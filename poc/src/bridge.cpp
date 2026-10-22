#include "bridge.h"

#include <girepository/girepository.h>
#include <gio/gio.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <exception>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Session;
struct Class;
struct Object {
  Session* session;
  GObject* nativeRef;
  napi_ref wrapper = nullptr;
  GType type;
  gulong destroyHandler = 0;
  gulong visibleHandler = 0;
  bool destroyed = false;
};

struct InfoDelete {
  template <typename T> void operator()(T* info) const {
    if (info) gi_base_info_unref(reinterpret_cast<GIBaseInfo*>(info));
  }
};
template <typename T> using Info = std::unique_ptr<T, InfoDelete>;

enum class Kind { Void, Boolean, Int32, Uint32, Double, String, Filename, Object, Unsupported };
struct Type {
  Kind kind = Kind::Unsupported;
  GType gtype = G_TYPE_INVALID;
  std::string reason;
};
struct Parameter {
  Type type;
  bool nullable;
  std::string name;
};
struct Callable {
  Session* session;
  Info<GIFunctionInfo> info;
  std::string name;
  std::string reason;
  Type result;
  std::vector<Parameter> parameters;
  GType receiver = G_TYPE_INVALID;
  bool constructor = false;
  GITransfer transfer = GI_TRANSFER_NOTHING;
};
struct Property {
  Session* session;
  GType receiver;
  GParamSpec* spec;
  std::string name;
  std::string reason;
};
struct Class {
  Session* session;
  GType type;
  std::string name;
  napi_ref constructor = nullptr;
  std::unique_ptr<Callable> nativeConstructor;
};
struct Connection {
  Session* session;
  Object* object;
  gulong handler = 0;
  napi_ref callback = nullptr;
  GType result;
};
struct Inventory {
  std::string name;
  std::string category;
  std::string reason;
};
struct NamespaceGlobal {
  Session* session;
  std::string name;
  std::string version;
};
struct Namespace {
  napi_ref root = nullptr;
  bool failedInitialization = false;
  std::vector<Inventory> entries;
};
struct InvocationFrame {
  std::vector<GIArgument> values;
  std::vector<std::string> strings;
  GIArgument result{};
};
struct Session {
  napi_env env;
  GIRepository* repository = nullptr;
  std::thread::id owner = std::this_thread::get_id();
  GMainLoop* loop = nullptr;
  std::atomic<bool> failed{false};
  bool closing = false;
  bool running = false;
  GType windowType = G_TYPE_INVALID;
  Info<GIFunctionInfo> destroyWindow;
  GListModel* toplevels = nullptr;
  gulong toplevelsHandler = 0;
  Object* wrapping = nullptr;
  std::unordered_map<GObject*, std::unique_ptr<Object>> objects;
  std::unordered_map<GType, std::unique_ptr<Class>> classes;
  std::unordered_map<std::string, Namespace> namespaces;
  std::vector<std::unique_ptr<NamespaceGlobal>> namespaceGlobals;
  std::vector<std::unique_ptr<Callable>> callables;
  std::vector<std::unique_ptr<Property>> properties;
  std::vector<std::unique_ptr<Connection>> connections;
};

void check(napi_status status) {
  if (status != napi_ok) throw std::runtime_error("Node-API operation failed");
}
[[noreturn]] void reject(const std::string& message) { throw std::runtime_error(message); }
void throwJS(napi_env env, const char* message) noexcept {
  bool pending = false;
  napi_is_exception_pending(env, &pending);
  if (!pending) napi_throw_error(env, nullptr, message);
}
template <typename F> napi_value boundary(napi_env env, F&& fn) noexcept {
  try { return fn(); }
  catch (const std::exception& error) { throwJS(env, error.what()); }
  catch (...) { throwJS(env, "Native bridge failure"); }
  return nullptr;
}
Session& session(napi_env env) {
  void* data = nullptr;
  check(napi_get_instance_data(env, &data));
  if (!data) reject("GNOME session is not installed");
  auto& s = *static_cast<Session*>(data);
  if (s.owner != std::this_thread::get_id()) reject("GNOME access requires the owner thread");
  if (s.closing) reject("GNOME session is shutting down");
  return s;
}
napi_value undefined(napi_env env) { napi_value v; check(napi_get_undefined(env, &v)); return v; }
napi_value null(napi_env env) { napi_value v; check(napi_get_null(env, &v)); return v; }
napi_value text(napi_env env, const std::string& str) {
  napi_value v; check(napi_create_string_utf8(env, str.data(), str.size(), &v)); return v;
}
napi_value number(napi_env env, double value) {
  napi_value v; check(napi_create_double(env, value, &v)); return v;
}
napi_valuetype jsKind(napi_env env, napi_value value) {
  napi_valuetype kind; check(napi_typeof(env, value, &kind)); return kind;
}
std::string stringValue(napi_env env, napi_value value) {
  if (jsKind(env, value) != napi_string) reject("Expected a string");
  size_t length;
  check(napi_get_value_string_utf8(env, value, nullptr, 0, &length));
  std::string result(length + 1, '\0');
  size_t copied;
  check(napi_get_value_string_utf8(env, value, result.data(), result.size(), &copied));
  result.resize(copied);
  if (result.find('\0') != std::string::npos) reject("Embedded NUL is not supported");
  return result;
}
double numeric(napi_env env, napi_value value, double low, double high, bool integral) {
  if (jsKind(env, value) != napi_number) reject("Expected a number");
  double result;
  check(napi_get_value_double(env, value, &result));
  if (!std::isfinite(result) || result < low || result > high ||
      (integral && std::trunc(result) != result)) reject("Number is outside the native range or is fractional");
  return result;
}
std::string camel(const char* name) {
  std::string result;
  bool upper = false;
  for (const char* p = name; *p; ++p) {
    if (*p == '_' || *p == '-') { upper = true; continue; }
    result += upper ? g_ascii_toupper(*p) : *p;
    upper = false;
  }
  return result;
}
struct Arguments {
  napi_value self = nullptr;
  void* data = nullptr;
  std::vector<napi_value> values;
  Arguments(napi_env env, napi_callback_info info) {
    size_t count = 0;
    check(napi_get_cb_info(env, info, &count, nullptr, &self, &data));
    values.resize(count);
    if (count) check(napi_get_cb_info(env, info, &count, values.data(), &self, &data));
  }
  void count(size_t expected) const {
    if (values.size() != expected) reject("Wrong argument count, expected " + std::to_string(expected));
  }
};
Object& unwrap(Session& s, napi_value value, GType expected = G_TYPE_OBJECT) {
  void* pointer = nullptr;
  if (jsKind(s.env, value) != napi_object || napi_unwrap(s.env, value, &pointer) != napi_ok || !pointer)
    reject("Expected a native GObject wrapper");
  Object* object = nullptr;
  for (auto& [native, entry] : s.objects) {
    if (entry.get() == pointer) { object = entry.get(); break; }
  }
  if (!object || !g_type_is_a(object->type, expected)) reject("Native object has the wrong GType");
  if (object->destroyed) reject("Native window has been destroyed");
  return *object;
}
Type typeFromInfo(GITypeInfo* info, bool result) {
  auto tag = gi_type_info_get_tag(info);
  bool pointer = gi_type_info_is_pointer(info);
  if (tag == GI_TYPE_TAG_VOID && !pointer && result) return {Kind::Void, 0, {}};
  if (tag == GI_TYPE_TAG_UTF8) return {Kind::String, 0, {}};
  if (tag == GI_TYPE_TAG_FILENAME) return {Kind::Filename, 0, {}};
  if (tag == GI_TYPE_TAG_INTERFACE && pointer) {
    Info<GIBaseInfo> target(gi_type_info_get_interface(info));
    if (target && (GI_IS_OBJECT_INFO(target.get()) || GI_IS_INTERFACE_INFO(target.get()))) {
      GType type = gi_registered_type_info_get_g_type(GI_REGISTERED_TYPE_INFO(target.get()));
      if (type && g_type_is_a(type, G_TYPE_OBJECT))
        return {Kind::Object, type, {}};
    }
  }
  if (!pointer) {
    switch (tag) {
      case GI_TYPE_TAG_BOOLEAN: return {Kind::Boolean, 0, {}};
      case GI_TYPE_TAG_INT32: return {Kind::Int32, 0, {}};
      case GI_TYPE_TAG_UINT32: return {Kind::Uint32, 0, {}};
      case GI_TYPE_TAG_DOUBLE: return {Kind::Double, 0, {}};
      default: break;
    }
  }
  return {Kind::Unsupported, 0, std::string("Unsupported native type ") + gi_type_tag_to_string(tag) + (pointer ? " pointer" : "")};
}
Type typeFromGType(GType type) {
  if (type == G_TYPE_BOOLEAN) return {Kind::Boolean, 0, {}};
  if (type == G_TYPE_INT) return {Kind::Int32, 0, {}};
  if (type == G_TYPE_UINT) return {Kind::Uint32, 0, {}};
  if (type == G_TYPE_DOUBLE) return {Kind::Double, 0, {}};
  if (type == G_TYPE_STRING) return {Kind::String, 0, {}};
  if (g_type_is_a(type, G_TYPE_OBJECT)) return {Kind::Object, type, {}};
  return {Kind::Unsupported, 0, std::string("Unsupported GValue type ") + g_type_name(type)};
}
Class& ensureClass(Session& s, GIObjectInfo* info);
napi_value wrap(Session& s, GObject* native, GITransfer transfer, bool constructor);

void fromJS(Session& s, const Type& type, bool nullable, napi_value value,
            GIArgument& out, std::string& storage) {
  if (jsKind(s.env, value) == napi_null) {
    if (!nullable || (type.kind != Kind::Object && type.kind != Kind::String && type.kind != Kind::Filename))
      reject("Native argument is not nullable");
    out.v_pointer = nullptr;
    return;
  }
  switch (type.kind) {
    case Kind::Boolean:
      if (jsKind(s.env, value) != napi_boolean) reject("Expected a boolean");
      { bool b; check(napi_get_value_bool(s.env, value, &b)); out.v_boolean = b; }
      return;
    case Kind::Int32: out.v_int32 = static_cast<int32_t>(numeric(s.env, value, INT32_MIN, INT32_MAX, true)); return;
    case Kind::Uint32: out.v_uint32 = static_cast<uint32_t>(numeric(s.env, value, 0, UINT32_MAX, true)); return;
    case Kind::Double: out.v_double = numeric(s.env, value, -std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), false); return;
    case Kind::String: storage = stringValue(s.env, value); out.v_string = storage.data(); return;
    case Kind::Filename: {
      auto utf8 = stringValue(s.env, value);
      GError* error = nullptr;
      char* filename = g_filename_from_utf8(utf8.c_str(), utf8.size(), nullptr, nullptr, &error);
      if (!filename) {
        std::string message = error ? error->message : "Filename conversion failed";
        g_clear_error(&error); reject(message);
      }
      storage = filename; g_free(filename); out.v_string = storage.data(); return;
    }
    case Kind::Object: out.v_pointer = unwrap(s, value, type.gtype).nativeRef; return;
    default: reject(type.reason.empty() ? "Unsupported input type" : type.reason);
  }
}
napi_value toJS(Session& s, const Type& type, const GIArgument& arg,
                GITransfer transfer = GI_TRANSFER_NOTHING, bool constructor = false) {
  napi_value result;
  switch (type.kind) {
    case Kind::Void: return undefined(s.env);
    case Kind::Boolean: check(napi_get_boolean(s.env, arg.v_boolean, &result)); return result;
    case Kind::Int32: check(napi_create_int32(s.env, arg.v_int32, &result)); return result;
    case Kind::Uint32: check(napi_create_uint32(s.env, arg.v_uint32, &result)); return result;
    case Kind::Double: return number(s.env, arg.v_double);
    case Kind::String:
    case Kind::Filename: {
      if (!arg.v_string) return null(s.env);
      std::unique_ptr<char, decltype(&g_free)> owned(transfer == GI_TRANSFER_EVERYTHING ? arg.v_string : nullptr, g_free);
      if (type.kind == Kind::String) return text(s.env, arg.v_string);
      GError* error = nullptr;
      std::unique_ptr<char, decltype(&g_free)> utf8(g_filename_to_utf8(arg.v_string, -1, nullptr, nullptr, &error), g_free);
      if (!utf8) {
        std::string message = error ? error->message : "Filename conversion failed";
        g_clear_error(&error); reject(message);
      }
      return text(s.env, utf8.get());
    }
    case Kind::Object: {
      auto* object = static_cast<GObject*>(arg.v_pointer);
      if (object && !g_type_is_a(G_OBJECT_TYPE(object), type.gtype)) {
        if (transfer == GI_TRANSFER_EVERYTHING) g_object_unref(object);
        reject("Native return value has the wrong GType");
      }
      return wrap(s, object, transfer, constructor);
    }
    default: reject(type.reason);
  }
}
std::unique_ptr<Callable> describe(Session& s, GIFunctionInfo* info, const std::string& name) {
  auto call = std::make_unique<Callable>();
  call->session = &s;
  call->info.reset(info);
  call->name = name;
  auto* ci = GI_CALLABLE_INFO(info);
  auto flags = gi_function_info_get_flags(info);
  call->constructor = flags & GI_FUNCTION_IS_CONSTRUCTOR;
  auto unsupported = [&](const std::string& reason) { if (call->reason.empty()) call->reason = reason; };
  if (gi_callable_info_can_throw_gerror(ci)) unsupported("GError signatures are not implemented");
  if (gi_callable_info_skip_return(ci)) unsupported("Skipped return values are not implemented");
  if (gi_callable_info_get_instance_ownership_transfer(ci) != GI_TRANSFER_NOTHING)
    unsupported("Instance ownership transfer is not implemented");
  if (flags & GI_FUNCTION_IS_METHOD) {
    auto* container = gi_base_info_get_container(reinterpret_cast<GIBaseInfo*>(info));
    if (container && (GI_IS_OBJECT_INFO(container) || GI_IS_INTERFACE_INFO(container))) {
      call->receiver = gi_registered_type_info_get_g_type(GI_REGISTERED_TYPE_INFO(container));
      if (!call->receiver) unsupported("Unregistered receiver type");
    } else unsupported("Non-GObject methods are not implemented");
  }
  Info<GITypeInfo> result(gi_callable_info_get_return_type(ci));
  call->result = typeFromInfo(result.get(), true);
  if (call->result.kind == Kind::Unsupported) unsupported("Return value. " + call->result.reason);
  call->transfer = gi_callable_info_get_caller_owns(ci);
  if (call->transfer == GI_TRANSFER_CONTAINER) unsupported("Container return ownership is not implemented");
  for (unsigned i = 0; i < gi_callable_info_get_n_args(ci); ++i) {
    Info<GIArgInfo> arg(gi_callable_info_get_arg(ci, i));
    Info<GITypeInfo> type(gi_arg_info_get_type_info(arg.get()));
    Parameter parameter{typeFromInfo(type.get(), false), !!gi_arg_info_may_be_null(arg.get()),
                        gi_base_info_get_name(reinterpret_cast<GIBaseInfo*>(arg.get()))};
    if (gi_arg_info_get_direction(arg.get()) != GI_DIRECTION_IN) unsupported("Out/inout arguments are not implemented");
    if (gi_arg_info_get_ownership_transfer(arg.get()) != GI_TRANSFER_NOTHING) unsupported("Input ownership transfer is not implemented");
    if (gi_arg_info_is_skip(arg.get()) || gi_arg_info_is_caller_allocates(arg.get())) unsupported("Hidden/caller-allocated arguments are not implemented");
    unsigned index;
    if (gi_arg_info_get_closure_index(arg.get(), &index) || gi_arg_info_get_destroy_index(arg.get(), &index) ||
        gi_arg_info_get_scope(arg.get()) != GI_SCOPE_TYPE_INVALID) unsupported("Callback arguments are not implemented");
    if (parameter.type.kind == Kind::Unsupported) unsupported("Argument " + parameter.name + ". " + parameter.type.reason);
    call->parameters.push_back(std::move(parameter));
  }
  return call;
}
InvocationFrame invokeNative(Session& s, const Callable& call,
                             const std::vector<napi_value>& values, napi_value receiver) {
  if (!call.reason.empty()) reject(call.name + ". " + call.reason);
  if (values.size() != call.parameters.size())
    reject("Wrong argument count, expected " + std::to_string(call.parameters.size()));
  InvocationFrame frame;
  const size_t offset = call.receiver ? 1 : 0;
  frame.values.resize(values.size() + offset);
  frame.strings.resize(values.size());
  if (call.receiver) frame.values[0].v_pointer = unwrap(s, receiver, call.receiver).nativeRef;
  for (size_t i = 0; i < values.size(); ++i) {
    const auto& parameter = call.parameters[i];
    fromJS(s, parameter.type, parameter.nullable, values[i], frame.values[i + offset], frame.strings[i]);
  }
  GError* error = nullptr;
  if (!gi_function_info_invoke(call.info.get(), frame.values.data(), frame.values.size(), nullptr, 0, &frame.result, &error)) {
    std::string message = error ? error->message : "Native invocation failed";
    g_clear_error(&error); reject(call.name + ". " + message);
  }
  return frame;
}
napi_value invoke(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env);
    Arguments args(env, info);
    const auto& call = *static_cast<Callable*>(args.data);
    auto frame = invokeNative(s, call, args.values, args.self);
    return toJS(s, call.result, frame.result, call.transfer, call.constructor);
  });
}

GIArgument fromGValue(const GValue* value, const Type& type) {
  GIArgument arg{};
  switch (type.kind) {
    case Kind::Boolean: arg.v_boolean = g_value_get_boolean(value); break;
    case Kind::Int32: arg.v_int32 = g_value_get_int(value); break;
    case Kind::Uint32: arg.v_uint32 = g_value_get_uint(value); break;
    case Kind::Double: arg.v_double = g_value_get_double(value); break;
    case Kind::String: arg.v_string = const_cast<char*>(g_value_get_string(value)); break;
    case Kind::Object: arg.v_pointer = g_value_get_object(value); break;
    default: reject(type.reason);
  }
  return arg;
}
void intoGValue(GValue* value, const Type& type, const GIArgument& arg) {
  switch (type.kind) {
    case Kind::Boolean: g_value_set_boolean(value, arg.v_boolean); break;
    case Kind::Int32: g_value_set_int(value, arg.v_int32); break;
    case Kind::Uint32: g_value_set_uint(value, arg.v_uint32); break;
    case Kind::Double: g_value_set_double(value, arg.v_double); break;
    case Kind::String: g_value_set_string(value, arg.v_string); break;
    case Kind::Object: g_value_set_object(value, arg.v_pointer); break;
    default: reject(type.reason);
  }
}
struct Value {
  GValue value = G_VALUE_INIT;
  explicit Value(GType type) { g_value_init(&value, type); }
  ~Value() { g_value_unset(&value); }
};
napi_value getProperty(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(0);
    auto& property = *static_cast<Property*>(args.data);
    if (!property.reason.empty()) reject(property.name + ". " + property.reason);
    if (!(property.spec->flags & G_PARAM_READABLE)) reject("Native property is not readable");
    auto& object = unwrap(s, args.self, property.receiver);
    Value value(G_PARAM_SPEC_VALUE_TYPE(property.spec));
    g_object_get_property(object.nativeRef, property.spec->name, &value.value);
    auto type = typeFromGType(G_VALUE_TYPE(&value.value));
    return toJS(s, type, fromGValue(&value.value, type));
  });
}
napi_value setProperty(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(1);
    auto& property = *static_cast<Property*>(args.data);
    if (!property.reason.empty()) reject(property.name + ". " + property.reason);
    if (!(property.spec->flags & G_PARAM_WRITABLE) || property.spec->flags & G_PARAM_CONSTRUCT_ONLY)
      reject("Native property is not writable after construction");
    auto& object = unwrap(s, args.self, property.receiver);
    auto type = typeFromGType(G_PARAM_SPEC_VALUE_TYPE(property.spec));
    GIArgument argument{}; std::string storage;
    fromJS(s, type, true, args.values[0], argument, storage);
    Value value(G_PARAM_SPEC_VALUE_TYPE(property.spec));
    intoGValue(&value.value, type, argument);
    if (g_param_value_validate(property.spec, &value.value)) reject("Property value is outside its GParamSpec range");
    g_object_set_property(object.nativeRef, property.spec->name, &value.value);
    return undefined(env);
  });
}
void callbackFailure(Session& s, const char* message) noexcept {
  std::fprintf(stderr, "NativeScript GNOME callback error. %s\n", message);
  s.failed.store(true);
  g_main_loop_quit(s.loop);
}
void reportPending(Session& s) noexcept {
  bool pending = false;
  napi_is_exception_pending(s.env, &pending);
  if (!pending) return;
  napi_value error = nullptr, description = nullptr;
  napi_get_and_clear_last_exception(s.env, &error);
  if (error && napi_coerce_to_string(s.env, error, &description) == napi_ok) {
    char buffer[2048]; size_t length = 0;
    if (napi_get_value_string_utf8(s.env, description, buffer, sizeof buffer, &length) == napi_ok)
      std::fprintf(stderr, "%s\n", buffer);
  }
  napi_is_exception_pending(s.env, &pending);
  if (pending) napi_get_and_clear_last_exception(s.env, &error);
}
void signalMarshal(GClosure* closure, GValue* result, guint count, const GValue* values, gpointer, gpointer) noexcept {
  auto& connection = *static_cast<Connection*>(closure->data);
  auto& s = *connection.session;
  if (result && G_VALUE_HOLDS_BOOLEAN(result)) g_value_set_boolean(result, false);
  if (s.owner != std::this_thread::get_id()) {
    callbackFailure(s, "Off-thread signal entry is not implemented"); return;
  }
  if (s.closing || s.failed.load()) return;
  napi_handle_scope scope = nullptr;
  if (napi_open_handle_scope(s.env, &scope) != napi_ok) {
    callbackFailure(s, "Could not open callback handle scope"); return;
  }
  try {
    if (count != 1 || !G_VALUE_HOLDS_OBJECT(&values[0])) reject("Unsupported signal parameters");
    napi_value callback, receiver, returned;
    check(napi_get_reference_value(s.env, connection.callback, &callback));
    auto type = typeFromGType(G_VALUE_TYPE(&values[0]));
    receiver = toJS(s, type, fromGValue(&values[0], type));
    check(napi_call_function(s.env, receiver, callback, 1, &receiver, &returned));
    if (connection.result == G_TYPE_BOOLEAN) {
      if (jsKind(s.env, returned) != napi_boolean) reject("Boolean signal callback must return a boolean");
      bool b; check(napi_get_value_bool(s.env, returned, &b)); g_value_set_boolean(result, b);
    }
  } catch (const std::exception& error) {
    callbackFailure(s, error.what()); reportPending(s);
  } catch (...) { callbackFailure(s, "Unknown signal callback failure"); reportPending(s); }
  if (napi_close_handle_scope(s.env, scope) != napi_ok) callbackFailure(s, "Could not close callback handle scope");
}
struct Signal { guint id; GQuark detail; GType result; };
Signal signalInfo(Object& object, const std::string& name) {
  guint id; GQuark detail;
  if (!g_signal_parse_name(name.c_str(), object.type, &id, &detail, true)) reject("Unknown native signal " + name);
  GSignalQuery query{}; g_signal_query(id, &query);
  GType result = query.return_type & ~G_SIGNAL_TYPE_STATIC_SCOPE;
  if (query.n_params != 0 || (result != G_TYPE_NONE && result != G_TYPE_BOOLEAN))
    reject("Unsupported signal signature. Only no-parameter void/boolean signals are implemented");
  return {id, detail, result};
}
napi_value connect(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(2);
    auto& object = unwrap(s, args.self);
    auto signal = signalInfo(object, stringValue(env, args.values[0]));
    if (jsKind(env, args.values[1]) != napi_function) reject("Signal callback must be a function");
    auto connection = std::make_unique<Connection>();
    connection->session = &s; connection->object = &object; connection->result = signal.result;
    check(napi_create_reference(env, args.values[1], 1, &connection->callback));
    auto* pointer = connection.get();
    s.connections.push_back(std::move(connection));
    GClosure* closure = g_closure_new_simple(sizeof(GClosure), pointer);
    g_closure_set_marshal(closure, signalMarshal);
    pointer->handler = g_signal_connect_closure_by_id(object.nativeRef, signal.id, signal.detail, closure, false);
    if (!pointer->handler) reject("Signal connection failed");
    return number(env, pointer->handler);
  });
}
napi_value disconnect(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(1);
    auto& object = unwrap(s, args.self);
    double id = numeric(env, args.values[0], 1, 9007199254740991.0, true);
    for (auto& connection : s.connections) {
      if (connection->object == &object && static_cast<double>(connection->handler) == id) {
        if (g_signal_handler_is_connected(object.nativeRef, connection->handler))
          g_signal_handler_disconnect(object.nativeRef, connection->handler);
        return undefined(env);
      }
    }
    reject("Signal handler does not belong to this object/session");
  });
}
napi_value emit(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(2);
    auto& object = unwrap(s, args.values[0]);
    auto signal = signalInfo(object, stringValue(env, args.values[1]));
    Value instance(object.type); g_value_set_object(&instance.value, object.nativeRef);
    if (signal.result == G_TYPE_NONE) {
      g_signal_emitv(&instance.value, signal.id, signal.detail, nullptr);
      return undefined(env);
    }
    Value result(signal.result);
    g_signal_emitv(&instance.value, signal.id, signal.detail, &result.value);
    return toJS(s, typeFromGType(signal.result), fromGValue(&result.value, typeFromGType(signal.result)));
  });
}

bool visibleWindows(Session& s) {
  if (!s.toplevels) return false;
  for (guint i = 0; i < g_list_model_get_n_items(s.toplevels); ++i) {
    auto* window = static_cast<GObject*>(g_list_model_get_item(s.toplevels, i));
    if (!window) continue;
    gboolean visible = false;
    g_object_get(window, "visible", &visible, nullptr);
    g_object_unref(window);
    if (visible) return true;
  }
  return false;
}
void windowDestroyed(GObject*, gpointer data) noexcept {
  auto& object = *static_cast<Object*>(data);
  auto& s = *object.session;
  if (s.owner != std::this_thread::get_id()) { callbackFailure(s, "Off-thread window destruction"); return; }
  object.destroyed = true;
  if (!visibleWindows(s)) g_main_loop_quit(s.loop);
}
void windowVisible(GObject*, GParamSpec*, gpointer data) noexcept {
  auto& s = *static_cast<Session*>(data);
  if (s.owner != std::this_thread::get_id()) { callbackFailure(s, "Off-thread window change"); return; }
  if (s.running && !visibleWindows(s)) g_main_loop_quit(s.loop);
}
void toplevelsChanged(GListModel* model, guint, guint, guint, gpointer data) noexcept {
  auto& s = *static_cast<Session*>(data);
  if (s.owner != std::this_thread::get_id()) { callbackFailure(s, "Off-thread toplevel registry change"); return; }
  for (auto& [native, object] : s.objects) {
    if (!s.windowType || !g_type_is_a(object->type, s.windowType) || object->destroyed) continue;
    bool registered = false;
    for (guint i = 0; i < g_list_model_get_n_items(model); ++i) {
      auto* item = static_cast<GObject*>(g_list_model_get_item(model, i));
      registered = item == native;
      if (item) g_object_unref(item);
      if (registered) break;
    }
    if (!registered) object->destroyed = true;
  }
  windowVisible(nullptr, nullptr, data);
}
Object& retain(Session& s, GObject* native, GITransfer transfer, bool constructor) {
  auto found = s.objects.find(native);
  if (found != s.objects.end()) {
    if (transfer == GI_TRANSFER_EVERYTHING) g_object_unref(native);
    return *found->second;
  }
  // A constructor owns its initial floating reference. A borrowed getter never does.
  if ((constructor || transfer == GI_TRANSFER_EVERYTHING) && g_object_is_floating(native)) g_object_ref_sink(native);
  else if (transfer != GI_TRANSFER_EVERYTHING) g_object_ref(native);
  auto object = std::make_unique<Object>();
  object->session = &s; object->nativeRef = native; object->type = G_OBJECT_TYPE(native);
  auto* pointer = object.get();
  s.objects.emplace(native, std::move(object));
  if (s.windowType && g_type_is_a(pointer->type, s.windowType)) {
    pointer->destroyHandler = g_signal_connect(native, "destroy", G_CALLBACK(windowDestroyed), pointer);
    pointer->visibleHandler = g_signal_connect(native, "notify::visible", G_CALLBACK(windowVisible), &s);
  }
  return *pointer;
}
napi_value construct(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info);
    auto& klass = *static_cast<Class*>(args.data);
    napi_value target; check(napi_get_new_target(env, info, &target));
    if (!target) reject("Native class constructor requires new");
    napi_value constructor; check(napi_get_reference_value(env, klass.constructor, &constructor));
    bool exact = false; check(napi_strict_equals(env, target, constructor, &exact));
    if (!exact) reject("Native subclass registration is not implemented");
    Object* object = s.wrapping;
    s.wrapping = nullptr;
    if (!object) {
      if (!G_TYPE_IS_INSTANTIATABLE(klass.type) || G_TYPE_IS_ABSTRACT(klass.type)) reject("Native type is abstract or noninstantiable");
      if (!klass.nativeConstructor) reject("No introspected native constructor named new. Use a supported named factory");
      const auto& factory = *klass.nativeConstructor;
      if (factory.result.kind != Kind::Object) reject("Native constructor does not return a GObject");
      auto frame = invokeNative(s, factory, args.values, args.self);
      auto* native = static_cast<GObject*>(frame.result.v_pointer);
      if (!native) reject("Native constructor failed");
      if (!g_type_is_a(G_OBJECT_TYPE(native), klass.type)) {
        if (factory.transfer == GI_TRANSFER_EVERYTHING) g_object_unref(native);
        reject("Native constructor returned the wrong GType");
      }
      object = &retain(s, native, factory.transfer, true);
    } else {
      args.count(0);
    }
    check(napi_wrap(env, args.self, object, nullptr, nullptr, nullptr));
    check(napi_create_reference(env, args.self, 1, &object->wrapper));
    return args.self;
  });
}
void inherit(napi_env env, napi_value child, napi_value parent) {
  napi_value global, object, setter, ignored;
  check(napi_get_global(env, &global)); check(napi_get_named_property(env, global, "Object", &object));
  check(napi_get_named_property(env, object, "setPrototypeOf", &setter));
  napi_value values[]{child, parent};
  check(napi_call_function(env, object, setter, 2, values, &ignored));
}
void addCallable(Session& s, napi_value object, GIFunctionInfo* info, const std::string& prefix,
                 std::vector<napi_property_descriptor>* descriptors = nullptr,
                 std::unordered_set<std::string>* defined = nullptr) {
  std::string name = camel(gi_base_info_get_name(reinterpret_cast<GIBaseInfo*>(info)));
  auto call = describe(s, info, prefix + "." + name);
  auto* pointer = call.get();
  auto ns = gi_base_info_get_namespace(reinterpret_cast<GIBaseInfo*>(info));
  s.namespaces[ns].entries.push_back({call->name, "callable", call->reason});
  s.callables.push_back(std::move(call));
  if (defined && !defined->insert(name).second) return;
  if (descriptors) {
    napi_property_descriptor property{};
    property.utf8name = pointer->name.c_str() + prefix.size() + 1;
    property.method = invoke; property.data = pointer;
    property.attributes = static_cast<napi_property_attributes>(napi_default_method | (pointer->receiver ? 0 : napi_static));
    descriptors->push_back(property);
  } else {
    napi_value fn; check(napi_create_function(s.env, name.c_str(), name.size(), invoke, pointer, &fn));
    check(napi_set_named_property(s.env, object, name.c_str(), fn));
  }
}
Class& ensureClass(Session& s, GIObjectInfo* info) {
  GType type = gi_registered_type_info_get_g_type(GI_REGISTERED_TYPE_INFO(info));
  if (!type || !g_type_is_a(type, G_TYPE_OBJECT)) reject("Non-GObject class is not implemented");
  if (auto found = s.classes.find(type); found != s.classes.end()) return *found->second;
  auto klass = std::make_unique<Class>();
  klass->session = &s; klass->type = type; klass->name = gi_base_info_get_name(reinterpret_cast<GIBaseInfo*>(info));
  auto* pointer = klass.get();
  s.classes.emplace(type, std::move(klass));
  Info<GIObjectInfo> parent(gi_object_info_get_parent(info));
  Class* parentClass = parent ? &ensureClass(s, parent.get()) : nullptr;
  std::string ns = gi_base_info_get_namespace(reinterpret_cast<GIBaseInfo*>(info));
  std::string prefix = ns + "." + pointer->name;
  Info<GIFunctionInfo> factory(gi_object_info_find_method(info, "new"));
  if (factory && (gi_function_info_get_flags(factory.get()) & GI_FUNCTION_IS_CONSTRUCTOR))
    pointer->nativeConstructor = describe(s, factory.release(), prefix);
  std::string constructorReason;
  if (G_TYPE_IS_ABSTRACT(type) || !G_TYPE_IS_INSTANTIATABLE(type)) constructorReason = "Native type is abstract or noninstantiable";
  else if (!pointer->nativeConstructor) constructorReason = "No introspected native constructor named new. Use a supported named factory";
  else if (pointer->nativeConstructor->result.kind != Kind::Object) constructorReason = "Native constructor does not return a GObject";
  else constructorReason = pointer->nativeConstructor->reason;
  s.namespaces[ns].entries.push_back({prefix, "constructor", constructorReason});
  for (unsigned i = 0; i < gi_object_info_get_n_signals(info); ++i) {
    Info<GISignalInfo> signal(gi_object_info_get_signal(info, i));
    auto* callable = GI_CALLABLE_INFO(signal.get());
    Info<GITypeInfo> result(gi_callable_info_get_return_type(callable));
    auto converted = typeFromInfo(result.get(), true);
    bool supported = gi_callable_info_get_n_args(callable) == 0 &&
                     (converted.kind == Kind::Void || converted.kind == Kind::Boolean);
    s.namespaces[ns].entries.push_back({prefix + "::" + gi_base_info_get_name(reinterpret_cast<GIBaseInfo*>(signal.get())),
        "signal", supported ? "" : "Signal parameter/return conversions are not implemented"});
  }
  std::vector<napi_property_descriptor> descriptors;
  std::unordered_set<std::string> defined;
  for (unsigned i = 0; i < gi_object_info_get_n_methods(info); ++i)
    addCallable(s, nullptr, gi_object_info_get_method(info, i), prefix, &descriptors, &defined);
  for (unsigned i = 0; i < gi_object_info_get_n_interfaces(info); ++i) {
    Info<GIInterfaceInfo> iface(gi_object_info_get_interface(info, i));
    for (unsigned j = 0; j < gi_interface_info_get_n_methods(iface.get()); ++j) {
      auto* method = gi_interface_info_get_method(iface.get(), j);
      if (gi_function_info_get_flags(method) & GI_FUNCTION_IS_METHOD)
        addCallable(s, nullptr, method, prefix, &descriptors, &defined);
      else gi_base_info_unref(reinterpret_cast<GIBaseInfo*>(method));
    }
  }
  auto addControl = [&](const char* name, napi_callback callback) {
    napi_property_descriptor descriptor{}; descriptor.utf8name = name; descriptor.method = callback;
    descriptor.attributes = napi_default_method;
    descriptors.push_back(descriptor); defined.insert(name);
  };
  addControl("connect", connect); addControl("disconnect", disconnect);
  GObjectClass* objectClass = G_OBJECT_CLASS(g_type_class_ref(type));
  if (objectClass) {
    guint count = 0;
    GParamSpec** specs = g_object_class_list_properties(objectClass, &count);
    for (guint i = 0; i < count; ++i) {
      std::string name = camel(specs[i]->name);
      if (!defined.insert(name).second) continue;
      auto property = std::make_unique<Property>();
      property->session = &s; property->receiver = type; property->spec = g_param_spec_ref(specs[i]); property->name = name;
      property->reason = typeFromGType(G_PARAM_SPEC_VALUE_TYPE(specs[i])).reason;
      s.namespaces[ns].entries.push_back({prefix + "." + name, "property", property->reason});
      napi_property_descriptor descriptor{};
      descriptor.utf8name = property->name.c_str(); descriptor.getter = getProperty; descriptor.setter = setProperty;
      descriptor.attributes = napi_enumerable; descriptor.data = property.get();
      descriptors.push_back(descriptor); s.properties.push_back(std::move(property));
    }
    g_free(specs); g_type_class_unref(objectClass);
  }
  napi_value constructor, prototype;
  check(napi_define_class(s.env, pointer->name.c_str(), pointer->name.size(), construct, pointer,
                         0, nullptr, &constructor));
  check(napi_get_named_property(s.env, constructor, "prototype", &prototype));
  for (auto descriptor : descriptors) {
    napi_value target = descriptor.attributes & napi_static ? constructor : prototype;
    descriptor.attributes = static_cast<napi_property_attributes>(descriptor.attributes & ~napi_static);
    check(napi_define_properties(s.env, target, 1, &descriptor));
  }
  check(napi_create_reference(s.env, constructor, 1, &pointer->constructor));
  if (parentClass) {
    napi_value parentConstructor, proto, parentProto;
    check(napi_get_reference_value(s.env, parentClass->constructor, &parentConstructor));
    check(napi_get_named_property(s.env, constructor, "prototype", &proto));
    check(napi_get_named_property(s.env, parentConstructor, "prototype", &parentProto));
    inherit(s.env, proto, parentProto); inherit(s.env, constructor, parentConstructor);
  }
  return *pointer;
}
napi_value wrap(Session& s, GObject* native, GITransfer transfer, bool constructor) {
  if (!native) return null(s.env);
  auto& object = retain(s, native, transfer, constructor);
  if (object.wrapper) { napi_value result; check(napi_get_reference_value(s.env, object.wrapper, &result)); return result; }
  Class* klass = nullptr;
  for (GType type = object.type; type && !klass; type = g_type_parent(type)) {
    Info<GIBaseInfo> info(gi_repository_find_by_gtype(s.repository, type));
    if (info && GI_IS_OBJECT_INFO(info.get())) klass = &ensureClass(s, GI_OBJECT_INFO(info.get()));
  }
  if (!klass) reject("No GObject class metadata for returned object");
  napi_value ctor, result; check(napi_get_reference_value(s.env, klass->constructor, &ctor));
  s.wrapping = &object;
  auto status = napi_new_instance(s.env, ctor, 0, nullptr, &result);
  s.wrapping = nullptr;
  check(status); return result;
}

napi_value unsupported(napi_env env, napi_callback_info info) {
  return boundary(env, [&]() -> napi_value {
    session(env); Arguments args(env, info);
    reject(static_cast<Callable*>(args.data)->reason);
  });
}
napi_value unsupportedMember(Session& s, napi_value target, const std::string& ns, const std::string& name, const std::string& reason) {
  auto entry = std::make_unique<Callable>(); entry->session = &s; entry->name = name; entry->reason = reason;
  napi_value stub; check(napi_create_function(s.env, name.c_str(), name.size(), unsupported, entry.get(), &stub));
  check(napi_set_named_property(s.env, target, name.c_str(), stub));
  s.callables.push_back(std::move(entry));
  s.namespaces[ns].entries.push_back({ns + "." + name, "type", reason});
  return stub;
}
void addMetadataMethods(Session& s, napi_value target, GIBaseInfo* info, const std::string& prefix) {
  if (GI_IS_STRUCT_INFO(info)) {
    for (unsigned i = 0; i < gi_struct_info_get_n_methods(GI_STRUCT_INFO(info)); ++i)
      addCallable(s, target, gi_struct_info_get_method(GI_STRUCT_INFO(info), i), prefix);
  } else if (GI_IS_UNION_INFO(info)) {
    for (unsigned i = 0; i < gi_union_info_get_n_methods(GI_UNION_INFO(info)); ++i)
      addCallable(s, target, gi_union_info_get_method(GI_UNION_INFO(info), i), prefix);
  } else if (GI_IS_INTERFACE_INFO(info)) {
    for (unsigned i = 0; i < gi_interface_info_get_n_methods(GI_INTERFACE_INFO(info)); ++i)
      addCallable(s, target, gi_interface_info_get_method(GI_INTERFACE_INFO(info), i), prefix);
  }
}
napi_value loadNamespace(Session& s, const std::string& name, const char* version) {
  if (s.namespaces[name].failedInitialization) reject("Namespace initialization previously failed. " + name);
  if (auto found = s.namespaces.find(name); found != s.namespaces.end() && found->second.root) {
    napi_value result; check(napi_get_reference_value(s.env, found->second.root, &result)); return result;
  }
  GError* error = nullptr;
  if (!gi_repository_require(s.repository, name.c_str(), version, static_cast<GIRepositoryLoadFlags>(0), &error)) {
    std::string message = error ? error->message : "Could not load typelib"; g_clear_error(&error); reject(message);
  }
  s.namespaces[name].failedInitialization = true;
  napi_value object, global;
  check(napi_create_object(s.env, &object));
  for (unsigned i = 0; i < gi_repository_get_n_infos(s.repository, name.c_str()); ++i) {
    Info<GIBaseInfo> info(gi_repository_get_info(s.repository, name.c_str(), i));
    std::string member = gi_base_info_get_name(info.get());
    std::string prefix = name + "." + member;
    if (GI_IS_FUNCTION_INFO(info.get())) {
      addCallable(s, object, GI_FUNCTION_INFO(gi_base_info_ref(info.get())), name);
    } else if (GI_IS_OBJECT_INFO(info.get())) {
      GType type = gi_registered_type_info_get_g_type(GI_REGISTERED_TYPE_INFO(info.get()));
      if (type && g_type_is_a(type, G_TYPE_OBJECT)) {
        auto& klass = ensureClass(s, GI_OBJECT_INFO(info.get()));
        napi_value ctor; check(napi_get_reference_value(s.env, klass.constructor, &ctor));
        check(napi_set_named_property(s.env, object, member.c_str(), ctor));
      } else unsupportedMember(s, object, name, member, "Non-GObject classes are not implemented");
    } else if (GI_IS_ENUM_INFO(info.get())) {
      napi_value enumeration; check(napi_create_object(s.env, &enumeration));
      auto* ei = GI_ENUM_INFO(info.get());
      for (unsigned j = 0; j < gi_enum_info_get_n_values(ei); ++j) {
        Info<GIValueInfo> value(gi_enum_info_get_value(ei, j));
        auto integer = gi_value_info_get_value(value.get());
        if (integer >= -9007199254740991LL && integer <= 9007199254740991LL)
          check(napi_set_named_property(s.env, enumeration, gi_base_info_get_name(reinterpret_cast<GIBaseInfo*>(value.get())), number(s.env, integer)));
      }
      for (unsigned j = 0; j < gi_enum_info_get_n_methods(ei); ++j)
        addCallable(s, enumeration, gi_enum_info_get_method(ei, j), prefix);
      check(napi_set_named_property(s.env, object, member.c_str(), enumeration));
    } else if (GI_IS_CONSTANT_INFO(info.get())) {
      auto* ci = GI_CONSTANT_INFO(info.get());
      Info<GITypeInfo> ti(gi_constant_info_get_type_info(ci)); auto type = typeFromInfo(ti.get(), true);
      if (type.kind == Kind::Unsupported || type.kind == Kind::Object || type.kind == Kind::Void) {
        unsupportedMember(s, object, name, member, "Constant conversion is not implemented. " + type.reason);
      } else {
        GIArgument value{};
        if (!gi_constant_info_get_value(ci, &value)) reject("Could not read constant " + prefix);
        try {
          auto js = toJS(s, type, value);
          check(napi_set_named_property(s.env, object, member.c_str(), js));
        } catch (...) { gi_constant_info_free_value(ci, &value); throw; }
        gi_constant_info_free_value(ci, &value);
      }
    } else {
      auto target = unsupportedMember(s, object, name, member, "This metadata type has no implemented constructor/conversion");
      addMetadataMethods(s, target, info.get(), prefix);
    }
  }
  check(napi_create_reference(s.env, object, 1, &s.namespaces[name].root));
  check(napi_get_global(s.env, &global));
  napi_property_descriptor published{};
  published.utf8name = name.c_str(); published.value = object;
  published.attributes = static_cast<napi_property_attributes>(napi_writable | napi_enumerable | napi_configurable);
  check(napi_define_properties(s.env, global, 1, &published));
  s.namespaces[name].failedInitialization = false;
  return object;
}
napi_value namespaceGetter(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(0);
    const auto& candidate = *static_cast<NamespaceGlobal*>(args.data);
    const char* version = gi_repository_is_registered(s.repository, candidate.name.c_str(), nullptr)
        ? gi_repository_get_version(s.repository, candidate.name.c_str()) : candidate.version.c_str();
    return loadNamespace(s, candidate.name, version);
  });
}
void registerNamespaces(Session& s) {
  std::unordered_map<std::string, std::string> versions;
  size_t count = 0;
  const char* const* paths = gi_repository_get_search_path(s.repository, &count);
  for (size_t i = 0; i < count; ++i) {
    GDir* directory = g_dir_open(paths[i], 0, nullptr);
    if (!directory) continue;
    while (const char* file = g_dir_read_name(directory)) {
      std::string filename(file);
      if (!filename.ends_with(".typelib")) continue;
      auto dash = filename.rfind('-');
      if (dash == std::string::npos || dash == 0) continue;
      std::string name = filename.substr(0, dash);
      bool identifier = g_ascii_isalpha(name[0]) || name[0] == '_';
      for (char ch : name) identifier = identifier && (g_ascii_isalnum(ch) || ch == '_');
      if (!identifier) continue;
      std::string version = filename.substr(dash + 1, filename.size() - dash - 9);
      auto& selected = versions[name];
      if (version > selected) selected = version;
    }
    g_dir_close(directory);
  }
  napi_value global; check(napi_get_global(s.env, &global));
  for (auto& [name, version] : versions) {
    if ((name == "Gtk" || name == "Gdk" || name == "Gsk") &&
        gi_repository_is_registered(s.repository, name.c_str(), "4.0")) version = "4.0";
    bool exists = false; check(napi_has_named_property(s.env, global, name.c_str(), &exists));
    if (exists) continue;
    auto candidate = std::make_unique<NamespaceGlobal>();
    candidate->session = &s; candidate->name = name; candidate->version = version;
    napi_property_descriptor descriptor{};
    descriptor.utf8name = candidate->name.c_str(); descriptor.getter = namespaceGetter;
    descriptor.attributes = static_cast<napi_property_attributes>(napi_enumerable | napi_configurable);
    descriptor.data = candidate.get();
    s.namespaceGlobals.push_back(std::move(candidate));
    check(napi_define_properties(s.env, global, 1, &descriptor));
  }
}
napi_value inspect(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(1);
    auto name = stringValue(env, args.values[0]);
    loadNamespace(s, name, nullptr);
    napi_value result, entries; check(napi_create_object(env, &result)); check(napi_create_array(env, &entries));
    check(napi_set_named_property(env, result, "namespace", text(env, name)));
    check(napi_set_named_property(env, result, "scope", text(env, "Callable and property conversion inventory. Native subclasses, vfuncs, arbitrary callbacks, containers and production GC coordination are not implemented.")));
    uint32_t index = 0;
    for (const auto& entry : s.namespaces.at(name).entries) {
      napi_value item, supported; check(napi_create_object(env, &item));
      check(napi_get_boolean(env, entry.reason.empty(), &supported));
      check(napi_set_named_property(env, item, "name", text(env, entry.name)));
      check(napi_set_named_property(env, item, "kind", text(env, entry.category)));
      check(napi_set_named_property(env, item, "supported", supported));
      check(napi_set_named_property(env, item, "reason", text(env, entry.reason)));
      check(napi_set_element(env, entries, index++, item));
    }
    check(napi_set_named_property(env, result, "entries", entries)); return result;
  });
}
gboolean timeoutQuit(gpointer data) noexcept {
  auto& s = *static_cast<Session*>(data); g_main_loop_quit(s.loop); return G_SOURCE_REMOVE;
}
GSource* timer(Session& s, guint milliseconds) {
  GSource* source = g_timeout_source_new(milliseconds);
  g_source_set_callback(source, timeoutQuit, &s, nullptr);
  g_source_attach(source, g_main_loop_get_context(s.loop));
  return source;
}
void runLoop(Session& s, guint milliseconds, bool windowsOnly) {
  if (s.running) reject("Nested GNOME run loops are not implemented");
  if (s.failed.load() || (windowsOnly && !visibleWindows(s))) return;
  GSource* source = milliseconds ? timer(s, milliseconds) : nullptr;
  s.running = true; g_main_loop_run(s.loop); s.running = false;
  if (source) { g_source_destroy(source); g_source_unref(source); }
}
napi_value run(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(1);
    runLoop(s, static_cast<guint>(numeric(env, args.values[0], 1, UINT32_MAX, true)), false);
    return undefined(env);
  });
}
napi_value quit(napi_env env, napi_callback_info info) {
  return boundary(env, [&] {
    auto& s = session(env); Arguments args(env, info); args.count(0);
    g_main_loop_quit(s.loop); return undefined(env);
  });
}
void teardown(Session& s) noexcept {
  s.closing = true;
  if (s.toplevelsHandler) g_signal_handler_disconnect(s.toplevels, s.toplevelsHandler);
  for (auto& connection : s.connections) {
    if (connection->handler && g_signal_handler_is_connected(connection->object->nativeRef, connection->handler))
      g_signal_handler_disconnect(connection->object->nativeRef, connection->handler);
    if (connection->callback) napi_delete_reference(s.env, connection->callback);
  }
  for (auto& [native, object] : s.objects) {
    if (object->destroyHandler && g_signal_handler_is_connected(native, object->destroyHandler)) g_signal_handler_disconnect(native, object->destroyHandler);
    if (object->visibleHandler && g_signal_handler_is_connected(native, object->visibleHandler)) g_signal_handler_disconnect(native, object->visibleHandler);
  }
  for (auto& [native, object] : s.objects) {
    if (s.windowType && s.destroyWindow && g_type_is_a(object->type, s.windowType) && !object->destroyed) {
      GIArgument instance{}, result{}; instance.v_pointer = native;
      GError* error = nullptr;
      if (!gi_function_info_invoke(s.destroyWindow.get(), &instance, 1, nullptr, 0, &result, &error))
        callbackFailure(s, error ? error->message : "Window teardown failed");
      g_clear_error(&error);
    }
    if (object->wrapper) {
      napi_value wrapper;
      if (napi_get_reference_value(s.env, object->wrapper, &wrapper) == napi_ok) { void* ignored; napi_remove_wrap(s.env, wrapper, &ignored); }
      napi_delete_reference(s.env, object->wrapper);
    }
    g_object_unref(native);
  }
  for (auto& [type, klass] : s.classes) if (klass->constructor) napi_delete_reference(s.env, klass->constructor);
  for (auto& [name, ns] : s.namespaces) if (ns.root) napi_delete_reference(s.env, ns.root);
  for (auto& property : s.properties) g_param_spec_unref(property->spec);
  s.properties.clear(); s.callables.clear(); s.destroyWindow.reset();
  if (s.toplevels) g_object_unref(s.toplevels);
  if (s.repository) g_object_unref(s.repository);
  if (s.loop) g_main_loop_unref(s.loop);
}

}

napi_status ns_gnome_install(napi_env env) {
  try {
    void* existing = nullptr; check(napi_get_instance_data(env, &existing));
    if (existing) reject("Node-API instance data is already in use");
    auto s = std::make_unique<Session>(); s->env = env;
    s->repository = gi_repository_new(); s->loop = g_main_loop_new(nullptr, false);
    check(napi_set_instance_data(env, s.get(), nullptr, nullptr));
    auto* state = s.release();
    try {
      GError* loadError = nullptr;
      if (!gi_repository_require(state->repository, "Gtk", "4.0", static_cast<GIRepositoryLoadFlags>(0), &loadError)) {
        std::string message = loadError ? loadError->message : "Gtk typelib unavailable";
        g_clear_error(&loadError); reject(message);
      }
      Info<GIBaseInfo> init(gi_repository_find_by_name(state->repository, "Gtk", "init_check"));
      if (!init || !GI_IS_FUNCTION_INFO(init.get())) reject("Gtk.init_check metadata unavailable");
      GIArgument result{}; GError* error = nullptr;
      if (!gi_function_info_invoke(GI_FUNCTION_INFO(init.get()), nullptr, 0, nullptr, 0, &result, &error)) {
        std::string message = error ? error->message : "GTK bootstrap failed"; g_clear_error(&error); reject(message);
      }
      if (!result.v_boolean) reject("GTK bootstrap could not open a display");
      Info<GIBaseInfo> window(gi_repository_find_by_name(state->repository, "Gtk", "Window"));
      if (window && GI_IS_OBJECT_INFO(window.get())) {
        state->windowType = gi_registered_type_info_get_g_type(GI_REGISTERED_TYPE_INFO(window.get()));
        state->destroyWindow.reset(gi_object_info_find_method(GI_OBJECT_INFO(window.get()), "destroy"));
        Info<GIFunctionInfo> toplevels(gi_object_info_find_method(GI_OBJECT_INFO(window.get()), "get_toplevels"));
        GIArgument model{};
        if (!toplevels || !gi_function_info_invoke(toplevels.get(), nullptr, 0, nullptr, 0, &model, &error)) {
          std::string message = error ? error->message : "GTK toplevel metadata unavailable";
          g_clear_error(&error); reject(message);
        }
        if (!G_IS_LIST_MODEL(model.v_pointer)) reject("GTK toplevel registry is not a GListModel");
        state->toplevels = G_LIST_MODEL(g_object_ref(model.v_pointer));
        state->toplevelsHandler = g_signal_connect(state->toplevels, "items-changed", G_CALLBACK(toplevelsChanged), state);
      }
      loadNamespace(*state, "GLib", "2.0"); loadNamespace(*state, "GObject", "2.0");
      loadNamespace(*state, "Gtk", "4.0");
      registerNamespaces(*state);
      napi_value global, nativeScript;
      check(napi_get_global(env, &global));
      bool exists = false; check(napi_has_named_property(env, global, "NativeScript", &exists));
      if (exists) check(napi_get_named_property(env, global, "NativeScript", &nativeScript));
      else { check(napi_create_object(env, &nativeScript)); check(napi_set_named_property(env, global, "NativeScript", nativeScript)); }
      const struct { const char* name; napi_callback callback; } hooks[]{
        {"inspectNamespace", inspect}, {"emit", emit}, {"run", run}, {"quit", quit}
      };
      for (auto& hook : hooks) {
        napi_value fn; check(napi_create_function(env, hook.name, NAPI_AUTO_LENGTH, hook.callback, nullptr, &fn));
        check(napi_set_named_property(env, nativeScript, hook.name, fn));
      }
    } catch (...) {
      teardown(*state); napi_set_instance_data(env, nullptr, nullptr, nullptr); delete state; throw;
    }
    return napi_ok;
  } catch (const std::exception& error) { throwJS(env, error.what()); }
  catch (...) { throwJS(env, "GNOME installation failed"); }
  return napi_generic_failure;
}
bool ns_gnome_failed(napi_env env) {
  void* data = nullptr;
  return napi_get_instance_data(env, &data) != napi_ok || (data && static_cast<Session*>(data)->failed.load());
}
void ns_gnome_run(napi_env env) {
  try { auto& s = session(env); runLoop(s, 0, true); }
  catch (const std::exception& error) {
    void* data = nullptr; napi_get_instance_data(env, &data);
    if (data) callbackFailure(*static_cast<Session*>(data), error.what());
  } catch (...) {
    void* data = nullptr; napi_get_instance_data(env, &data);
    if (data) callbackFailure(*static_cast<Session*>(data), "GNOME main loop failed");
  }
}
void ns_gnome_shutdown(napi_env env) {
  void* data = nullptr;
  if (napi_get_instance_data(env, &data) != napi_ok || !data) return;
  auto* s = static_cast<Session*>(data);
  if (s->owner != std::this_thread::get_id() || s->running) {
    callbackFailure(*s, "Shutdown requires the idle owner thread"); return;
  }
  teardown(*s); napi_set_instance_data(env, nullptr, nullptr, nullptr); delete s;
}
