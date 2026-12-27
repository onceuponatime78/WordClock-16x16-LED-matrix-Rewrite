#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""A pretended clock to try the web page: python3 mock_server.py, then open http://localhost:8016

It uses the real settings, words, effects and renderer of the firmware, compiled for this computer.
"""
import argparse
import json
import os
import random
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from datetime import date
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
options.add_argument("--weather", type=int, default=0, help="weather code of the WMO, for example 61 = rain, 73 = snow, 95 = thunderstorm")
options.add_argument("--date", type=date.fromisoformat, help="for example 2026-12-31")
options.add_argument("--new-version", default="", help="that GitHub has, for example 9.9.0")
options.add_argument("--temperature", type=float, default=6.4, help="outside, in degrees Celsius")
options = options.parse_args()


def build_core():
    """Compiles what has changed. The first time takes a while because of the effects."""
    build = HERE / "build" / "mock"
    build.mkdir(parents=True, exist_ok=True)
    library = ROOT / "lib" / "wled_fx" / "src"
    folders = [HERE / "host", ROOT / "src", library]
    headers = max(path.stat().st_mtime for folder in folders for path in folder.rglob("*.h"))
    names = ("plates", "font", "settings", "reminders", "sun", "renderer", "text_tools", "animation", "acts", "led_colors", "pictures", "scores", "comments", "games", "films", "schedule")
    sources = [HERE / "mock_core.cpp", *(ROOT / "src" / f"{name}.cpp" for name in names), *library.rglob("*.cpp")]

    def compile_file(source):
        target = build / f"{source.stem}.o"
        if not target.exists() or target.stat().st_mtime < max(source.stat().st_mtime, headers):
            quiet = ["-w"] if library in source.parents else ["-Wall"]
            subprocess.run(["g++", "-std=gnu++17", "-O1", *quiet, *(f"-I{folder}" for folder in folders), "-c", str(source), "-o", str(target)], check=True)
        return str(target)

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        objects = list(pool.map(compile_file, sources))
    subprocess.run(["g++", *objects, "-o", str(build / "core")], check=True)
    return subprocess.Popen([str(build / "core")], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8")


class Clock:
    def __init__(self):
        self.core = build_core()
        self.lock = threading.Lock()
        self.effects = self.command("effects")
        self.revision = 1
        self.start = time.monotonic()
        self.offset = 0
        if options.time:
            hour, minute = map(int, options.time.split(":"))
            now = time.localtime()
            self.offset = (hour * 60 + minute) * 60 - (now.tm_hour * 60 + now.tm_min) * 60 - now.tm_sec
        if options.date:
            self.offset += (options.date - date.today()).days * 86400
        self.password = options.password
        self.token = "0123456789abcdef0123456789abcdef"
        self.sessions = set()
        self.online = not options.setup
        self.time_valid = self.online
        self.offline = False
        self.wifi_result = ""
        self.ssid = "Zuhause" if self.online else ""
        self.last = [""] * 12
        self.scan_until = 0
        self.timer = 0
        self.mqtt_password = False
        self.films = {}
        self.film_changes = 0
        self.update = {"status": "", "newer": False, "percent": -1}
        if options.set:
            self.command("set " + options.set)

    def command(self, line):
        with self.lock:
            self.core.stdin.write(line + "\n")
            self.core.stdin.flush()
            return self.core.stdout.readline().rstrip("\n")

    def set_film(self, number, data):
        if number not in ("1", "2", "3", "4"):
            return False
        if data and (data[:4] != b"WCF1" or not 1 <= data[4] <= 42 or len(data) != 256 + 768 * data[4]):
            return False
        self.films.pop(number, None)
        if data:
            self.films[number] = data
        self.film_changes += 1
        self.revision += 1
        self.command(f"film {number} {data.hex()}")
        return True

    def find_update(self, install):
        def step(status, percent=-1):
            self.update.update(status=status, percent=percent)
            self.revision += 1

        def run():
            step("searching")
            time.sleep(1)
            if not options.new_version:
                return step("failed")
            self.update.update(newer=options.new_version != "mock", version=options.new_version, notes="- Something new\n- Something better")
            if not install:
                return step("ok")
            for percent in range(0, 101, 10):
                step("loading", percent)
                time.sleep(0.3)
            step("restart")

        threading.Thread(target=run, daemon=True).start()

    def temperature(self):
        settings = json.loads(self.command("settings"))
        return options.temperature if (settings["weather"] or settings["skyFx"] or settings["pet"] or settings["rainWarn"]) and settings["place"] else "none"

    def frame(self):
        self.command(f"temperature {self.temperature()}")
        self.command(f"sky {0 if self.temperature() == 'none' else options.weather}")
        now = time.localtime(time.time() + self.offset)
        ms = int((time.monotonic() - self.start) * 1000)
        line = f"frame {ms} {int(self.time_valid)} {now.tm_hour} {now.tm_min} {now.tm_sec} {random.getrandbits(31)} {date(now.tm_year, now.tm_mon, now.tm_mday).toordinal() - 719163} {now.tm_gmtoff // 60}"
        moving, night, limit, effect, reminded, timer, timer_end, alarm, day_start, day_end, game, score, waking, solar, battery, car, pixels, *sentence = self.command(line).split(" ", 17)
        self.timer = int(timer)
        status = [night, limit, effect, reminded, timer_end, alarm, day_start, day_end, sentence[0] if sentence else "", game.strip("-"), score.strip("-"), now.tm_min, waking, solar, battery, car]
        if status != self.last:
            self.last = status
            self.revision += 1
        return moving == "1", pixels

    def state(self):
        self.frame()
        night, limit, effect, reminded, _, alarm, day_start, day_end, sentence, game, score, _, waking, solar, battery, car = self.last
        now = time.localtime(time.time() + self.offset)
        settings = json.loads(self.command("settings"))
        settings.update(ssid=self.ssid, offline=self.offline)
        network = "offline" if self.offline else "online" if self.online else "setup"
        return {
            "revision": self.revision,
            "settings": settings,
            "status": {
                "version": "mock", "time": time.strftime("%H:%M", now) if self.time_valid else "", "timeValid": self.time_valid,
                "sentence": sentence, "night": night == "1", "effect": int(effect), "limit": int(limit), "reminded": int(reminded),
                "timer": self.timer, "alarm": alarm == "1", "dayStart": int(day_start), "dayEnd": int(day_end),
                "temperature": None if self.temperature() == "none" else self.temperature(), "weather": "off" if self.temperature() == "none" else "ok",
                "game": game, "score": score, "waking": waking == "1", "solar": int(solar), "battery": int(battery), "car": int(car),
                "mqtt": ("connected" if settings["mqttHost"] != "nowhere" else "unreachable") if settings["mqtt"] and settings["mqttHost"] else "off",
                "hasMqttPassword": self.mqtt_password,
                "network": network, "wifiResult": self.wifi_result, "address": "192.168.4.1" if network != "online" else "192.168.1.42",
                "ssid": self.ssid, "signal": -58, "scanning": time.monotonic() < self.scan_until,
                "hasPassword": bool(self.password), "hasApPassword": False, "uptime": int(time.monotonic() - self.start), "memory": 143210, "memoryLow": 90000, "memoryBlock": 60000, "restartReason": 1, "crash": False,
                "films": [self.films[n][4] if n in self.films else 0 for n in "1234"], "filmChanges": self.film_changes,
                "update": self.update["status"], "latest": self.update.get("version", ""), "newer": self.update["newer"],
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
        return f"session={session}; Path=/; HttpOnly; SameSite=Strict; Max-Age=34560000"

    def do_GET(self):
        url = urlsplit(self.path)
        if url.path == "/":
            page, policy = build_page(ROOT / "web")
            return self.answer(200, page, "text/html; charset=utf-8", Content_Security_Policy=policy)
        if url.path.startswith("/do/"):
            clock.command(f"do {url.path[4:]} {url.query}")
            return self.answer(200, "OK", "text/plain")
        if not url.path.startswith("/api/"):
            return self.answer(404, "not found", "text/plain")
        if not self.allowed():
            return self.answer(401, {"error": "login"})
        if url.path == "/api/state":
            return self.answer(200, clock.state())
        if url.path == "/api/film":
            film = clock.films.get(dict(parse_qsl(url.query)).get("number"))
            return self.answer(200, film, "application/octet-stream") if film else self.answer(404, {"error": "empty"})
        if url.path == "/api/update":
            return self.answer(200, clock.update)
        if url.path == "/api/crash":
            return self.answer(200, b"no real report", "application/octet-stream")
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
        path = urlsplit(self.path).path
        if path == "/api/firmware":
            if not clock.password or not self.allowed():
                return self.answer(401, {"error": "login"})
            return self.answer(200, {}) if body[:1] == b"\xe9" else self.answer(400, {"error": "Wrong Magic Byte"})
        if path == "/api/film":
            if not self.allowed():
                return self.answer(401, {"error": "login"})
            good = clock.set_film(dict(parse_qsl(urlsplit(self.path).query)).get("number"), body)
            return self.answer(200, {"changes": clock.film_changes}) if good else self.answer(400, {"error": "film"})
        params = dict(parse_qsl(urlsplit(self.path).query if path == "/api/key" else body.decode(), keep_blank_values=True))
        if path == "/api/login":
            if clock.password and params.get("password") != clock.password:
                return self.answer(401, {"error": "password"})
            return self.answer(200, {}, Set_Cookie=self.new_session())
        if not self.allowed():
            return self.answer(401, {"error": "login"})
        if path == "/api/settings":
            wrong = clock.command("set " + urlencode(params))
            if wrong:
                return self.answer(400, {"error": wrong})
            if "mqttPassword" in params:
                clock.mqtt_password = bool(params["mqttPassword"])
            clock.revision += 1
            answer = {"revision": clock.revision}
            if any(name.startswith(("mqtt", "weather", "place", "skyFx", "pet", "rainWarn")) for name in params):
                clock.revision += 1  # the status changes a little later
            return self.answer(200, answer)
        if path == "/api/text":
            clock.command("text " + params.get("text", "").replace("\n", " "))
        elif path == "/api/show":
            clock.command("show " + params["seconds"])
        elif path == "/api/digital":
            clock.command("digital")
        elif path == "/api/temperature":
            clock.command("temperature")
        elif path in ("/api/signal", "/api/letters", "/api/oracle", "/api/wake/off", "/api/score", "/api/score/reset"):
            wrong = clock.command(f"do {path[5:]} {urlencode(params)}")
            if wrong:
                return self.answer(400, {"error": wrong})
        elif path in ("/api/act", "/api/spell", "/api/game", "/api/key"):
            wrong = clock.command(f"{path[5:]} {params.get('name') or params.get('text') or params.get('key', '')} {params.get('player', '')}".rstrip())
            if wrong:
                return self.answer(400, {"error": wrong})
        elif path in ("/api/update", "/api/update/check"):
            clock.find_update(path == "/api/update")
        elif path == "/api/timer":
            clock.command("timer " + params["seconds"])
        elif path == "/api/dismiss":
            clock.command("dismiss " + params["word"])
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
