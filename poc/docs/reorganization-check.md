# Reorganization verification — 2026-10-22

The runnable project moved from the repository root into `poc/`. All 23 executable source/build inputs were preserved byte-for-byte. The original manifest is [retained here](../../roadmap/archive/research/poc-baseline.sha256), with SHA-256:

```text
2c03cca94131200dbd97640c103809b9cb54ebfc3d839aba02df6e3889dd49fa
```

Native runtime sources, scripts, tests, adapter patches and dependency locks did not change. Documentation and layout changed; this manifest identifies the executable candidate, not every document or the final Git commit.

## Executed checks

From `poc/`, using the existing pinned reference checkouts/extracted development SDK:

```sh
sha256sum -c ../roadmap/archive/research/poc-baseline.sha256
./scripts/verify.sh
python3 scripts/verify-libadwaita.py
```

All passed after relocation and fresh compilation. Observed engines:

- V8 **13.6.233.17**, NativeScript adapter `5b697b393152f973dd392851fd72dacf03a7a0c9`.
- JSC **2.52.6**, same adapter revision and shared GNOME backend.

Terminal success markers:

```text
NS_GNOME_VERIFY_OK
NS_GNOME_ADW_SMOKE_OK V8
NS_GNOME_BATTERY_BUS_UNAVAILABLE_OK
NS_GNOME_ADW_SMOKE_OK JSC
NS_GNOME_BATTERY_BUS_UNAVAILABLE_OK
NS_GNOME_ADW_UI_OK
NS_GNOME_ADW_VERIFY_OK
```

The main gate rebuilt both engines, exercised native syntax/identity/signals, destruction and constructor-target regressions, callback failure exits, and real XTest mouse input/window closure under Xvfb. The libadwaita gate covered both engines, controlled battery cases, unavailable system bus and native interaction with both buttons. Native UI automation is V8/X11, not JSC mouse automation or Wayland evidence.

Additional checks passed: shell/Python syntax; relative Markdown links; unchanged archived proposal fingerprint; all 30 archived dependency-graph nodes have known prerequisites and no cycles. These structural checks were performed directly, not an independent plan approval or a new runtime code review.

## Evidence locations and limits

Fresh binaries, engine/source receipts, detailed logs and generated screenshots live in ignored `poc/.build/`. No compiled binary, extracted SDK, upstream checkout, SQLite session database or full-desktop screenshot is part of the commit. The cropped example screenshot is retained separately in `docs/screenshots/`.

Old generated scratch/evidence directories and removed session-oriented documents were backed up outside the repository during cleanup. They are not required to build or resume, and are not a portable evidence dependency.

This reused cached dependency acquisitions; a new-machine installer was not validated. Expected Xvfb EGL/DRI3 warnings occurred; the renderer is cairo and native checks use fatal GObject criticals. The original restrictions remain: incomplete ABI, session-long pinning, no production GC/async/module/debugger proof, no Hermes/QuickJS Linux conformance, no arm64/Wayland verification and no NativeScript Core/CLI integration.
