# WordClock 16x16 Rewrite

New firmware and web interface for the [WordClock 16x16 by AWSW](https://www.printables.com/@AWSW), a 3D printed clock that tells the
time in words with an ESP32 and 256 LEDs.

![The web interface with a live view of the clock](docs/images/desktop.png)

**[Try the demo](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/demo/)** ·
**[Install from the browser](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/)** ·
**[Download](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases)** ·
**[Installation](firmware/README.md#ready-made-files)** ·
**[Changes](firmware/CHANGELOG.md)**

## The clock to print

The case and the front plates are made by AWSW and are on Printables:

| Model | Front plates |
|---|---|
| [WordClock 16x16 - 2025](https://www.printables.com/model/1125181) | German, English, Spanish, French, Italian, Dutch, Swedish |
| [WordClock 16x16 - 2024](https://www.printables.com/model/768062) | Polish |
| [WordClock 16x16 LED matrix 2023-V1](https://www.printables.com/model/350568-wordclock-16x16-led-matrix-2023-v1) and [2023-V2](https://www.printables.com/model/361861-wordclock-16x16-led-matrix-2023-v2) | German, English, Dutch, Swedish |

This firmware supports the plates in this table. Choose yours under *Settings → Front plate*; those of 2023 have the year in their name.

## Functions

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

- Up to 16 extra words per plate, such as ALARM, BIRTHDAY or GARBAGE, each with its own colour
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
- Online update: the clock finds new versions on GitHub and installs them with one click, or from Home Assistant; if the new version does not start properly, the clock returns to the old one

## Installation

1. Connect the ESP32 by USB and open the [installation page](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/) in Chrome or Edge. Or write `wordclock-…-usb.bin` from the [releases](https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases) to it yourself.
2. Connect your phone to the WiFi **WordClock** and choose your WiFi.
3. Choose your front plate in the settings.

Details, the backup of the existing firmware and building it yourself: [firmware/README.md](firmware/README.md).

## Origin and licence

The WordClock 16x16 is a project by **AWSW** ([Printables](https://www.printables.com/@AWSW), [GitHub](https://github.com/AWSW-de)). This is an
independent rebuild based on AWSW's GPL-3 program of 2023. AWSW's repository of that program is no longer online; it came here through
[RiverRaid's copy](https://github.com/RiverRaid/WordClock-16x16-LED-matrix-2023), which added the background colour and
more addresses for switching. That version is kept in [`Code/`](Code/) together with its [description and photos](Code/README.md).

The firmware is licensed under the [GPL-3.0](LICENSE), the effects of WLED under the EUPL-1.2. The other libraries are listed in
[firmware/README.md](firmware/README.md#origin-and-licence). The 3D models have their own licence on Printables.
