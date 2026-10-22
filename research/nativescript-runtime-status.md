# NativeScript runtime direction: standard runtimes and the Node-API projects

Research date: **2026-10-22 UTC**. This is a public-source research snapshot, not an upstream roadmap commitment.

## Executive answer

The best-supported description of NativeScript's current public direction is **parallel development with partial convergence of capabilities**:

- Keep shipping and improving the standard V8-based iOS and Android runtimes.
- Continue the alternative/multi-engine runtime effort, now centered on `NativeScript/runtimes` (the former `napi-ios` repository).
- Give native plugins a Node-API interface in the standard runtimes too.
- Allow applications to explicitly select alternative runtime packages.

The reviewed public evidence does **not** establish an approved release/date for replacing the standard implementations, a deprecation schedule for them, or a decision that the alternative implementations are unnecessary. That is a bounded search result, not proof that no such decision exists privately or in an unlocated public source.

The strongest current project-policy source is the TSC's [NativeScript 9.1 announcement, 2026-08-27](https://blog.nativescript.org/nativescript-9-1-announcement/). After describing the standard runtimes' V8 upgrade and new Node-API addon interface, its future-work section explicitly includes:

> continued cross-engine work now that `runtimePackageName` lets a project pin an alternate runtime.

That is inconsistent with presenting the alternative effort as canceled because standard runtimes now expose Node-API. It is also not a promise that both implementations will be supported forever.

## 1. Three concepts that must not be collapsed

### A. Node-API support for native plugins

A runtime exposes the `napi_*` C interface so native addons can manipulate JavaScript values and call JavaScript. Its own platform bridge can still use V8 directly.

This is what the standard runtimes added in 9.1. The merged [iOS PR #437](https://github.com/NativeScript/ios/pull/437), by Eduardo Speroni, describes it as:

> Exposes a standard Node-API (`napi_*`) surface to plugin authors, alongside the existing JSI facade

and:

> plugins can be written against the Node-API C ABI instead of raw V8.

It merged into `main` on 2026-08-12. [Android PR #2004](https://github.com/NativeScript/android/pull/2004) ports that surface and merged into `main` on 2026-08-14. These are plugin-interface additions, not announcements of platform-bridge replacement.

### B. A platform bridge implemented against Node-API

The implementation exposing Java or Objective-C APIs itself uses Node-API, instead of one engine's C++ interface. That permits multiple engine adapters behind the bridge.

This was the architecture described by the 2025 Android rewrite announcement. It is a different change from simply exposing an addon interface.

### C. A multi-engine runtime using direct engine adapters

Engine choice does not require every platform call to cross Node-API. A shared native-binding implementation can also use concrete V8/JSI/JSC/QuickJS adapters. The newer runtime effort now includes this approach as well.

The underlying goal—engine choice and interoperability—is broader than one interface technology. “The future is multi-engine” and “every future bridge call must use Node-API” are not equivalent statements.

Node-API itself is not Node.js. The [official Node-API documentation](https://nodejs.org/api/n-api.html#node-api) describes an engine-independent interface for addons. Its ABI guarantee does not extend to arbitrary direct V8/libuv APIs or external libraries. It also does not imply that a desktop native binary is portable unchanged to Android or iOS.

## 2. What the project has actually said over time

### 2023–2024: embeddability and cross-ecosystem access

In the [Hermes Node-API discussion #1074](https://github.com/facebook/hermes/discussions/1074), Jamie Birch explains the NativeScript TSC's original goal:

> We (the NativeScript TSC) would like to bring NativeScript's ability to access native APIs to other JS engines/runtimes.

> To make NativeScript embeddable into other JS engines/runtimes, we've been rewriting it using Node-API.

The concrete use case is making native SDK access available inside Hermes/React Native, not merely replacing the engine inside conventional NativeScript apps.

The official [macOS Node-API preview, 2024-08-26](https://blog.nativescript.org/macos-node-api-preview/), by Diljit Singh with the TSC, describes “another iteration” that can run on JavaScript engines implementing Node-API and plug into Node, Deno, Hermes and QuickJS.

Birch's [React Summit US 2024 speaker slides](https://speakerdeck.com/shirakaba/react-native-meet-node-dot-js-native-addons) and [conference transcript](https://gitnation.com/contents/react-native-meet-nodejs-native-addons) corroborate the interoperability goal. The [official NativeScript social account's post, verified through the public Bluesky API](https://public.api.bsky.app/xrpc/app.bsky.feed.getPostThread?uri=at%3A%2F%2Fnativescript.bsky.social%2Fapp.bsky.feed.post%2F3lcgairxonc23&depth=0) also described bringing NativeScript to Hermes with an engine-agnostic Node-API. These are aspirations and implementation directions, not default-runtime deprecation policies.

### 2025-02-27: Android rewrite and a drop-in-replacement ambition

The official [Node-API engine previews announcement](https://blog.nativescript.org/nativescript-8-9-node-api-previews/), by TSC member Ammar Ahmed, says:

> These concerns have confirmed it just makes sense to evolve beyond a single-engine architecture.

> we've successfully rewritten the NativeScript Android runtime using Node-API

It presents the result as a compatible “drop-in replacement,” while also saying:

> We don't recommened shipping apps to production with the new runtimes just yet.

The typo is in the original. The post explicitly calls it an early preview and provides opt-in `napi-*` npm tags.

**What this establishes:** genuine ambition for a compatible newer implementation and engine choice. **What it does not establish:** an approved version/date when standard apps would switch by default. Its compatibility assertions were announcement claims, not independently revalidated here.

The statement “V8 is not going anywhere” in that post concerns the **engine**; it is not a promise that a particular V8-specific implementation will exist forever.

### 2025 roadmap issues: readiness and common infrastructure

The [N-API Android Runtime Roadmap #18](https://github.com/NativeScript/napi-android/issues/18), created 2025-03-14, describes things needed “before we release Node-API Runtimes for general usage.” It is a useful historical readiness checklist, not a reliable substitute for current release evidence: open checkboxes can become stale.

[Share code with Android runtime #7](https://github.com/NativeScript/runtimes/issues/7), created 2025-03-27, argues that a shared codebase makes more platforms easier. The iOS roadmap issue [#10](https://github.com/NativeScript/runtimes/issues/10) is closed but provides no substantive body/comment decision in the inspected response; its title and closed state do not establish a migration policy.

### 2025-11-18: TSC explicitly continues Node-API investment

The official [9.0 announcement](https://blog.nativescript.org/nativescript-9-announcement/) lists:

> Further Node-API engine work and cross-ecosystem interop.

as future TSC investment. It does not announce a replacement date.

### 2026: the implementation direction becomes more nuanced

The repository previously named `NativeScript/napi-ios` now resolves to **[`NativeScript/runtimes`](https://github.com/NativeScript/runtimes)**. This is a rename/consolidation of that effort, not a rename of the standard `NativeScript/ios` or `NativeScript/android` repositories.

**`NativeScript/runtime-node-api` is a separate older repository, not another alias.** Its [current pinned README](https://github.com/NativeScript/runtime-node-api/blob/fc424458428f949171288e3c04ffae200bbb713a/README.md) describes an embeddable Node-API/libffi runtime. Its last inspected `main` commit is from 2025-07-23; it is not archived, and its visible README/issues do not establish a formal retirement policy. It should not be conflated with the renamed `napi-ios` repository.

For Apple, [PR #33](https://github.com/NativeScript/runtimes/pull/33) merged into **`main` on 2026-05-26** and explicitly added engine-direct native dispatch while retaining generic Node-API paths. Thus direct-engine work is not merely an unmerged future proposal.

Several important merged changes target its **`refactor` branch, not `main`**:

- [PR #44](https://github.com/NativeScript/runtimes/pull/44), merged 2026-07-01, imports `napi-android` history under `platforms/android/`. Its rationale is a monorepo hosting iOS/macOS/Android, with room for future Linux/Windows work.
- [PR #73](https://github.com/NativeScript/runtimes/pull/73), merged 2026-08-25, says the Node-API backend remains the ownership/lifecycle reference while concrete direct-engine marshalling is preserved for faster call paths.
- [PR #67](https://github.com/NativeScript/runtimes/pull/67), merged 2026-09-24, says Apple and Android share a backend per engine rather than parallel platform-specific copies.

These are concrete engineering decisions inside the newer effort. They do not mean the standard app defaults changed, or that all consolidation is on default `main`.

An [open Android direct-layer PR #69](https://github.com/NativeScript/runtimes/pull/69), targeting `refactor`, proposes keeping Node-API and direct-engine binding layers for comparison. It says Node-API remains its default. **That default statement is scoped to the proposed alternative Android implementation**, not ordinary NativeScript apps or the current iOS backend.

There is also a direct maintainer course correction for embedding: in an [August 19, 2026 comment](https://github.com/facebook/hermes/discussions/1074#discussioncomment-18072620), Jamie Birch says the React Native package was ported from Node-API to JSI because of Node-API blockers. This concerns the React Native integration; it does not say all Node-API work is canceled.

### 2026-08-27: the latest major TSC statement supports both tracks

The [9.1 announcement](https://blog.nativescript.org/nativescript-9-1-announcement/) describes standard-runtime V8 modernization, a real event loop, module-system/debugging improvements, and a Node-API C ABI for addons. It **also** explicitly continues cross-engine work and adds alternate-runtime selection.

The [OpenJS Foundation summary](https://openjsf.org/blog/nativescript-9-1) corroborates the V8 upgrade and identifies Node-API as the stable C interface for native addons. It does not announce an engine-independent platform-bridge replacement.

The newer effort still has compatibility work underway: [open PR #74](https://github.com/NativeScript/runtimes/pull/74), created 2026-09-07 and targeting `android-react-native`, addresses booting Vite-bundled applications and documents an HMR limitation in its candidate. This is not a blanket assertion about every branch or published binary, but it is contrary to assuming all workflow parity is already complete.

There is also a concrete October boundary decision connecting the repositories: on 2026-10-13 Nathan Walker closed standard-runtime JSI PRs [iOS #510](https://github.com/NativeScript/ios/pull/510#issuecomment-6149788217) and [Android #2073](https://github.com/NativeScript/android/pull/2073#issuecomment-6149796149) without merging, explicitly moving that work to optional external packages in [runtimes PR #76](https://github.com/NativeScript/runtimes/pull/76). The latter is still open against `main`. This shows shared repository/package-boundary work, not a completed rollout or a default-runtime replacement decision.

## 3. What applications actually get today

Registry and released-tooling inspection independently supports the policy reading.

| Package | Observed npm `latest` | Published repository mapping |
| --- | --- | --- |
| `nativescript` CLI | 9.1.2 | `NativeScript/nativescript-cli` |
| `@nativescript/core` | 9.1.3 | `NativeScript/NativeScript` |
| `@nativescript/android` | 9.1.1 | `NativeScript/android` |
| `@nativescript/ios` | 9.1.0 | `NativeScript/ios` |

Sources: npm registry manifests for [CLI 9.1.2](https://registry.npmjs.org/nativescript/9.1.2), [Core 9.1.3](https://registry.npmjs.org/@nativescript%2fcore/9.1.3), [Android 9.1.1](https://registry.npmjs.org/@nativescript%2fandroid/9.1.1), and [iOS 9.1.0](https://registry.npmjs.org/@nativescript%2fios/9.1.0). These are as-observed tags; dist-tags can change.

The released CLI's [constants](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/constants.ts#L28-L32), [runtime selection](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/services/project-data-service.ts#L581-L711), and [version resolver](https://github.com/NativeScript/nativescript-cli/blob/1b69c327988e76a92daa6f32fd0b3268df5b6546/lib/package-installation-manager.ts#L40-L64) select the standard package names unless overridden. With no existing pin, lockfile, custom framework or configuration override, current stable CLI 9.1.2 selects the standard 9.1.x runtimes above.

The inspected default and blank templates, including Angular/Vue/React/Svelte/Solid variants, request Core but do not automatically select an engine-suffixed alternative. Core itself does not declare either runtime family as an npm dependency/peer dependency. Its [configuration interface](https://github.com/NativeScript/NativeScript/blob/45b3b99afd89f19e799da84203aa19d673f7b20a/packages/core/config/config.interface.ts#L3-L20) explicitly allows custom runtime package names, including `@nativescript/ios-hermes`.

This establishes a selectable contract, **not universal compatibility** between every Core release, plugin and alternative engine.

Alternatives are genuinely published but opt-in. For example, [iOS Hermes](https://registry.npmjs.org/@nativescript%2fios-hermes) has a `9.1.0-alpha.0` channel, and [Android V8](https://registry.npmjs.org/@nativescript%2fandroid-v8) has `9.0.0-alpha.5`. Their separate-package `latest` tags still point to 0.0.1, while newer work uses preview/alpha/dev channels. Historical `napi-*` tags on standard package names also remain available but are not current stable `latest`.

**Caution:** package names and repository fields alone are imperfect historical provenance. Old alternative versions sometimes carry the standard repository URL. Current source manifests, prerelease manifests and stable published artifacts are not interchangeable evidence. An unversioned `runtimePackageName` override also does not automatically select a newer alpha channel.

## 4. What the current code establishes

### Standard bridge: still V8-specific

The inspected standard iOS bridge still handles native globals with V8-specific callbacks and constructs V8 `FunctionTemplate` objects: [`MetadataBuilder`](https://github.com/NativeScript/ios/blob/20935bd5069c21b6c8af9b896d9db74cf4db647e/NativeScript/runtime/MetadataBuilder.mm#L95-L98). Its added [`NapiEnv`](https://github.com/NativeScript/ios/blob/20935bd5069c21b6c8af9b896d9db74cf4db647e/NativeScript/napi/NapiEnv.mm#L15-L22) is initialized from a V8 context.

Standard Android's [`ArgConverter`](https://github.com/NativeScript/android/blob/bdda73309de4d50d75b03ce995d15d1f0d1c3d56/test-app/runtime/src/main/cpp/ArgConverter.cpp#L92-L95) likewise works directly with V8 and JNI values. In contrast, the standalone alternative Android [`ArgConverter`](https://github.com/NativeScript/napi-android/blob/8a6cae036829728686c45854107121feb55d4fcd/test-app/runtime/src/main/cpp/runtime/conversion/ArgConverter.cpp#L15-L28) uses `napi_value` and Node-API operations inside the bridge.

The standard iOS [addon documentation](https://github.com/NativeScript/ios/blob/20935bd5069c21b6c8af9b896d9db74cf4db647e/docs/node-api.md) also documents host differences and limitations. At this revision iOS addons are linked into the application and registered rather than dynamically loaded as `.node` files. No general “all Node addons now work unchanged” claim follows.

### Newer Apple effort: pure Node-API and direct backends

On `runtimes/main`, [`NS_FFI_BACKEND=auto|napi|direct`](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/CMakeLists.txt#L21-L29) defaults automatically to:

- `napi` for generic/addon or no-embedded-engine builds;
- `direct` for embedded V8, Hermes, JavaScriptCore and QuickJS.

See the [selection logic](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/CMakeLists.txt#L145-L170). The [build script](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/scripts/build_nativescript.sh#L16-L18) defaults to `auto`; package build scripts do not force `napi`. These are source/build defaults, not binary inspection of every published alpha/preview.

The pure Node-API [class bridge](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/ffi/napi/Class.mm#L743-L750) remains present. The [boundary guard](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/scripts/check_ffi_boundaries.sh) explicitly separates it from direct engine code. The [JSI README](https://github.com/NativeScript/runtimes/blob/5b697b393152f973dd392851fd72dacf03a7a0c9/NativeScript/ffi/hermes/jsi/README.md) says the shared implementation can support NativeScript Hermes and React Native without going through Node-API, while retaining stated parity limitations.

Thus the previous explanation “the new runtime always talks through Node-API” was too simple for the current Apple implementation. The newer effort has not merely turned into a wrapper around the old standard runtime; it has developed additional backend choices.

## 5. Contrary evidence and uncertainty

The strongest default-migration wording found is in Nathan Walker's [open runtime-improvements RFC PR #52](https://github.com/NativeScript/rfcs/pull/52), created 2026-02-28: its proposed phases include “Default for new apps.” However:

- The RFC is **open and unmerged**, not an accepted release commitment.
- It proposes codegen/ownership/observability work, not an explicit `napi-ios`/`napi-android` replacement decision.
- Engine constraints remain an open question in the proposal.

It must not be silently treated as an approved schedule for a different runtime family.

The public [governance document](https://github.com/NativeScript/management/blob/master/nativescript-governance.md) assigns technical direction to the TSC. The inspected management/governance material and organization/RFC searches did not yield a formal resolution naming a default-switch release or retiring the standard repositories. Governance documentation itself is old and public indexing is incomplete, so this is only a bounded negative finding.

### Confidence

| Question | Conclusion | Confidence |
| --- | --- | --- |
| Which family is the ordinary stable default? | Standard `ios`/`android`. | High: registry + released CLI evidence. |
| Are standard runtimes receiving Node-API benefits? | Yes, particularly a native-addon interface. | High: merged PRs + releases + source. |
| Have they acquired the complete alternative multi-engine bridge architecture? | Not in the inspected implementations. | High: direct source evidence. |
| Has the newer effort been declared unnecessary/canceled? | Not in the reviewed public sources; latest TSC roadmap continues cross-engine work. | High for the positive roadmap statement; bounded negative finding. |
| Is replacement of standard runtimes officially scheduled? | No approved schedule located. | Moderate: public-source search cannot prove universal absence. |
| Will both families live forever? | Unknown. | No reliable prediction possible. |

## 6. Snapshot, methodology and limits

Inspected default-branch revisions:

| Repository | Revision | Head commit timestamp (UTC) |
| --- | --- | --- |
| `NativeScript/ios` | `20935bd5069c21b6c8af9b896d9db74cf4db647e` | 2026-10-13 03:34:07 |
| `NativeScript/android` | `bdda73309de4d50d75b03ce995d15d1f0d1c3d56` | 2026-10-12 21:20:03 |
| `NativeScript/runtimes` (former `napi-ios`) | `5b697b393152f973dd392851fd72dacf03a7a0c9` | 2026-09-12 15:27:34 |
| `NativeScript/napi-android` | `8a6cae036829728686c45854107121feb55d4fcd` | 2026-07-14 04:45:06 |
| `NativeScript/runtime-node-api` (separate older project) | `fc424458428f949171288e3c04ffae200bbb713a` | 2025-07-23 04:44:50 |

Commit recency is evidence of activity, not support policy. A repository's `pushed_at` may reflect a non-default branch. A PR's “merged” status does not mean merged into `main`; base branches are retained above. PR bodies may be edited after their creation date and author-supplied test results were not independently rerun.

Coverage includes official NativeScript/OpenJS announcements, public governance/RFCs, roadmap issues, relevant PR bodies and states, maintainer statements in Hermes discussions, public speaker slides/transcript and official social posts, npm registry manifests/dist-tags, published CLI/Core/template artifacts, released-tooling source, repository redirects/branches, and current bridge/build source. Key findings were checked against owning primary sources rather than search-engine-generated summaries. The final report's source-link check covered 50 distinct targets: 49 returned HTTP 200 to HEAD requests; the remaining Bluesky browser URL was replaced with its public API endpoint and its author, timestamp and full post were verified by GET. Link reachability is not a substitute for assessing what a source actually establishes.

Limits: no private Discord/internal meetings, no claim to search literally every public post, incomplete search/social indexing, no complete conference-video viewing, no new application builds, no independent benchmark/compatibility validation or disassembly of alternative runtime binaries. Current source and published prerelease binaries can differ. Therefore this report distinguishes stated intent, merged branch work, open proposals, and actual stable defaults instead of treating them as one roadmap.
