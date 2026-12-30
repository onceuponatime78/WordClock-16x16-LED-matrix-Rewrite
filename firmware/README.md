# WordClock 16x16 Studio: firmware

Firmware and web interface for the WordClock 16x16 (ESP32, 256 WS2812B LEDs on GPIO 32 or another pin). It is built on the
GPL-3 sketch of 2023 in [`legacy`](legacy).

- Time in words on 36 front plates: the 2023 plates (DE, EN, NL, SV), the 2025 plates (DE, EN, ES, FR, IT, NL, SV) and the Polish plate of 2024 (all by AWSW), and "Bottom Half Clock", "Full Front" and "Office" of this project in all eight languages
- Own colours and brightness for day and night, extra words such as ALARM or URLAUB in their own colour
- The effects of WLED behind the words, scrolling text, large digits
- Wake-up light, signals with pictures, energy values, warning of rain
- Fun: your own pictures, word quiz, magic ball, moon, holidays, New Year countdown, secret messages, games, real weather behind the words, ghost, pet, Pac-Man, comments
- MQTT with discovery for Home Assistant, kitchen timer, calendar, schedule
- WiFi setup by phone, operation without a router, optional password, online update
- No cloud, no telemetry, nothing is installed by itself

> Runs on a real clock with the English plate of 2025: display, effects, WiFi setup by phone, time from the internet and
> firmware upload.

## Build

You need [PlatformIO](https://platformio.org/install/cli). In this folder:

```sh
pio run
```

The result is `.pio/build/wordclock/firmware.bin`. The web page in `web/` is packed into the firmware by `scripts/embed_web.py`.

## Ready-made files

The easiest way is the [installation page](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/) in Chrome or Edge on a computer.

The [releases](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases) contain two files, so nothing has to be built:

- `wordclock-<version>-usb.bin` for the first installation by USB. It replaces everything on the ESP32, the settings too:
  `esptool --chip esp32 --baud 115200 write-flash 0x0 wordclock-<version>-usb.bin` (older versions: `write_flash`),
  then go on with step 3 below.
- `wordclock-<version>-update.bin` for the update by WiFi.

## First installation by USB

1. Connect the ESP32 to the computer.
2. Run `pio run -t upload`. Some boards need the BOOT button held while the upload starts.
3. The clock opens the WiFi **WordClock** (no password) and shows this as scrolling text. Connect your phone. If the setup page does not appear, open `http://192.168.4.1`.
4. Choose your WiFi and enter its password. The page then shows the address of the clock; `http://wordclock.local` works in most networks too.
5. Choose the front plate under *Settings*. If the data line of the LEDs is not on GPIO 32, the matrix stays dark until you choose its pin there under *Device*.

The first installation replaces the existing firmware. To be able to go back, save the flash first:
`esptool --chip esp32 read-flash 0 0x400000 backup.bin` (older versions: `read_flash`).
The backup contains your WiFi password, so do not share it.

## Update by WiFi

Open *Settings → Firmware*. The page shows whether there is a newer version, *Install now* does the rest: the clock downloads the
file from the installation page on GitHub over an encrypted connection, which takes about half a minute. With *Look for new versions every day*
the clock asks by itself. With *Install updates automatically* it also installs them, at night between 3 and 5 o'clock, and each version only once:
one that did not start properly has to be installed by hand. Both are off by default. With MQTT, Home Assistant shows the update too and can start it.

Without internet, or for your own build, choose the update file or `firmware.bin` there yourself. This needs a password (*Settings → Password*);
without one, uploads are refused.

The image goes to the second partition and is checked before the clock starts it. If the upload fails, the old
firmware stays. The new one is on trial for 30 seconds: if the clock
restarts or loses power in this time, the old one comes back.

The clock remembers the six latest sign-ins, also after a restart. *Sign out* ends the one of this browser, a new password ends all others.

**Forgotten password:** hold the BOOT button on the board for 10 seconds while the clock is running. There is no way to do this from the network.

The page uses plain HTTP. Use a password that you do not use elsewhere, and do not make the clock reachable from the internet.

## Smart home

Every command is a simple GET request that answers `OK` or a short error. The page *Smart Home* lists them ready to copy.

| Address | Effect |
|---|---|
| `/do/on`, `/do/off` | display on, off |
| `/do/brightness?value=40` | limit the brightness, 0 to 100 percent, until the next restart |
| `/do/brightness/auto` | end the limit |
| `/do/color?words=ffc58a&background=000000` | colours, for day and night; one of the two is enough |
| `/do/word?name=ALARM&on=1&color=ff3b30` | extra word on (`on=0`: off, also ends a reminder of the calendar); `color` is optional |
| `/do/text?text=Hello&color=7fd4ff&brightness=60` | scrolling text; `color` and `brightness` are optional |
| `/do/effect?name=Polar%20Lights`, `/do/effect/off` | animation behind the words |
| `/do/show?seconds=20` | animation without words |
| `/do/time` | time in large digits |
| `/do/timer?minutes=5&seconds=30`, `/do/timer/off` | kitchen timer; one of the two values is enough |
| `/do/temperature` | outside temperature, if it is known |
| `/do/spell?text=HELLO` | secret message with the letters of the front plate |
| `/do/signal?icon=washer&text=Done` | picture, then text. Optional: `color`, `seconds` for the picture (1 to 3600). Pictures: `washer`, `bell`, `window`, `door`, `mail`, `phone`, `car`, `battery`, `sun`, `umbrella`, `drop`, `fire`, `warning`, `trash`, `coffee`, `check`, `star`, `cake`, `heart`, `egg`, `pumpkin`, `tree`, `moon`, and your own: `picture1` to `picture4` |
| `/do/energy?solar=3200&battery=80&car=55` | values for the energy display: watts and percent, each one optional; forgotten after an hour |
| `/do/wake?on=1&time=06:45`, `/do/wake/off` | wake-up light; the second address ends it for today |
| `/do/oracle` | the magic ball answers |
| `/do/act?name=off` | ends a picture or a performance |
| `/do/act?name=ghost` | performance: `ghost`, `pet`, `pacman`, `tipsy`, `newyear`, `energy`, `sunrise`, `rain`, `snow`, `storm` |
| `/do/game?name=snake`, `/do/key?key=left&player=0` | game: `snake`, `tetris`, `pong`, `off`; keys: `left`, `right`, `up`, `down`, `drop`, `stop` |
| `/do/update`, `/do/update/check` | install the latest version from GitHub, or only look for it |
| `/do/status` | state as JSON |

With a password set, add `token=…` from the page *Smart Home* (it can be renewed there), or use HTTP Basic with any user name and the password.

These addresses work without a special header, so without a password any web page open in your network can call them.

## MQTT and Home Assistant

Enter the address of your broker under *Settings → MQTT*. With the Mosquitto app of Home Assistant this is the address of Home Assistant,
port 1883, with the name and password of a Home Assistant user. It is best to create one for the clock only. Home Assistant then shows the device
**WordClock** by itself, version 2024.12 or newer. When you switch MQTT off, the clock takes the device away again.

Other programs can use the same topics. `<id>` are the last six digits of the MAC address, commands must not be sent as retained messages:

| Topic | Content |
|---|---|
| `wordclock/<id>/available` | `online` or `offline` |
| `wordclock/<id>/state` | state as JSON |
| `wordclock/<id>/update` | installed and latest version as JSON |
| `wordclock/<id>/set/update` | `install` or `check` |
| `wordclock/<id>/set/light` | `ON`, `OFF` |
| `wordclock/<id>/set/brightness` | 0 to 100 percent, for the words, day or night depending on what it is now |
| `wordclock/<id>/set/color` | colour of the words, `255,197,138` |
| `wordclock/<id>/set/effect` | name of the effect or `off` |
| `wordclock/<id>/set/word/<n>` | extra word number n of the plate, `ON`, `OFF` |
| `wordclock/<id>/set/text` | scrolling text |
| `wordclock/<id>/set/spell` | secret message |
| `wordclock/<id>/set/signal` | `washer`, `washer: Washing machine done` or `washer #7fd4ff: Washing machine done` |
| `wordclock/<id>/set/solar`, `battery`, `car` | watts, percent, percent |
| `wordclock/<id>/set/wake` | `ON`, `OFF`, a time such as `06:45`, or `stop` for today |
| `wordclock/<id>/set/timer` | minutes, `0` stops the timer |
| `wordclock/<id>/set/show`, `.../digits`, `.../temperature` | anything: show, time in digits, outside temperature |

The connection is not encrypted, so the broker should be in your own network.

## Outside temperature

Switch it on under *Outside temperature* and search for your place. *Real weather* and the pet use the same place. The clock then asks [Open-Meteo](https://open-meteo.com/) every 15 minutes, by plain
HTTP, and sends only the place, rounded to two decimals (about a kilometre). The search by name goes from your browser to the same service. If there is no answer for two
hours, the clock shows no temperature instead of an old one. Open-Meteo is free for non-commercial use, its data are licensed under CC BY 4.0.

## Development

```sh
test/run.sh                                # host tests, needs only a C++ compiler
test/run.sh accept                         # stores changed sentences in test/sentences.txt; check the diff
python3 test/mock_server.py --time 10:22   # the web page without a clock, at http://localhost:8016
python3 demo/build.py dist/site/demo       # the demo for the browser, needs Emscripten
node demo/test.js dist/site/demo           # tests it
```

The mock server uses the real settings, words, effects and drawing code. Its first start takes a moment to compile them. `--setup` starts like a new
clock, `--password` sets a password, `--new-version 1.9.9` pretends that there is an update.

The [demo](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/demo/) is the same code as WebAssembly. `demo/demo.js` answers the
requests of the page instead of a clock.

| Path | Content |
|---|---|
| `src/main.cpp` | loop task: LEDs, time, commands, flash |
| `src/leds.*` | output to the LED chain |
| `src/boot_clock.cpp` | keeps early ESP32 chips from hanging at a restart |
| `src/web.*`, `src/auth.*` | web server, passwords and sessions |
| `src/actions.*` | what the smart home addresses and MQTT can do |
| `src/mqtt_link.*`, `src/mqtt_messages.*` | connection to the broker, messages |
| `src/wifi_link.*` | WiFi, access point, setup |
| `src/plates.*` | letters, words and sentences of the plates |
| `src/renderer.*`, `src/font.*`, `src/animation.*` | what the LEDs show |
| `src/acts.*`, `src/games.*`, `src/comments.*` | ghost, pet, New Year, sunrise, weather ...; games; what the clock says by itself |
| `src/films.*`, `src/film_store.*` | own pictures and films: format, storage in a flash partition of their own |
| `src/updates.*`, `src/update_link.*` | online update: version and answer, connection |
| `src/pictures.*`, `src/scores.*` | icons, moon, holidays, energy; high scores |
| `src/reminders.*`, `src/schedule.*`, `src/sun.*` | calendar, schedule, sunrise and sunset |
| `src/weather.*`, `src/weather_link.*` | outside temperature: question and answer, connection |
| `src/settings.*`, `src/store.*` | all settings in one table, saving |
| `src/shared.h`, `src/free_memory.h` | the data that the loop task and the web server exchange; free memory |
| `lib/wled_fx` | the WLED effects |
| `legacy` | the program of 2023 by AWSW, unchanged; only the tests use it |

**Release:** change `VERSION` in `src/shared.h`, describe the version in `CHANGELOG.md` and push the tag `v<version>-rewrite`. GitHub then runs the tests, builds
the files, publishes the release and updates the installation page. `python3 scripts/release.py` makes the same files in `dist/` after `pio run`.

To add a plate, enter its letters and words **at the end** of the list in `src/plates.cpp`, its letters in `plates/own.txt` and its number in `plates/locked.txt`.
For a changed copy of one of this project's plates, [`adapt.py`](../3D%20Print%20Files/tools/README.md#other-words) does all of this. The tests find words that are not on the plate.
Existing plates are fixed: printed fronts have their letters, and clocks save their number. A test compares both with `plates/locked.txt`.

The brightness is limited to 50 of 255 (`MAX_BRIGHTNESS` in `src/settings.h`). Check the power supply before you raise it.

## Origin and licence

The WordClock 16x16 is a project by **AWSW** ([GitHub](https://github.com/AWSW-de), [Printables](https://www.printables.com/@AWSW)):
the case, the front plates and the original program. This firmware is based on that program's GPL-3 version,
received through [RiverRaid's copy](https://github.com/RiverRaid/WordClock-16x16-LED-matrix-2023) with its additions, and
is licensed under the **GNU General Public License, version 3** (GPL-3.0-only), see [`../LICENSE`](../LICENSE). It comes without any warranty.

It contains no code from the vendor's newer firmware. [`../docs/SPEC.md`](../docs/SPEC.md) lists the sources that were used.
The plates in `plates/2026*.txt` are this project's own. The other letters in `plates/` were transcribed from the published front plate models (Printables
[1125181](https://www.printables.com/model/1125181) and [768062](https://www.printables.com/model/768062), CC BY-NC 4.0).
The models themselves are not included.

| Third-party software | Licence | Use |
|---|---|---|
| [WLED 16.1](https://github.com/wled/WLED) | EUPL-1.2 | effects, in `lib/wled_fx`, changes listed there |
| [FastLED](https://github.com/FastLED/FastLED) | MIT | colour functions inside `lib/wled_fx` |
| [ESPAsyncWebServer](https://github.com/ESP32Async/ESPAsyncWebServer), [AsyncTCP](https://github.com/ESP32Async/AsyncTCP) | LGPL-3.0 | web server |
| [Arduino core for ESP32](https://github.com/espressif/arduino-esp32) | LGPL-2.1 | platform |
| [ESP-IDF](https://github.com/espressif/esp-idf) | Apache-2.0 | platform |
