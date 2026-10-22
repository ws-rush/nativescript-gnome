# NativeScript GNOME runtime design

## Target

**This is the intended GNOME platform contract, not a claim of existing CLI/Core support.** The current implementation is a bounded PoC. Its Node-API seam does not imply that every current upstream cross-engine backend routes through Node-API; see [the dated upstream status](../../research/README.md).

The goal is to make GNOME a NativeScript platform. V8 is the default engine. Platform bindings use NativeScript's shared Node-API interface so changing engines does not require a second GTK binding implementation.

The public API follows NativeScript's direct native access. GJS and gtkx inform the implementation of GObject lifetime, invocation, and signals. They do not define the app-facing API.

```js
const window = new Gtk.Window();
window.title = 'NativeScript on GNOME';

const button = new Gtk.Button();
button.label = 'Hello';
window.child = button;

button.connect('clicked', () => {
	button.label = 'Clicked';
});
window.present();
```

The runtime exposes native namespaces at startup. An app does not call `gi.require`, import a GJS module, or construct a separate binding session. Native classes are JavaScript constructors with prototypes. GObject properties are JavaScript accessors. Methods use one consistent NativeScript-facing naming projection. GNOME namespace versions belong in runtime or application configuration, not per-widget imports.

The exact signal convenience API and naming collision policy remain parts of the GNOME platform contract. They must not be confused with NativeScript Core's cross-platform `Observable` API.

## Source foundation

Use the engine adapters from `NativeScript/napi-ios`, pinned in `sources.lock`. Its `NativeScript/napi/common/js_native_api.h` defines the shared API. Its V8 and JSC adapters implement it for each engine. Hermes and QuickJS adapters exist upstream but require separate Linux build and conformance work.

Reuse this engine layer directly. Replace the Objective-C platform backend with a GNOME backend. Do not attempt to turn `objc_msgSend`, Foundation ownership, or Mach-O metadata into GObject APIs.

The first Linux V8 build can use V8 exported by `libnode` as the embedding library. That does not require a Node environment or make the app a Node addon. The executable must initialize the NativeScript adapter itself. A successful Node script that imports a `.node` module would not prove this runtime architecture.

## Module boundary

```text
App JavaScript and generated TypeScript declarations
                    |
NativeScript bootstrap and native global classes
                    |
GNOME binding backend using js_native_api.h
                    |
          NativeScript engine adapter
          V8 default | JSC | Hermes | QuickJS

GNOME binding backend
  -> GIRepository metadata
  -> GI invocation and libffi
  -> GType, GObject properties, and signals
  -> GLib main context
```

`src/bridge.h` is the shared contract between the executable and the platform backend.

- `ns_gnome_install` creates the environment's platform binding state and native globals.
- `ns_gnome_run` runs the native event loop after app execution.
- `ns_gnome_failed` reports callback failures to the process owner.
- `ns_gnome_shutdown` disconnects callbacks and releases environment-owned state before engine destruction.

The backend must not include V8, JavaScriptCore, Node, or libuv APIs. The host owns engine creation, script evaluation, pending engine work, error reporting, and engine destruction.

## Domain model

The first implementation uses one session-owned registry per engine environment.

```text
Session
  metadata repository and namespace registry
  native GType -> JavaScript constructor and prototype
  native object pointer -> native reference and JavaScript wrapper reference
  native signal connections and protected callbacks
  owner thread and main loop

Callable metadata
  receiver type
  parameter types, directions, nullability, and transfer rules
  return type and transfer rule
  callback scope and related argument indices

Invocation frame
  one call's converted arguments and temporary allocations
```

GI metadata, not a widget list, drives discovery and binding. The invocation frame is per-call because a native callback can reenter the runtime. Native wrapper identity has one owner. Two getters returning the same native pointer must return the same JavaScript object.

## First milestone and full API access

The proof must run one unchanged app script under actual NativeScript V8 and JSC adapters. It must construct real GTK objects through native classes, read and write properties, call native methods, and receive native signals. A native mouse click must change the demo button label. A source check must reject engine-specific dependencies in the GNOME backend.

This is the first verifiable unit of the port, not the completed runtime. Unsupported conversions are unfinished implementation work, not permanent GJS-derived restrictions.

The target includes arrays, structs, unions, out and inout parameters, callback scope, async APIs, errors, native subclassing, interfaces, and virtual methods. Tests must expand with these capabilities. TypeScript declarations must describe the actual projected runtime names and types.

GI covers introspectable APIs, not literally every public C symbol. APIs absent from installed typelibs need supplemental metadata generation or a NativeScript native plugin path. A complete GNOME access claim requires auditing those gaps rather than assuming typelib discovery proves them available.

## Lifetime and scheduling

A bounded first proof can keep objects and callback references alive until shutdown. That cannot be the final GC policy. Production work needs wrapper identity with weak references, toggle-reference transitions on the owner thread, callback cycles, disposal, reentrant finalizers, and engine teardown ordering.

The runtime owns the GLib event loop. The app does not need to pump it manually. Promise jobs, timers, async native completions, and engine tasks need a defined integration policy. Running a static window does not prove those semantics.

## Decisions superseded

The initial source review favored a standalone JSC bridge as a cheap GI experiment. The user clarified that the artifact must be a NativeScript runtime with default V8 and replaceable engines. That candidate was stopped before compilation.

A subsequent draft proposed a public namespace importer. The user rejected GJS-style usage. The implementation contract now requires startup native globals, real constructors, property accessors, and NativeScript-style method projection. The abandoned draft is not the product API.
