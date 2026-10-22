# NativeScript GNOME

An experimental GNOME/GTK4 runtime using NativeScript's engine adapters: **V8 by default, JavaScriptCore as a second verified engine**, and one shared GObject Introspection backend.

**Status: runnable native-binding PoC, not a supported NativeScript platform.** Ordinary `@nativescript/core` applications and `ns run gnome` do not work yet. This is an independent experiment, not an official NativeScript release.

## Start here when returning

1. **Run what already works:** [PoC build/run guide](poc/README.md).
2. **Check what was actually proved:** [verification and limitations](poc/docs/verification.md).
3. **Resume the platform work:** [GNOME roadmap](roadmap/README.md). Start with the baseline/maintainer-scope gate, not a large Core port.
4. **Refresh your NativeScript assumptions:** [cross-engine status](research/README.md), dated **2026-10-22**. Standard app defaults and alternative engine runtimes are different tracks.

## Repository map

| Folder | Purpose |
| --- | --- |
| [`poc/`](poc/README.md) | C++ host/backend, JS demos, regression tests, Linux adapter patches, pinned dependencies and build scripts |
| [`roadmap/`](roadmap/README.md) | Next steps toward a GNOME runtime, CLI integration and Core support; historical detailed proposal retained separately |
| [`research/`](research/README.md) | Source-backed NativeScript runtime/defaults research and the original GNOME architecture study |

## Current checkpoint

| Demonstrated | Not yet established |
| --- | --- |
| Same direct-native GTK scripts on V8 and JSC | Hermes/QuickJS Linux builds or conformance |
| Native classes, properties, identity, methods and signals | Complete GI ABI coverage, native subclasses or generated types |
| GTK/libadwaita window, click counter and native UPower battery query | Production GC, asynchronous scheduling, modules or debugging |
| Regression checks and native mouse input under Xvfb | Wayland/arm64, portable distributions, CLI/Core app compatibility |

The runtime is a standalone embedder, not a Node application or GJS wrapper. Its V8 build uses `libnode` as an embedding library without creating a Node environment.

## Reproduce the PoC

From the repository root:

```sh
cd poc
./scripts/fetch-references.sh
python3 scripts/fetch-local-deps.py
./scripts/verify.sh
python3 scripts/verify-libadwaita.py
./scripts/run-libadwaita.sh
```

The pinned local SDK targets the original **Debian testing x86_64** development host and still needs compatible host libraries. It is not a portable installer. See the [full prerequisites](poc/README.md#build-and-run) before running.

![NativeScript libadwaita PoC](poc/docs/screenshots/libadwaita.png)

## Keep source and local artifacts separate

- `poc/.references/`: ignored upstream checkouts and extracted SDK archives; acquired from the lockfiles.
- `poc/.build/`: ignored executables, temporary probes, logs and generated screenshots; rebuild after moving the checkout.
- `.deciduous/`: local session state, excluded from Git.
- Historical implementation reviews and decisions are retained in [`poc/docs/`](poc/docs/verification.md). Historical planning material is in [`roadmap/archive/`](roadmap/archive/README.md).

No upstream issue, PR, package ownership or maintainer approval is implied by this repository. Refresh the dated research and confirm the upstream contribution boundary before starting the next stage.
