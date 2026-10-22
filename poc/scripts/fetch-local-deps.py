#!/usr/bin/env python3
import hashlib
import http.client
import json
import platform
import subprocess
import urllib.parse
from contextlib import closing
from pathlib import Path

root = Path(__file__).resolve().parent.parent
if platform.system() != "Linux" or platform.machine() != "x86_64":
    raise SystemExit("The pinned development archives target Debian testing on x86_64 Linux.")

try:
    lock = json.loads((root / "dependencies.lock.json").read_text())
except (OSError, json.JSONDecodeError) as error:
    raise SystemExit(f"Cannot read the dependency lock. {error}") from error
for package in lock["packages"]:
    directory = root / ".references" / package["directory"]
    directory.mkdir(parents=True, exist_ok=True)
    archive = directory / package["file"]
    if not archive.exists():
        temporary = archive.with_suffix(archive.suffix + ".part")
        try:
            print(f"Download {package['package']} {package['version']}", flush=True)
            url = urllib.parse.urlsplit(package["archive_url"])
            if url.scheme != "https" or url.netloc != "deb.debian.org":
                raise RuntimeError("Only HTTPS archives from deb.debian.org are allowed.")
            with closing(http.client.HTTPSConnection("deb.debian.org", timeout=60)) as connection:
                connection.request("GET", url.path)
                with connection.getresponse() as response, temporary.open("wb") as target:
                    if response.status != 200:
                        raise RuntimeError(f"Archive download returned HTTP {response.status}.")
                    while chunk := response.read(1024 * 1024):
                        target.write(chunk)
            with temporary.open("rb") as source:
                downloaded = hashlib.file_digest(source, "sha256").hexdigest()
            if downloaded != package["sha256"]:
                raise RuntimeError(f"Checksum mismatch for {archive.name}.")
            temporary.replace(archive)
        finally:
            temporary.unlink(missing_ok=True)
    with archive.open("rb") as source:
        actual = hashlib.file_digest(source, "sha256").hexdigest()
    if actual != package["sha256"]:
        raise RuntimeError(f"Checksum mismatch for {archive.name}. The archive was not extracted.")
    subprocess.run(["dpkg-deb", "-x", str(archive), str(directory / "sysroot")], check=True)
    print(f"Verified and extracted {archive.name}")

print("NS_GNOME_LOCAL_DEPS_OK")
