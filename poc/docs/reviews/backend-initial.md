# Backend correctness review

## Verdict

ISSUES. One blocking lifetime defect affects the milestone's ordinary window construction and shutdown.

Verified `src/bridge.cpp` SHA256 before and after reading. Reverified the identical preserved candidate `.build/backend-review-35a9d.cpp` before reporting. All source line references below describe that candidate, not subsequent active-source edits.

`35a9d015dddc214bf49036f61112ad37b046840fab4782b529e48d6c7fce5567`

## Finding

**P1. Direct GtkWindow construction does not acquire the bridge's independent native reference.**

`src/bridge.cpp:599-601`, `construct`, calls `g_object_new` and unconditionally passes `GI_TRANSFER_EVERYTHING` to `retain`. At lines 573-574, a nonfloating result therefore receives no additional reference. GtkWindow has GTK-owned lifetime, unlike an ordinary newly allocated owned GObject. The bridge records ownership it has not acquired.

Primary metadata in `/usr/share/gir-1.0/Gtk-4.0.gir:183853-183865` documents GTK's internal toplevel reference and the constructor's transfer-none return. Lines 184105-184119 document `destroy` dropping GTK's internal reference. Consequently `window.destroy()` can free the native window while `Session.objects` still contains its pointer. Teardown calls `g_signal_handler_is_connected` on that pointer at lines 929-930 and ultimately unrefs it again at line 945. Later native-address reuse can also collide with the stale identity entry.

Reproducer, already supplied by the parent in `tests/window-destroy.js`.

```js
const window = new Gtk.Window();
window.destroy();
print('NS_GNOME_WINDOW_DESTROY_OK');
```

I read `.build/window-destroy-before-v8.log` and `.build/window-destroy-before-jsc.log`. Both contain the marker followed by `instance with invalid (NULL) class pointer`. The parent reports exit 134 under fatal criticals. I did not execute either engine or independently instrument the failing reference count. I also read the parent's `.build/ownership-probe.cpp` and log. Its weak-ref assertions establish raw construction finalizes on destroy, while transfer-none construction plus a caller ref survives until unref. I did not run that probe.

The constructor inventory at lines 648-649 marks Gtk.Window supported based only on GType instantiability. It therefore includes this unsafe direct construction path. This is accidental broken support, not deferred GC work.

## Coverage

Read all 1,028 backend lines, the header, runtime contract, both examples, and all three requested tests. Traced owned/borrowed/floating results, wrapper identity, strong N-API roots and teardown, receiver/prototype installation, reentrant closure disconnect, signature preflight, lazy namespace globals, and uncapped window-loop exit.

Callable inventory and invocation share `describe`'s rejection reason. I found no additional concrete signature-policy mismatch. Unsupported containers, enums, structs, out/inout arguments, callbacks, subclassing, and production GC remain explicit implementation gaps, not findings. This is not an exhaustive installed-namespace conformance claim.

## Verification and limitations

Backend-only compilation succeeded with no diagnostics.

```sh
c++ -std=c++20 -Wall -Wextra -Wpedantic -c /home/rush/Projects/ns-gnome/src/bridge.cpp -o /tmp/ns-gnome-backend-review.o -I/home/rush/Projects/ns-gnome/.references/napi-ios/NativeScript/napi/common -I/home/rush/Projects/ns-gnome/.references/deps/sysroot/usr/include/glib-2.0 $(pkg-config --cflags glib-2.0 gobject-2.0)
```

Also ran SHA256 checks and a metadata-only ctypes query for GI search paths. Read upstream V8/JSC N-API implementation and supplied GI headers. Core GClosure headers were absent from the supplied sysroot, so I used the installed GLib header and GIR metadata. No integrated builds, engine executions, nested agents, packages, source edits, or git writes.

Prove It Works kept compilation separate from runtime proof. Minimize Reader Load directed the ownership trace through construction, retention, destruction, and teardown.
