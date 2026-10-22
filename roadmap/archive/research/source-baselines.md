# Source baselines for the GNOME port plan

## Local proof of concept

The local repository's current commit is `8db90c4e1b341cd8502f1581057c664a4490f02a`. It is the initial commit and does not contain the working PoC. Treating it as a complete implementation baseline would be incorrect.

`plans/research/poc-baseline.sha256` records the actual source, examples, tests, scripts, patches, and dependency locks used for this plan. Its SHA-256 is `2c03cca94131200dbd97640c103809b9cb54ebfc3d839aba02df6e3889dd49fa`.

The native backend hash is `f5b8c4c4fa7dbf47251a7622f416a9ea72577a534dc990517566b96189ac13ea`. The host hash is `6fa749b099938828cc98afe010bfa6350119e1bff614bdcee1f12641052954cb`.

The earlier session ran `./scripts/verify.sh` and `python3 scripts/verify-libadwaita.py` successfully. The evidence is in `docs/verification.md`, the retained review reports, and the frozen `.build/verified-*` directories. This planning task does not invent a new performance baseline or silently rerun implementation work.

## Upstream sources inspected

| Source | Revision | Source location |
| --- | --- | --- |
| NativeScript Core | `3224f1b437106cc5d1926fde19e1233e42d52786` | `https://github.com/NativeScript/NativeScript` |
| NativeScript CLI | `e157c9fb8b3ef9d8e79635e6b5520805b3790b04` | `https://github.com/NativeScript/nativescript-cli` |
| NativeScript Node-API runtime | `5b697b393152f973dd392851fd72dacf03a7a0c9` | Existing `.references/napi-ios`, pinned by `sources.lock` |
| NativeScript legacy iOS runtime | `20935bd5069c21b6c8af9b896d9db74cf4db647e` | Existing `.references/ios`, pinned by `sources.lock` |
| GJS | `149411d4a294dd98f4268e121962b8c670ca578e` | Existing `.references/gjs`, implementation reference only |
| gtkx | `cab52be1802a3916c7040aa8cccdbe540dba41bc` | Existing `.references/gtkx`, implementation reference only |

Core and CLI were downloaded into disposable `/tmp/ns-gnome-upstream-plan.Qa2Rf9/` checkouts for read-only research. No changes to those sources are authorized. Their durable identities are the repository URLs and revisions, not the temporary filesystem paths.

## Planning limits

No upstream issue, PR, repository placement, npm package name, release commitment, or maintainer endorsement has been obtained. None may be implied by the plan.

There is no `docs/contributing/architecture/primitives.yaml` in this PoC. Use a source-grounded component diagram instead of inventing identifiers from a nonexistent architecture map.

The source investigation is limited to runtime readiness, Core integration, and CLI integration. It is not an exhaustive security, accessibility, performance, platform-API, or legal audit. Existing licensing notices are evidence to preserve, not proof that distribution review is complete.
