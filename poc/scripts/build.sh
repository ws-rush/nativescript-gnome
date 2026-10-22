#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$root/scripts/build-engine-probe.sh" "${1:-v8}"
mapfile -d '' -t gi_flags < <(pkg-config --cflags gtk4 gobject-2.0 libffi | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
mapfile -d '' -t gi_libs < <(pkg-config --libs gtk4 gobject-2.0 libffi | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
if pkg-config --atleast-version=2.80 girepository-2.0; then
  mapfile -d '' -t repository_flags < <(pkg-config --cflags girepository-2.0 | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
  mapfile -d '' -t repository_libs < <(pkg-config --libs girepository-2.0 | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
else
  headers="$root/.references/deps/sysroot/usr/include/glib-2.0"
  if [[ ! -f "$headers/girepository/girepository.h" ]]; then
    printf 'Need girepository-2.0 >= 2.80 or local GLib GI headers under %s\n' "$headers" >&2
    exit 1
  fi
  printf 'Warning: using local GLib 2.90.0-1 GI headers with host GI 2.89.4; bridge must use only GI 2.80 APIs.\n' >&2
  repository_flags=(-I"$headers")
  repository_libs=(-l:libgirepository-2.0.so.0)
fi
binary="$root/.build/ns-gnome"
if [[ $engine == jsc ]]; then binary+="-jsc"; fi
snapshot() {
  python3 - "$root" "$build" "$binary" "$1" "${engine_objects[@]}" <<'PY'
import hashlib, json, pathlib, sys
root, build, binary = map(pathlib.Path, sys.argv[1:4])
paths = [root / path for path in ('src/main.cpp', 'src/bridge.cpp', 'src/bridge.h',
         'scripts/build.sh', 'scripts/build-engine-probe.sh',
         'patches/v8-linux.patch', 'patches/jsc-linux.patch')]
paths += list(map(pathlib.Path, sys.argv[5:]))
digest = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
inputs = {str(path.relative_to(root)): digest(path) for path in paths}
baseline = build / 'integrated-inputs.json'
if sys.argv[4] == 'before':
    baseline.write_text(json.dumps(inputs, indent=2) + '\n')
else:
    assert inputs == json.loads(baseline.read_text()), 'Build inputs changed during compilation; rebuild required'
    (build / 'integrated-snapshot.json').write_text(json.dumps(dict(
        inputs=inputs, binary=str(binary.relative_to(root)), binary_sha256=digest(binary)), indent=2) + '\n')
PY
}
snapshot before
"${compiler[@]}" "${cxxflags[@]}" "${gi_flags[@]}" "${repository_flags[@]}" \
  "$root/src/main.cpp" "$root/src/bridge.cpp" "${engine_objects[@]}" \
  "${user_ldflags[@]}" "${engine_libs[@]}" "${gi_libs[@]}" "${repository_libs[@]}" -o "$binary"
snapshot after
printf 'Built %s\n' "$binary"
