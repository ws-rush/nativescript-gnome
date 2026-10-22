#!/usr/bin/env python3
import os
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parent.parent
build = root / ".build"
build.mkdir(exist_ok=True)
environment = os.environ.copy()
environment.update(GDK_BACKEND="x11", GSK_RENDERER="cairo", GTK_A11Y="none",
                   G_DEBUG="fatal-criticals")
typelibs = root / ".references/battery-deps/sysroot/usr/lib/x86_64-linux-gnu/girepository-1.0"
if typelibs.is_dir():
    environment["GI_TYPELIB_PATH"] = str(typelibs) + (
        os.pathsep + environment["GI_TYPELIB_PATH"] if environment.get("GI_TYPELIB_PATH") else "")
if (not environment.get("DBUS_SYSTEM_BUS_ADDRESS")
        and not Path("/run/dbus/system_bus_socket").is_socket()
        and Path("/run/host/run/dbus/system_bus_socket").is_socket()):
    environment["DBUS_SYSTEM_BUS_ADDRESS"] = "unix:path=/run/host/run/dbus/system_bus_socket"
for variable, directory in {
    "HOME": "home", "XDG_CONFIG_HOME": "config", "XDG_CACHE_HOME": "cache",
    "XDG_DATA_HOME": "data",
}.items():
    target = build / "libadwaita-test" / directory
    target.mkdir(parents=True, exist_ok=True)
    environment[variable] = str(target)

checks = """
function assert(value, message) {
    if (!value) throw new Error(message);
}
assert(window instanceof Adw.Window && window instanceof Gtk.Window, 'native window inheritance');
assert(window.content === toolbar, 'Adw.Window content preserves native identity');
assert(toolbar.content === page && page.child === actions, 'native widget hierarchy');
assert(actions.getChildAt(0, 0) === button && actions.getChildAt(1, 0) === batteryButton, 'both native buttons');
assert(actions.getChildAt(0, 1) === batteryStatus, 'separate battery status label');
assert(header.titleWidget.title === 'NativeScript', 'native header title');
assert(button.hasCssClass('suggested-action') && button.hasCssClass('pill'), 'native button styling');
NativeScript.emit(button, 'clicked');
assert(clicks === 1 && page.description === 'Button clicked 1 time.', 'first click updates the page');
NativeScript.emit(button, 'clicked');
assert(clicks === 2 && page.description === 'Button clicked 2 times.', 'second click updates the count');
assert(button.label === 'Click again', 'click updates the native button label');
assert(batteryStatus.label === 'Battery not checked yet.', 'battery check is lazy');
NativeScript.emit(batteryButton, 'clicked');
assert(batteryStatus.label !== 'Battery not checked yet.', 'native battery query completes');
if (power && power.device && power.device.isPresent) {
    const expected = `Battery: ${Math.round(power.device.percentage)}% · ${power.client.onBattery ? 'On battery power' : 'Plugged in'}`;
    assert(batteryStatus.label === expected, 'live native battery result');
    print('NS_GNOME_BATTERY_LIVE', NativeScript.engine, batteryStatus.label);
} else {
    assert(['No system battery detected.', 'Battery information unavailable.'].includes(batteryStatus.label), 'honest unavailable result');
    print('NS_GNOME_BATTERY_LIVE_UNAVAILABLE', NativeScript.engine);
}
const nativePower = Object.getOwnPropertyDescriptor(globalThis, 'UPowerGlib');
const cases = [
    [{isPresent: true, percentage: 72.4}, true, 'Battery: 72% · On battery power'],
    [{isPresent: true, percentage: 100}, false, 'Battery: 100% · Plugged in'],
    [{isPresent: false, percentage: 0}, false, 'No system battery detected.'],
    [null, false, 'No system battery detected.'],
    [{isPresent: true, percentage: NaN}, true, 'Battery information unavailable.'],
    [{isPresent: true, percentage: -1}, true, 'Battery information unavailable.'],
    [{isPresent: true, percentage: 101}, true, 'Battery information unavailable.'],
];
for (const [device, onBattery, expected] of cases) {
    let constructions = 0;
    Object.defineProperty(globalThis, 'UPowerGlib', {configurable: true, value: {
        Client: class {
            constructor() { constructions++; }
            getDisplayDevice() { return device; }
            get onBattery() { return onBattery; }
        },
    }});
    power = null;
    NativeScript.emit(batteryButton, 'clicked');
    assert(batteryStatus.label === expected, 'controlled battery result');
    NativeScript.emit(batteryButton, 'clicked');
    assert(constructions === 1, 'repeated clicks reuse the native client');
}
let failInitialization = true;
Object.defineProperty(globalThis, 'UPowerGlib', {configurable: true, value: {
    Client: class {
        constructor() { if (failInitialization) throw new Error('Service unavailable'); }
        getDisplayDevice() { return {isPresent: true, percentage: 50}; }
        get onBattery() { return false; }
    },
}});
power = null;
NativeScript.emit(batteryButton, 'clicked');
assert(power === null && batteryStatus.label === 'Battery information unavailable.', 'service failure is handled');
failInitialization = false;
NativeScript.emit(batteryButton, 'clicked');
assert(batteryStatus.label === 'Battery: 50% · Plugged in', 'initialization retries after failure');
Object.defineProperty(globalThis, 'UPowerGlib', {configurable: true, value: undefined});
power = null;
NativeScript.emit(batteryButton, 'clicked');
assert(batteryStatus.label === 'Battery information unavailable.', 'missing typelib does not break the UI');
NativeScript.emit(button, 'clicked');
assert(clicks === 3 && page.description === 'Button clicked 3 times.', 'original counter still works');
if (nativePower) Object.defineProperty(globalThis, 'UPowerGlib', nativePower);
else delete globalThis.UPowerGlib;
window.destroy();
print('NS_GNOME_ADW_SMOKE_OK', NativeScript.engine);
"""
probe = build / "libadwaita-smoke.js"
example = (root / "examples/libadwaita.js").read_text()
probe.write_text(example + checks)
unavailable = build / "libadwaita-bus-unavailable.js"
unavailable.write_text(example + """
NativeScript.emit(batteryButton, 'clicked');
if (batteryStatus.label !== 'Battery information unavailable.')
    throw new Error('Unavailable system bus must produce a handled error');
window.destroy();
print('NS_GNOME_BATTERY_BUS_UNAVAILABLE_OK');
""")


def verify(command, marker, name, env=None):
    result = subprocess.run(
        ["timeout", "30s", "xvfb-run", "-a", "-s", "-screen 0 800x600x24",
         "dbus-run-session", "--", *command],
        cwd=root, env=environment if env is None else env,
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, timeout=35, check=False,
    )
    (build / f"libadwaita-{name}.log").write_text(result.stdout)
    if result.returncode != 0 or marker not in result.stdout.splitlines():
        raise RuntimeError(f"{name} failed with exit {result.returncode}.\n{result.stdout}")
    print(marker)


for binary, engine in [("ns-gnome", "V8"), ("ns-gnome-jsc", "JSC")]:
    verify([str(build / binary), "run", str(probe)],
           f"NS_GNOME_ADW_SMOKE_OK {engine}", engine.lower())
    verify([str(build / binary), "run", str(unavailable)],
           "NS_GNOME_BATTERY_BUS_UNAVAILABLE_OK", f"bus-unavailable-{engine.lower()}",
           environment | {"DBUS_SYSTEM_BUS_ADDRESS": "unix:path=/nonexistent/ns-gnome-test-bus"})
verify(["python3", "scripts/drive-demo.py", "libadwaita"],
       "NS_GNOME_ADW_UI_OK", "ui")
print("NS_GNOME_ADW_VERIFY_OK")
