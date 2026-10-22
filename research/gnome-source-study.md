# A NativeScript-style GNOME runtime

## Overview

The useful part of the iOS architecture is metadata-driven native access. The platform implementation is not a portable Objective-C-to-GObject adapter.

The source checkouts in `poc/sources.lock` are the starting point for this study. From `poc/`, `scripts/fetch-references.sh` fetches those exact revisions into `.references/` and refuses to overwrite changed checkouts. Third-party source is not vendored into this project's code.

The runtime design replaces the iOS metadata reader with GIRepository and Objective-C invocation with GI invocation. It reuses NativeScript's Node-API engine adapters, with V8 as the default. Native globals, constructors, properties, and wrapper identity remain runtime responsibilities. See [the PoC runtime contract](../poc/docs/runtime-design.md). The chosen Node-API seam is specific to this PoC; [current upstream runtime research](README.md) also distinguishes direct-engine backends. The first milestone does not establish NativeScript Core compatibility.

## Key concepts

A typelib describes a namespace, callable signatures, native types, argument directions, transfer ownership, and callback relationships. A GIR file is XML used by development tools. A typelib is compiled introspection data used at runtime.

A wrapper associates a JavaScript object with a native pointer. Wrapper identity matters. Two getters returning one native object must not produce unrelated JavaScript identities.

An invocation frame owns one call's argument buffers. Reentrant signal callbacks must not overwrite an outer call's temporary storage.

A GObject reference is not a JavaScript root. Production bindings must coordinate both systems, including callbacks that retain JavaScript closures.

## How the iOS code works

In [NativeScript/ios `MetadataBuilder.mm`](https://github.com/NativeScript/ios/blob/20935bd5069c21b6c8af9b896d9db74cf4db647e/NativeScript/runtime/MetadataBuilder.mm), `GlobalPropertyGetter` looks up metadata through `ArgConverter::GetMeta`. It creates or retrieves a V8 constructor for classes. For C functions, it resolves a native symbol and installs `CFunctionCallback` with metadata and the function address.

`CFunctionCallback` builds a `CMethodCall`. `Interop::CallFunctionInternal` in `NativeScript/runtime/Interop.mm` prepares an FFI call interface, converts arguments, calls `ffi_call`, and converts the result. `ObjectManager` owns wrapper disposal and Objective-C releases. These are separate concerns, not one generic engine bridge.

The newer [NativeScript/napi-ios `CFunction.mm`](https://github.com/NativeScript/napi-ios/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/ffi/napi/CFunction.mm) uses Node-API values. `registerFunctionGlobals` installs callbacks. `getCFunction` resolves and caches native function signatures. `CFunction::jsCallDirect` converts arguments, invokes a generated dispatcher or libffi, and converts the return value. `CFunctionInvocationFrame` allocates per-call storage.

Objective-C classes follow a different path. `Class::JS_classGetter` obtains classes through `objc_getClass`. `ClassMember::objcNativeCall` uses Objective-C dispatch. `Object::getObject` maintains wrapper identity and native references. `ObjCBridge` installs finalizers. These paths need GObject replacements.

[The napi-ios CMake target](https://github.com/NativeScript/napi-ios/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/CMakeLists.txt) accepts Apple platforms and rejects unknown targets. Its source depends on Foundation, dispatch, Apple SDKs, and Mach-O metadata. Choosing an engine or disabling engine embedding does not make this target Linux-compatible.

## How GJS and gtkx solve the GNOME side

[GJS `gi/function.cpp`](https://github.com/GNOME/gjs/blob/149411d4a294dd98f4268e121962b8c670ca578e/gi/function.cpp) prepares callable metadata and argument caches. `Function::invoke` converts arguments, accounts for the receiver and GError, calls libffi, converts outputs, and releases temporary values. GJS does not route every call through the simple GI invoke helper. That helper remains suitable for a bounded prototype.

[GJS `gi/object.cpp`](https://github.com/GNOME/gjs/blob/149411d4a294dd98f4268e121962b8c670ca578e/gi/object.cpp) maintains native-to-JS identity and uses toggle references. `wrapped_gobj_toggle_notify` schedules unsafe transitions on the owner thread. `ObjectInstance::connect_impl` creates a GClosure. `Gjs::Closure::marshal` in `gi/value.cpp` converts signal GValues and guards JS entry during GC and off-thread emissions.

[gtkx `packages/codegen/src/gir/parse.ts`](https://github.com/gtkx-org/gtkx/blob/cab52be1802a3916c7040aa8cccdbe540dba41bc/packages/codegen/src/gir/parse.ts) parses GIR XML. Its generated descriptors reach `api/bind.rs::bind_function` and [native `api/call.rs::execute_call_inner`](https://github.com/gtkx-org/gtkx/blob/cab52be1802a3916c7040aa8cccdbe540dba41bc/packages/native/src/api/call.rs). This path builds a libffi call interface and runs codecs. It is a generated binding architecture, not runtime typelib lookup.

gtkx also has real wrapper, closure, and event-loop machinery. `value/wrapper.rs` manages qdata identity and toggle references. `ffi/closure.rs` dispatches callbacks through the installed Node environment. `host/node_env.rs` requires the installation thread. `runloop.rs` integrates native loop work with Node.

## Alternatives

| Candidate | What it preserves | What it costs |
| --- | --- | --- |
| Extract the napi-ios C-call core into a Linux Node-API module | Node-API conventions, potential reuse of converters and dispatch code | Separate Apple dependencies, retain richer GI annotations, integrate GLib with libuv |
| A standalone JavaScriptCore and GI bridge | Metadata-driven synchronous native access, direct runtime typelib discovery | New engine-specific wrapper code, no Node ecosystem or NativeScript compatibility |
| Use GJS directly | Existing mature GI bindings and GNOME loop integration | SpiderMonkey runtime and GJS semantics, no evidence that NativeScript runtime code is portable |
| Adopt gtkx's binding architecture | Existing Node-API and generated binding experience | Rust and generated GIR descriptors instead of the proposed runtime typelib architecture |

The initial review favored the standalone bridge for a cheap GI experiment. The user clarified that actual NativeScript runtime architecture and NativeScript-style usage are requirements. That experiment stopped before compilation. The selected foundation now reuses napi-ios's engine adapters and adds a shared GNOME backend. Neither a source-level design nor a binding demo establishes compatibility with `@nativescript/core`.

## Corrections to the comparison matrix

- GIRepository is the discovery component. On modern GLib, its library and pkg-config name are `girepository-2.0`, while the introspected GIRepository namespace is version `3.0`. Older examples use `g_` prefixes and `g_function_info_invoke`. The modern API uses `gi_function_info_invoke`.
- A typelib describes APIs but does not guarantee that every described signature is safe for an incomplete bridge. Direction, transfer, array lengths, callback scope, and hidden parameters affect invocation.
- Toggle references plus weak JS handles are a production lifetime design, not an automatic consequence of calling `g_object_add_toggle_ref`. Queued transitions, thread affinity, identity, and closure cycles need explicit handling.
- `g_type_register_static` registers a native type. JavaScript subclassing also needs class initialization, vfunc trampolines, interfaces, parent chaining, and lifetime rules. It is outside this experiment.
- `ts-for-gir` is a possible typing tool, not part of the runtime proof. Packaging types under `@nativescript/*` is an untested proposal, not an established integration.

## Resources and limitations

The [linked deep-dive](https://gist.github.com/shirakaba/b792c7b90530e90cc337782e2eab05ba) helped identify the legacy runtime flow. It calls itself a draft and contains tentative explanations. This study uses the checked-out code for concrete claims.

The [architecture video](https://www.youtube.com/watch?v=cbgkAbb3IOo) could not be transcribed by the available tool. No claim here relies on unseen video content.

The two design candidates and cross-check use the available parent model. A requested alternate-family model returned an access error before doing work. This is independent task separation, not a diverse-model consensus.
