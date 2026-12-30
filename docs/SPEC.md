# WordClock 16x16, GPL rebuild: functional specification

Goal: a new firmware on top of the GPL-3 sketch in `firmware/legacy/` (V1.x of 2023), with a newly designed web
interface. This document describes behaviour only. It is the only description of newer functions that may be used.

## Provenance rules

- Allowed sources: this repository (`firmware/legacy`, the photos of 2023 in its history under `Code/Images`, `firmware/plates`, `firmware/lib/wled_fx`), public library documentation, this document.
- Not allowed: the vendor's newer firmware binaries, anything decompiled or reconstructed from them, texts copied from the vendor's newer web pages.
- `firmware/plates/2025.txt` was transcribed from the published 3D models of the front plates (Printables model 1125181 by AWSW,
  CC BY-NC 4.0). `firmware/plates/2024-pl.txt` (Polish)
  comes in the same way from model 768062 (WordClock 16x16 - 2024), same author and licence. The model files are not part of the repository. The transcription contains the letters only.

## Hardware

ESP32 (4 MB flash), 256 WS2812B LEDs (GRB, 800 kHz) on GPIO 32 (setting `ledPin`), 16 x 16. LEDs run in a zigzag from the top right as seen from
the front: row 0 right to left, row 1 left to right, and so on. Brightness is limited to 50 of 255 in every mode (compile-time constant).

## Build

PlatformIO project in `firmware/`: espressif32@9.0.0 (Arduino core 4.0.0), board esp32dev, `min_spiffs.csv`,
ESP32Async/AsyncTCP@3.6.1, ESP32Async/ESPAsyncWebServer@3.12.1. Avoid more dependencies unless they
clearly save complexity. C++17, small files with clear ownership, comments only where the code is not obvious.
Web page: hand-written HTML/CSS/JS without framework and without external resources, gzipped into the firmware by a build script.

## Plates and words

- Plates: the four of 2023 (DE, EN, NL, SWE; LED tables in `firmware/legacy/Code.ino`, words are two rows high) the seven of 2025 (de, en, es, fr, it, nl, swe) and the Polish one of 2024 (pl), and the project's own ones of 2026, each in eight languages: Bottom Half Clock (`plates/2026.txt`, time in the lower half), Full Front (`plates/2026full.txt`) and Office (`plates/2026office.txt`), both with the time in the same places all over the plate. They say the time with the same sentences as the older plate of their language; the tests compare them.
- 2025 plates: store the letter grid and define words by row and text, so that positions are found in the grid, not typed in. A word that is
  not found must fail a host test (or the build). The grid is also the source of the live view in the web page. For the 2023 plates use the LED ranges of the
  GPL code; letters for the live view only where they can be derived with certainty (otherwise show lit cells without letters).
- Words are chosen so that the sentence reads from top to bottom.
- Steps of 5 minutes; optionally the remaining 1 to 4 minutes as "+ n MINUTE(N)" in the last row, singular for 1.

Phrases (row numbers from 1; H = hour, N = next hour):

| | :00 | :05 :10 :15 :20 | :25 | :30 | :35 | :40 :45 :50 :55 |
|---|---|---|---|---|---|---|
| de | ES IST H UHR (EIN UHR) | FÜNF/ZEHN/VIERTEL/ZWANZIG NACH H | FÜNF VOR HALB N | HALB N | FÜNF NACH HALB N | ZWANZIG/VIERTEL/ZEHN/FÜNF VOR N |
| en | IT IS H O'CLOCK | FIVE/TEN/QUARTER/TWENTY PAST H | TWENTY FIVE PAST H | HALF PAST H | TWENTY FIVE TO N | ... TO N |
| nl | HET IS H UUR | VIJF/TIEN/KWART OVER H, :20 TIEN VOOR HALF N | VIJF VOOR HALF N | HALF N | VIJF OVER HALF N | :40 TIEN OVER HALF N, KWART/TIEN/VIJF VOOR N |
| swe | KLOCKAN ÄR H | FEM/TIO/KVART/TJUGO ÖVER H | FEM I HALV N | HALV N | FEM ÖVER HALV N | TJUGO/KVART/TIO/FEM I N |
| fr | IL EST H HEURE(S), MIDI, MINUIT | H HEURE(S) CINQ/DIX/ET QUART/VINGT | VINGT-CINQ | ET DEMIE | N MOINS VINGT-CINQ | N MOINS VINGT/QUART/DIX/CINQ |
| it | SONO LE H, È L'UNA | H E CINQUE/DIECI/UN QUARTO/VENTI | E VENTICINQUE | E TRENTA | E TRENTACINQUE | N MENO VENTI/UN QUARTO/DIECI/CINQUE |
| es | SON LAS H, ES LA UNA | H Y CINCO/DIEZ/CUARTO/VEINTE | Y VEINTICINCO | Y MEDIA | N MENOS VEINTICINCO | N MENOS VEINTE/CUARTO/DIEZ/CINCO |
| pl | JEST H | PIĘĆ/DZIESIĘĆ/KWADRANS/DWADZIEŚCIA PO H | DWADZIEŚCIA PIĘĆ PO H | WPÓŁ DO N | ZA DWADZIEŚCIA PIĘĆ N | ZA DWADZIEŚCIA/KWADRANS/DZIESIĘĆ/PIĘĆ N |

The Polish plate has the hours only in the nominative, so PO H and WPÓŁ DO N cannot be fully grammatical. ZA is part of CZAS (row 5),
DO and PO are in row 10. The last row has MIN, no plural. DOKŁĄDNIE is spelled that way on the plate.

Where the 2023 GPL code phrases a language differently on its own plate, keep it for that plate.
HEURE is singular for UNE; no HEURES after MIDI and MINUIT. Swedish "I" must stand between the minute word and HALV or the hour.

Extra words: every meaningful additional word of a plate (for example ALARM, GEBURTSTAG, URLAUB, UPDATE, WLAN, WORDCLOCK; "GELBER SACK" spans two rows)
can be switched on with its own colour. Time words are drawn on top. Up to 25 per plate. The places up to 30 take own scrolling texts, counted from the last one (`src/own_texts.h`).
On plates with TODAY and TOMORROW the calendar adds one of them to words marked as `dated`, but none if both would apply.
On plates marked as `single` (Office) the phrases share words, so only one lights up; the calendar goes first. The setting `boss` completes phrases about BOSS, LADY or LADY BOSS.

## Functions

1. **Time**: NTP server and POSIX time zone configurable (list of common zones plus free text). After a loss of WiFi the clock goes on and reconnects.
2. **Colours**: words and background, for day and night. Option: random, well readable word colour every minute during the day.
3. **Brightness**: words and background, for day and night; day start and end in minutes; intervals over midnight work.
4. **Transitions** when the time changes: none, fade (about 0.3 s), falling letters, dissolve, typing. All other changes fade, unless "none" is chosen.
5. **Animations** with `lib/wled_fx` (see `WledFx.h`), about 40 frames per second, drawn behind the words: effect, palette, speed, intensity, three custom sliders, three
   checkboxes, three colours, brightness, dark edge around words, also at night, automatic change of the effect after n minutes (random matrix effect; Rainbow palette if the effect brings none).
   Choosing an effect loads its default values. Effect metadata uses the WLED format, the page shows only the controls an effect uses.
   Show: animation without words for n seconds, on request and optionally at every full hour (not at night).
   Without animation nothing is redrawn needlessly. Off by default.
6. **Scrolling text**: any text (UTF-8, at least the letters of all plate languages) with colour and brightness, from web page and Smart-Home URL. Never blocks the web server.
7. **Digital time**: at full and half hour for 15 s in large digits, switchable, plus a button.
   **Fun** (each one switchable, New Year on by default): ghost, pet, Pac-Man at the full hour, tipsy nights, New Year, weather behind the words, comments at chosen
   times, secret messages, three games. They start by themselves only while the clock shows the time; texts and digits wait until they are over. Alarm and firmware progress come first.
   **Pictures** (`src/pictures.*`): the icons have 16 fixed colours, one hex digit per pixel; the page has the same lists and `test/run.sh` compares them.
   Own pictures are **films** (`src/films.*`) of 1 to 42 pictures in full colours with a duration each, four places of 32 KB in the partition `spiffs`, read directly from the flash.
   The browser decodes images and GIFs and scales them down, the clock only checks and stores the finished film. Signals wait for games, texts and each other.
   **Wake-up light**: replaces everything behind the words, ignores the brightness limit and runs with the display off; ten minutes after the wake-up time it ends.
   **Outside temperature**: from Open-Meteo for the chosen place, off by default; at second 30 of every n-th minute for some seconds, with the word of the plate if it has one, and on request. Not shown if older than two hours. On plates with TODAY and TOMORROW the highest temperature of tomorrow follows for the same time, if it is known and really for tomorrow.
8. **Display on/off** as a setting.
9. **Smart-Home**: simple GET URLs on the normal port under `/do/...`, each answering with short text: display on/off, brightness override and its end, colours, extra word on/off with colour, text, effect, show, status as JSON.
   The page lists them ready to copy with the current address. With a web password they need HTTP Basic auth or a token parameter that can be renewed in the page.
10. **WiFi setup** by phone: access point "WordClock" with captive portal, network list, clear error if the connection fails, stored credentials are not deleted because the router is off:
    try again regularly and offer the access point meanwhile.
11. **Offline mode**: own access point, no router; the time is set from the browser; the clock shows it.
12. **Password** for the web page (optional): only a salted slow hash is stored, sessions with random cookie (HttpOnly, SameSite=Strict) that survive a restart, the clock stores only their hashes, delay after wrong attempts.
    Forgotten password: reset only by holding the BOOT button (GPIO 0) for 10 s, never from the network.
13. **Firmware upload** in the web page: only with a password set and a valid session. The image goes to the other partition, is checked, the old firmware stays if anything fails.
    Rollback: the new image is confirmed only after its web server runs. Progress on LEDs and page.
14. **Security**: requests that change something need POST and a custom header (Smart-Home URLs excepted), Host check against DNS rebinding, body size limit except for authorised firmware uploads.
    WiFi password and secrets are never sent to the browser. All strings are escaped in HTML and JSON.
15. **Settings** in NVS under an own namespace, one place that defines name, type, range and default. Changes are saved at most every few seconds. Factory reset. Export and import are not needed.
16. No cloud, no telemetry, nothing is installed by itself unless the user has switched that on. Looking for a new version once a day and installing it at night are off by default.
17. **Online update** (`src/update_link.*`), started by page, MQTT or `/do/update`: the clock reads `update.json` and the image from the installation page on GitHub. The address is fixed, the
    certificate is checked, so this needs no password. TLS needs about 45 KB for a moment: one connection for both files, the effect pauses, and during an installation MQTT pauses too.
18. **Schedule** (`src/schedule.*`): up to 12 entries with days, time and what changes. After a power cut the clock catches up on what it missed.
19. **Timer** in large digits or as an hourglass (`sandglass`, off by default). The sand depends only on the share of the time that is over. The last ten seconds are always digits.
20. **Demo** (`firmware/demo/`): the web page on top of the hardware independent code as WebAssembly. Nothing is stored, network and smart home are pretended.

Everything that draws runs in one task; web handlers only pass on requests.

## Web interface

The live clock is the centre: a large view of the plate with real letters, colours and glow at the top, in every section. Below it the few controls used daily (on/off, brightness, animation, show, extra words),
then sections for colours, animation, words, text, smart home and settings. Designed for phones first (390 px), good on a desktop with the clock on the left and controls on the right.
Dark by default, light variant, follows the system unless chosen. Calm and reduced, one accent colour taken from the current word colour, no template look, no emoji as icons (inline SVG).
German and English user interface, chosen by browser language and switchable. Keyboard and screen reader usable, sufficient contrast, reduced motion respected, touch targets of 44 px.
Sliders apply live without flooding the clock. Errors and lost connection are shown clearly. All texts are newly written.
About section: origin (AWSW: original project, plates, GPL code of 2023; links to github.com/AWSW-de and printables.com/@AWSW), licence GPL-3, third-party list with licences.

## Tests

Host tests (plain g++, one script, less than a minute) for: all words found on all plates, sentence for every 5 minutes on every plate printed as text and compared with an expected file,
night interval, LED mapping, singular/plural, settings parsing, UTF-8 text. A small mock server so that the page can be tried in a browser without a clock.
