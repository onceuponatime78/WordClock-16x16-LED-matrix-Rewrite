#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Makes the demo for the browser: python3 demo/build.py FOLDER. Needs Emscripten (em++) in the PATH.

The page is the one of the clock, and behind it runs the real firmware as WebAssembly, without the parts for the hardware.
"""
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "test"))
from core import build_core  # noqa: E402

POLICY = ("default-src 'none'; connect-src 'self' https://geocoding-api.open-meteo.com; img-src data:; base-uri 'none'; form-action 'self'; "
          "style-src 'self'; script-src 'self' 'wasm-unsafe-eval'")

target = Path(sys.argv[1])
target.mkdir(parents=True, exist_ok=True)
build = HERE / "build"
build_core("em++", build / "clock.js", ["-O2", "-DNDEBUG", f"-ffile-prefix-map={ROOT}=."], [
    "--no-entry", "-sMODULARIZE", "-sEXPORT_NAME=createClock", "-sENVIRONMENT=web,node", "-sALLOW_MEMORY_GROWTH", "-sSTACK_SIZE=256KB",
    "-sEXPORTED_FUNCTIONS=_command", "-sEXPORTED_RUNTIME_METHODS=ccall"])

version = re.search(r'VERSION\[\] = "([^"]+)"', (ROOT / "src" / "shared.h").read_text())[1]
page = (ROOT / "web" / "index.html").read_text(encoding="utf-8")
for old, new in (
    ("<title>WordClock</title>", f'<title>WordClock Demo</title>\n<meta http-equiv="Content-Security-Policy" content="{POLICY}">'),
    ("<style></style>", '<link rel="stylesheet" href="style.css">\n<link rel="stylesheet" href="demo.css">'),
    ("<body>", '<body>\n<p id="demo"></p>'),
    ("<script></script>", f'<script src="clock.js"></script>\n<script src="demo.js" data-version="{version}"></script>\n<script src="app.js"></script>'),
):
    assert page.count(old) == 1, f"{old} must be in index.html once"
    page = page.replace(old, new)
(target / "index.html").write_text(page, encoding="utf-8")
for file in (build / "clock.js", build / "clock.wasm", HERE / "demo.js", HERE / "demo.css", ROOT / "web" / "app.js", ROOT / "web" / "style.css"):
    shutil.copy(file, target)
print(f"Demo {version}: {sum(file.stat().st_size for file in target.iterdir()) // 1024} KB")
