# Published NativeScript runtime/tooling contracts

**Evidence snapshot: 2026-10-22 UTC.** This consolidates the earlier registry/source investigation into a durable repository note. Moving tags and repository heads must be rechecked when resuming. It does not claim that current source, historical preview binaries and every engine/plugin are mutually compatible.

## Stable defaults and release identities

| Package | Observed npm `latest` | npm publication UTC | Published repository | Release commit |
| --- | --- | --- | --- | --- |
| `nativescript` | 9.1.2 | 2026-10-01T02:14:14.972Z | `NativeScript/nativescript-cli` | `1b69c327988e76a92daa6f32fd0b3268df5b6546` |
| `@nativescript/core` | 9.1.3 | 2026-10-06T23:28:01.356Z | `NativeScript/NativeScript` | `45b3b99afd89f19e799da84203aa19d673f7b20a` |
| `@nativescript/android` | 9.1.1 | 2026-09-05T18:22:52.665Z | `NativeScript/android` | `60d03e98f215d63f3043cce926197f8044950ad1` |
| `@nativescript/ios` | 9.1.0 | 2026-08-27T18:16:46.243Z | `NativeScript/ios` | `5d4569c197810cdd4c1e02e7c16d42a01a77d5c0` |

Primary registry documents contain dist-tags, publication times and version manifests:

- https://registry.npmjs.org/nativescript
- https://registry.npmjs.org/@nativescript%2fcore
- https://registry.npmjs.org/@nativescript%2fandroid
- https://registry.npmjs.org/@nativescript%2fios

Release cross-checks:

- https://github.com/NativeScript/nativescript-cli/releases/tag/v9.1.2
- https://github.com/NativeScript/NativeScript/releases/tag/9.1.3-core
- https://github.com/NativeScript/android/releases/tag/v9.1.1
- https://github.com/NativeScript/ios/releases/tag/v9.1.0

Both standard runtimes are V8-based. Android's published 9.1.1 manifest reports V8 **14.9.207.39**; the iOS 9.1.0 release notes explicitly upgrade V8 to that version. The iOS standard default is not the old JSC implementation. Android's v9.1.1 release body has a 9.1.0 heading; use the tag and npm manifest for artifact identity.

## What the released CLI selects

The published [CLI 9.1.2 tarball](https://registry.npmjs.org/nativescript/-/nativescript-9.1.2.tgz) was inspected and cross-checked against the shipped source revision:

1. [Constants](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/constants.ts#L28-L32) name `@nativescript/android` and `@nativescript/ios` as the standard runtimes.
2. [Runtime lookup](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/services/project-data-service.ts#L581-L711) honors old `tns-*` metadata, otherwise examines devDependencies using `nsConfig.ios.runtimePackageName || standardName` and the Android equivalent. No installed runtime means configured/default package name with no version.
3. [Platform installation](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/controllers/platform-controller.ts#L146-L184) honors a local framework path or explicit version; otherwise it asks for the latest compatible version of the selected package.
4. [Version resolution](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/package-installation-manager.ts#L40-L64) uses `~<CLI major>.<CLI minor>.0` for a stable CLI: return npm `latest` if it satisfies, otherwise maximum satisfying version, otherwise `latest`. This is a semver heuristic, not a behavioral compatibility test.

**Observed result:** CLI 9.1.2 plus an otherwise unpinned/default app selects Android 9.1.1 and iOS 9.1.0. An older CLI, lockfile, devDependency, explicit platform version, local framework or runtime override can change the result.

The [default template mapping](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/constants.ts#L146-L160) selects `@nativescript/template-hello-world`; TypeScript selects its `-ts` counterpart. Inspected default/blank JS/TS and Angular/Vue/React/Svelte/Solid manifests request Core, not an alternative runtime:

- https://registry.npmjs.org/@nativescript%2ftemplate-hello-world/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-hello-world-ts/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-blank/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-blank-ts/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-hello-world-ng/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-blank-vue/9.1.2
- https://registry.npmjs.org/@nativescript%2ftemplate-blank-react/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-blank-svelte/9.1.1
- https://registry.npmjs.org/@nativescript%2ftemplate-blank-solid/9.1.1

These September 20, 2026 versions depend on `@nativescript/core: ~9.1.0` and do not pin a runtime family. Most identify template source SHA `32490ed5b526461b174d926c924dc4a86098310c`; React's published gitHead is `1350d382fb4b0ed4c6e9685df909518b2688e004`. Do not assume all artifacts share one source revision.

## Core does not mandate either runtime family

Core 9.1.3's [published manifest](https://registry.npmjs.org/@nativescript%2fcore/9.1.3) declares no standard/alternative runtime dependency and no peerDependencies. Its `nativescript.platforms` fields contain historical iOS/Android minimums of 6.0.0—not a guarantee that all current Core features run on every 6.x/alternative runtime.

Its [configuration type](https://github.com/NativeScript/NativeScript/blob/45b3b99afd89f19e799da84203aa19d673f7b20a/packages/core/config/config.interface.ts#L3-L20) explicitly supports optional `runtimePackageName`, giving `@nativescript/ios-hermes` as an example. The [prepare hook](https://github.com/NativeScript/NativeScript/blob/45b3b99afd89f19e799da84203aa19d673f7b20a/packages/core/cli-hooks/before-checkForChanges.mjs) checks old CLI/webpack minimums, not a napi/direct runtime-family requirement.

This is a selectable package contract, **not proof of complete compatibility**. Core 9.1.3 is an ES module package and still requires its NativeScript platform APIs, loader behavior and native support. Absence of a runtime npm dependency does not make it an arbitrary Node.js library.

Historical core channels also remain: `napi=8.9.0-napi.1` (2025-01-22), `napi-es5=8.9.0-napi-es5.0` (2025-01-19), `preview=9.0.0-preview.3` (2025-08-04). Installing `core@napi` is not selecting current stable Core.

## Published alternatives are opt-in and version-specific

| Package family | Observed channels | Relevant dates |
| --- | --- | --- |
| `@nativescript/ios-v8`, `ios-jsc`, `ios-hermes` | `latest=0.0.1`, `preview=9.0.0-preview.2`, `alpha=9.1.0-alpha.0` | latest May 22; preview May 26; alpha August 29, 2026 |
| `@nativescript/ios-quickjs` | `latest=0.0.1`, `preview=9.0.0-preview.3`, `alpha=9.1.0-alpha.0`, `dev=9.1.0-dev.0` | preview August 10; alpha August 29; dev September 23, 2026 |
| `@nativescript/android-v8`, `android-jsc`, `android-hermes`, `android-primjs`, `android-quickjs-ng` | `latest=0.0.1`, `alpha=9.0.0-alpha.5` | latest June 26; alpha October 1, 2026 |
| `@nativescript/android-quickjs`, `android-shermes` | `latest=0.0.1` only | June 26, 2026 |

Exact primary registry URLs:

- https://registry.npmjs.org/@nativescript%2fios-v8
- https://registry.npmjs.org/@nativescript%2fios-jsc
- https://registry.npmjs.org/@nativescript%2fios-hermes
- https://registry.npmjs.org/@nativescript%2fios-quickjs
- https://registry.npmjs.org/@nativescript%2fandroid-v8
- https://registry.npmjs.org/@nativescript%2fandroid-jsc
- https://registry.npmjs.org/@nativescript%2fandroid-hermes
- https://registry.npmjs.org/@nativescript%2fandroid-primjs
- https://registry.npmjs.org/@nativescript%2fandroid-quickjs-ng
- https://registry.npmjs.org/@nativescript%2fandroid-quickjs
- https://registry.npmjs.org/@nativescript%2fandroid-shermes

The inspected version lists contain 0.0.1 as the only non-prerelease semver version. The archives are real, substantial artifacts; a low version is not evidence of an empty placeholder or nonexistence. Conversely, a `latest` tag is not a production-readiness certification.

**Resolver trap:** changing only `runtimePackageName` does not opt into alpha. Stable CLI 9.1.2 cannot satisfy stable `~9.1.0` with `9.1.0-alpha.0` and falls back to the alternative package's `latest=0.0.1`. Select the intended package **and** version/channel explicitly, then test that exact combination.

Old tags still exist on standard package names: Android `napi-v8`, `napi-quickjs`, `napi-hermes`, `napi-shermes`, `napi-primjs` resolve to 8.9.0-napi-*.12 from March 20, 2025; `napi-jsc` is 8.9.0-napi-jsc.11 from February 26. iOS `napi-v8` is 9.0.0-napi-v8.0 from July 22, 2025; `napi-quickjs`/`napi-hermes` are 8.9.0-napi-*.1 from June 30. None is the standard current `latest`.

## Repository mappings are not complete binary provenance

- `NativeScript/napi-ios` redirects to `NativeScript/runtimes`. Inspected main SHA: `5b697b393152f973dd392851fd72dacf03a7a0c9`, commit date 2026-09-12T15:27:34Z.
- Standalone napi-android main: `8a6cae036829728686c45854107121feb55d4fcd`, commit date 2026-07-14T04:45:06Z.
- The iOS 0.0.1 engine manifests identify `napi-ios`, sometimes generic `packages/ios`; newer alpha/dev manifests identify `runtimes` and their engine-specific package directory.
- Android engine 0.0.1 manifests identify `NativeScript/android`; newer alpha manifests identify `NativeScript/runtimes`, `platforms/android`. Standalone napi-android source manifests instead identify `NativeScript/napi-android`, `packages/android-*`.
- At the Apple SHA, source manifests declare `@nativescript/ios` 0.0.1 and engine variants 0.0.2, not the published standard runtime's 9.1.0. Matching a package name in source does not prove that repository built the stable binary.
- `@nativescript/napi-ios` and `@nativescript/napi-android` returned registry 404s; these repository labels are not the published runtime package names.

Source manifests and refs:

- https://api.github.com/repos/NativeScript/napi-ios
- https://api.github.com/repos/NativeScript/runtimes/git/ref/heads/main
- https://api.github.com/repos/NativeScript/napi-android/git/ref/heads/main
- https://github.com/NativeScript/runtimes/tree/5b697b393152f973dd392851fd72dacf03a7a0c9/packages
- https://github.com/NativeScript/napi-android/tree/8a6cae036829728686c45854107121feb55d4fcd/packages

## Current Apple build defaults do not force napi

At that pinned Apple source revision:

- Engine-package build scripts call `build_all_ios.sh --v8/--jsc/--hermes/--quickjs`; they do not force `NS_FFI_BACKEND=napi`.
- [build_all_ios.sh](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/scripts/build_all_ios.sh) forwards flags; `IOS_VARIANT` controls package staging.
- [build_nativescript.sh](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/scripts/build_nativescript.sh) defaults `NS_FFI_BACKEND=auto`, supports explicit direct/napi overrides and passes the backend into CMake.
- Its effective selector and [CMakeLists.txt](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/CMakeLists.txt) select direct for embedded V8/JSC/QuickJS/Hermes and napi for generic/no-engine/addon builds.

These are source defaults. Historical releases, other branches and environment/build overrides may differ. No disassembly or backend verification of every published alternative binary was performed.

## Addon support is a distinct contract

The standard [iOS 9.1.0 release](https://github.com/NativeScript/ios/releases/tag/v9.1.0) includes “Node-API (napi) surface for plugin developers,” [commit 3900e1c](https://github.com/NativeScript/ios/commit/3900e1ca9f6749e55a93375759e2aa242964eb9a), alongside direct V8/Obj-C bridge changes. Addon support therefore does not establish a bridge replacement.

Separate packages also exist: [ios-node-api](https://registry.npmjs.org/@nativescript%2fios-node-api) has `latest=0.4.0` (February 14, 2026), while [objc-node-api](https://registry.npmjs.org/@nativescript%2fobjc-node-api) has `latest=1.0.0-alpha.7` (June 7, 2024). These are not the default app runtime's package/version. Source ios-node-api build scripts target a separate generic/addon integration use case.

## Evidence limits

The original investigation inspected registry metadata, current templates, release identities, shipped CLI/core artifacts and pinned source manifests/build scripts. It did not install/build every alternative, run a Core/plugin compatibility matrix, certify production readiness or establish future migration dates. The repository retains this summary and primary URLs, not all transient HTTP responses or compiled artifacts. See [runtime direction](nativescript-runtime-status.md) for separately sourced announcements and branch/issue context.
