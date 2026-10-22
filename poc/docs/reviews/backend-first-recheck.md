# Bounded backend recheck

## Candidate

Read `/tmp/ns-gnome-backend-review.md`, which reviewed `35a9d015dddc214bf49036f61112ad37b046840fab4782b529e48d6c7fce5567`.

Current `src/bridge.cpp` and `.build/review-final/bridge.cpp` both hash to `2b524863597453669bc0308d0ba230aa84a88ddbf27f414bdf3cff3a1be9ddf8`, matching `.build/review-final/candidate.sha256`. Hashes remained unchanged across the runtime matrix.

Executed existing binaries without rebuilding.

- `.build/ns-gnome`. SHA256 `79e5769bc20b0ff38b7e8d8e495d9c394c2387e75fca4bb34644d2d36bcfe3bf`.
- `.build/ns-gnome-jsc`. SHA256 `06294fa83c42a3d8cfe843144e1e149f21f5594c01c348d80be6708e59c1bb68`.

## Prior P1. PASS

Snapshot lines 600-623 invoke the GI-described `new`, validate the returned runtime GType against the target class, and retain using its declared transfer. There is no raw `g_object_new` fallback. Lines 581-598 acquire an independent reference for nonfloating transfer-none windows and balance duplicate full-transfer results. Lines 357-375 preflight constructor and method arguments through the same invocation path.

Both engines independently passed `tests/window-destroy.js`, `tests/native-syntax.js`, and `examples/smoke.js` through shutdown under fatal criticals. The prior dangling-window ownership failure did not recur.

## Bounded delta. ISSUES

**P2. Destroyed windows can still reach invalid native lifecycle operations.**

The guard at snapshot line 212 trusts `Object.destroyed`. Only `windowDestroyed` sets it at line 570. Session pinning delays that signal. The toplevel-model callback at lines 578-580 fixes loop exit but does not update object lifecycle state.

This minimal probe reaches native code on both engines.

```js
const window = new Gtk.Window();
window.destroy();
window.present();
window.destroy();
```

Both `reopen-destroyed-{v8,jsc}.log` files contain GTK's warning, `A window is shown after it has been destroyed. This will leave the window in an inconsistent state.` The bridge does not reject. Separate post-close and post-destroy probes show the same acceptance after title/child access. No crash occurred, and this is not evidence that the prior use-after-free remains.

## Checks and limits

All probes, drivers, result records, and private logs are in `/tmp/ns-gnome-backend-recheck.EBE2Qv/`. Every binary execution used `GDK_BACKEND=x11 GSK_RENDERER=cairo GTK_A11Y=none G_DEBUG=fatal-criticals` with a 15-second timeout inside Xvfb and a private D-Bus session. The external-close driver uses the same environment and timeout around the driver and binary.

`adjacent.js` passed on both engines. It checks all six Adjustment arguments, borrowed/floating constructors, actual Window GType despite Widget return metadata, 1,000 duplicate full returns each for button/window, borrowed identity, surviving children, ordinary/inherited descriptors, and invalid count/type/nullability/subclass/signature rejection.

The two-window X11 driver observed both close callbacks, survival after the first close, and exit zero after the last close on both engines. All 16 binary executions exited zero. Exit zero does not clear the four warning-producing lifecycle probes or the two minimal reproducers.

Gtk GIR requires a non-null Application for ApplicationWindow. Creating Application requires unsupported enum flags. Rejection was verified, but positive `ApplicationWindow(app)` construction was not. Wrong-return-GType rejection was inspected, not fault-injected. Reference balance was traced, not leak-profiled. Existing parent gate logs were corroborative only. No broad audit, source/build edits, packages, agents, or git writes occurred.

Prove It Works selected real binaries. Test Behavior, Not Implementation selected observable identity, warnings, and closure. Model the Domain kept engine/test combinations in case records.
