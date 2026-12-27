# SPDX-License-Identifier: GPL-3.0-only
"""Joins web/index.html, style.css and app.js to one page and writes it, gzipped, to src/web_page.h.

PlatformIO runs this before every build. The mock server imports build_page().
"""
import base64
import gzip
import hashlib
from pathlib import Path


def build_page(web):
    """Returns the page and the matching Content-Security-Policy."""
    page = (web / "index.html").read_text(encoding="utf-8")
    hashes = {}
    for kind, tag, file in (("style", "style", "style.css"), ("script", "script", "app.js")):
        text = "\n" + (web / file).read_text(encoding="utf-8")
        hashes[kind] = base64.b64encode(hashlib.sha256(text.encode()).digest()).decode()
        marker = f"<{tag}></{tag}>"
        assert page.count(marker) == 1, f"{marker} must be in index.html once"
        page = page.replace(marker, f"<{tag}>{text}</{tag}>")
    policy = (
        f"default-src 'none'; connect-src 'self' https://geocoding-api.open-meteo.com; img-src data:; base-uri 'none'; form-action 'self'; "
        f"frame-ancestors 'none'; style-src 'sha256-{hashes['style']}'; script-src 'sha256-{hashes['script']}'"
    )
    return page.encode(), policy


def write_header(root):
    page, policy = build_page(root / "web")
    data = gzip.compress(page, 9, mtime=0)
    etag = hashlib.sha256(data).hexdigest()[:16]
    lines = [", ".join(str(b) for b in data[i : i + 32]) for i in range(0, len(data), 32)]
    header = (
        "// Made by scripts/embed_web.py from the files in web/, do not edit.\n"
        "#pragma once\n#include <stdint.h>\n"
        f'constexpr char WEB_PAGE_ETAG[] = "\\"{etag}\\"";\n'
        f'constexpr char WEB_PAGE_CSP[] = "{policy}";\n'
        "constexpr uint8_t WEB_PAGE[] = {\n" + ",\n".join(lines) + "};\n"
    )
    target = root / "src" / "web_page.h"
    if not target.exists() or target.read_text() != header:
        target.write_text(header)
    print(f"Web page: {len(page)} bytes, {len(data)} gzipped")


try:
    Import("env")  # noqa: F821  (defined by PlatformIO)
except NameError:
    pass
else:
    write_header(Path(env.subst("$PROJECT_DIR")))  # noqa: F821
