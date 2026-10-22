#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .references
while read -r name url revision; do
    target=".references/$name"
    if [[ ! -d "$target/.git" ]]; then
        git init -q "$target"
        git -C "$target" remote add origin "$url"
        git -C "$target" fetch --depth 1 origin "$revision"
        git -C "$target" checkout -q --detach FETCH_HEAD
    fi
    actual=$(git -C "$target" rev-parse HEAD)
    if [[ "$actual" != "$revision" ]]; then
        printf 'Refusing to modify %s. Expected %s, found %s.\n' "$target" "$revision" "$actual" >&2
        exit 1
    fi
    if [[ -n "$(git -C "$target" status --porcelain)" ]]; then
        printf 'Reference checkout is modified. Inspect %s before proceeding.\n' "$target" >&2
        exit 1
    fi
    printf '%s %s\n' "$name" "$actual"
done < sources.lock
