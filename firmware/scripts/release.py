#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Makes the files of a release in dist/ from the finished build: python3 scripts/release.py [tag]

With a tag it stops if the tag does not fit the version in src/shared.h.
"""
import hashlib
import json
import os
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / ".pio" / "build" / "wordclock"
PACKAGES = Path(os.environ.get("PLATFORMIO_CORE_DIR", Path.home() / ".platformio")) / "packages"
BOOT_APP0 = PACKAGES / "framework-arduinoespressif32" / "tools" / "partitions" / "boot_app0.bin"

version = re.search(r'VERSION\[\] = "([^"]+)"', (ROOT / "src" / "shared.h").read_text())[1]
if len(sys.argv) > 1 and sys.argv[1] != f"v{version}-rewrite":
    sys.exit(f"The tag {sys.argv[1]} does not fit version {version}")
notes = re.search(rf"^## {re.escape(version)}\n(.*?)(?=^## |\Z)", (ROOT / "CHANGELOG.md").read_text(encoding="utf-8"), re.S | re.M)
if not notes:
    sys.exit(f"Version {version} is missing in CHANGELOG.md")

dist = ROOT / "dist"
shutil.rmtree(dist, ignore_errors=True)
site = dist / "site"
shutil.copytree(ROOT.parent / "site", site)

firmware = (BUILD / "firmware.bin").read_bytes()
if version.encode() + b"\0" not in firmware:
    sys.exit("The build is older than the version")
image = bytearray()
for offset, part in ((0x1000, (BUILD / "bootloader.bin").read_bytes()), (0x8000, (BUILD / "partitions.bin").read_bytes()), (0xE000, BOOT_APP0.read_bytes()), (0x10000, firmware)):
    if len(image) > offset:
        sys.exit(f"The part before {offset:#x} is too long")
    image += b"\xff" * (offset - len(image)) + part

files = {f"wordclock-{version}-update.bin": firmware, f"wordclock-{version}-usb.bin": bytes(image)}
for name, data in files.items():
    (dist / name).write_bytes(data)
(dist / "SHA256SUMS.txt").write_text("".join(f"{hashlib.sha256(data).hexdigest()}  {name}\n" for name, data in files.items()))

usb = f"wordclock-{version}-usb.bin"
shutil.copy(dist / usb, site / usb)
manifest = {"name": "WordClock 16x16 Studio", "version": version, "new_install_prompt_erase": False,
            "builds": [{"chipFamily": "ESP32", "parts": [{"path": usb, "offset": 0}]}]}
(site / "manifest.json").write_text(json.dumps(manifest, indent=2))

# For the search by the clock, see src/updates.cpp
update = f"wordclock-{version}-update.bin"
shutil.copy(dist / update, site / update)
(site / "update.json").write_text(json.dumps({"version": version, "size": len(firmware), "notes": re.sub(r"[*`]", "", notes[1]).strip()}, indent=2))

(dist / "NOTES.md").write_text(f"""{notes[1].strip()}

| File | Use |
|---|---|
| `wordclock-{version}-update.bin` | Update by WiFi under *Settings → Firmware*. From 1.9.0 on the clock can fetch it by itself. |
| `{usb}` | First installation by USB, written to address `0x0`. Replaces the existing firmware and all settings. |

The first installation also works [from the browser](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/) with Chrome or Edge.
License: GPL-3.0, the effects of WLED EUPL-1.2.
""", encoding="utf-8")
print(f"Version {version}: {', '.join(files)}")
