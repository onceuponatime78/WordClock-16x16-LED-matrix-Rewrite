#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host tests, needs only a C++ compiler. "run.sh accept" stores the current sentences as the expected ones.
set -e
cd "$(dirname "$0")"
mkdir -p build
CORE="../src/plates.cpp ../src/font.cpp ../src/settings.cpp ../src/reminders.cpp ../src/sun.cpp ../src/weather.cpp ../src/acts.cpp ../src/led_colors.cpp ../src/comments.cpp ../src/own_texts.cpp ../src/games.cpp ../src/pictures.cpp ../src/films.cpp ../src/schedule.cpp ../src/updates.cpp ../src/scores.cpp ../src/mqtt_messages.cpp ../src/renderer.cpp ../src/text_tools.cpp"

# The time functions of the sketch of 2023, unchanged, to compare the four old plates with them.
sed -n '/^uint32_t colorRGB;/,/^\/\/ # Background color function/p' ../legacy/Code.ino > build/sketch_2023.inc

${CXX:-g++} -std=c++17 -O1 -g -Wall -Wextra -fsanitize=address,undefined -I../src -Ibuild tests.cpp $CORE -o build/tests
./build/tests build/sentences.txt
if [ "$1" = accept ]; then cp build/sentences.txt sentences.txt; fi
diff sentences.txt build/sentences.txt
echo "Sentences: $(grep -c ':' sentences.txt) as expected"

# The page and the clock have to know the same pictures and colours.
if command -v python3 > /dev/null; then python3 - <<'PYTHON'
import re
clock, page = open("../src/pictures.cpp", encoding="utf-8").read(), open("../web/app.js", encoding="utf-8").read()
icons = re.findall(r'^    \{"(\w+)", \{', clock, re.M) + ["moon"]
assert re.search(r"const SIGNALS = '(.*?)'", page)[1].split() == icons
paints = re.findall(r"0x(\w{6})", re.search(r"PAINTS\[16\] = \{(.*?)\}", clock, re.S)[1])
assert re.search(r"const PAINTS = '(.*?)'", page)[1].split() == paints
pins = re.search(r"LED_PINS\[\] = \{(.*?)\}", open("../src/settings.cpp", encoding="utf-8").read())[1]
assert re.search(r"const LED_PINS = \[(.*?)\]", page)[1] == pins
print("Pictures: same names and colours in the page")
PYTHON
fi

# The message for Home Assistant, read by a real JSON parser
if command -v python3 > /dev/null; then python3 - build/discovery.jsonl <<'PYTHON'
import json, sys
for line in open(sys.argv[1], encoding="utf-8"):
    message = json.loads(line)
    parts = message["components"]
    assert message["device"]["identifiers"] and message["origin"]["name"] and len(parts) == 44 and len(line) < 15000
    assert len(parts["light"]["effect_list"]) == 209
    ids = [part["unique_id"] for part in parts.values() if len(part) > 1]
    assert len(ids) == len(set(ids)) and all(part["platform"] for part in parts.values())
print("Home Assistant discovery: valid JSON")
PYTHON
fi
