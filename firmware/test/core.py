# SPDX-License-Identifier: GPL-3.0-only
"""Compiles the hardware independent part of the firmware with mock_core.cpp, for mock_server.py and demo/build.py."""
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
NAMES = ("plates", "font", "settings", "reminders", "sun", "renderer", "text_tools", "animation", "acts", "led_colors", "pictures", "scores", "comments", "own_texts", "games", "films", "schedule")


def build_core(compiler, target, flags, link_flags):
    """Compiles what has changed. The first time takes a while because of the effects."""
    build = target.parent
    build.mkdir(parents=True, exist_ok=True)
    library = ROOT / "lib" / "wled_fx" / "src"
    folders = [HERE / "host", ROOT / "src", library]
    headers = max(path.stat().st_mtime for folder in folders for path in folder.rglob("*.h"))
    sources = [HERE / "mock_core.cpp", *(ROOT / "src" / f"{name}.cpp" for name in NAMES), *library.rglob("*.cpp")]

    def compile_file(source):
        result = build / f"{source.stem}.o"
        if not result.exists() or result.stat().st_mtime < max(source.stat().st_mtime, headers):
            quiet = ["-w"] if library in source.parents else ["-Wall"]
            subprocess.run([compiler, "-std=gnu++17", *flags, *quiet, *(f"-I{folder}" for folder in folders), "-c", str(source), "-o", str(result)], check=True)
        return str(result)

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        objects = list(pool.map(compile_file, sources))
    subprocess.run([compiler, *objects, *flags, *link_flags, "-o", str(target)], check=True)
