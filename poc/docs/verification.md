# Verification evidence

Commands and paths on this page are relative to `poc/` unless noted otherwise. Historical results below were recorded on 2026-10-21. The repository was reorganized on 2026-10-22 without changing native sources, executable scripts, patches or dependency locks.

The original runtime and planning manifests/reviews remain evidence for their exact candidates, not blanket support guarantees. Fresh builds write `.build/candidate.sha256` and engine receipts locally; those generated files are not committed. The [2026-10-22 reorganization check](reorganization-check.md) rebuilt both engines and passed both existing verification gates from the new folder with the same executable-input manifest.

## Runtime gate

`scripts/verify.sh` passed on the source snapshot in `.build/candidate.sha256`. It built the default V8 executable and the JSC executable from the actual NativeScript Node-API adapters. Neither executable creates a Node environment.

| Check | V8 13.6.233.17 | JSC 2.52.6 |
| --- | --- | --- |
| Adapter probe without Node globals | Passed | Passed |
| NativeScript-style globals, constructors, properties, and methods | Passed | Passed |
| Native identity, inherited methods, Unicode, supported scalars | Passed | Passed |
| Native signals, reentrant native call, disconnect, boolean return | Passed | Passed |
| Unsupported signatures and invalid arguments reject | Passed | Passed |
| Window destruction and shutdown under fatal GObject criticals | Passed | Passed |
| Correct constructor target and explicit native-subclass rejection | Passed | Passed |
| Callback exception and invalid callback return exit with status 1 | Passed | Passed |
| Real mouse click, changed button label, and native window closure | Passed | Not driven through mouse automation |

The same `examples/smoke.js`, `tests/native-syntax.js`, `tests/window-destroy.js`, and `tests/jsc-new-target.js` ran unchanged on both engines. The frozen native-syntax test was not edited to accommodate either engine. The window-destruction regression also checks that further method and property access rejects before reaching GTK.

The final V8 UI run uses XTest mouse input under Xvfb. It records `NS_GNOME_DEMO_READY`, `NS_GNOME_DEMO_CLICKED`, and `NS_GNOME_UI_OK` in `.build/ui.log`. The parent inspected both images. `.build/demo-before.png` shows `Click me`. `.build/demo-after.png` shows `Clicked`.

Both engines emit EGL warnings under Xvfb because hardware DRI3 is unavailable. The verified renderer uses cairo. No GObject critical warning was ignored. These runs use `G_DEBUG=fatal-criticals`.

## Candidate

| File | SHA-256 |
| --- | --- |
| `src/bridge.cpp` | `f5b8c4c4fa7dbf47251a7622f416a9ea72577a534dc990517566b96189ac13ea` |
| `src/main.cpp` | `6fa749b099938828cc98afe010bfa6350119e1bff614bdcee1f12641052954cb` |
| `patches/v8-linux.patch` | `37221de31eda58d070ceffe9c8981f8d48881b7ebbf3f8b0fd1011b51737ac96` |
| `patches/jsc-linux.patch` | `50b64fb8149e8a1ec35843301c73b9ac8c3828113dd5fc71a720405d98e3677b` |

The original runtime manifest had SHA-256 `068f66369786ab82232b4a768a3910b94e842226b24471debe8355aef29b4667`. Adding the libadwaita/battery example, launcher, verification scripts and optional UPower typelib did not change native runtime sources or engine patches. That later input manifest has SHA-256 `2c03cca94131200dbd97640c103809b9cb54ebfc3d839aba02df6e3889dd49fa` and is committed as [the historical source baseline](../../roadmap/archive/research/poc-baseline.sha256). Check it from `poc/` with `sha256sum -c ../roadmap/archive/research/poc-baseline.sha256`.

Binary-to-source manifests are in `.build/engine-v8/integrated-snapshot.json` and `.build/engine-jsc/integrated-snapshot.json`.

Old `.build/verified-*` and review scratch directories were moved out of the checkout during cleanup, not published as dependencies or presented as reproducible binaries. The retained hashes and review reports document those historical runs; rebuild to obtain new logs and binary receipts. A [cropped libadwaita screenshot](screenshots/libadwaita.png) is retained in Git; the full-desktop screenshot was excluded.

Pinned upstream revisions are in `sources.lock`. All reference checkouts remain unchanged. Pinned local archive URLs and SHA-256 values are in `dependencies.lock.json`. `scripts/fetch-local-deps.py` verified and extracted the cached archives. A full clean-machine dependency installation was not tested.

## Libadwaita example

`examples/libadwaita.js` passed on the same V8 and JSC runtimes with installed libadwaita 1.9.2. No native source change was required. The current example's SHA-256 is `60fe3877f264f7405f587e9d27032c43913495ccfb958fe973bcc653de7ebd5f`.

The second button uses native `UPowerGlib.Client`, `getDisplayDevice`, `isPresent`, `percentage`, and `onBattery`. The host has libupower-glib 1.91.2. The pinned optional typelib comes from `gir1.2-upowerglib-1.0` 1.90.9. It is read from a local unpacked archive, not installed system-wide.

`python3 scripts/verify-libadwaita.py` checks the exact example's widget hierarchy, constructor inheritance, property identity, CSS classes, click count, battery output, and teardown on both engines. Both native live queries displayed `Battery: 100% · Plugged in` during verification. Controlled namespace replacements separately cover on-battery power, no battery, null display device, invalid percentages, missing metadata, client reuse, and initialization retry. A real native client with an unavailable system-bus address also produced the handled unavailable message on both engines.

The UI check clicks both buttons with native mouse input and closes the window. The parent inspected `.build/libadwaita-before.png` and `.build/libadwaita-after.png`. The existing counter changes to `Button clicked 1 time.` and the separate battery label shows the live result. The launcher was also tested with `GI_TYPELIB_PATH` and `DBUS_SYSTEM_BUS_ADDRESS` initially unset, confirming the local-metadata and mounted-host-bus setup.

The full original runtime gate and default GTK UI driver passed again. This example does not prove additional marshaling types or complete libadwaita or UPower coverage.

## Defects caught by the gate

The original backend printed the smoke success marker, then aborted during teardown. `new Gtk.Window()` incorrectly treated raw GObject allocation as an owned native constructor return. A minimal create-and-destroy script reproduced the failure on both engines. A native weak-reference probe confirmed GTK's internal ownership.

A zero-argument factory correction solved Gtk.Window but left the same raw-allocation premise in another native class. Gtk.ApplicationWindow reproduced the fault. The final implementation removes raw-allocation fallback. Native `new` invokes the introspected constructor with its actual arguments and transfer rules. Unsupported constructors reject before invocation.

Session-pinned windows remain alive after GTK drops its own reference. The event loop now observes GTK's toplevel GListModel rather than treating JS-wrapper finalization as window closure.

The first bounded recheck cleared the original reference bug but found that `destroy(); present()` still reached GTK. The final model-change callback marks removed windows destroyed. The access guard now rejects further native calls and properties. The expanded regression failed before the correction and passed under both engines afterward.

V8's Node-API class methods use exact native function-template receiver signatures. Installing inherited GNOME methods through those descriptors caused `Illegal invocation`. The backend now defines ordinary prototype methods and validates the native receiver's GType itself.

JSC's upstream constructor callback reported the original class instead of the actual JavaScript `new.target`. A private native constructor and JavaScript forwarding wrapper now preserve the target. Tests verify direct construction and alternate targets. This does not implement native subclass registration.

## Review status

The first independent backend review found the blocking window-ownership defect. The first recheck cleared that P1 and reported a P2 destroyed-window access defect. The final lifecycle recheck returned PASS on the current candidate and binaries. Its eight executions covered destruction, native close, hidden windows, hide-on-close windows, and multiple windows on both engines. No inconsistent-window warning or GObject critical occurred.

The historical final verdict is in [the lifecycle recheck](reviews/backend-final-recheck.md). Earlier findings remain in [the initial review](reviews/backend-initial.md) and [first recheck](reviews/backend-first-recheck.md).

The independent [engine-host review](reviews/engine-host.md) returned PASS for the unchanged engine-host and patch inputs. It checked binary snapshots, constructor target behavior, error handling, the absence of Node globals, cached dependency hashes, and the acquisition-script error-reporting delta. It did not test clean-machine acquisition or deferred runtime features. Its audit notes requested immutable evidence anchors and an explicit record of the alternate-family access failure. Append-only entries in `docs/decisions.tsv` address those omissions.

The requested alternate model family returned an access error. Reviews use independent tasks on the available model. They are not diverse-model consensus.

## Limits

This gate covers the plain-script binding milestone on the development host. It does not verify Wayland interaction, full native API coverage, modules, TypeScript loading, Hermes, QuickJS, promises, async native callbacks, production garbage collection, native subclassing, or `@nativescript/core` integration.

The initial standalone JSC experiment and public namespace-import design were superseded after user clarification. Neither defines the final runtime API.
