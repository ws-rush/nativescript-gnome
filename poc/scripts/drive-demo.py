#!/usr/bin/env python3
import ctypes
import os
import re
import selectors
import subprocess
import sys
import time
from pathlib import Path


class ClientData(ctypes.Union):
    _fields_ = [("bytes", ctypes.c_char * 20), ("longs", ctypes.c_long * 5)]


class ClientMessage(ctypes.Structure):
    _fields_ = [("type", ctypes.c_int), ("serial", ctypes.c_ulong),
                ("send_event", ctypes.c_int), ("display", ctypes.c_void_p),
                ("window", ctypes.c_ulong), ("message_type", ctypes.c_ulong),
                ("format", ctypes.c_int), ("data", ClientData)]


class XEvent(ctypes.Union):
    _fields_ = [("client", ClientMessage), ("pad", ctypes.c_long * 24)]


root = Path(__file__).resolve().parent.parent
os.chdir(root)
output_dir = root / ".build"
output_dir.mkdir(exist_ok=True)
demos = {
    "gtk": {
        "command": [str(output_dir / "ns-gnome"), "run", "examples/demo.js"],
        "title": "NativeScript GNOME PoC",
        "ready": b"NS_GNOME_DEMO_READY",
        "clicks": [(0.5, 0.5, b"NS_GNOME_DEMO_CLICKED")],
        "prefix": "demo", "success": "NS_GNOME_UI_OK",
    },
    "libadwaita": {
        "command": ["./scripts/run-libadwaita.sh"], "title": "NativeScript Libadwaita Demo",
        "ready": b"NS_GNOME_ADW_READY",
        "clicks": [(0.25, 0.8, b"NS_GNOME_ADW_CLICKED"),
                   (0.75, 0.8, b"NS_GNOME_ADW_BATTERY_CHECKED")],
        "prefix": "libadwaita", "success": "NS_GNOME_ADW_UI_OK",
    },
}
mode = sys.argv[1] if len(sys.argv) == 2 else "gtk"
if len(sys.argv) > 2 or mode not in demos:
    raise SystemExit("Usage: drive-demo.py [gtk|libadwaita]")
demo = demos[mode]

x11 = ctypes.CDLL("libX11.so.6")
xtst = ctypes.CDLL("libXtst.so.6")
x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
x11.XOpenDisplay.restype = ctypes.c_void_p
x11.XDefaultRootWindow.argtypes = [ctypes.c_void_p]
x11.XDefaultRootWindow.restype = ctypes.c_ulong
x11.XWarpPointer.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_ulong,
                           ctypes.c_int, ctypes.c_int, ctypes.c_uint,
                           ctypes.c_uint, ctypes.c_int, ctypes.c_int]
x11.XFlush.argtypes = [ctypes.c_void_p]
x11.XCloseDisplay.argtypes = [ctypes.c_void_p]
x11.XInternAtom.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_int]
x11.XInternAtom.restype = ctypes.c_ulong
x11.XSendEvent.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_int,
                          ctypes.c_long, ctypes.POINTER(XEvent)]
x11.XSendEvent.restype = ctypes.c_int
xtst.XTestFakeButtonEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint,
                                   ctypes.c_int, ctypes.c_ulong]
xtst.XTestFakeButtonEvent.restype = ctypes.c_int

display = x11.XOpenDisplay(None)
if not display:
    raise RuntimeError("Run this driver inside xvfb-run with GDK_BACKEND=x11.")

process = subprocess.Popen(
    demo["command"],
    stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
)
assert process.stdout is not None
stdout_fd = process.stdout.fileno()
selector = selectors.DefaultSelector()
selector.register(stdout_fd, selectors.EVENT_READ)
transcript = bytearray()


def wait_for(marker, seconds):
    deadline = time.monotonic() + seconds
    while marker not in transcript:
        remaining = deadline - time.monotonic()
        if remaining <= 0:
            raise RuntimeError(f"Demo did not produce {marker!r}.")
        if not selector.select(remaining):
            continue
        chunk = os.read(stdout_fd, 65536)
        if not chunk:
            raise RuntimeError(f"Demo exited before {marker!r}.")
        transcript.extend(chunk)


def screenshot(name):
    subprocess.run(["import", "-window", "root", str(output_dir / name)],
                   check=True, timeout=5)


try:
    wait_for(demo["ready"], 10)
    window = None
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        tree = subprocess.check_output(["xwininfo", "-root", "-tree"], text=True)
        match = re.search(rf'(0x[0-9a-f]+) "{re.escape(demo["title"])}"', tree)
        if match:
            window = match.group(1)
            break
        time.sleep(0.05)
    if window is None:
        raise RuntimeError("The native GTK demo window was not found.")
    details = subprocess.check_output(["xwininfo", "-id", window], text=True)
    values = {}
    for key in ["Absolute upper-left X", "Absolute upper-left Y", "Width", "Height"]:
        found = re.search(rf"{key}:\s+(-?\d+)", details)
        if not found:
            raise RuntimeError(f"xwininfo omitted {key}.")
        values[key] = int(found.group(1))
    time.sleep(0.2)
    screenshot(f'{demo["prefix"]}-before.png')
    for horizontal, vertical, marker in demo["clicks"]:
        x = values["Absolute upper-left X"] + round(values["Width"] * horizontal)
        y = values["Absolute upper-left Y"] + round(values["Height"] * vertical)
        x11.XWarpPointer(display, 0, x11.XDefaultRootWindow(display), 0, 0, 0, 0, x, y)
        if not xtst.XTestFakeButtonEvent(display, 1, 1, 0):
            raise RuntimeError("XTest rejected the button press.")
        if not xtst.XTestFakeButtonEvent(display, 1, 0, 0):
            raise RuntimeError("XTest rejected the button release.")
        x11.XFlush(display)
        wait_for(marker, 5)
        time.sleep(0.1)
    screenshot(f'{demo["prefix"]}-after.png')
    event = XEvent()
    event.client.type = 33
    event.client.send_event = 1
    event.client.display = display
    event.client.window = int(window, 16)
    event.client.message_type = x11.XInternAtom(display, b"WM_PROTOCOLS", 0)
    event.client.format = 32
    event.client.data.longs[0] = x11.XInternAtom(display, b"WM_DELETE_WINDOW", 0)
    if not x11.XSendEvent(display, event.client.window, 0, 0, ctypes.byref(event)):
        raise RuntimeError("X11 rejected the window close request.")
    x11.XFlush(display)
    remaining, _ = process.communicate(timeout=5)
    transcript.extend(remaining)
    if process.returncode != 0:
        raise RuntimeError(f"Demo exited with code {process.returncode}.")
    print(transcript.decode("utf-8", errors="replace"), end="")
    print(demo["success"])
finally:
    if process.poll() is None:
        process.kill()
        remaining, _ = process.communicate()
        transcript.extend(remaining)
    (output_dir / f'{demo["prefix"]}.log').write_bytes(transcript)
    selector.close()
    x11.XCloseDisplay(display)
