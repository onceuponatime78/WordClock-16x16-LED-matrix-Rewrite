# WordClock 16x16 Studio

A clock that tells the time in words, with an ESP32 and 256 LEDs: a case to print yourself, and a firmware with a web interface.

[![The word clock of this project in its stand, showing IT IS TEN PAST TEN](docs/images/clock.jpg)](3D%20Print%20Files)

*Rendering of the 3D model with the front Bottom Half Clock English*

**[3D model and print files](3D%20Print%20Files)** ·
**[Parts list](3D%20Print%20Files/PARTS.md)** ·
**[Assembly with video](3D%20Print%20Files/ASSEMBLY.md)** ·
**[Printables](https://www.printables.com/model/1985629)**

> **You already have a WordClock 16x16 by [AWSW](https://www.printables.com/@AWSW)?** The firmware is compatible: it is made for the same hardware, an ESP32 with the
> LEDs on GPIO 32, so nothing has to be rebuilt, and it knows [the AWSW front plates](#front-plates) of 2023, 2024 and 2025. Tested on a real AWSW clock
> with the English plate of 2025. Only the printed parts of the two designs do not fit each other.

**[Try the demo](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/demo/)** ·
**[Install from the browser](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/)** ·
**[Download](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases)** ·
**[Installation](firmware/README.md#ready-made-files)** ·
**[Changes](firmware/CHANGELOG.md)**

## The clock to print

A flat case of 184 x 184 x 36 mm with one USB-C cable. The letters are behind a smooth, light face, stay faint and stand out when they light up.
The front can be changed without soldering.

<p>
  <img src="docs/images/photo-front.jpg" width="32%" alt="Photo of the printed clock in its stand, showing IT IS TWENTY TO TWELVE + 4 MINUTES in red">
  <img src="docs/images/photo-full-front.jpg" width="32%" alt="Photo of the clock with the front Full Front English, showing IT IS TWENTY PAST TWELVE in warm white over a blue effect">
  <img src="docs/images/photo-office.jpg" width="32%" alt="Photo of the clock with the front Office English, showing IT IS HALF PAST EIGHT + 2 MINUTES and SEND MORE COFFEE">
  <img src="docs/images/photo-back.jpg" width="32%" alt="Photo of the back with the cable, the holes for the wall and the slots for air">
  <img src="docs/images/photo-side.jpg" width="32%" alt="Photo of the flat clock from the side">
  <img src="docs/images/photo-inside.jpg" width="32%" alt="Photo of the wired carrier with the ESP32, the three clamps and the USB-C socket">
</p>

*Photos of the printed clock. Top: Bottom Half Clock, Full Front and Office in English. Below: the back, the side and the inside*

[![How the clock goes together](docs/images/assembly.webp)](3D%20Print%20Files/ASSEMBLY.md)

There are three fronts, each in English, German, Spanish, French, Italian, Dutch, Swedish and Polish:

| Front | Idea |
|---|---|
| **Bottom Half Clock** | The time is in the lower half, the day above it, with words that can be combined: TODAY or TOMORROW with PAPER BIN, BIRTHDAY or TEMPERATURE, LAUNDRY READY, WINDOW OPEN, GOOD NIGHT |
| **Full Front** | The same words, with the time spread over the whole plate |
| **Office** | Phrases for the office door, like DO NOT DISTURB or COFFEE TIME |

<p>
  <img src="docs/images/front-bottom-half-clock-english.jpg" width="32%" alt="Bottom Half Clock English at ten past ten, with TOMORROW PAPER BIN in green">
  <img src="docs/images/front-full-front-english.jpg" width="32%" alt="Full Front English at ten past ten, with GOOD MORNING in green">
  <img src="docs/images/front-office-english.jpg" width="32%" alt="Office English at ten past ten, with COFFEE TIME in green">
</p>

*Renderings of Bottom Half Clock, Full Front and Office in English, each at ten past ten with one of its other words in green*

## Front plates

Besides the three fronts above, the firmware supports the plates of AWSW, whose files are on Printables:

| Model | Front plates |
|---|---|
| [WordClock 16x16 - 2025](https://www.printables.com/model/1125181) | German, English, Spanish, French, Italian, Dutch, Swedish |
| [WordClock 16x16 - 2024](https://www.printables.com/model/768062) | Polish |
| [WordClock 16x16 LED matrix 2023-V1](https://www.printables.com/model/350568-wordclock-16x16-led-matrix-2023-v1) and [2023-V2](https://www.printables.com/model/361861-wordclock-16x16-led-matrix-2023-v2) | German, English, Dutch, Swedish |

Choose yours under *Settings → Front plate*; those of 2023 have the year in their name.

## Functions

![The web interface with a live view of the clock](docs/images/desktop.png)

<p>
  <img src="docs/images/phone-home.png" width="32%" alt="Start page on the phone">
  <img src="docs/images/phone-animation.png" width="32%" alt="Choice of the animation">
  <img src="docs/images/phone-colors.png" width="32%" alt="Colours, light appearance">
  <img src="docs/images/phone-schedule.png" width="32%" alt="Schedule for effects, colours and the display">
  <img src="docs/images/phone-pictures.png" width="32%" alt="Drawing your own pictures and films">
  <img src="docs/images/phone-fun.png" width="32%" alt="Games, pictures, quiz and more">
</p>

**Time**
- Time in words in steps of five minutes, single minutes in the last row (can be switched off)
- Time in large digits on request or every half hour
- Time from the internet with a time server and time zone of your choice, summer time included

**Colours and brightness**
- Colour and brightness of the words and of the background
- Separate colours and brightness at night, at fixed times or by sunrise and sunset
- A new colour every minute
- Schedule: another effect, another colour or display off, at the times and on the days you choose
- When the time changes: fade, falling letters, dissolve, typing or switch at once

**Animations**
- 209 effects and 73 colour palettes of [WLED](https://github.com/wled/WLED) behind the words, with speed, intensity and the other controls of each effect
- A dark edge around the words keeps the time readable
- Automatic change of the effect after a time of your choice, among all effects or only your favourites
- Show: the animation without words for a short time, on request or at every full hour

**Words and messages**

<img src="docs/images/signals.png" alt="Wake-up light, finished washing machine, warning of rain and a picture of your own on the front plate">

- 30 places per plate: up to 25 extra words and phrases, such as ALARM, BIRTHDAY or GARBAGE, and own scrolling texts in the rest, each with its own colour
- Calendar: the word for trash day lights up from the evening before in the colour of the bin, every 1 to 4 weeks; also for birthdays and single dates. Tap the word when it is done
- Your own messages as scrolling text
- Kitchen timer with a countdown in large digits or as an hourglass with running sand
- Wake-up light: a sunrise behind the words before the time to get up, on the days you choose
- Signals: a picture and a text for events at home, such as a finished washing machine or the doorbell
- Energy: solar power, house battery and car, sent by your smart home
- Warning of rain: an umbrella at the time you leave home if rain is likely
- Outside temperature every few minutes, for the place of your choice, from blue in frost to red in heat

**Fun**

<img src="docs/images/fun.png" alt="The pet, Pac-Man, the New Year countdown and Tetris on the front plate">

- New Year: countdown of the last minute of the year in large digits, then fireworks and the new year
- Secret message: the clock spells your text letter by letter with the letters of its front plate
- Games: Snake, Tetris and Pong, controlled by phone or with the arrow keys, with high scores; Pong also for two players with two phones
- Real weather: rain, snow and thunderstorms behind the words when it is like that outside
- Pac-Man eats the old time at every full hour, with a ghost behind him
- Ghost hour: at midnight, and at Halloween every hour of the evening
- Pet: a cat that drops in twice an hour during the day. It shivers in frost, sweats in the heat and sulks when nobody opens the web page for three days. At night it sleeps, and you only see it when you call it
- Your own pictures: draw with a finger on the phone and watch it live on the clock, or upload an image or an animated GIF. The browser turns it into 16 × 16 dots; logos, symbols and pixel art look best. Several pictures become a film
- Word quiz: the clock shows scrambled letters, you guess the word on the phone
- Magic ball: answers questions with yes, no or maybe
- Moon: the real moon twice an hour at night
- Holidays: a tree in Advent, snow at Christmas, a heart on Valentine's Day, eggs at Easter, a pumpkin at Halloween
- Comments: texts of your own at chosen times and days, several take turns at random
- Tipsy: in the nights to Saturday and Sunday the words stagger when the time changes

Each of them can be switched on separately and tried out at once. Only New Year is on from the start.

**Web interface**
- Live view of the clock with the letters of your front plate
- For phone and computer, dark and light, in English and German
- No app, no account, no telemetry. The only outside services are the time server, GitHub for updates and, if you switch it on, [Open-Meteo](https://open-meteo.com/) for the weather

**Smart home**
- [MQTT](firmware/README.md#mqtt-and-home-assistant): Home Assistant finds the clock by itself, with display, brightness, colour, effects, words, text, secret messages, signals, energy values, wake-up light, timer and firmware update
- Simple addresses for Home Assistant, Shelly, shortcuts and others: display, brightness, colours, words, text, animation, show, secret messages, signals, energy values, performances, games, status as JSON
- See the [list of commands](firmware/README.md#smart-home)

**WiFi, security and backup**
- Setup by phone; a new clock explains it in scrolling text
- Works without a router too, with its own WiFi
- Optional password, and a key for the smart home addresses; the browser stays signed in, also after a restart of the clock
- All settings can be saved to a file and loaded again
- Online update: the clock finds new versions on GitHub and installs them with one click, from Home Assistant or, if you like, by itself at night; if the new version does not start properly, the clock returns to the old one

## Installation

1. Connect the ESP32 by USB and open the [installation page](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/) in Chrome or Edge. Or write `wordclock-…-usb.bin` from the [releases](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases) to it yourself.
2. Connect your phone to the WiFi **WordClock** and choose your WiFi.
3. Choose your front plate in the settings.

Details, the backup of the existing firmware and building it yourself: [firmware/README.md](firmware/README.md).

## Origin and licence

The WordClock 16x16 is a project by **AWSW** ([Printables](https://www.printables.com/@AWSW), [GitHub](https://github.com/AWSW-de)). This is an
independent rebuild based on AWSW's GPL-3 program of 2023. AWSW's repository of that program is no longer online; it came here through
[RiverRaid's copy](https://github.com/RiverRaid/WordClock-16x16-LED-matrix-2023), which added the background colour and
more addresses for switching. That version is kept in [`firmware/legacy/`](firmware/legacy).

The firmware is licensed under the [GPL-3.0](LICENSE), the effects of WLED under the EUPL-1.2. The other libraries are listed in
[firmware/README.md](firmware/README.md#origin-and-licence). The 3D models of AWSW have their own licence on Printables.
The files in [`3D Print Files`](3D%20Print%20Files) are an own design and are licensed under [CC BY-NC-SA 4.0](3D%20Print%20Files/LICENSE), not under the GPL.
