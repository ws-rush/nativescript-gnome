# NativeScript cross-engine status

**Research snapshot: 2026-10-22 UTC.** Recheck the linked registries, release artifacts and branch heads when resuming; this is not a promise about future defaults.

## What ships by default

| Component | Observed stable npm `latest` |
| --- | --- |
| CLI `nativescript` | 9.1.2 |
| `@nativescript/core` | 9.1.3 |
| `@nativescript/android` | 9.1.1 |
| `@nativescript/ios` | 9.1.0 |

Default templates and released CLI logic select the **standard V8-based Android/iOS runtimes**, unless the app pins or overrides them. Core does not mandate either runtime family as an npm dependency/peer dependency.

## Keep these three concepts separate

1. **Node-API native addons:** the standard runtimes can expose `napi_*` for plugins while their platform bridges still use V8 directly.
2. **A Node-API-based platform bridge:** native binding code uses a shared Node-API interface behind which engines can be replaced. This is the seam used by this GNOME PoC.
3. **Direct multi-engine backends:** the newer Apple runtime effort can select concrete V8/JSC/Hermes/QuickJS backends without routing every call through Node-API.

`NativeScript/napi-ios` now redirects to `NativeScript/runtimes`. That does not mean the standard repositories were renamed or that every branch/package has the same bridge implementation. Consolidation work on `refactor` is not automatically the default branch or a released artifact.

## Alternative-runtime status

- Engine-suffixed iOS/Android runtime packages exist and require opt-in.
- Their separate-package `latest` tags still resolve to **0.0.1**; newer work uses **preview/alpha/dev** channels. Old `napi-*` tags also remain on standard package names.
- `runtimePackageName` changes package identity; specify the intended version/channel too. An unversioned override does not automatically pick the newest alpha.
- Current Apple source builds default to `NS_FFI_BACKEND=auto`: direct for embedded engines, napi for generic/addon builds. This is not binary provenance for every older prerelease.
- Shared architecture, headers or a “drop-in” ambition do **not** establish complete Core/plugin/ABI/workflow compatibility.
- The reviewed evidence does not establish a committed release/date for switching ordinary apps to alternative implementations or retiring the standard runtimes.

## Read the evidence

- [Runtime direction and source/announcement history](nativescript-runtime-status.md): policy statements, repository/branch distinctions, source paths, uncertainties and primary-source links.
- [Published package/tooling contracts](runtime-packaging.md): exact npm tags, dates, release SHAs, template dependencies, CLI selection and version-specific caveats.
- [Original GNOME source study](gnome-source-study.md): how NativeScript, GJS and gtkx informed this PoC. It describes the chosen PoC seam, not every current upstream backend.
- [GNOME implementation roadmap](../roadmap/README.md): what remains before this experiment is a real NativeScript platform.

These are dated observations and proposals—not maintainer endorsement, a complete compatibility matrix or a blanket “future default” prediction.
