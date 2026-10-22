# NativeScript GNOME runtime proof of concept

This project starts a NativeScript runtime for GNOME and GTK. V8 is the default engine. The GNOME backend uses NativeScript's shared Node-API interface, not GJS or an engine-specific GTK binding.

The app-facing contract is direct native access.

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

Native namespaces are globals. Native classes have constructors and prototypes. GObject properties are JavaScript properties. The runtime initializes GTK and owns the native event loop. The app does not import through `gi.require` or pump GLib itself.

## Build and run

Run all commands below from this folder. From the repository root, first run:

```sh
cd poc
```

Build outputs stay in `poc/.build/`; fetched sources and SDKs stay in `poc/.references/`. Neither belongs in Git. Rebuild after moving the checkout: local library rpaths and build receipts contain absolute paths.

Fetch the pinned source references.

```sh
./scripts/fetch-references.sh
```

On the development host's Debian testing x86_64 setup, fetch the pinned local SDK archives. This does not install system packages.

```sh
python3 scripts/fetch-local-deps.py
```

The SDK uses host runtime libraries as well. Other distributions need an equivalent compatible SDK. This is not a portable packaging solution.

Build the default V8 executable and run the example.

```sh
./scripts/build.sh
.build/ns-gnome run examples/demo.js
```

Build the JSC executable against the same GNOME backend.

```sh
./scripts/build.sh jsc
.build/ns-gnome-jsc run examples/demo.js
```

The build uses the actual engine adapters from `NativeScript/napi-ios`. Linux portability patches apply to ignored build copies. Upstream checkouts stay unchanged. V8 exported by `libnode` supplies the embedding library. The executable creates a NativeScript engine environment, not a Node environment or addon.

The build needs C++20, pkg-config, GIRepository 2.0 development headers, GTK4 with typelibs, and an engine SDK. JSC uses JavaScriptCoreGTK 4.1. The development session also uses locally unpacked Debian SDK packages under `.references/`. Those files are not part of the repository.

## Run the libadwaita example

With libadwaita 1.4 or newer and its `Adw-1.typelib` installed, run:

```sh
./scripts/run-libadwaita.sh
```

The example uses `Adw.Window`, `Adw.ToolbarView`, `Adw.HeaderBar`, and `Adw.StatusPage`. The original button updates the click count. **Check battery** reads UPower's display device and shows its percentage and power-source status in a separate label. Missing batteries and unavailable battery information have explicit messages. Close the window to exit.

Battery access needs `libupower-glib3`, `UPowerGlib-1.0.typelib`, and a running UPower service on the system bus. The pinned local SDK fetcher also acquires the optional UPower typelib without installing system packages:

```sh
python3 scripts/fetch-local-deps.py
```

The launcher exposes that local metadata. In this development container, it uses the mounted host system bus if the normal system-bus socket is absent. An explicitly configured `DBUS_SYSTEM_BUS_ADDRESS` takes precedence. On a normal GNOME system with installed typelibs, the original `.build/ns-gnome run examples/libadwaita.js` command also works.

Use `./scripts/run-libadwaita.sh jsc` for the same example on JSC. No runtime rebuild is needed if the executables already exist.

Verify the exact example on both engines and exercise a real native mouse click:

```sh
python3 scripts/verify-libadwaita.py
```

This optional check needs the same UI-test tools listed below. It checks the actual native battery query, controlled no-battery and invalid-value cases, service failure, missing metadata, retry, and both button interactions. Hardware-dependent results are reported separately from controlled test cases. Images and logs use the `.build/libadwaita-` prefix.

## Verify

The integrated gate builds both engines, runs the same native-syntax and smoke scripts, and drives a native mouse click under Xvfb.

```sh
./scripts/verify.sh
```

It requires Python 3, Xvfb, `dbus-run-session`, `xwininfo`, ImageMagick's `import`, X11, and XTest. Logs, before/after images, and the candidate fingerprint go under `.build/`.

The integrated gate passed on V8 13.6.233.17 and JSC 2.52.6. [Verification evidence](docs/verification.md) records the candidate and remaining limits. The proof does not establish complete GNOME API support.

## Scope

This is a proof of concept, not a completed NativeScript platform. It is not yet compatible with `@nativescript/core` applications or NativeScript CLI platform commands.

Discovery is generic and uses installed typelibs. Marshaling is incomplete. Unsupported signatures throw and appear in the `NativeScript.inspectNamespace` diagnostic inventory. Objects and callback closures remain rooted until shutdown. Production GC, native subclassing, complex values, arbitrary callbacks, and async scheduling remain work for the port.

All GNOME API access is the target, not a claim established by loading typelibs. Public C APIs absent from typelibs require supplemental metadata or native plugins.

## Read the source findings

- [Source study](../research/gnome-source-study.md) traces NativeScript iOS, napi-ios, GJS, and gtkx with pinned source links.
- [Current NativeScript cross-engine status](../research/README.md) distinguishes standard runtime defaults, optional engine packages and Node-API addon support.
- [Runtime design](docs/runtime-design.md) records the engine boundary and NativeScript-facing API.
- [GNOME roadmap](../roadmap/README.md) names the resume point and separates this proof from a complete platform.
- `sources.lock` pins the upstream references.
- `docs/decisions.tsv` records the abandoned JSC-only experiment and the API corrections.
