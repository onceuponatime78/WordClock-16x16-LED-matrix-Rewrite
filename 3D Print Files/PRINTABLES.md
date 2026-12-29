# Text of the Printables page

The [page on Printables](https://www.printables.com/model/1985629) has this text. Change both together.

- **Name:** WordClock 16x16 Studio – LED word clock, 3 fronts, 8 languages
- **Summary:** Flat word clock to print yourself: 256 LEDs, ESP32, one USB-C cable, free firmware with web interface
- **Tags:** led, clock, ws2812b, esp32, petg, wled, homedecor, homeassistant, wordclock, wortuhr
- **Licence:** CC BY-NC-SA 4.0

---

This clock tells the time in words. It is 184 x 184 x 36 mm, stands in its stand or hangs on the wall, and needs one USB-C cable. The letters are behind a smooth, light face, stay faint and stand out when they light up.

**Everything else is on GitHub:** [parts list, assembly guide with video, firmware and editable design files](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite) · [try the firmware in your browser](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/demo/)

## Three fronts, eight languages

- **Bottom Half Clock:** the time in the lower half, the day above it, for example TODAY or TOMORROW with PAPER BIN, BIRTHDAY or TEMPERATURE
- **Full Front:** the same words, with the time spread over the whole plate
- **Office:** phrases for the office door, like DO NOT DISTURB or COFFEE TIME

Each in English, German, Spanish, French, Italian, Dutch, Polish and Swedish.

## Print settings

PETG, 0.4 mm nozzle, 0.2 mm layers, no supports. The bed has to be at least 184 x 184 mm. The 3MF files are PrusaSlicer projects for a Prusa CORE One. You need one front, the carrier and the lid; the stand is not needed on the wall.

| Part | Walls | Infill | Filament | Time |
|---|---|---|---|---|
| Front | 3 | 100 % | light for the first 0.4 mm, then black | 13.5 h |
| Carrier | 4 | 40 % | any | 6.5 h |
| Lid | 3 | 20 % | any | 4.5 h |
| Stand | 3 | 40 % | any | 1.7 h |

The front pauses for one filament change at 0.6 mm. The black has to be opaque. With the STL files, load `front-face-light.stl` and `front-mask-dark.stl` together as one object with two parts, and use at least 8 solid bottom layers.

## Main parts

Flexible 16x16 WS2812B matrix (160 x 160 mm), ESP32 board with USB-C, USB-C socket with mounting plate, two Wago 221-413 and one 221-412, M3 screws, 5 V supply with at least 3 A. The [full list](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/blob/main/3D%20Print%20Files/PARTS.md) says which dimensions matter. Some soldering is needed.

**Safety:** 5 V at 3 A can make a short circuit hot enough to burn. Wire it with the supply unplugged, measure before you switch it on, and have someone with experience look at it if you are not sure. This is a hobby project without any test or approval.

## Firmware

Free and open source (GPL-3.0): web interface, animations, calendar, weather, Home Assistant, online updates. [Install it from the browser](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/). It also runs on the WordClock 16x16 by [AWSW](https://www.printables.com/@AWSW).

## Origin

The idea of a 16x16 word clock with this matrix and an ESP32 comes from the WordClock 16x16 by AWSW, and the firmware builds on its GPL program of 2023. The case and the fronts are a design of their own; the parts do not fit the AWSW clock.

The model was designed with the help of AI (Claude, 3D Builds), then test-printed and corrected on the real clock. The pictures marked as renderings are made from the same files in Blender.
