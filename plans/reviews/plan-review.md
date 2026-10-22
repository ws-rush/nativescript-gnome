# REWORK

Independent cold plan review using the available parent model family. Alternate-family access was unavailable earlier with HTTP 403. This is not diverse-model consensus.

Reviewed the original 916-line `plans/001-upstream-gnome.md` completely, all four research notes, `docs/runtime-design.md`, and `docs/verification.md`. Throughput checkpoint is n/a for this read-only investigation. Sequence work into verifiable units shaped the prerequisite and acceptance checks below.

## Blocking findings

1. **G07 leaves a safety-critical callback policy to the executor.** G07 Build and live lane 8 require synchronous-return callbacks without deadlock, but do not distinguish owner-thread invocation from a foreign thread whose caller may hold a lock needed by the owner. Appendix B says to define that policy, without making the decision a prerequisite. The PoC currently rejects foreign-thread entry in `src/bridge.cpp:467-473`. Replacing that rejection with blocking owner-context dispatch can deadlock, even though ordinary callback tests pass. Minimal correction is to specify owner-thread inline delivery and an explicit unsupported policy for foreign-thread synchronous callbacks in the first tranche. Any blocking rendezvous needs a separately reviewed lock/reentrancy contract and a native fixture where the owner waits on the emitter. Keep no-return asynchronous delivery separate.

2. **G00 has contradictory hardware acceptance.** The global verdict rule requires all ten scenarios and treats missing hardware as a gap, while G00 lane 6 says to read the battery only if available and record its absence. This leaves an ordinary batteryless CI runner unable to distinguish a valid unavailable-service result from a blocking missing test. Optional UPower hardware should not prevent proposing the runtime. Minimal correction is to define lane 6's passing unavailable-hardware outcome explicitly, retain mandatory isolated service fixtures, and separately require real battery evidence only for a claimed hardware integration tier. Do not silently mark an unexecuted hardware read PASS.

## Assessment

The roadmap can reasonably support an upstream scope discussion after these bounded corrections. It does not establish acceptance or implementation readiness for every later package.

The runtime/Core/CLI distinction is sound. G00 requires sponsorship, ownership, repository and support decisions. Separate repository stacks use immutable dependency revisions rather than impossible cross-repository Git ancestry. Later-wave rows require successor plans, rather than claiming one final compatibility PR.

The bootstrap warning is accurate. Inspected Core `packages/core/index.ts` imports globals, whose eager dependencies include crypto. `packages/core/wgc/crypto/index.ts:20-41` returns the caller's unchanged buffer when both mobile flags are false. D03 requires native behavior or explicit failure, D05 limits supported imports, and D09 closes the root barrel. Existing mobile regressions are explicit gates.

Engine support and full native access are honestly conditional. G02 addresses JSC scope/root gaps, G06 removes the run-long scope and session pinning, and G07 addresses job pumping. Inspected adapter `jsc/jsr.cpp:64-66` is a no-op job pump, unlike V8. These are future obligations, not completed evidence. Performance budgets are labeled calibration proposals, not measurements. No additional numerical blocker was established.

## Limitations and candidate drift

During the pause, the requested plan disappeared and a 930-line revision appeared at `roadmap/archive/001-upstream-gnome.md`. PoC sources moved under `poc/`, and the pinned temporary Core/CLI checkouts disappeared. This verdict covers the original text, not that later revision. No immutable hash of the original was captured. Parent must reconcile findings against its current candidate.

Critical Core and adapter premises were source-checked. CLI conclusions remain bounded by the pinned research notes. Historical execution evidence was read, not independently reproduced. No builds, tests, installations, git writes, public actions, nested agents, or source edits were performed.
