#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""A pretended clock to try the web page: python3 mock_server.py, then open http://localhost:8016

It uses the real settings, words and renderer of the firmware (compiled for this computer); effects are only hinted at.
"""
import argparse
import json
import random
import re
import subprocess
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qsl, urlencode, urlsplit

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "scripts"))
from embed_web import build_page  # noqa: E402

options = argparse.ArgumentParser(description=__doc__)
options.add_argument("--port", type=int, default=8016)
options.add_argument("--time", help="start time, for example 10:24")
options.add_argument("--setup", action="store_true", help="new clock without WiFi")
options.add_argument("--password", default="", help="web password")
options.add_argument("--set", default="", help="settings, for example 'plate=1&fx=on'")
options = options.parse_args()


def build_core():
    (HERE / "build").mkdir(exist_ok=True)
    target = HERE / "build" / "mock_core"
    names = ("plates", "font", "settings", "renderer", "text_tools")
    sources = [HERE / "mock_core.cpp"] + [ROOT / "src" / f"{name}.cpp" for name in names]
    subprocess.run(["g++", "-std=c++17", "-O1", f"-I{ROOT / 'src'}", *map(str, sources), "-o", str(target)], check=True)
    return subprocess.Popen([str(target)], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8")


def read_effects():
    source = ROOT / "lib" / "wled_fx" / "src"
    numbers = dict(re.findall(r"#define FX_MODE_(\w+)\s+(\d+)", (source / "FX.h").read_text(encoding="utf-8")))
    code = (source / "FX.cpp").read_text(encoding="utf-8")
    info = dict(re.findall(r'_data_FX_MODE_(\w+)\[\] PROGMEM = "([^"]*)"', code))
    added = re.findall(r"addEffect\(FX_MODE_(\w+),", code)
    effects = [[int(numbers[name]), info[name]] for name in ["STATIC", *added] if name in info and name in numbers]
    palettes = (source / "palette_names.cpp").read_text(encoding="utf-8").split('=====(')[1].split(")=====")[0]
    return {"effects": sorted({e[0]: e for e in effects}.values()), "palettes": json.loads(palettes)}


class Clock:
    def __init__(self):
        self.core = build_core()
        self.lock = threading.Lock()
        self.effects = read_effects()
        self.revision = 1
        self.start = time.monotonic()
        self.offset = 0
        if options.time:
            hour, minute = map(int, options.time.split(":"))
            now = time.localtime()
            self.offset = (hour * 60 + minute) * 60 - (now.tm_hour * 60 + now.tm_min) * 60 - now.tm_sec
        self.password = options.password
        self.token = "0123456789abcdef0123456789abcdef"
        self.sessions = set()
        self.online = not options.setup
        self.time_valid = self.online
        self.offline = False
        self.wifi_result = ""
        self.ssid = "Zuhause" if self.online else ""
        self.last = [""] * 4
        self.scan_until = 0
        if options.set:
            self.command("set " + options.set)

    def command(self, line):
        with self.lock:
            self.core.stdin.write(line + "\n")
            self.core.stdin.flush()
            return self.core.stdout.readline().rstrip("\n")

    def frame(self):
        now = time.localtime(time.time() + self.offset)
        ms = int((time.monotonic() - self.start) * 1000)
        line = f"frame {ms} {int(self.time_valid)} {now.tm_hour} {now.tm_min} {now.tm_sec} {random.getrandbits(31)}"
        moving, night, limit, pixels, *sentence = self.command(line).split(" ", 4)
        status = [night, limit, sentence[0] if sentence else "", now.tm_min]
        if status != self.last:
            self.last = status
            self.revision += 1
        return moving == "1", pixels

    def state(self):
        self.frame()
        night, limit, sentence, _ = self.last
        now = time.localtime(time.time() + self.offset)
        settings = json.loads(self.command("settings"))
        settings.update(ssid=self.ssid, offline=self.offline)
        network = "offline" if self.offline else "online" if self.online else "setup"
        return {
            "revision": self.revision,
            "settings": settings,
            "status": {
                "version": "mock", "time": time.strftime("%H:%M", now) if self.time_valid else "", "timeValid": self.time_valid,
                "sentence": sentence, "night": night == "1", "effect": settings["fxId"], "limit": int(limit),
                "network": network, "wifiResult": self.wifi_result, "address": "192.168.4.1" if network != "online" else "192.168.1.42",
                "ssid": self.ssid, "signal": -58, "scanning": time.monotonic() < self.scan_until,
                "hasPassword": bool(self.password), "hasApPassword": False, "uptime": int(time.monotonic() - self.start), "memory": 143210,
            },
            "networks": [
                {"ssid": "Zuhause", "signal": -52, "open": False},
                {"ssid": "Nachbar <b>5G</b>", "signal": -71, "open": False},
                {"ssid": "Café", "signal": -83, "open": True},
            ],
            "token": self.token,
            "maxBrightness": 50,
        }

    def try_wifi(self, ssid, password):
        self.wifi_result = "trying"
        self.revision += 1

        def finish():
            self.wifi_result = "password" if password == "wrongwrong" else "connected"
            if self.wifi_result == "connected":
                self.online = self.time_valid = True
                self.offline = False
                self.ssid = ssid
            self.revision += 1

        threading.Timer(3, finish).start()


clock = Clock()


class Handler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, *_):
        pass

    def answer(self, code, body, kind="application/json", **headers):
        if not isinstance(body, bytes):
            body = (body if isinstance(body, str) else json.dumps(body)).encode()
        self.send_response(code)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(body)))
        for name, value in headers.items():
            self.send_header(name.replace("_", "-"), value)
        self.end_headers()
        self.wfile.write(body)

    def allowed(self):
        cookie = self.headers.get("Cookie", "")
        return not clock.password or any(f"session={session}" in cookie for session in clock.sessions)

    def new_session(self):
        session = f"{random.getrandbits(128):032x}"
        clock.sessions.add(session)
        return f"session={session}; Path=/; HttpOnly; SameSite=Strict"

    def do_GET(self):
        url = urlsplit(self.path)
        if url.path == "/":
            page, policy = build_page(ROOT / "web")
            return self.answer(200, page, "text/html; charset=utf-8", Content_Security_Policy=policy)
        if url.path.startswith("/do/"):
            return self.answer(200, "OK", "text/plain")
        if not url.path.startswith("/api/"):
            return self.answer(404, "not found", "text/plain")
        if not self.allowed():
            return self.answer(401, {"error": "login"})
        if url.path == "/api/state":
            return self.answer(200, clock.state())
        if url.path == "/api/plates":
            return self.answer(200, clock.command("plates"))
        if url.path == "/api/effects":
            return self.answer(200, clock.effects)
        if url.path == "/api/frame":
            moving, pixels = clock.frame()
            head = clock.revision.to_bytes(4, "little") + bytes([moving, 0, 0, 0])
            return self.answer(200, head + bytes.fromhex(pixels), "application/octet-stream")
        return self.answer(404, {"error": "url"})

    def do_POST(self):
        body = self.rfile.read(int(self.headers.get("Content-Length", 0)))
        if "X-WordClock" not in self.headers:
            return self.answer(403, {"error": "header"})
        path = self.path
        if path == "/api/firmware":
            if not clock.password or not self.allowed():
                return self.answer(401, {"error": "login"})
            return self.answer(200, {}) if body[:1] == b"\xe9" else self.answer(400, {"error": "Wrong Magic Byte"})
        params = dict(parse_qsl(body.decode(), keep_blank_values=True))
        if path == "/api/login":
            if clock.password and params.get("password") != clock.password:
                return self.answer(401, {"error": "password"})
            return self.answer(200, {}, Set_Cookie=self.new_session())
        if not self.allowed():
            return self.answer(401, {"error": "login"})
        if path == "/api/settings":
            if "fxId" in params:  # like loadEffectDefaults()
                info = next((e[1] for e in clock.effects["effects"] if e[0] == int(params["fxId"])), "")
                found = dict(re.findall(r"(\w+)=(\d+)", info.rsplit(";", 1)[-1]))
                names = {"sx": ("fxSpeed", 128), "ix": ("fxIntensity", 128), "c1": ("fxC1", 128), "c2": ("fxC2", 128), "c3": ("fxC3", 16),
                         "o1": ("fxO1", 0), "o2": ("fxO2", 0), "o3": ("fxO3", 0), "pal": ("fxPalette", 11)}
                for short, (name, standard) in names.items():
                    params.setdefault(name, found.get(short, standard))
            wrong = clock.command("set " + urlencode(params))
            if wrong:
                return self.answer(400, {"error": wrong})
            clock.revision += 1
            return self.answer(200, {"revision": clock.revision})
        if path == "/api/text":
            clock.command("text " + params.get("text", "").replace("\n", " "))
        elif path == "/api/show":
            clock.command("show " + params["seconds"])
        elif path == "/api/digital":
            clock.command("digital")
        elif path == "/api/brightness":
            clock.command("limit " + params["limit"])
        elif path == "/api/time":
            clock.time_valid = True
        elif path == "/api/scan":
            clock.scan_until = time.monotonic() + 2
            threading.Timer(2, lambda: setattr(clock, "revision", clock.revision + 1)).start()
        elif path == "/api/wifi":
            clock.try_wifi(params["ssid"], params.get("password", ""))
        elif path == "/api/offline":
            clock.offline = params["on"] == "1"
        elif path == "/api/token":
            clock.token = f"{random.getrandbits(128):032x}"
            return self.answer(200, {"token": clock.token})
        elif path == "/api/password":
            if clock.password and params.get("old") != clock.password:
                return self.answer(401, {"error": "password"})
            clock.password = params.get("new", "")
            clock.sessions.clear()
            clock.revision += 1
            return self.answer(200, {}, Set_Cookie=self.new_session())
        elif path == "/api/logout":
            clock.sessions.clear()
        elif path not in ("/api/restart", "/api/reset"):
            return self.answer(404, {"error": "url"})
        clock.revision += 1
        return self.answer(200, {})


if __name__ == "__main__":
    print(f"http://localhost:{options.port}  (Ctrl+C ends it)", flush=True)
    try:
        ThreadingHTTPServer(("127.0.0.1", options.port), Handler).serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        clock.core.terminate()
