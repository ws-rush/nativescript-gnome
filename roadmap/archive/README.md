# Historical planning evidence

The detailed proposal and source investigations here were written on **2026-10-22**, before the runnable PoC was committed and before the repository was reorganized.

**Use [the current roadmap](../README.md) to resume.** The detailed proposal is preserved for technical acceptance criteria and provenance, not as an active agent workflow or an approved upstream program.

## Contents

- [Original full proposal](001-upstream-gnome.md): G00–G07 and later runtime/CLI/Core work packages.
- [Source baselines](research/source-baselines.md): exact upstream revisions and original PoC hashes.
- [Runtime readiness](research/runtime-readiness.md), [Core integration](research/core-integration.md), [CLI integration](research/cli-integration.md).
- [Original dependency graph](research/dependency-graph.json): eight initial units and 22 later work packages.
- [Original review status](reviews/plan-review.md): the first independent attempt stopped at a usage limit.
- [Late original-text review](reviews/plan-review-original-rework.md): REWORK for callback-thread safety and optional-hardware acceptance. It covers an earlier 916-line proposal without an immutable fingerprint, not the archived 930-line revision. The [current roadmap](../README.md) retains these constraints; neither report approves execution.
- `decisions.tsv`: historical planning decisions.

## Reading old paths and status statements

The files are intentionally preserved as historical snapshots. Their `plans/` paths now mean `roadmap/archive/`; old root `src/`, `scripts/`, `tests/`, lockfiles, `.references/` and `.build/` belong under `poc/`. Old `docs/verification.md` means [`poc/docs/verification.md`](../../poc/docs/verification.md).

Statements that HEAD was the empty initial commit describe the planning snapshot, not the reorganized repository. Claims of a successful structural checker are historical reports: the external agent playbook/checker is not bundled or required here. Generated check-output text files were removed during cleanup.

The original source manifest is unchanged and still checks the PoC's executable inputs. From the repository root:

```sh
(cd poc && sha256sum -c ../roadmap/archive/research/poc-baseline.sha256)
```

That succeeds only while those inputs remain unchanged. For later changes, retain the old baseline and record fresh test evidence instead of overwriting history.

The graph's `source` field uses the original path. Its `source_sha256` refers to the unchanged archived proposal, not the current concise roadmap. Old dependency order is a planning aid; upstream changes and maintainer decisions can require a revised plan.
