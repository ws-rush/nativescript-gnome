# Build a NativeScript GNOME platform

**Resume point: preserve the working PoC, agree the upstream boundary, then harden the runtime.** The GTK demo is complete as a bounded experiment; production runtime, CLI and Core integration have not been implemented.

## Before writing the next feature

- [ ] Reproduce [the PoC gates](../poc/README.md#verify) on your current machine and record its Git revision, engine versions and source fingerprint.
- [ ] Refresh [NativeScript's runtime status](../research/README.md). The PoC pins an adapter snapshot; it does not automatically track the newer runtime monorepo or its other branches.
- [ ] Obtain maintainer agreement on experimental scope, repository placement, engine-provider reuse, package ownership and ongoing CI/release responsibility. No official GNOME package/repository has been allocated.
- [ ] Review the [runtime](archive/research/runtime-readiness.md), [CLI](archive/research/cli-integration.md) and [Core](archive/research/core-integration.md) source investigations. Their upstream revisions are historical, not current checkout guarantees.
- [ ] Reconcile the [original-text review findings](archive/reviews/plan-review-original-rework.md), then independently review the current implementation plan before executing it. The late review returned REWORK on an earlier, unfingerprinted proposal—not approval of the archived revision.

Do not begin with a giant `@nativescript/core` PR or advertise a supported platform from a window screenshot.

## First contribution sequence

These are proposed work units, **not existing GitHub PRs**. Every unit needs a fixed source/dependency revision, runnable tests and retained evidence. Shared-engine changes also need existing-platform regression coverage.

| Unit | Work | Exit gate |
| --- | --- | --- |
| G00 | Agree scope/ownership and freeze a reviewed, reproducible PoC baseline | Maintainer decisions, provenance/licensing review and clean-checkout reproduction |
| G01 | Isolate the V8 Linux adapter/host boundary | Engine-only conformance, errors and repeated environment teardown; no Node globals |
| G02 | Prove JSC host parity | Same constructor, scope, weak-root, lifecycle and capability tests; stubs are not support |
| G03 | Establish a clean GNOME runtime build and native fixtures | Locked SDK/toolchain, CI and compiled C/GObject fixtures; X11 and Wayland test strategy |
| G04 | Normalize metadata and namespace/name projection | Deterministic versions, collision diagnostics and matching runtime/type inventory |
| G05 | Complete scalar/error/out-reference ABI handling | Native expected-result fixtures on both engines, including failure and ownership cases |
| G06 | Replace session-long object/closure pinning | Forced-GC/destruction counters, callback cycles, thread-safe disposal and sanitizer evidence |
| G07 | Integrate GLib and engine jobs | Promises, timers, worker callbacks, reentrancy, cancellation and shutdown/liveness tests; explicit safe callback-thread policy |

G01 follows G00; G02 follows G01; G03 follows G00–G02; G04 follows G03; G05 follows G04. G06 needs G02/G04/G05; G07 needs G01/G02/G05/G06. Engine-independent GNOME bindings must remain one backend, not one implementation per engine.

## Later waves

| Wave | Deliver | Do not claim success until |
| --- | --- | --- |
| Native runtime/SDK | Containers, records, arbitrary callbacks/async, subclasses, modules/debugger, declarations and non-GI native plugins | Each ABI/ownership family has native fixtures and actual engine conformance |
| CLI | GNOME identity, runtime selection, prepare/build, desktop launch/watch/debug, resources and plugin packaging | A clean local runtime artifact works through real CLI commands without mobile-platform impersonation |
| Core | GNOME resolution/flags, bootstrap services, Application/NativeWindow, basic UI, layout/styling, resources and XML | A documented Core import subset works first; root imports and ordinary apps require their full dependency closure |
| Supported release | Maintainer-owned artifacts, updates, security/support matrix and distribution policy | Clean installs/upgrades plus real X11/Wayland and x86_64/arm64 evidence |

CLI tarball/launch experiments need not wait for a fully supported release. Core common-code portability work can start early, but neither is a claim that arbitrary existing apps/plugins are portable.

## Decisions worth preserving

- **Product API:** direct native globals, constructors, prototypes and properties—not app-side `gi.require`, a GJS dependency or a widget allowlist.
- **Engine policy:** V8 default; JSC is the second PoC engine. Hermes and QuickJS require their own Linux build and behavioral evidence.
- **Engine seam:** the PoC uses NativeScript's Node-API adapter interface. Current upstream also has direct-engine backends; choose the maintained seam with maintainers rather than assuming the repository name settles it.
- **Coverage:** typelib discovery is not complete invocation support. Public APIs absent from GI need supplemental metadata or native plugins.
- **Lifetime:** current object/callback pinning and an open host handle scope are demo shortcuts, not production GC.
- **Callback safety:** deliver owner-thread synchronous callbacks inline; keep foreign-thread synchronous-return callbacks explicitly unsupported in the first tranche. Blocking rendezvous needs a separately reviewed lock/reentrancy contract and deadlock fixtures; no-return async delivery is separate.
- **Hardware gates:** a handled missing battery/service is a valid baseline result, not a fabricated hardware PASS or a blocker to proposing the runtime. Isolated service/error fixtures remain mandatory; real battery evidence is required only for a claimed hardware integration tier.
- **Core traps:** non-Android `_iosView` fallthrough, eager globals/barrel imports, resource/XML platform selectors and crypto fallthrough need explicit fixes.
- **Tooling traps:** package lookup, platform registries, mobile device discovery, LiveSync and debugging contain separate closed-world assumptions.
- **Acceptance:** an ordinary documented NativeScript app built and run through GNOME tooling is the final platform gate.

## Detailed evidence, not an active execution script

The [archived full proposal](archive/001-upstream-gnome.md) retains the original G00–G07 breakdown, later work packages and proposed gates. Its extensive agent/session mechanics are historical and are not required to work on this project.

The [archive guide](archive/README.md) explains old paths, fingerprints and review gaps. Use this page for the current next steps; do not treat old unmeasured performance budgets, initial-commit statements or agent checklists as current approval.
