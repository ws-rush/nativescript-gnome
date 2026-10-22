# Bounded lifecycle correction. PASS

The prior P2 is cleared for the tested candidate. This supplements `docs/reviews/backend-first-recheck.md`. Its prior P1 clearance and other findings remain unchanged.

## Candidate

`src/bridge.cpp` matches `.build/review-lifecycle/bridge.cpp` at SHA256 `f5b8c4c4fa7dbf47251a7622f416a9ea72577a534dc990517566b96189ac13ea`.

`.build/candidate.sha256` matches its lifecycle snapshot at SHA256 `068f66369786ab82232b4a768a3910b94e842226b24471debe8355aef29b4667`. Every manifest entry verified.

Existing binary SHA256 values were unchanged before and after testing.

- `.build/ns-gnome` has `7d1c5179995540ba14c89e2f69b3d7a7b7df36a3d781c32bd1772a4adaf9ef7a`.
- `.build/ns-gnome-jsc` has `3b1c39a46d34700f6c26262deed10e4b8a0ba724a32bb776534d7860f03b771a`.

The inspected delta only changes `toplevelsChanged`. It checks thread ownership and marks tracked windows absent from the toplevel model as destroyed. Existing `unwrap` rejects them before native dispatch.

## Evidence

Eight executions passed across V8 and JSC, each exiting zero under X11/Xvfb, Cairo, private D-Bus, fatal criticals, and a 15-second timeout.

- Explicit destruction before and after presentation rejects present, title get/set, and repeated destroy with `Native window has been destroyed`.
- Programmatic close and external WM_DELETE_WINDOW reject subsequent access.
- Hidden, invisible, and hide-on-close windows survive unrelated window creation/destruction and remain readable, writable, and presentable.
- Closing one of two windows preserves the other. Closing the last exits the automatic host loop.

No GTK inconsistent-window warning or critical occurred. Only Xvfb EGL/DRI3 warnings appeared.

Probes, logs, and hash checks are in `/tmp/ns-gnome-lifecycle-final.w6FBKT/`.

Prove It Works selected existing binaries. Test Behavior, Not Implementation selected observable rejection and survival.

## Limits

No Wayland, off-thread fault injection, callback-reentrant destruction, leak profiling, or production GC testing. Intentional native pinning remains outside scope. No rebuild, source/shared-build edits, nested agents, packages, or git writes occurred.
