# GNOME runtime readiness

## Overview and evidence boundary

GNOME application authors need stable native identity, callbacks, and platform access. NativeScript maintainers need a supported engine contract and reproducible, independently reviewable releases. This PoC demonstrates binding mechanics, not that release contract.

throughput checkpoint: n/a, read-only investigation

This investigation read both complete local C++ files, examples, tests, build scripts, patches, and relevant pinned adapter implementations. No builds, executions, installations, reference changes, or public actions occurred. Core and CLI were outside scope.

`HEAD` is `8db90c4e1b341cd8502f1581057c664a4490f02a`. Its tree is empty. The PoC is staged or dirty, not contained in that commit. Reference `napi-ios` is clean at `5b697b393152f973dd392851fd72dacf03a7a0c9`.

Observed SHA-256 values:

| File | Hash |
| --- | --- |
| `src/bridge.cpp` | `f5b8c4c4fa7dbf47251a7622f416a9ea72577a534dc990517566b96189ac13ea` |
| `src/main.cpp` | `6fa749b099938828cc98afe010bfa6350119e1bff614bdcee1f12641052954cb` |
| `patches/v8-linux.patch` | `37221de31eda58d070ceffe9c8981f8d48881b7ebbf3f8b0fd1011b51737ac96` |
| `patches/jsc-linux.patch` | `50b64fb8149e8a1ec35843301c73b9ac8c3828113dd5fc71a720405d98e3677b` |

These match `docs/verification.md`. That document reports V8 and JSC script gates and V8 X11 mouse automation. Those are historical results, not reruns here. Smoke success does not establish production GC or complete API coverage. No performance claim or numerical performance budget follows.

## How it works and where it stops

`src/main.cpp::execute` enters the engine, installs the bridge, evaluates one script, runs GLib, then shuts down. Its cleanup hooks are synchronous. `src/bridge.cpp::Session` owns GI metadata, classes, objects, connections, and the default-context loop. The bridge uses Node-API, not engine-specific APIs. `scripts/build-engine-probe.sh` imports actual NativeScript adapters. Default V8 currently links Debian `libnode.so.137` as an engine provider without creating a Node environment.

`retain`, `construct`, and `connect` keep native references and strong JS references until `teardown`. `disconnect` disconnects the native handler but retains its callback root. No wrapper finalizer, toggle-reference policy, weak identity cache, or cross-heap cycle collection exists. `execute` also leaves its outer handle scope open across the loop. Dropping registry roots alone therefore cannot prove collection. Current retention prevents premature collection in the demo, not long-running leaks.

Below, `A` means `.references/napi-ios/NativeScript/napi/`. `A/v8/v8-api.cpp::Reference` implements weak persistent handles. `InvokeFinalizerFromGC` immediately finalizes experimental environments, which `v8/jsr.cpp` creates. `A/jsc/jsc-api.cpp::napi_ref__` uses protection and finalization tracking. JSC handle scopes are stubs. Neither implementation proves safe GObject disposal or cycle coordination.

`session` enforces owner-thread access. `signalMarshal` fails off-thread entry instead of dispatching it. `runLoop` rejects nesting and automatically runs only while windows are visible. Neither host calls `js_execute_pending_jobs`. V8's implementation pumps platform work and checkpoints microtasks. JSC's returns success without work. Promise creation APIs exist, but scheduling, rejection reporting, and asynchronous native completion remain unproven.

`typeFromInfo`, `describe`, and `invokeNative` support a narrow scalar/string/GObject subset through GI invocation. Out parameters, containers, GError signatures, callback arguments, and input ownership transfer reject. Enum constants do not establish enum-argument support. `ensureClass` projects inheritance and properties, but `construct` explicitly rejects native subclasses. `registerNamespaces` scans ambient search paths and chooses versions lexicographically. `loadNamespace` trusts typelibs and their libraries.

## Adoption decision

| Shape | Advantage | Obligation |
| --- | --- | --- |
| Upstream shared engine package or extraction | One maintained adapter contract across platforms | Maintainers must agree ownership, compatibility, release policy, and host-service boundaries. |
| Pinned adapter-source import in a new GNOME runtime | Bounded starting point using existing adapters | GNOME owns provenance, Linux patches, upstream rebases, and compatibility evidence until convergence. |

Recommend the pinned import first, with an explicit extraction destination agreed later. This is staged convergence, not permission to place code in any NativeScript repository. Preserve default V8 and backend independence. Do not substitute JSC alone, GJS public imports, or a widget allowlist.

## Finite critical path and acceptance

Each numbered unit ends in an executable gate before its dependent unit proceeds. The **Sequence work into verifiable units** principle changes delivery from a broad rewrite to these bounded review candidates.

1. **Reviewed baseline and provenance.** Before implementation, obtain a reviewed baseline commit containing the PoC and freeze its complete source manifest. Audit adapter origins, engine dependencies, notices, modification notices, plugin licensing, and redistribution obligations. `.references/napi-ios/packages/ios-v8/LICENSE` contains Apache-2.0 text, but copying it alone is not a complete audit. Gate a disposable clean-machine build from locked inputs without cached archives, local sysroots, mismatched GI headers, or absolute development rpaths. Check rejection of corrupted dependencies. Start from `sources.lock`, `dependencies.lock.json`, and `scripts/build*.sh`.

2. **Host contract.** Separate engine lifecycle/services from GNOME metadata, invocation, and ownership. Define entry scopes, roots, job pumping, error reporting, and teardown behind `A/common/jsr_common.h`. Define capabilities rather than treating successful stubs as support. Gate repeated environment creation/destruction, initialization failure, handle scopes, cleanup ordering, and isolation with an engine-only native test executable. Retain no-Node-global assertions.

3. **Ownership.** Specify wrapper/native lifetime states, weak identity, native retention, callback roots, toggle-reference transitions, and cycle-breaking rules. Never release thread-affine objects inside an unsafe engine GC callback. Gate forced-GC native fixtures with destruction counters covering JS-only and native-only reachability, callback cycles, disconnect reclamation, floating/full/borrowed transfers, resurrection, and shutdown. Run sanitizers and fatal GObject criticals.

4. **Scheduling.** Define owner-context dispatch, synchronous-return signal restrictions, cancellation, shutdown races, and application liveness independent of windows. Gate native worker callbacks, promise order after signals and timers, rejection reporting, platform tasks, starvation, and teardown with queued work. Pointers are `signalMarshal`, `runLoop`, `main.cpp`, and `A/*/jsr.cpp`.

5. **ABI and projection.** Add a compiled C/GObject fixture plus generated typelib. Gate ownership, nullability, integer widths, enums/flags, arrays, boxed records/unions, out/inout, GError, callback scopes, destroy notifications, and naming collisions against native expected results. Then gate registered subclasses, vfunc dispatch, properties, signals, and base calls. Generate declarations and runtime inventory from the same normalized metadata model.

6. **Platform access and trust.** Target all platform APIs through GI plus versioned extension metadata and compiled native plugins for non-introspectable symbols. Gate a non-GI fixture through that path. Require explicit ABI signatures; arbitrary C symbols are not automatically callable. Gate deterministic namespace/library versions, collision diagnostics, canonical package paths, dependency provenance, and rejection of substituted typelibs/plugins before loading. Native loading executes trusted code, not sandboxed JavaScript.

7. **Modules and debugging.** Implement host-owned resolution and asynchronous module evaluation. The V8 patch disables modules; `A/v8/v8-module-loader.cpp` depends on `RuntimeConfig` and polls top-level-await microtasks. Gate module cycles, dynamic imports, pending/rejected top-level await, source maps, breakpoints, native exception stacks, and debugger teardown. The inspector sources under `A/v8/v8_inspector/` are not a wired debugger in this host.

8. **Release promotion.** Gate X11 and Wayland integration plus clean x86_64 and arm64 releases. Promote default V8 only after units 1–7 pass and maintainers approve ownership and placement. Promote JSC, Hermes, or QuickJS separately through equivalent capability gates, never by shared headers alone. Retain patch-rebase and upstream-platform regression checks for either adoption shape.

Existing `scripts/verify.sh`, `tests/*.js`, and `scripts/verify-libadwaita.py` remain regression inputs. They contain no compiled native ownership/ABI fixture. Production GC, async callbacks, modules, debugging, clean builds, Wayland, arm64, and extra-engine readiness were not tested here.
