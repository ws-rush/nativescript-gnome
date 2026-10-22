#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
engine=${1:-v8}
case "$engine" in v8|jsc) ;; *) printf 'Usage: %s [v8|jsc]\n' "$0" >&2; exit 2 ;; esac
revision=5b697b393152f973dd392851fd72dacf03a7a0c9
upstream="$root/.references/napi-ios"
build="$root/.build/engine-$engine"
sysroot="$root/.references/engine-deps/sysroot"
libdir="$sysroot/usr/lib/x86_64-linux-gnu"
if [[ $(git -C "$upstream" rev-parse HEAD) != "$revision" ]]; then
  printf 'Expected NativeScript napi-ios revision %s\n' "$revision" >&2
  exit 1
fi
git -C "$upstream" diff --exit-code HEAD -- NativeScript/napi >/dev/null
mkdir -p "$build/$engine"
cp -a "$upstream/NativeScript/napi/common" "$build/"
cp -a "$upstream/NativeScript/napi/$engine/"*.h "$upstream/NativeScript/napi/$engine/"*.cpp "$build/$engine/"
patch --quiet --batch -d "$build" -p1 < "$root/patches/$engine-linux.patch"
cp -a "$upstream/packages/ios-$engine/LICENSE" "$build/UPSTREAM-LICENSE"

mapfile -d '' -t compiler < <(python3 -c 'import os,shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(os.environ.get("CXX", "c++")))+b"\0")')
mapfile -d '' -t user_cxxflags < <(python3 -c 'import os,shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(os.environ.get("CXXFLAGS", "-O0 -g"))))')
mapfile -d '' -t user_ldflags < <(python3 -c 'import os,shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(os.environ.get("LDFLAGS", ""))))')
cxxflags=(-std=c++20 -pthread -I"$build/common" -I"$build/$engine" -I"$root/src" "-DNS_GNOME_ADAPTER_REVISION=\"$revision\"")
engine_sources=("$build/$engine/jsr.cpp" "$build/$engine/$engine-api.cpp")
if [[ $engine == v8 ]]; then
  if [[ ! -f "$libdir/libnode.so.137" || ! -f "$sysroot/usr/include/node/v8.h" ]]; then
    printf 'Missing local Debian libnode137 and matching libnode-dev. Extract them under %s\n' "$sysroot" >&2
    exit 1
  fi
  cxxflags+=(-I"$sysroot/usr/include/node" -I"$sysroot/usr/include/nodejs/deps/v8/include" -DNS_GNOME_SCRIPT_ONLY '-DNS_GNOME_ENGINE_NAME="V8"')
  engine_version=$(python3 - "$sysroot/usr/include/node/v8-version.h" <<'PY'
import pathlib, re, sys
header = pathlib.Path(sys.argv[1]).read_text()
print('.'.join(re.search(r'#define V8_' + key + r'\s+(\d+)', header).group(1)
               for key in ('MAJOR_VERSION', 'MINOR_VERSION', 'BUILD_NUMBER', 'PATCH_LEVEL')))
PY
)
  engine_sources+=("$build/v8/SimpleAllocator.cpp")
  engine_libs=(-L"$libdir" "-Wl,--disable-new-dtags" "-Wl,-rpath,$libdir" "-Wl,-rpath-link,$libdir" -l:libnode.so.137 -ldl)
else
  mapfile -d '' -t jsc_cflags < <(pkg-config --cflags javascriptcoregtk-4.1 | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
  mapfile -d '' -t jsc_libs < <(pkg-config --libs javascriptcoregtk-4.1 | python3 -c 'import shlex,sys;sys.stdout.buffer.write(b"\0".join(s.encode() for s in shlex.split(sys.stdin.read())))')
  engine_version=$(pkg-config --modversion javascriptcoregtk-4.1)
  cxxflags+=("${jsc_cflags[@]}" '-DNS_GNOME_ENGINE_NAME="JSC"')
  engine_libs=("${jsc_libs[@]}")
fi
cxxflags+=("-DNS_GNOME_ENGINE_VERSION=\"$engine_version\"" "${user_cxxflags[@]}")
engine_objects=()
for source in "${engine_sources[@]}"; do
  object="$build/$(basename "$source" .cpp).o"
  "${compiler[@]}" "${cxxflags[@]}" -c "$source" -o "$object"
  engine_objects+=("$object")
done
python3 - "$root" "$build" "$revision" <<'PY'
import hashlib, json, pathlib, subprocess, sys, urllib.parse
root, build, revision = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]), sys.argv[3]
packages = []
pool = {'libada-url0-3': 'a/ada-url', 'libcares2': 'c/c-ares',
        'libhdr-histogram6': 'libh/libhdr-histogram', 'libnode-dev': 'n/nodejs',
        'libnode137': 'n/nodejs', 'libsimdjson33': 's/simdjson', 'libsimdutf35': 's/simdutf'}
for package in sorted((root / '.references/engine-deps').glob('*.deb')):
    name, version, architecture = subprocess.check_output(
        ['dpkg-deb', '-f', str(package), 'Package', 'Version', 'Architecture'], text=True
    ).strip().splitlines()
    name = name.removeprefix('Package: ')
    packages.append(dict(file=package.name, package=name,
                         archive_url='https://deb.debian.org/debian/pool/main/' + pool[name] + '/' + urllib.parse.quote(package.name),
                         version=version.removeprefix('Version: '),
                         architecture=architecture.removeprefix('Architecture: '),
                         sha256=hashlib.sha256(package.read_bytes()).hexdigest()))
(build / 'dependencies.json').write_text(json.dumps(dict(
    adapter_revision=revision, acquisition='Debian public packages, locally extracted only',
    packages=packages,
    javascriptcoregtk_version=subprocess.run(
        ['pkg-config', '--modversion', 'javascriptcoregtk-4.1'], text=True,
        capture_output=True).stdout.strip() or None), indent=2) + '\n')
(build / 'bridge-stub.cpp').write_text('''#include "bridge.h"
#include <cstdlib>
namespace {
bool installed = false;
struct VerifyShutdown { ~VerifyShutdown() { if (installed) std::abort(); } } verify_shutdown;
}
napi_status ns_gnome_install(napi_env env) {
  napi_value global, native_script;
  if (installed) std::abort();
  installed = true;
  napi_status status = napi_get_global(env, &global);
  if (status != napi_ok) return status;
  status = napi_create_object(env, &native_script);
  if (status != napi_ok) return status;
  return napi_set_named_property(env, global, "NativeScript", native_script);
}
bool ns_gnome_failed(napi_env) { return false; }
void ns_gnome_run(napi_env) { if (!installed) std::abort(); }
void ns_gnome_shutdown(napi_env) {
  if (!installed) std::abort();
  installed = false;
}
''')
(build / 'probe.js').write_text('''function add(a, b) { return a + b; }
if (add(19, 23) !== 42) throw new Error("function evaluation failed");
if (typeof process !== "undefined" || typeof require !== "undefined")
  throw new Error("unexpected Node environment");
if (!["V8", "JSC"].includes(NativeScript.engine)) throw new Error("engine name");
print("ENGINE_PROBE", NativeScript.engine, add(19, 23), "λ");
print();
''')
(build / 'throw.js').write_text('throw new Error("EXPECTED_ENGINE_ERROR");\n')
(build / 'syntax.js').write_text('function (\n')
(build / 'print-throw.js').write_text('print({toString() { throw new Error("EXPECTED_PRINT_ERROR"); }});\n')
PY
"${compiler[@]}" "${cxxflags[@]}" "$root/src/main.cpp" "$build/bridge-stub.cpp" "${engine_objects[@]}" "${user_ldflags[@]}" "${engine_libs[@]}" -o "$build/probe"
"$build/probe" --version
output=$("$build/probe" run "$build/probe.js")
[[ $output == "ENGINE_PROBE "*" 42 λ" ]]
printf '%s\n' "$output"
for test in throw syntax print-throw; do
  status=0
  "$build/probe" run "$build/$test.js" >"$build/$test.stdout" 2>"$build/$test.stderr" || status=$?
  if [[ $status != 1 ]]; then
    printf 'Expected exit 1 for %s, got %s\n' "$test" "$status" >&2
    exit 1
  fi
done
python3 - "$build" <<'PY'
import pathlib, sys
build = pathlib.Path(sys.argv[1])
for test, expected in [('throw', 'EXPECTED_ENGINE_ERROR'), ('syntax', 'SyntaxError'),
                       ('print-throw', 'EXPECTED_PRINT_ERROR')]:
    diagnostic = (build / (test + '.stderr')).read_text()
    assert 'Uncaught JavaScript exception:' in diagnostic and expected in diagnostic, diagnostic
PY
printf 'ENGINE_PROBE_OK %s\n' "$engine"
