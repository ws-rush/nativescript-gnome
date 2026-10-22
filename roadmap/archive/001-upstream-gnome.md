# Upstream the NativeScript GNOME platform

Build a maintainable NativeScript runtime for GTK4 and libadwaita, with V8 by default and replaceable engines.
Keep NativeScript-style native globals, constructors, properties, interop, and class prototypes.
Land the native-runtime foundation before claiming CLI or NativeScript Core compatibility.
This document specifies eight initial contribution units, G00 through G07, and the later platform roadmap.
Upstream acceptance is a maintainer decision, not a result the PoC or this plan can guarantee.

## How to read this

One box is one unit of work. Every box names the evidence that checks it. Check a box only when its evidence exists.
A nested box is a sub-step. Keep source SHAs, commands, logs, screenshots, native fixture counters, and verdicts together.
The body is a how-to. The appendices explain the architecture, evidence, later waves, support policy, and source pointers.

The execution convention is `poteto-mode/playbooks/autopilot-stack.md`, with one stack per repository and explicit cross-repository dependencies.
A Git branch cannot have a parent in another repository. Use approved immutable dependency revisions between those stacks.
The operator and NativeScript maintainers land the changes. No merge authority is granted to an agent.
No implementation, issue creation, PR creation, publication, scheduling, or source cleanup is authorized by this planning request.
The operational playbook is an optional coordinator aid, not a dependency to add to NativeScript.
The lane/model language describes contributor-side execution. NativeScript maintainers are not being asked to install an agent harness or adopt its merge rules.
Translate accepted checks into ordinary repository CI and reproducible scripts. Maintainers can amend this proposed verification process during G00.

Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

The eight PR ids are logical contribution units, not existing GitHub PR numbers. New paths and commands below are proposed unless identified as observed.
If a unit needs multiple independently owned repositories, split it into prerequisite PRs with separate verdicts rather than hiding a second change.
Read Appendix A before relying on the PoC. It is not committed in the current initial commit.
Read Appendix E before running commands. Some upstream setup commands are destructive and must not run in this working tree.
Later-wave rows in Appendix D are work packages, not permission to implement a whole component family in one PR.

## Program checklist

### Arm the program

- [ ] State this plan and its experimental support scope to the operator, then stop. Start implementation only on an explicit go.
- [ ] Obtain maintainer scope, contribution, repository, and ownership decisions in G00 before promoting a first-class platform.
- [ ] Read the current contribution guidance in each actual target checkout, starting with `git show origin/main:README.md`. Read its current PR template, contribution notes, build definitions, and CI configuration too.
- [ ] Re-read the installed execution, how, architect, swarm, no-comments, and shipping playbooks if that coordinator is used. Do not assume NativeScript contains a personal `pstack/skills` directory.
- [ ] On an explicit autonomous execution grant only, arm the audit cadence as `/loop 1h` or the harness equivalent. Do not schedule it while merely writing or reading this plan.
- [ ] Use this audit instruction. Re-read the approved execution contract. Check active owner side effects, source fingerprints, dependency gates, stale evidence, and blocked lanes. Record changes in the decision trail. Post a status message only for a new decision, changed blocker, verified head, or published artifact. Replace a stuck owner using a fresh consolidated brief.
- [ ] On a hold or stand-down, stop all writers and preserve exact source heads, uncommitted work, processes, and pending verification.

### Spawn owners

- [ ] Resolve repository aliases from G00. `P` is this PoC, `E` is the approved NativeScript engine-adapter source, `R` is the approved GNOME runtime location, `C` is NativeScript Core including webpack5, and `L` is nativescript-cli.
- [ ] Execute G00, G01, G02, G03, G04, G05, G06, G07 in dependency order. G01 and G02 modify shared adapter ownership and therefore must not race.
- [ ] After G03, an approved later-wave bundler identity investigation can proceed independently. It cannot advertise a working Core backend before its runtime and Core prerequisites pass.
- [ ] Give every writer disjoint paths or an isolated worktree. One integration owner writes shared metadata schemas, public API decisions, or stack topology.
- [ ] Assign local checks to owners. Assign shared runtime/mobile regression checks to the integration owner at a fixed candidate.
- [ ] Hold operator review gates for G03, G04, G06, G07 and later UI/CLI interactions. A reviewer screenshot/video approval is separate from automated test success.
- [ ] Refresh the throughput checkpoint at each wave. Run blocking engine/ABI/GC experiments first. Parallelize only independent metadata, tooling, docs, and platform slices after their shared contract is fixed.

### PR mechanics, for every PR

- [ ] Confirm current NativeScript contribution requirements and required issue/CLA status. Historical docs mention master and old setup commands; current inspected branches are main.
- [ ] Resolve the actual repository and forge. Use the repository's supported PR process. Never fabricate an organization repository, npm scope, or published version.
- [ ] Create a focused ready-for-review PR only after the operator authorizes public work and its local gates pass. A stack child targets its parent in the same repository.
- [ ] Run the target repository's observed build, typecheck, lint, and test commands from Appendix E. Preserve iOS/Android and engine-provider regression coverage.
- [ ] Review the diff for unnecessary abstractions, comments, suppressions, copied code notices, and out-of-scope work before committing or requesting review.
- [ ] Triage automated reviewer findings on their merits. Preserve unresolved findings outside a cleared/reopened task result.
- [ ] Record source revision, dependency revisions, fixture versions, build configuration, engine capabilities, and native-library versions in every evidence bundle.
- [ ] Rebase only with an explicit integration decision. Revalidate affected evidence after source, ABI, dependency, fixture, build-flag, or runtime-image changes.

### Verdict and merge, for every PR

- [ ] Run the unit gate, all ten declared live scenarios, the performance gate, and an independent source/evidence review at the same candidate SHA.
- [ ] Treat lanes as explicit coverage obligations, not vague claims that an agent tested everything. Run them with the resolved available worker model and isolated outputs.
- [ ] Require native-runtime sanitizer/lifetime evidence and existing mobile regression evidence where the changed code is shared. A Node-hosted unit test cannot substitute for native GTK execution.
- [ ] Require every blocking lane to return PASS. Unsupported, inconclusive, missing-hardware, or missing-runner results are gaps, not passes.
- [ ] For a bounded fix, preserve the earlier findings and run a focused recheck at the new candidate. Broaden again when behavior or architecture changes.
- [ ] Deliver one reviewed stack per repository. The operator or maintainers merge in dependency order. After a merge rebase, apply the shipping patch-id/evidence rule or rerun affected checks.
- [ ] Do not publish an official package, enable auto-merge, or claim supported-platform status solely because local CI is green.

### Boot recipe, for every live lane

- [ ] Use a disposable checkout at the exact PR head and the recorded baseline SHA. Never reuse the PoC's personal home, session bus, system-bus mount, or mutable reference tree.
- [ ] Create isolated HOME, XDG directories, D-Bus test services, test data, engine SDK, and declared native dependencies. Record their versions and the runner image.
- [ ] For engine/CLI work, drive a real terminal through the available CLI control tool or PTY. Capture its actual output in a terminal screenshot and transcript.
- [ ] For GTK work, drive a real window. XTest/Xvfb is an existing X11 precedent. Establish and validate a native Wayland driver in the G03 spike; do not reuse XTest as alleged Wayland proof.
- [ ] Use a nested compositor and a real accessible UI action/input path for Wayland. If automation is unavailable, provision an appropriate runner and record BLOCKED rather than invent screenshots.
- [ ] Keep read-only diagnostics separate from input. Do not mutate application internals as a substitute for the live interaction lane.
- [ ] Save artifacts under `artifacts/<PR id>/<head SHA>/lane-<n>/`. Each lane below names its screenshot, and also retains its command, transcript, assertions, and environment record.
- [ ] Run the proposed performance procedure from Appendix F before taking ratios or accepting a budget. No performance measurements were made by this planning task.

## Agree on platform scope and freeze the contribution baseline (G00)

**Depends on.** None.

**Files.**

- [ ] Create the proposed Core document `tools/notes/GnomePlatform.md`, or the maintainer-selected RFC location. Do not create it upstream until an issue owner accepts the location.
- [ ] Record the reviewed PoC source manifest and accepted repository/package ownership in the contribution branch. Exclude `.deciduous/`, local caches, machine paths, and secrets.

**Build.**

- [ ] Obtain an issue sponsor and required contributor agreement. Record the approved experimental support tier, runtime repository, default V8 policy, namespace API contract, and the owner of ongoing releases.
- [ ] Freeze a real reviewed PoC commit. The current initial commit does not contain the PoC. Record a source SHA and the manifest, not just the initial commit.
- [ ] Record an accepted dependency/SDK baseline and numeric performance budgets on named hardware. No current speed, memory, or all-API claim is approved by this plan.

**You see.**

- [ ] A maintainer can reproduce the PoC and read a bounded native-runtime proposal without being asked to accept a complete Core port. Save the source fingerprint and a receipt for this unit in `artifacts/G00/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run the local bundled `check-plan.mjs` on this file, verify `sha256sum -c plans/research/poc-baseline.sha256`, and attach the issue/CLA evidence. Do not run destructive upstream setup scripts in this working tree. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Run the frozen PoC on trunk and proposal head. If upstream trunk lacks GNOME, record that and separately reproduce the frozen PoC without inventing upstream results. Save `artifacts/G00/$HEAD/lane-1/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 2. Run the V8 engine probe and display its actual version. Save `artifacts/G00/$HEAD/lane-2/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 3. Run the JSC engine probe and display its actual version. Save `artifacts/G00/$HEAD/lane-3/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 4. Run the GTK native-global window and click its button. Save `artifacts/G00/$HEAD/lane-4/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 5. Run the libadwaita counter and close its window. Save `artifacts/G00/$HEAD/lane-5/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 6. Read the live battery if available and record unavailable hardware honestly. Save `artifacts/G00/$HEAD/lane-6/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 7. Exercise the unavailable battery-service case on an isolated bus. Save `artifacts/G00/$HEAD/lane-7/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 8. Review the declared unsupported API inventory against the demo imports. Save `artifacts/G00/$HEAD/lane-8/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 9. Inspect source provenance and dependency lock checksums from a clean checkout. Save `artifacts/G00/$HEAD/lane-9/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.
- [ ] Lane 10. Inspect the iOS/Android non-regression scope and the recorded maintainer decisions. Save `artifacts/G00/$HEAD/lane-10/screen.png`. Pass when the frozen behavior or documented decision matches the approved scope, with no fabricated trunk capability.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure unchanged PoC first-present latency, native-call latency, idle CPU, and memory counters; document-only changes must not change the runtime.
- [ ] Probe. Use the proposed Appendix F probe for the unchanged GTK and libadwaita PoC. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply unchanged-path policy plus the calibrated budgets below. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** None. G00 is not review-gated.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. Maintainers accept the scope and ownership before the next code contribution. An unanswered proposal is not approval.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Upstream the minimal standalone V8 Linux adapter (G01)

**Depends on.** G00.

**Files.**

- [ ] Edit existing `E/NativeScript/napi/v8/jsr.cpp`, `jsr.h`, and `v8-api.cpp` only where Linux host support or supported V8 API compatibility requires it.
- [ ] Create proposed `E/NativeScript/napi/tests/host-conformance/` and an isolated Linux build target. Preserve Apple build paths and upstream notices.

**Build.**

- [ ] Use the existing `js_create_runtime`, `js_create_napi_env`, scope, evaluation, error, cleanup, and teardown interfaces. Keep V8 as the default without constructing a Node environment.
- [ ] Replace PoC version/rpath assumptions with an approved V8 SDK contract. The current `libnode.so.137` provider is a proven development choice, not a required production dependency.
- [ ] Submit narrowly scoped portability and teardown fixes upstream. Do not copy the Objective-C backend or introduce a GNOME-specific branch in the platform-independent Node-API operations.

**You see.**

- [ ] The NativeScript V8 adapter evaluates a script and repeatedly creates and destroys environments on Linux with no `process` or Node `require`. Save the source fingerprint and a receipt for this unit in `artifacts/G01/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Add the proposed host-conformance CMake/CTest target and run `ctest --test-dir out/host-conformance -R v8 --output-on-failure`. Run the existing Apple adapter checks on an appropriate runner. Attach exact commands resolved from the approved build target. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Run the same engine-host script at trunk and head. Record Linux unsupported on trunk when applicable; compare unchanged Apple behavior separately. Save `artifacts/G01/$HEAD/lane-1/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 2. Evaluate arithmetic, strings, and thrown exceptions through Node-API. Save `artifacts/G01/$HEAD/lane-2/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 3. Repeat environment creation and destruction with native finalizer counters. Save `artifacts/G01/$HEAD/lane-3/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 4. Verify nested handle scopes and escaping a value through the declared scope API. Save `artifacts/G01/$HEAD/lane-4/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 5. Exercise cleanup hooks and environment destruction after initialization failure. Save `artifacts/G01/$HEAD/lane-5/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 6. Verify weak references without invoking GTK or unsafe JS during GC. Save `artifacts/G01/$HEAD/lane-6/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 7. Verify absent Node globals and the exact default engine identity. Save `artifacts/G01/$HEAD/lane-7/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 8. Run the approved alternate V8 SDK version or reject it with a version diagnostic. Save `artifacts/G01/$HEAD/lane-8/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 9. Run sanitizer-enabled engine lifecycle tests on Linux. Save `artifacts/G01/$HEAD/lane-9/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.
- [ ] Lane 10. Run the existing macOS/iOS adapter smoke on a real supported Apple runner. Save `artifacts/G01/$HEAD/lane-10/screen.png`. Pass when the stated Node-API contract holds and existing supported Apple behavior remains unchanged.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure environment-create/destroy latency, script completion latency, resident memory after repeated environment teardown.
- [ ] Probe. Use the proposed Appendix F probe for an engine-only Node-API host. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply engine budget in the ratified manifest and zero native live-environment count after teardown. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** None. G01 is not review-gated.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. The adapter owner accepts the focused patch and publishes or identifies an immutable engine revision usable by GNOME.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Make the second engine satisfy the same host contract (G02)

**Depends on.** G01. Keep this a separate adapter PR.

**Files.**

- [ ] Edit existing `E/NativeScript/napi/jsc/jsc-api.cpp`, `jsc-api.h`, `jsr.cpp`, and the host-conformance fixture from G01.
- [ ] Add explicit engine capability tests beside the adapters. Do not alter the GNOME bridge to hide provider differences.

**Build.**

- [ ] Resolve Linux includes, supported JavaScriptCoreGTK versions, constructor/new.target propagation, scope/root semantics, weak references, exceptions, and teardown.
- [ ] Treat PoC `patches/jsc-linux.patch` as a tested lead, not an upstream-ready drop-in. Preserve Objective-C constructor identity and instanceof behavior on Apple.
- [ ] Publish a capability result that distinguishes implemented operations from no-op stubs. Defer Hermes and QuickJS promotion until this same suite passes for them.

**You see.**

- [ ] One unchanged conformance script reports equivalent V8 and JSC semantics, including alternate constructor targets and failure exits. Save the source fingerprint and a receipt for this unit in `artifacts/G02/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run the proposed `ctest --test-dir out/host-conformance -R 'v8|jsc' --output-on-failure` plus constructor-target and weak-reference tests. Recheck Apple constructor metadata and instance tests rather than accepting Linux-only proof. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Run identical direct-construction tests and document the existing new.target failure; preserve unrelated Apple semantics. Save `artifacts/G02/$HEAD/lane-1/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 2. Construct a native class directly and check its public constructor/prototype. Save `artifacts/G02/$HEAD/lane-2/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 3. Use Reflect.construct with an alternate new.target. Save `artifacts/G02/$HEAD/lane-3/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 4. Create a JS-derived native class and verify the backend receives the actual target. Save `artifacts/G02/$HEAD/lane-4/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 5. Exercise bound constructors and constructor arguments. Save `artifacts/G02/$HEAD/lane-5/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 6. Verify instanceof for ordinary wrappers and Apple native metadata. Save `artifacts/G02/$HEAD/lane-6/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 7. Drop a weak reference and observe the native finalizer counter. Save `artifacts/G02/$HEAD/lane-7/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 8. Throw from a callback and verify the process error result. Save `artifacts/G02/$HEAD/lane-8/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 9. Destroy an environment with live references and pending cleanup hooks. Save `artifacts/G02/$HEAD/lane-9/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.
- [ ] Lane 10. Run the same case set under both providers and publish capability differences. Save `artifacts/G02/$HEAD/lane-10/screen.png`. Pass when the provider returns the specified result without a GNOME-specific workaround or an unreported capability gap.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure the same engine lifecycle and callback/root metrics as G01, measured separately per provider.
- [ ] Probe. Use the proposed Appendix F probe for the shared engine-host conformance program. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply per-provider budgets; do not compare a JIT-enabled provider with a different execution mode as a speedup. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** None. G02 is not review-gated.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. The engine owner approves compatibility evidence. If weak-reference or scope semantics remain unimplemented, stop G06 and do not advertise production engine compatibility.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Build the GNOME runtime and native fixture reproducibly (G03)

**Depends on.** G00, G01, G02.

**Files.**

- [ ] Create the maintainer-approved runtime repository `R` with proposed `CMakeLists.txt` and CMake presets, `src/host/`, `src/gnome/`, `tests/native/`, and CI definitions.
- [ ] Import the minimal PoC binding and examples with attribution. Replace development-only `scripts/build*.sh` behavior rather than importing local sysroots and absolute rpaths.

**Build.**

- [ ] Start with one conventional build system and one pinned NativeScript adapter source dependency. Use a shared adapter package only if maintainers have already agreed and published it.
- [ ] Create a compiled C/GObject fixture and its GIR/typelib. Cover custom ownership, native destruction counters, callbacks, errors, and native expected values before adding more marshaling.
- [ ] Build the runtime from a clean supported Linux image using matching GI headers/runtime and a declared V8 SDK. Keep Node.js as a build tool only if needed, not the app runtime.

**You see.**

- [ ] A clean clone builds a V8 GNOME executable and runs the existing native-global GTK demo without `/home/rush`, host-bus mounts, or cached Debian archives. Save the source fingerprint and a receipt for this unit in `artifacts/G03/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Create proposed runtime targets `cmake -S . -B out -DBUILD_TESTING=ON`, `cmake --build out`, and `ctest --test-dir out --output-on-failure`. Use CMake with Ninja unless G00 approves and records a different build system. Register the frozen PoC tests and fixture tests before calling this green. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Reproduce frozen PoC behavior, and record unsupported upstream Linux baseline rather than pretending trunk already launches it. Save `artifacts/G03/$HEAD/lane-1/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 2. Build V8 on clean x86_64 Linux without the PoC reference sysroot. Save `artifacts/G03/$HEAD/lane-2/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 3. Build/run the JSC target through the same backend. Save `artifacts/G03/$HEAD/lane-3/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 4. Build on native arm64 or a declared cross-build plus native execution runner. Save `artifacts/G03/$HEAD/lane-4/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 5. Launch the GTK demo on X11 and close it through native input. Save `artifacts/G03/$HEAD/lane-5/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 6. Launch the GTK demo on a nested Wayland compositor using the validated native driver. Save `artifacts/G03/$HEAD/lane-6/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 7. Run fixture ownership/error cases with fatal GObject criticals. Save `artifacts/G03/$HEAD/lane-7/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 8. Rebuild with a deliberately corrupt dependency hash and verify rejection. Save `artifacts/G03/$HEAD/lane-8/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 9. Inspect the executable/library closure for host paths and accidental Node environment dependencies. Save `artifacts/G03/$HEAD/lane-9/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.
- [ ] Lane 10. Run the libadwaita example with optional UPower absent and verify an honest supported/unavailable result. Save `artifacts/G03/$HEAD/lane-10/screen.png`. Pass when the declared clean-build or failure result is reproducible and supported window behavior matches the frozen example.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure clean build duration, artifact size, cold first-present time, and fixture-call latency.
- [ ] Probe. Use the proposed Appendix F probe for the clean-build native window and fixture. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply initial clean-build and first-present budgets ratified in G00; zero undeclared runtime-library dependencies. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** The operator reviews before merge.

- [ ] Post the lane screenshots and a 30 to 60 second video of the interaction to the operator. Save them under `artifacts/G03/$HEAD/review/`. Stop at merge-ready until the operator reviews them.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. Accept the minimal runtime as experimental source only. This does not approve complete native API or Core compatibility.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Normalize metadata and freeze the NativeScript projection (G04)

**Depends on.** G03.

**Files.**

- [ ] Refactor PoC equivalents of `typeFromInfo`, `describe`, `ensureClass`, `registerNamespaces`, and `loadNamespace` into proposed `R/src/metadata/` and `R/src/bindings/` modules.
- [ ] Create proposed `R/schema/`, `R/tests/projection/`, and `R/docs/native-api.md`. Keep the public app contract separate from GI wire structures.

**Build.**

- [ ] Give namespace versions, native types, callables, transfer/nullability/direction rules, and naming one normalized model. Parse external metadata at the repository boundary.
- [ ] Keep automatic native globals, actual constructors/prototypes, camelCase methods/properties, native factories, and NativeScript interop conventions. Do not add app-side gi.require/importNamespace.
- [ ] Replace lexicographic version selection with deterministic configured versions and conflict errors. Detect naming collisions instead of silently keeping one entry.
- [ ] Generate an honest callable inventory from the same model. Include excluded/non-introspectable symbols and the supplemental metadata/native-plugin route.

**You see.**

- [ ] An app uses `new Gtk.Window()` and native properties unchanged, while incompatible namespace versions and conflicting names produce precise diagnostics. Save the source fingerprint and a receipt for this unit in `artifacts/G04/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run proposed projection golden tests, native constructor/property identity tests, and declaration-shape fixtures through CTest. Include Gtk.Window transfer-none and ApplicationWindow constructor-argument regressions. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Run the same native-global example and compare names, constructors, properties, and identity. Save `artifacts/G04/$HEAD/lane-1/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 2. Load a third installed namespace without app-side imports. Save `artifacts/G04/$HEAD/lane-2/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 3. Exercise configured versions and reject incompatible dependencies. Save `artifacts/G04/$HEAD/lane-3/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 4. Exercise versions 1.9 and 1.10 to prove numeric version ordering. Save `artifacts/G04/$HEAD/lane-4/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 5. Resolve inherited methods and interfaces without class-template receiver failures. Save `artifacts/G04/$HEAD/lane-5/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 6. Construct via default new and named native factories with exact arguments. Save `artifacts/G04/$HEAD/lane-6/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 7. Read/write native properties and reject wrong GTypes/nullability. Save `artifacts/G04/$HEAD/lane-7/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 8. Load a fixture with deliberate projected-name collisions. Save `artifacts/G04/$HEAD/lane-8/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 9. Compare the supported/unsupported inventory with actual invocation outcomes. Save `artifacts/G04/$HEAD/lane-9/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.
- [ ] Lane 10. Reject a substituted or out-of-package typelib/library under the production loading policy. Save `artifacts/G04/$HEAD/lane-10/screen.png`. Pass when the native projection and rejection result match the single approved metadata/naming contract.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure namespace load latency, projected class/function lookup latency, and metadata memory footprint.
- [ ] Probe. Use the proposed Appendix F probe for a metadata-driven native-global app. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply namespace-import budget and unchanged lookup-path policy, with zero silent collision/version fallbacks. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** The operator reviews before merge.

- [ ] Post the lane screenshots and a 30 to 60 second video of the interaction to the operator. Save them under `artifacts/G04/$HEAD/review/`. Stop at merge-ready until the operator reviews them.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. Maintainers approve the public GNOME projection before declarations, Core wrappers, or plugins depend on it.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Implement scalar, error, and reference-call ABI semantics (G05)

**Depends on.** G04.

**Files.**

- [ ] Edit proposed `R/src/marshalling/`, normalized callable plans, and `R/tests/native/abi-*` fixtures.
- [ ] Document public out/inout and native error conventions in `R/docs/native-api.md`. Do not expose GJS-specific tuple conventions accidentally.

**Build.**

- [ ] Complete integer widths, safe 64-bit values, booleans, floating values, enums/flags, GType, nullable strings, filenames, and explicit pointer/reference rules.
- [ ] Implement GError, out/inout, and caller-allocated parameters with transfer-aware per-call storage and reentrant native invocation.
- [ ] Use NativeScript's accepted interop reference/value contract. Add an explicit metadata annotation/adapter for unsupported native ABI cases rather than guessing signatures.

**You see.**

- [ ] The same JS fixture passes native expected values and errors on both engines, including a Gio call that returns an out value or GError. Save the source fingerprint and a receipt for this unit in `artifacts/G05/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run proposed `ctest --test-dir out -R 'abi|references|native-errors' --output-on-failure` on both engines with ASan/UBSan. Add boundary, nullability, overflow, embedded-NUL, ownership, and reentrant frame tests. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Re-run supported PoC scalar calls and compare exact results. Save `artifacts/G05/$HEAD/lane-1/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 2. Pass signed and unsigned boundary values and reject overflow/truncation. Save `artifacts/G05/$HEAD/lane-2/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 3. Round-trip 64-bit values without precision loss. Save `artifacts/G05/$HEAD/lane-3/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 4. Pass enum/flag values and reject invalid native domains where specified. Save `artifacts/G05/$HEAD/lane-4/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 5. Round-trip Unicode and filenames under distinct encodings. Save `artifacts/G05/$HEAD/lane-5/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 6. Exercise nullable inputs and non-null return guarantees. Save `artifacts/G05/$HEAD/lane-6/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 7. Exercise out and inout NativeScript reference values. Save `artifacts/G05/$HEAD/lane-7/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 8. Translate GError and preserve its domain/code/message. Save `artifacts/G05/$HEAD/lane-8/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 9. Reenter native invocation from a callback while an outer frame is active. Save `artifacts/G05/$HEAD/lane-9/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.
- [ ] Lane 10. Exercise input ownership transfer and free every temporary exactly once. Save `artifacts/G05/$HEAD/lane-10/screen.png`. Pass when JS results, reference mutations, native destruction counters, and errors match the C fixture without sanitizer failures.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure scalar/out/error call latency and temporary allocation count for the fixture.
- [ ] Probe. Use the proposed Appendix F probe for the scalar/reference native ABI fixture. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply native-call budget and unchanged-path policy; zero unbalanced fixture allocations. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** None. G05 is not review-gated.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. Land only the listed ABI family. Arrays, records, arbitrary callbacks, and subclassing remain separate later-wave PRs.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Replace session pinning with production object lifetime coordination (G06)

**Depends on.** G02, G04, G05.

**Files.**

- [ ] Edit proposed `R/src/objects/`, host scope boundaries, wrapper registry, signal-root ownership, and `R/tests/native/lifetime-*`.
- [ ] If an engine-provider change is required, open a separate adapter PR and record it as a dependency. Do not hide it in a platform binding.

**Build.**

- [ ] Specify live/disposed/finalizing/environment-closing transitions, one native identity owner, weak/strong JS handle transitions, and GTK owner-thread disposal.
- [ ] Close the long-lived outer handle scope from PoC `main.cpp::execute`. Persistent roots must be intentional and reclaimable, not retained by the evaluation scope.
- [ ] Implement transfer-full/borrowed/floating handling, toggle-reference transition delivery where appropriate, callback-cycle handling, disconnect reclamation, and shutdown ordering.
- [ ] Define the behavior for native-only and JS-only reachability, native destruction with a JS wrapper, finalizer reentrancy, and queued off-thread notifications.

**You see.**

- [ ] Objects and disconnected closures are reclaimed during a running app, not only at process exit, while native identity and destroyed-window guards remain correct. Save the source fingerprint and a receipt for this unit in `artifacts/G06/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run proposed forced-GC lifetime fixture tests with native finalization/root counters, ASan/LSan/UBSan, and fatal GObject criticals under V8 and JSC. Check scopes, resurrection, callback cycles, and repeated open/close. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Re-run current Gtk.Window ownership/destruction tests and compare native identity. Save `artifacts/G06/$HEAD/lane-1/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 2. Drop JS-only wrappers and observe native destruction. Save `artifacts/G06/$HEAD/lane-2/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 3. Keep a native-only reference and prove the correct JS wrapper remains usable. Save `artifacts/G06/$HEAD/lane-3/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 4. Release the final native reference and prove the wrapper/closure can collect. Save `artifacts/G06/$HEAD/lane-4/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 5. Create callback cycles and disconnect handlers while callbacks reenter. Save `artifacts/G06/$HEAD/lane-5/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 6. Exercise floating, full, and borrowed object returns plus duplicate full returns. Save `artifacts/G06/$HEAD/lane-6/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 7. Destroy a window and reject subsequent native method/property access. Save `artifacts/G06/$HEAD/lane-7/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 8. Close one of two windows and preserve the other; close the last and exit. Save `artifacts/G06/$HEAD/lane-8/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 9. Queue native notifications from another thread and verify owner-thread finalization. Save `artifacts/G06/$HEAD/lane-9/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.
- [ ] Lane 10. Destroy the engine environment with pending roots/finalizers and assert zero live fixture objects. Save `artifacts/G06/$HEAD/lane-10/screen.png`. Pass when the declared lifetime state and exact destruction/root counters hold with no use-after-free, leaked fixture object, or unsafe GC entry.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure live native/JS root counters, full-GC latency, post-collection memory after repeated object cycles, idle CPU.
- [ ] Probe. Use the proposed Appendix F probe for a long-lived object/closure ownership fixture and GTK window. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply zero fixture object/root leaks; ratified retained-memory/GC budgets and unchanged-path policy. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** The operator reviews before merge.

- [ ] Post the lane screenshots and a 30 to 60 second video of the interaction to the operator. Save them under `artifacts/G06/$HEAD/review/`. Stop at merge-ready until the operator reviews them.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. Do not promote the runtime beyond a bounded demo until this gate passes on every engine advertised as supported.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Integrate host tasks and native callback scheduling (G07)

**Depends on.** G01, G02, G05, G06.

**Files.**

- [ ] Edit proposed `R/src/host/`, `R/src/scheduling/`, `R/src/signals/`, engine job-pump adapters, and `R/tests/native/scheduling-*`.
- [ ] Keep GUI-thread restrictions explicit without copying GJS limitations into the public runtime contract. Separate APIs requiring different delivery policies.

**Build.**

- [ ] Replace window-visibility-only liveness with an application/task model covering visible windows, background work, pending jobs, cancellation, and shutdown.
- [ ] Pump engine platform tasks/microtasks and the GLib main context with bounded work and defined ordering. Implement timers, unhandled rejection reporting, and per-entry scopes.
- [ ] Implement scope/destroy-notify rules for scalar callbacks and signals, owner-context delivery, reentrant disconnect, and shutdown races. Do not queue a synchronous return-valued callback and pretend it returned synchronously.
- [ ] Record remaining complex callback, async GI, worker, module, and debugger work in the later-wave contract. Complete those before claiming the corresponding platform capabilities.

**You see.**

- [ ] Promises, timers, native signals, and a headless native task complete without app-side GLib pumping or premature process exit. Save the source fingerprint and a receipt for this unit in `artifacts/G07/`.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run proposed `ctest --test-dir out -R 'scheduling|signals|callbacks' --output-on-failure` with deterministic ordering fixtures and cancellation/teardown fault injection on both providers. Record the command, environment, output, and exact candidate in the receipt.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on `inherit-parent` at the PR head, per the boot recipe. The resolved available model and any model-family limitation belong in the receipt.

- [ ] Lane 1. Regression lane against trunk. Run the existing native button callbacks and last-window-close scenario. Save `artifacts/G07/$HEAD/lane-1/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 2. Resolve a promise after a native signal and verify the documented order. Save `artifacts/G07/$HEAD/lane-2/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 3. Run a timer and platform task while the GTK loop is idle. Save `artifacts/G07/$HEAD/lane-3/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 4. Complete headless work without a visible window. Save `artifacts/G07/$HEAD/lane-4/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 5. Cancel queued work during application shutdown. Save `artifacts/G07/$HEAD/lane-5/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 6. Exercise callback scope call and notified with exact destroy notifications. Save `artifacts/G07/$HEAD/lane-6/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 7. Deliver a no-return native worker notification to its owning context. Save `artifacts/G07/$HEAD/lane-7/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 8. Exercise a synchronous-return callback without deadlock or invented return values. Save `artifacts/G07/$HEAD/lane-8/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 9. Reject an unhandled promise and emit the specified process/application error. Save `artifacts/G07/$HEAD/lane-9/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.
- [ ] Lane 10. Run high-rate native events without starving frame presentation or engine jobs. Save `artifacts/G07/$HEAD/lane-10/screen.png`. Pass when the documented ordering, affinity, cancellation, liveness, and error contract holds without app-side event-loop calls.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure native-to-JS dispatch latency, microtask/timer tail latency, idle CPU, and event-flood frame completion.
- [ ] Probe. Use the proposed Appendix F probe for a mixed native-event, promise, timer, and background-task app. Run the recorded baseline first, then 30 paired/interleaved samples with identical hardware, engine mode, fixtures, renderer, and declared work. Save raw samples.
- [ ] Baseline. Record actual trunk results where the same feature exists. Otherwise record unsupported trunk explicitly and run the unchanged native/SDK reference harness on both checkouts. That reference is context, not a fabricated NativeScript trunk implementation.
- [ ] Rule. Apply dispatch/liveness budgets, maximum 1 percent of one idle CPU core under the ratified test, and unchanged-path policy. Fail an equivalent-path p95 regression above 10 percent in two paired batches. Fail any fixture leak above zero. For absent trunk features, use the ratified absolute numeric budget instead of a ratio. Missing baseline or ratified budget is BLOCKED.

**Review gate.** The operator reviews before merge.

- [ ] Post the lane screenshots and a 30 to 60 second video of the interaction to the operator. Save them under `artifacts/G07/$HEAD/review/`. Stop at merge-ready until the operator reviews them.

**Merge.**

- [ ] Obtain independent clean verdicts at the exact head, resolve findings, and check the dependency revisions. The foundational runtime tranche is complete only after the operator and maintainers review the native interaction evidence. This is not the full GNOME platform release.
- [ ] The operator or maintainers land the PR. Record the merged SHA or the explicit not-merged outcome before starting dependent work.

## Close the program

- [ ] Check every G00-G07 unit against its own source and artifact receipts. Preserve unresolved or deferred findings explicitly.
- [ ] Confirm unchanged iOS/Android behavior in the touched shared code, not just Linux demos.
- [ ] Record the foundation's exact runtime, engine, SDK, fixture, package, and source versions.
- [ ] Report the native-runtime foundation as complete only within its declared scope. Do not label the full Core/CLI platform finished.
- [ ] Write and approve the next wave's component-sized implementation plans from Appendix D before assigning its owners.
- [ ] Hand the operator the reviewed per-repository stacks and acceptance receipts. Publication and platform promotion remain maintainer actions.

## Appendix A. Prototype evidence

The runnable PoC settles the initial feasibility question. It does not settle production lifetime, async semantics, complete native ABI access, or upstream adoption.

| Question | Existing evidence | What it proves | What remains unproven |
| --- | --- | --- | --- |
| Can NativeScript's actual adapters run the same GNOME backend? | `P/src/main.cpp`, `P/src/bridge.h`, `P/scripts/build-engine-probe.sh`, retained binary manifests | Default V8 and JSC evaluate the same native-access scripts without a Node environment | Full provider conformance, weak-root collection, other engines |
| Can apps use native globals rather than GJS imports? | `P/tests/native-syntax.js`, `P/examples/demo.js` | Constructors, properties, prototypes, camelCase calls, native identity | Final naming/version policy, all native types, subclass registration |
| Can real GTK and libadwaita input reach JS? | `P/docs/verification.md`, frozen `.build/verified-068f6636/` and `.build/verified-libadwaita-8902db5d/` | Native X11 mouse input, property changes, window close | Wayland, accessibility/input coverage, long-running applications |
| Can another system namespace work without handwritten widget bindings? | `P/examples/libadwaita.js`, `P/scripts/verify-libadwaita.py`, frozen `.build/verified-battery-2c03cca9/` | Native UPower battery queries and handled missing-service behavior | Complete UPower bindings, permissions, production packaging |
| Does native ownership require more than generic allocation? | `P/docs/reviews/backend-initial.md`, `backend-first-recheck.md`, `backend-final-recheck.md` | Transfer-none Gtk.Window ownership and destroyed-window access require explicit handling | General cross-heap GC/cycles, boxed values, arbitrary native disposal |
| Does another engine automatically behave identically? | `P/tests/jsc-new-target.js`, `P/patches/jsc-linux.patch` | A real new.target mismatch was caught and corrected for the PoC | Apple constructor regressions and production JSC root/scope semantics |

The PoC's native backend hash is `f5b8c4c4fa7dbf47251a7622f416a9ea72577a534dc990517566b96189ac13ea`.
The host hash is `6fa749b099938828cc98afe010bfa6350119e1bff614bdcee1f12641052954cb`.
The full source baseline is `plans/research/poc-baseline.sha256`, hash `2c03cca94131200dbd97640c103809b9cb54ebfc3d839aba02df6e3889dd49fa`.

There is no honest implementation commit SHA or frozen branch name yet.
The current initial commit `8db90c4e1b341cd8502f1581057c664a4490f02a` has an empty tree.
G00 must create and review a real baseline commit before implementation owners branch from it.
Do not silently include the staged `.deciduous/` database or other unrelated work.

The native windows, adapter probes, battery queries, and failure tests were executed earlier in this session.
This planning task inspected their source/evidence and did not run a new performance benchmark.
Current upstream Core and CLI source research is read-only. Their builds and tests were not executed here.

## Appendix B. Architecture, data model, and alternatives

### Keep the platform contract independent of the engine

```mermaid
flowchart TD
    App["NativeScript app"] --> Core["Optional Core GNOME adapters"]
    App --> Native["Native namespace globals and classes"]
    Core --> Native
    Native --> Binding["GNOME binding through NativeScript Node-API"]
    Binding --> Metadata["GI metadata and versioned supplemental metadata"]
    Binding --> Ownership["Native identity, lifetime, callbacks, owner context"]
    Binding --> Provider["Existing NativeScript engine adapter"]
    Provider --> V8["V8 default"]
    Provider --> JSC["JSC after conformance"]
    Provider --> Other["Hermes and QuickJS after conformance"]
    Metadata --> GNOME["GObject, GTK4, libadwaita, GIO and other libraries"]
    Ownership --> GNOME
    Tooling["CLI, webpack5, SDK and generated declarations"] --> App
```

This is a component map, not a classification against an invented primitives registry.
This PoC has no `docs/contributing/architecture/primitives.yaml`.

Preserve the caller's native usage.

```js
const window = new Gtk.Window();
window.title = 'NativeScript on GNOME';
const button = new Gtk.Button();
button.label = 'Hello';
window.child = button;
window.present();
```

Do not require `gi.require`, GJS module imports, app-side GLib pumping, or a widget allowlist.
The current `.connect` helper is provisional GNOME runtime API, not Core Observable's `.on` contract.
Agree signal and constructor conventions in G00/G04.
Keep NativeScript's `@NativeClass` and interop conventions recognizable rather than copying GJS subclass/out-parameter syntax.
Native final/abstract types must still obey their native restrictions.

### Give each body of knowledge one owner

These are proposed internal records, not APIs that already exist.

| Record | Knowledge it owns |
| --- | --- |
| NamespaceManifest | Names, semantic versions, dependencies, SDK origin, development and packaged loading policies |
| TypeDescriptor | ABI width/alignment, nullability, GType/boxed identity, fields, enum domain, projection name |
| CallablePlan | Receiver, argument directions, transfer, hidden relationships, return/error convention, callback scope |
| ObjectRecord | Native pointer/type, one identity entry, native/JS reachability, disposal/finalization state, owner context |
| CallbackRecord | JS root, native closure, scope, destroy-notify, return policy, delivery context, cancellation |
| HostEnvironment | Engine capabilities, short entry scopes, task/microtask pumping, errors, worker isolation, teardown |
| PlatformSupportMatrix | Native namespace/type/signature coverage and supported Core/CLI features at each published tier |

Generate native declarations and runtime projection decisions from the same normalized naming/type model.
Core's own public `.d.ts` declarations remain the existing handwritten Core API contract.
Do not assume `ts-for-gir` output designed for GJS automatically matches this runtime.

The PoC's `Session` already centralizes identity, but strong roots and a run-long handle scope retain otherwise-dead values.
Replace that policy deliberately. Do not scatter weak flags/finalizers around each widget.
A GObject toggle callback is not permission to enter JS from a native worker or GC callback.
Root transitions, native disposal, JS collection, disconnect reclamation, and environment shutdown require a documented state machine and native fixture counters.

Use runtime-owned application/task liveness, not only visible windows.
A legitimate background native task must not disappear when the last window closes.
Define synchronous callback return policies explicitly. Posting work later cannot preserve an immediate native return value.
GTK's thread affinity is a native requirement. It is not a reason to inherit every unrelated GJS restriction.

### Choose a convergent adoption shape

| Alternative | Decision |
| --- | --- |
| Port the Objective-C iOS backend wholesale | Reject. Foundation, objc dispatch, Mach-O metadata, and Apple ownership do not become GObject semantics through platform switches. |
| Write a standalone JSC GTK framework | Reject. It fails the required default-V8, interchangeable-engine NativeScript runtime objective. |
| Adopt GJS as the app runtime/API | Reject. Use its code as a reference for difficult GObject mechanics, not the engine or public NativeScript contract. |
| Adopt gtkx's generated descriptor/react architecture | Reject as the runtime foundation. Its source is useful for FFI and ownership comparison; its public architecture is a different product. |
| Import a pinned NativeScript adapter source revision in the GNOME runtime | Recommended initial implementation after G00. Keep provenance, a narrow patch queue, capability tests, and an explicit upstream convergence owner. |
| Extract/publish one shared NativeScript engine module first | Desirable when maintainers agree ownership and release boundaries. Do not block all GNOME work on an unapproved organization-wide refactor. |

CMake with Ninja is the proposed runtime default because the current NativeScript runtime already uses CMake.
Do not introduce a second build system without an accepted G00 decision.
The approved V8 SDK may be a supported standalone build or an explicitly approved shared provider.
The PoC's Debian libnode provider proves embedding feasibility, not a portable release strategy or Node addon compatibility.

### Define a complete native-access route

Treat GI as the standard metadata source, not a promise that every C symbol is introspectable.
Support additional compatible namespaces through metadata, without code changes for each library.
Provide versioned supplemental metadata and an accepted compiled native-plugin route for skipped, variadic, private-layout, or otherwise non-introspectable public APIs.
Require explicit ABI information and tests. Never guess C signatures or advertise arbitrary `dlsym` access as complete binding support.

Maintain one inventory with supported, deliberately excluded, blocked, and unimplemented entries and reasons.
An explicit unimplemented entry is honest experimental reporting, not completion of a promised stable SDK profile.
Before claiming a stable profile, close its required coverage gaps or narrow the profile with maintainer approval.
Trusted native access executes native code. It is not an untrusted-JavaScript sandbox.
Production library/typelib/plugin loading still needs deterministic origins and substitution/path tests.

## Appendix C. Risks and decisions that block upstream adoption

| Risk | Evidence or reason | Gate and response |
| --- | --- | --- |
| No maintainer support/ownership | No upstream issue, approved repository, npm name, or maintenance commitment exists for this work | G00. Seek a sponsor and experimental scope before major shared changes. No plan can guarantee merge. |
| Empty committed baseline | Initial commit does not include the PoC; current working tree contains staged/dirty source | G00. Review and freeze real source. Do not use initial SHA as implementation provenance. |
| Engine contract has gaps | Adapter capabilities and JSC scope/job stubs are not production conformance | G01/G02/G06/G07. Block support promotion until real behavior is tested. |
| GC and callback cycles leak | Session roots, retained disconnected callbacks, run-long entry scope | G06. Native destruction/root counters and sanitizer stress, not RSS alone. |
| API coverage is much wider than the demo | Containers, records, out/error, callbacks, GType subclasses remain incomplete | G05 and B01-B04. Native C/GObject fixture families before binding claims. |
| Namespace versions depend on host state | PoC ambient discovery chooses lexicographic versions | G04. Explicit app/SDK versions and packaged origin policy. |
| Core is not platform-neutral today | Non-Android `ViewBase._setupUI` stores `_iosView`; globals/barrels eagerly import more services | D02-D05. Close dependencies honestly and preserve mobile regressions. |
| Silent bootstrap errors can become security bugs | A third platform can take neither mobile branch in `wgc/crypto` and return an unchanged buffer | D03. Real OS CSPRNG or explicit unsupported failure. Never use Math.random for crypto or silently return empty data. |
| CLI assumes mobile devices | Separate identity, package, command, launch, LiveSync, debug and stub assumptions | C01-C03. Test local desktop targets through real lifecycle, not just enum changes. |
| No native Wayland control skill is established | Current UI evidence uses XTest under X11 | G03. Validate a compositor/native-input driver on a disposable runner. Unavailable is BLOCKED. |
| Distribution depends on developer machines | Local Debian sysroots, header/runtime mismatch warning, absolute SDK rpaths and host-bus fallback | G03/B08. Clean matching SDK builds, declared shared-library closure, no development mount in shipped launcher. |
| License/provenance remains incomplete | Preserving one Apache file is not an audit of engine, Node-derived code, GTK/JSC, libffi and native dependencies | G00/B08. Preserve notices, modification notices, SPDX/SBOM inventory and distribution obligations. Obtain appropriate legal review where needed. |
| Additional-engine names imply unsupported capabilities | Shared headers alone do not prove Hermes/QuickJS behavior | E01. Promote only after the common conformance/GC/scheduling/module suite passes. |
| Full desktop parity is mistaken for one PR | Core exports, layouts, input, services and plugin ecosystem are separate domains | D wave. Inventory and decompose before execution. No giant final compatibility PR. |

Stop and report instead of improvising when maintainer scope differs, an engine capability fails, native ownership cannot be specified, a supported mobile target regresses, or work needs an out-of-scope repository.
After two fixes fail the same gate, record and test the shared premise before making a third.
Keep unresolved findings and the old candidate separate from a recheck brief.
Do not relax a native test or omit a platform to manufacture a green result.

No user decision is needed to finish this document.
Future human-only decisions include official support tier, repository/npm ownership, maintenance commitments, distribution policy, and acceptance of public API changes.
This plan recommends defaults but does not assume those decisions have been made.

## Appendix D. Complete platform roadmap after the initial stack

### Use release tiers instead of one ambiguous done flag

| Tier | Gate | Permitted claim |
| --- | --- | --- |
| Existing PoC | Historical local verification | Native binding feasibility on the development machine |
| Reviewed foundation | G00-G07 | Mergeable experimental runtime foundation within a declared narrow ABI/profile |
| Experimental native SDK | B wave and C01/C02 | CLI-driven native GTK/libadwaita apps with documented coverage and distribution |
| Experimental Core GNOME | D01-D06 and relevant CLI work | A tested, explicitly scoped Core application subset, not arbitrary root-barrel/plugin compatibility |
| Supported GNOME platform | D09 and E wave | Ordinary documented NativeScript apps on the declared GNOME feature/SDK matrix |

A native runtime can be accepted before complete Core parity if maintainers agree on experimental scope.
Do not claim that a successful `new Gtk.Window()` example already runs existing `@nativescript/core` applications.
Do not require a Core rewrite before sending focused portable-engine fixes upstream.

### Finish the native runtime in component-sized contributions

Each row is a later work package. Before starting it, create checked successor plans with one ABI family or subsystem per PR, the same evidence discipline, exact paths, and refreshed upstream sources.

| Unit | Depends on | Concrete work and completion gate |
| --- | --- | --- |
| B01 | G05 | Arrays, array-length relationships, zero termination, lists and maps. Compare fixture results, nested transfer and cleanup with native C. Split collection families rather than one large marshaller rewrite. |
| B02 | G05 | Boxed values, records/unions, field access, by-value ABI, caller allocation and interop memory. Pass architecture/alignment and lifetime tests on x86_64 and arm64. |
| B03 | B01, B02, G07 | Arbitrary callbacks, async/finish pairs, callback scopes/destroy notifications, cancellation and promise integration. Pass a real isolated D-Bus service fixture, not only a JS mock. |
| B04 | B02, B03, G06 | `@NativeClass`/GType registration, interfaces, properties, signals, vfunc trampolines and parent chaining. Respect native final types. Test a custom GTK widget/layout type and GC after native callbacks. |
| B05 | G07 | NativeScript module/bundle loading, CommonJS/ESM requirements agreed upstream, source maps, dynamic import, top-level await and V8 inspector integration. Debuggers must target this standalone host, not a Node environment. Separate module and debugger PRs. |
| B06 | G04, B01-B04 | Native declarations generated from the approved projection, native subclass/decorator metadata, versioned SDK definitions and type/runtime parity tests. Keep generated native types separate from Core's handwritten API declarations. |
| B07 | G04, B01-B06 | Supplemental metadata/native-plugin packaging, namespace and ABI capability inventory, and non-GI fixture access. Test unknown namespace support without widget-specific code and a genuine non-introspectable symbol path. |
| B08 | G03, B05-B07, C02 | Reproducible default-V8 runtime artifacts, optional engine packages, typelibs/native-library closure, SBOM/notices, ABI/version policy and upgrade/rollback. Test clean x86_64 and arm64 installations on the supported baseline distributions. |

GTK4 is the toolkit baseline. Libadwaita is the GNOME application layer, not a replacement for GTK.
Propose GLib/GIRepository 2.80 or newer and libadwaita 1.4 or newer as a starting support discussion because the PoC uses those API families.
Do not call those minimums supported until clean-image tests verify the exact GTK/GLib/Adw/engine combinations.
UPower and other optional services must fail honestly when absent.
The development container's mounted host system bus must not become a shipped application requirement.

### Add real CLI and bundler support

These are proposed user commands, not commands that work today.

```sh
ns platform add gnome
ns prepare gnome
ns build gnome
ns run gnome
ns debug gnome
```

| Unit | Depends on | Concrete work and completion gate |
| --- | --- | --- |
| C01 | G03, G04, B05, D01 | Extend platform identity, runtime package lookup, framework staging, project data, resources, native dependencies, build/artifact discovery and host validation. Use a local experimental runtime tarball and declared native profile before requesting npm publication. Full supported artifact promotion remains B08. |
| C02 | C01, G06, G07 | Add a local desktop launch target rather than routing through Android/iOS device discovery. Implement process/window lifecycle, exit/error propagation, watch/reload, plugin resources, cleanup and unsupported-host errors. |
| C03 | C02, B05 | Register debug commands and transport/lifecycle per supported engine. Prove a breakpoint, source map, native-error stack, disconnect and reload with no orphaned process. Do not advertise V8 inspector equivalence for every engine automatically. |

Use the current `IPlatformData` and `IPlatformProjectService` seams unless maintainers explicitly approve a broader provider registry.
Their existence does not establish a public plug-in platform-provider contract.
Bring up experimental CLI packaging/launch before the full supported-distribution gate. Do not make basic CLI development wait for all native API families or imply that a local tarball is a supported release.
Do not use the host's Linux detection as GNOME application-target identity.
Do not change bare `ns run` defaults or existing mobile behavior silently.
Declare the GNOME runtime package name, `App_Resources/GNOME` convention, engine configuration and release ownership only after G00 acceptance.

### Port Core without pretending its common code already works

| Unit | Depends on | Concrete work and completion gate |
| --- | --- | --- |
| D01 | G00, G04 | Add approved `__GNOME__`/platform identity, scoped native declarations and package metadata. Update webpack5 platform flags/resolution, Core resource qualifiers and XML platform-tag handling. Verify Android/iOS/visionOS resolution is unchanged. The complete generated native SDK remains B06. |
| D02 | D01 | Audit the ViewBase/ViewCommon import closure and separate actual shared behavior from mobile branches. Remove the non-Android-equals-iOS assumption without adding GTK access to unguarded common code. This portability audit can start before the full native declaration SDK. Run mobile tests with each small refactor. |
| D03 | D01, G07, B03, B07 | Implement the bootstrap dependency closure for timers/frame scheduling, filesystem/path access, settings, screen/device metrics, text, network/fetch/XHR, and crypto. Split providers into focused PRs. Supply real native behavior or explicit failure, never silent fake values. |
| D04 | D02, D03 | Implement GNOME application and NativeWindow adapters preserving ApplicationCommon ready/window/content/unload ordering. Prove `Application.run({create})`, close requests, multiple windows, headless tasks and shutdown. |
| D05 | D04, B04 | Implement the first closed UI slice, View, a vertical container, Label and Button, with Property native setters/change notifications/reset/disposal. Use declared supported imports until the root-barrel closure is real. Prove a Core button updates observable text. |
| D06 | D05, B02 | Implement documented styling/layout semantics, DIP/scale, measure/allocate/invalidation, fonts/backgrounds, text changes, resize, focus, keyboard, accessibility and RTL. Decide custom GTK layout managers versus direct widget allocation through measured prototypes, not string CSS translation assumptions. |
| D07 | D01, D03, D05, D06 | Complete XML/builder/resource loading, platform qualifiers and supported styling resources. Test NativeScript markup semantics rather than GJS GtkBuilder substitution. |
| D08 | D06, B03, B07 | Port remaining layouts and controls as separately reviewed families, then navigation/Frame/Page, ActionBar/dialogs, text input/IME, images, virtualized lists, gestures/animation, WebView and accessibility behavior. Each family gets its own support row and successor plan. |
| D09 | D07, D08, C03 | Close the ordinary `@nativescript/core` root export/global bootstrap graph, declarations and template integration. Run public conformance apps through `ns run gnome` and all existing mobile automated suites. Audit native plugins/framework integrations separately. |

Core source demonstrates that adding filename suffixes alone is insufficient.
The first supported application must not load Android/iOS-only globals indirectly through a supposedly common dependency.
A partial backend must not quietly return zero/empty screen, filesystem, network, or cryptographic results.
If maintainers accept an experimental scoped entrypoint before full barrel support, document it as a temporary tier contract.
Do not market that as compatibility with arbitrary existing NativeScript apps.

### Promote and maintain the platform

| Unit | Depends on | Gate |
| --- | --- | --- |
| E01 | B08, C03 | Native-runtime SDK release owner, vulnerability/dependency update policy, provider capabilities, clean Linux artifacts, documented native API coverage, X11/Wayland/x86_64/arm64 gates and upgrade tests |
| E02 | E01, D09 | Maintainer-approved Core GNOME feature matrix, default template/CLI/docs, native plugin compatibility policy, real input/accessibility tests, mobile non-regression, release and support ownership |

Keep V8 the default. Require the same ABI/GC/scheduling/module contract for each engine claimed supported.
JSC's PoC success does not waive those gates. Hermes and QuickJS remain unverified until separately ported and tested.
Keep Angular/Vue/React renderer integrations out of the runtime critical path. Test them after the relevant Core API contracts exist.
Choose one initial supported distribution/SDK image, then add others through the same clean-install gate.
A single development container is not a distribution support matrix.

### Define the final user-visible acceptance

The complete platform is not done until all of these hold.

- A clean supported GNOME installation can create/build/run a documented NativeScript app with the approved CLI/runtime packages and no PoC paths or manual engine embedding.
- V8 runs by default. Selecting another advertised engine preserves the same native binding and Core behavior.
- Direct native namespace access and generated typings follow the approved NativeScript projection, without GJS imports.
- The required native SDK inventory has no unexplained unsupported entries. Non-GI APIs have a tested supplemental/plugin route.
- Ordinary supported Core imports, declarations, UI/lifecycle/style behavior, application services and templates work through `ns run gnome`.
- Supported native plugins declare genuine GNOME implementation/dependencies. iOS/Android native binaries are not assumed portable.
- Production lifetime, callback cycles, native threads, promises/modules/errors, accessibility/input, packaging and upgrade tests pass.
- Existing supported NativeScript platforms remain green.
- Maintainers accept the ownership, repository placement, release process, documentation and support tier. Green code cannot substitute for this decision.

## Appendix E. Source pointers, commands, and drift checks

### Stamp the source before execution

The source baselines are fully recorded in `plans/research/source-baselines.md`.
Core was inspected at `3224f1b437106cc5d1926fde19e1233e42d52786`.
CLI was inspected at `e157c9fb8b3ef9d8e79635e6b5520805b3790b04`.
The NativeScript Node-API adapter source is pinned at `5b697b393152f973dd392851fd72dacf03a7a0c9`.

Before execution, fetch the selected upstream branches and compare the scoped files with these revisions.
If signatures or ownership have drifted, update the implementation plan and revalidate the seam before editing.
Do not pin a months-long effort to stale research while claiming it tracks current main.
No current Core/CLI build, whole-repository security audit, or platform admission decision was performed by this planning task.

### Read the load-bearing source

| Source | Facts to preserve |
| --- | --- |
| `P/src/main.cpp:104-145` | Engine entry, script-only evaluation, run-long handle scope, native loop and teardown |
| `P/src/bridge.cpp` | Session, normalized-type precursor, invocation, strong wrapper registry, signal handling, namespace discovery and visible-window loop |
| `E/NativeScript/napi/common/jsr_common.h` | Existing engine lifecycle/job interfaces, not an abstract promise of capability |
| `E/NativeScript/napi/v8/jsr.cpp` and `jsc/jsr.cpp` | Actual runtime creation, scope/cleanup, job pumping, platform assumptions |
| `C/packages/core/platform/common.ts:4-14` | Closed platform names and compile-time flags |
| `C/packages/core/global-types.d.ts:140-143,252-262` | Platform globals and NativeClass public declaration |
| `C/packages/core/ui/core/view-base/index.ts:1218-1246` | Non-Android setup currently assigns `_iosView` |
| `C/packages/core/application/application-common.ts` | notifyReady, window registration, content resolution and unregister lifecycle |
| `C/packages/core/native-window/native-window-common.ts:48-76` | NativeWindow content installation and event ordering |
| `C/packages/core/globals/index.ts:1-12` | Eager timer/frame/text/XHR/fetch/crypto import closure |
| `C/packages/core/wgc/crypto/index.ts:20-41` | Both mobile flags false can leave the requested buffer unchanged |
| `C/packages/core/module-name-resolver/qualifier-matcher/index.ts:93-108` | Android/iOS resource qualifiers |
| `C/packages/core/ui/builder/index.ts:40-43,438-450` | XML platform-tag handling |
| `C/packages/webpack5/src/configuration/base.ts:366-391` | Platform extension precedence and visionOS fallback |
| `C/tools/transformers/native-class.js:128-147` | Existing decorator lowering assumptions |
| `C/tools/notes/CorePlatformModules.md` | Handwritten public Core declarations and platform implementation contract |
| `L/lib/services/platforms-data-service.ts:7-38` | Platform project-service registry is closed over existing platforms |
| `L/lib/services/project-data-service.ts:579-713` | Runtime package lookup and non-Android/iOS assumptions |
| `L/lib/controllers/prepare-controller.ts:443-534` | Independent prepared-runtime package metadata handling |
| `L/lib/resolvers/livesync-service-resolver.ts:12-26` | Apple/Android LiveSync resolver |
| `L/lib/controllers/debug-controller.ts:293-309` | Platform-specific debugger dispatch |
| `L/lib/services/platform/add-platform-service.ts:107-212` | Runtime framework staging and project creation |
| `L/test/stubs.ts` | SDK-free injection seams plus non-iOS-means-Android test assumptions |

Read the full research notes for additional file pointers and observed conventions.
They are evidence summaries, not instructions that override the current source or maintainer decisions.

### Use observed commands without inventing passes

| Scope | Observed command | Evidence status |
| --- | --- | --- |
| PoC | `./scripts/verify.sh` | Passed earlier on both runtime engines and V8 native UI |
| PoC | `python3 scripts/verify-libadwaita.py` | Passed earlier with native battery and handled failure cases |
| Core | `npx nx run core:build` | Defined by inspected project configuration, not run here |
| Core | `npx nx run core:lint` | Defined, not run here |
| Core | `npx nx run core:test` | Defined, not run here; current config selects iOS-oriented mocks |
| Core mobile automation | `npx nx run apps-automated:test:ios` and `npx nx run apps-automated:test:android` | Defined targets, not run here; require appropriate SDKs/runners |
| CLI | `npm run tsc` | Defined, not run here |
| CLI | `npm run build` | Defined, not run here; writes dist and generates test dependencies/assets |
| CLI | `npm test` | Defined, not run here; builds first and runs compiled-dist Vitest |
| Future runtime | CMake/CTest targets in G01-G07 | Proposed interfaces to implement and register, not currently working upstream commands |

Never execute Core's `npm run setup` or clean scripts in this dirty PoC.
Core's current setup path invokes ignored-file cleanup. CLI's clean path also removes files.
Provision disposable checkouts for installs/builds and inspect the exact commands first.
Do not run formatters with write flags as supposed read-only lint.
CLI tests rely on TypeScript emit for constructor injection; running tests against arbitrary transpilation is not equivalent.
Core's current mocked iOS Vitest run is not GTK execution.

### Follow contribution guidance with current maintainer confirmation

The inspected Core contribution notes require an issue, CLA, conventions, tests, and green Android/iOS checks.
The current PR template recommends suggestion approval before substantial feature work.
The CLI contribution file still refers to master while inspected CI uses main.
Confirm the current submission/release process instead of blindly following stale branch commands.
Do not force-push shared branches or delete user work based on old documentation.

Primary permalinks:

- [Core platform rules](https://github.com/NativeScript/NativeScript/blob/3224f1b437106cc5d1926fde19e1233e42d52786/tools/notes/CorePlatformModules.md).
- [Core contribution notes](https://github.com/NativeScript/NativeScript/blob/3224f1b437106cc5d1926fde19e1233e42d52786/tools/notes/CONTRIBUTING.md).
- [Core PR template](https://github.com/NativeScript/NativeScript/blob/3224f1b437106cc5d1926fde19e1233e42d52786/.github/PULL_REQUEST_TEMPLATE.md).
- [Core view setup](https://github.com/NativeScript/NativeScript/blob/3224f1b437106cc5d1926fde19e1233e42d52786/packages/core/ui/core/view-base/index.ts#L1218-L1246).
- [Core globals](https://github.com/NativeScript/NativeScript/blob/3224f1b437106cc5d1926fde19e1233e42d52786/packages/core/globals/index.ts).
- [CLI platform registry](https://github.com/NativeScript/nativescript-cli/blob/e157c9fb8b3ef9d8e79635e6b5520805b3790b04/lib/services/platforms-data-service.ts).
- [CLI runtime lookup](https://github.com/NativeScript/nativescript-cli/blob/e157c9fb8b3ef9d8e79635e6b5520805b3790b04/lib/services/project-data-service.ts#L579-L713).
- [CLI contribution guidance](https://github.com/NativeScript/nativescript-cli/blob/e157c9fb8b3ef9d8e79635e6b5520805b3790b04/CONTRIBUTING.md).
- [Existing adapter lifecycle](https://github.com/NativeScript/napi-ios/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/napi/common/jsr_common.h).

### Keep scope and STOP conditions enforceable

Only edit the paths assigned to a unit and its accepted test/build files.
A new source repository or engine-provider change requires a named prerequisite, not an implicit scope expansion.
Stop on missing maintainer approval, incompatible SDK/ABI, unsupported required engine operations, repeated unexplained native warnings, or an unresolved mobile regression.
Do not turn unsupported features into no-op success or silently skip a required engine/architecture/display server.
The remaining plan remains unchanged when a bounded recheck only clears one finding.

## Appendix F. Performance and live verification policy

No performance numbers were measured for this roadmap.
The values below are proposed starting budgets to calibrate and ratify in G00, not claims about current speed.
A PR cannot pass with an unmeasured baseline, an unapproved threshold, or unlike scenarios presented as a speedup.

Use a reviewed native/engine reference harness with the same fixture operation and named user-visible end state.
Where NativeScript trunk supports the same path, compare trunk and head directly.
Where it does not, record unsupported trunk and measure the native/SDK reference in both checkouts.
Publish the reference result separately and enforce an absolute budget for the added runtime work and the end state.
Do not report a NativeScript trunk/head ratio for a nonexistent trunk GNOME implementation.

Proposed initial budget discussion:

| Metric | Proposed starting policy, subject to G00 calibration |
| --- | --- |
| First visible GTK frame on the fixed CI runner | At most 1500 ms for the declared minimal app, with engine/library cold/warm states recorded |
| First namespace load | At most 500 ms for the declared namespace/version and test image |
| Scalar/reference bridge call | p95 added-work budget at most 500 microseconds on the fixed fixture workload |
| Owner-context callback dispatch | p95 at most 16 ms under the specified synthetic load, excluding external service time |
| Idle app process CPU | At most 1 percent of one core over a 60-second idle sample; separate compositor/test-driver CPU |
| Native lifetime | Zero unbalanced fixture objects, closures, roots, handles, or ownership transfers |
| Long-lived memory | A ratified per-provider post-GC retained-memory plateau after warm-up; initially discuss at most 5 MiB growth over 10000 fixture cycles |
| Equivalent already-supported paths | Investigate and fail a reproducible p95 regression above 10 percent in two paired batches unless maintainers approve a documented tradeoff |

Record exact thresholds, machine/runner, engine mode, sample unit, warm-up, sample count, and acceptance rules in a versioned budget manifest.
The numbers can change during G00 calibration with evidence. They must not change silently after a failing candidate.
Collect at least 30 baseline/head pairs for latency work, with baseline measured first and subsequent order interleaved.
For memory and idle CPU, record the full duration/work count and native counters, not one noisy end-of-process RSS sample.
Record baseline and head SHAs plus SDK, fixture, build flags, renderer, OS, architecture, and engine version.

Trace what limits a failed number before optimizing.
Separate JS engine startup, GI metadata loading, native library initialization, GLib scheduling, compositor work, and external D-Bus service latency.
Do not claim a faster bridge because fewer bindings were loaded, a different renderer ran, or one engine used a different JIT mode.
No performance optimization is authorized by this planning request.

Use the existing X11 driver only where it actually applies.
For Wayland, validate the chosen native automation path and permissions on the runner before declaring a live lane available.
No browser automation tool proves native GTK input.
No printed success marker alone proves a correct visible window, correct native destruction, or a working debugger.
Save native screenshots and a short interaction video for every review-gated unit.
Keep AT-SPI/accessibility, keyboard focus, text input/IME, scaling, multiple windows, and display-server behavior in later-wave regression coverage.

## Appendix G. Staffing, estimates, and ownership

The PoC's short implementation time is not an estimate for a supported platform.
The remaining work crosses engine embedding, FFI/ABI, GObject GC, desktop lifecycle, tooling, TypeScript declarations, and Core UI semantics.
Use at least one runtime/FFI owner, one Core/tooling owner, a GNOME reviewer, and appropriate engine/mobile reviewers.
Two or three experienced contributors can overlap disjoint later-wave work after the shared contracts settle.

As an unmeasured planning estimate, this is a multi-quarter platform effort, not a few follow-up weekends.
Individual portability PRs can be small. Production GC, arbitrary callbacks, native subclasses, packaging, and Core compatibility are the high-uncertainty work.
Re-estimate after G01/G02 provider conformance, G06 forced-GC evidence, and the first D05 Core app.
Maintainer review/ownership decisions have no guaranteed timeline.

The immediate recommended action is G00, a scoped upstream proposal with the reproducible PoC and honest limitations.
Do not submit the entire PoC as a large Core PR or promise official package names before that discussion.
This planning task stops with the plan. It does not open issues, execute the stack, or schedule agents.

## Appendix H. Plan validation and review status

The structural checker reports `8 PR sections, 0 problems`. Its complete output is in `plans/check-result.txt`.
The dependency graph in `plans/research/dependency-graph.json` contains eight initial contributions and 22 later work packages, with no missing prerequisites or cycles.
The PoC baseline manifest was verified unchanged after writing the plan. Current upstream Core/CLI tests and production runtime experiments were not run by this planning task.

The independent cold reviewer hit a usage limit and returned no report or verdict. This is not an independent PASS.
`plans/reviews/plan-review.md` records the review gap and the author's subsequent consistency checks.
Obtain an independent human or agent review before executing this program.
`plans/decisions.tsv` records the planning decisions and the evidence limits.
These plan checks do not establish implementation correctness, maintainer endorsement, or future merge acceptance.
