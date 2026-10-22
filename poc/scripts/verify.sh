#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .build/test-home .build/test-cache .build/test-config .build/test-data
export HOME="$PWD/.build/test-home"
export XDG_CACHE_HOME="$PWD/.build/test-cache"
export XDG_CONFIG_HOME="$PWD/.build/test-config"
export XDG_DATA_HOME="$PWD/.build/test-data"
export GDK_BACKEND=x11 GSK_RENDERER=cairo GTK_A11Y=none G_DEBUG=fatal-criticals

./scripts/fetch-references.sh > .build/references.log
./scripts/build.sh > .build/build-v8.log 2>&1
./scripts/build.sh jsc > .build/build-jsc.log 2>&1

if rg -n 'v8::|JavaScriptCore|JSObject|JSValue|#include [<"](node|uv)' src/bridge.cpp; then
    printf 'The GNOME backend depends on a specific engine.\n' >&2
    exit 1
fi

if rg -n 'gi\.require|importNamespace|NativeScript\.run|Gtk\.init' examples/demo.js; then
    printf 'The demo requires app-side binding or event-loop setup.\n' >&2
    exit 1
fi

for engine in v8 jsc; do
    binary=.build/ns-gnome
    if [[ "$engine" == jsc ]]; then
        binary=.build/ns-gnome-jsc
    fi
    "$binary" --version > ".build/version-$engine.log"
    if [[ "$engine" == v8 ]]; then
        grep -qi 'v8' ".build/version-$engine.log"
    else
        grep -Eqi 'jsc|javascriptcore' ".build/version-$engine.log"
    fi
    timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
        dbus-run-session -- "$binary" run examples/smoke.js \
        > ".build/smoke-$engine.log" 2>&1
    grep -q '^NS_GNOME_SMOKE_OK$' ".build/smoke-$engine.log"
    timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
        dbus-run-session -- "$binary" run tests/native-syntax.js \
        > ".build/native-syntax-$engine.log" 2>&1
    grep -q '^NS_GNOME_NATIVE_SYNTAX_OK$' ".build/native-syntax-$engine.log"
    timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
        dbus-run-session -- "$binary" run tests/window-destroy.js \
        > ".build/window-destroy-$engine.log" 2>&1
    grep -q '^NS_GNOME_WINDOW_DESTROY_OK$' ".build/window-destroy-$engine.log"
    timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
        dbus-run-session -- "$binary" run tests/jsc-new-target.js \
        > ".build/new-target-$engine.log" 2>&1
    grep -q '^JSC_NEW_TARGET_OK$' ".build/new-target-$engine.log"
    for test in callback-error callback-return-error; do
        status=0
        timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
            dbus-run-session -- "$binary" run "tests/$test.js" \
            > ".build/$test-$engine.log" 2>&1 || status=$?
        if [[ "$status" != 1 ]]; then
            printf 'Expected callback failure exit 1 for %s on %s, got %s.\n' "$test" "$engine" "$status" >&2
            exit 1
        fi
    done
    grep -q 'NS_GNOME_EXPECTED_CALLBACK_FAILURE' ".build/callback-error-$engine.log"
    grep -q 'Boolean signal callback must return a boolean' ".build/callback-return-error-$engine.log"
done

timeout 30s xvfb-run -a -s '-screen 0 640x480x24' \
    dbus-run-session -- python3 scripts/drive-demo.py > .build/ui.log 2>&1
grep -q '^NS_GNOME_UI_OK$' .build/ui.log

{
    find src examples tests scripts patches -type f ! -path '*/__pycache__/*' -print0
    printf '%s\0' sources.lock dependencies.lock.json
} | sort -z | xargs -0 sha256sum > .build/candidate.sha256
printf 'NS_GNOME_VERIFY_OK\n'
