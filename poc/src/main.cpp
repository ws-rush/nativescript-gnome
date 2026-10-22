#include "bridge.h"
#include "jsr.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using CleanupHook = void (*)(void*);
std::map<napi_env, std::vector<std::pair<CleanupHook, void*>>> cleanup_hooks;

void check(napi_status status, const char* operation) {
  if (status != napi_ok) {
    throw std::runtime_error(std::string(operation) + " failed (Node-API status " +
                             std::to_string(status) + ")");
  }
}

std::string string_value(napi_env env, napi_value value) {
  napi_value text;
  check(napi_coerce_to_string(env, value, &text), "convert to string");
  size_t length = 0;
  check(napi_get_value_string_utf8(env, text, nullptr, 0, &length), "string length");
  std::vector<char> buffer(length + 1);
  check(napi_get_value_string_utf8(env, text, buffer.data(), buffer.size(), &length),
        "read string");
  return {buffer.data(), length};
}

bool report_exception(napi_env env) {
  bool pending = false;
  if (napi_is_exception_pending(env, &pending) != napi_ok || !pending) return false;
  napi_value error;
  if (napi_get_and_clear_last_exception(env, &error) != napi_ok) {
    std::cerr << "Uncaught JavaScript exception (unavailable)\n";
    return true;
  }
  try {
    std::string display = string_value(env, error);
    napi_valuetype type;
    check(napi_typeof(env, error, &type), "exception type");
    if (type == napi_object || type == napi_function) {
      napi_value stack;
      if (napi_get_named_property(env, error, "stack", &stack) == napi_ok &&
          napi_typeof(env, stack, &type) == napi_ok && type == napi_string) {
        std::string trace = string_value(env, stack);
        if (trace.find(display) == std::string::npos) display += '\n' + trace;
        else display = std::move(trace);
      } else {
        napi_value ignored;
        napi_get_and_clear_last_exception(env, &ignored);
      }
    }
    std::cerr << "Uncaught JavaScript exception: " << display << '\n';
  } catch (const std::exception&) {
    napi_value ignored;
    napi_get_and_clear_last_exception(env, &ignored);
    std::cerr << "Uncaught JavaScript exception (cannot format thrown value)\n";
  }
  return true;
}

napi_value print(napi_env env, napi_callback_info info) {
  napi_handle_scope scope;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return nullptr;
  try {
    size_t count = 0;
    check(napi_get_cb_info(env, info, &count, nullptr, nullptr, nullptr), "print arguments");
    std::vector<napi_value> values(count);
    check(napi_get_cb_info(env, info, &count, values.data(), nullptr, nullptr),
          "print arguments");
    std::string line;
    for (size_t i = 0; i < count; ++i) {
      if (i) line += ' ';
      line += string_value(env, values[i]);
    }
    std::cout << line << std::endl;
  } catch (const std::exception& error) {
    bool pending = false;
    napi_is_exception_pending(env, &pending);
    if (!pending) napi_throw_error(env, nullptr, error.what());
  }
  napi_close_handle_scope(env, scope);
  return nullptr;
}

void install_host(napi_env env) {
  napi_value global, native_script, engine, print_function;
  check(napi_get_global(env, &global), "global object");
  check(napi_get_named_property(env, global, "NativeScript", &native_script), "NativeScript global");
  check(napi_create_string_utf8(env, NS_GNOME_ENGINE_NAME, NAPI_AUTO_LENGTH, &engine),
        "engine name");
  check(napi_set_named_property(env, native_script, "engine", engine), "NativeScript.engine");
  check(napi_create_function(env, "print", NAPI_AUTO_LENGTH, print, nullptr, &print_function),
        "print function");
  check(napi_set_named_property(env, global, "print", print_function), "print global");
}

int execute(napi_env env, const std::string& source, const char* filename, bool version) {
  NapiScope engine_entry(env, false);
  napi_handle_scope scope;
  check(napi_open_handle_scope(env, &scope), "open run scope");
  int result = 0;
  bool bridge_started = false;
  try {
    if (version) {
      napi_value name;
      check(js_get_runtime_version(env, &name), "runtime version");
      std::cout << "ns-gnome " << string_value(env, name) << ' ' << NS_GNOME_ENGINE_VERSION
                << " (NativeScript napi-ios " << NS_GNOME_ADAPTER_REVISION << ")\n";
    } else {
      bridge_started = true;
      check(ns_gnome_install(env), "install GNOME bridge");
      install_host(env);
      napi_value script, value;
      check(napi_create_string_utf8(env, source.data(), source.size(), &script), "script source");
      check(js_execute_script(env, script, filename, &value), "execute script");
      if (report_exception(env)) result = 1;
      if (!result && !ns_gnome_failed(env)) ns_gnome_run(env);
      if (ns_gnome_failed(env)) result = 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    result = 1;
  }
  if (report_exception(env)) result = 1;
  if (bridge_started) {
    ns_gnome_shutdown(env);
    if (report_exception(env)) result = 1;
  }
  check(napi_close_handle_scope(env, scope), "close run scope");
  return result;
}
}  // namespace

// This script-only host supplies synchronous cleanup hooks without the Apple
// task scheduler. No async cleanup or thread-safe-function API is implemented.
extern "C" napi_status napi_add_env_cleanup_hook(napi_env env, CleanupHook hook, void* data) {
  if (!env || !hook) return napi_invalid_arg;
  auto& hooks = cleanup_hooks[env];
  for (const auto& entry : hooks) {
    if (entry == std::pair{hook, data}) return napi_invalid_arg;
  }
  hooks.emplace_back(hook, data);
  return napi_ok;
}

extern "C" napi_status napi_remove_env_cleanup_hook(napi_env env, CleanupHook hook, void* data) {
  auto found = cleanup_hooks.find(env);
  if (!env || !hook || found == cleanup_hooks.end()) return napi_invalid_arg;
  auto& hooks = found->second;
  for (auto it = hooks.begin(); it != hooks.end(); ++it) {
    if (*it == std::pair{hook, data}) {
      hooks.erase(it);
      if (hooks.empty()) cleanup_hooks.erase(found);
      return napi_ok;
    }
  }
  return napi_invalid_arg;
}

void js_run_env_cleanup_hooks(napi_env env) {
  while (cleanup_hooks.contains(env)) {
    auto& hooks = cleanup_hooks.at(env);
    auto [hook, data] = hooks.back();
    hooks.pop_back();
    if (hooks.empty()) cleanup_hooks.erase(env);
    hook(data);
  }
}

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--help") {
    std::cout << "Usage: " << argv[0] << " run <script.js>\n"
              << "       " << argv[0] << " --version\n"
              << "Executes a plain JavaScript script. No TypeScript or module loader.\n";
    return 0;
  }
  bool version = argc == 2 && std::string(argv[1]) == "--version";
  if (!version && (argc != 3 || std::string(argv[1]) != "run")) {
    std::cerr << "Usage: " << argv[0] << " run <script.js>\n";
    return 2;
  }
  std::string source;
  if (!version) {
    std::ifstream file(argv[2], std::ios::binary);
    if (!file) {
      std::cerr << "Cannot open script: " << argv[2] << '\n';
      return 1;
    }
    source.assign(std::istreambuf_iterator<char>(file), {});
    if (file.bad()) {
      std::cerr << "Cannot read script: " << argv[2] << '\n';
      return 1;
    }
  }
  napi_runtime runtime = nullptr;
  napi_env env = nullptr;
  int result = 1;
  try {
    check(js_create_runtime(&runtime), "create runtime");
    check(js_create_napi_env(&env, runtime), "create environment");
    result = execute(env, source, version ? nullptr : argv[2], version);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (env && js_free_napi_env(env) != napi_ok) result = 1;
  if (runtime && js_free_runtime(runtime) != napi_ok) result = 1;
  return result;
}
