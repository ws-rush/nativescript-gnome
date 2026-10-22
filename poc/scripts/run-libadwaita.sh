#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
if [[ $# -gt 1 ]]; then
    printf 'Usage: %s [v8|jsc]\n' "$0" >&2
    exit 2
fi
case "${1:-v8}" in
    v8) binary="$root/.build/ns-gnome" ;;
    jsc) binary="$root/.build/ns-gnome-jsc" ;;
    *) printf 'Usage: %s [v8|jsc]\n' "$0" >&2; exit 2 ;;
esac
typelibs="$root/.references/battery-deps/sysroot/usr/lib/x86_64-linux-gnu/girepository-1.0"
if [[ -d "$typelibs" ]]; then
    export GI_TYPELIB_PATH="$typelibs${GI_TYPELIB_PATH:+:$GI_TYPELIB_PATH}"
fi
if [[ -z "${DBUS_SYSTEM_BUS_ADDRESS:-}" && ! -S /run/dbus/system_bus_socket && -S /run/host/run/dbus/system_bus_socket ]]; then
    export DBUS_SYSTEM_BUS_ADDRESS=unix:path=/run/host/run/dbus/system_bus_socket
fi
exec "$binary" run "$root/examples/libadwaita.js"
