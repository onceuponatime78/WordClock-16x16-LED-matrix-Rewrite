# Changes

This firmware has its own version numbers. They have nothing to do with the V1 to V5 of the original project.
The last number stands for corrections, the middle one for new functions, the first one for changes after which the
clock has to be set up again.

## 1.15.0

- The clock can install new versions by itself, at night between 3 and 5 o'clock. Off by default, under *Settings → Firmware*. It waits for the end of a timer, an alarm, the wake-up light or a game, and it does not try a version again that did not start properly
- One more phrase on the English Office front: PANIC TIME
- The page shows the phrases of a plate in alphabetical order

## 1.14.0

- 238 more phrases on the 24 fronts to print and on eight older plates, from words that they have already, such as GOOD DAY, CAR DOOR OPEN, NOT NOW or READY FOR THE LADY. Printed fronts get them with the update, no letter changes
- Every plate now has 30 places. Those that its phrases leave free take own scrolling texts, under *Words*: with a colour, a switch in Home Assistant and dates in the calendar. While one is on, it scrolls again and again; the interval can be chosen
- The speed of scrolling texts can be chosen, under *Text* and *Words*
- The outside temperature waits for the end of a scrolling text

## 1.13.1

- The project is now called WordClock 16x16 Studio instead of WordClock 16x16 Rewrite, also in Home Assistant. Its address on GitHub stays, so clocks go on finding updates
- New since 1.10.1: a clock of its own to print, with a case, a parts list, assembly instructions and three fronts (Bottom Half Clock, Full Front and Office) in eight languages

## 1.13.0

- The data pin of the LED matrix can be chosen under *Settings → Device*, for clocks with other wiring. It stays GPIO 32 unless you change it

## 1.12.1

- *Real weather* no longer shows rain for drizzle, which the weather service often reports while it is dry
- While rain, snow, a thunderstorm or the sunrise hides the animation, the page and Home Assistant say so, for example "Sky: rain"

## 1.12.0

- Two more kinds of front plates of this project, with the time spread over the whole plate: "Full Front" has the words of Bottom Half Clock,
  "Office" phrases for the office door: READY FOR TALK, DO NOT DISTURB, COFFEE TIME, BLAME THE WIFI, MEETING BINGO and more
- On the office plate one phrase lights up at a time, and *Words* has a choice whether the phrases mean the BOSS, the LADY or the LADY BOSS
- Bottom Half Clock, Full Front and Office in all eight languages: English, German, Spanish, French, Italian, Dutch, Swedish and Polish.
  Not every phrase found room in Spanish, French, Italian and Polish
- The outside temperature uses the largest gap between the lit words on these plates

## 1.11.0

- New front plate "Bottom Half Clock English", this project's own, with the time in the lower half and everything else above it: PAPER BIN, BIO BIN, PLASTIC BIN, TRASH, MAIL, LAUNDRY READY, CAR READY, WINDOW OPEN, GOOD NIGHT and more.
  Trash days, birthdays and holidays of the calendar light up with TODAY or TOMORROW
- On this plate the outside temperature has two parts: TODAY TEMPERATURE is the one of now, TOMORROW TEMPERATURE the highest one of tomorrow
- More reserve for sending the picture to the LEDs, against single wrong colours that flash up

## 1.10.1

- The picture of the car is more angular, the way children draw it, and easier to recognise
- The project is now a repository of its own instead of a fork. The origin names RiverRaid's additions to the program of 2023 too

## 1.10.0

- The kitchen timer as an hourglass: sand runs through the whole clock, and the last ten seconds count down in digits. Off at first,
  see *Kitchen timer*
- The front plates are now called "AWSW Deutsch", "AWSW English" and so on. Only the older ones with other letters keep their year, 2023.
  Your choice stays
- [Demo](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/demo/) in the browser, without a clock

## 1.9.1

- About 10 KB more free memory, and much more in reserve while the page is open or the clock looks for an update
- After an update the report of an old crash disappears by itself

## 1.9.0

- Online update: *Settings → Firmware* shows whether there is a newer version, and the clock downloads and installs it with one
  click. If you switch it on, the clock looks once a day. Home Assistant shows the new version too and can start the update
- Your own pictures in all colours instead of 16, and as films: up to 42 pictures one after the other, drawn by yourself, from
  several images or from an animated GIF. The pictures you already have are kept
- Schedule: at the times and on the days you choose, the clock changes the effect, the colour of the words or switches the display on or off
- The free memory shown under *Firmware* now only counts what the clock can use for everything
- There was no version 1.8.0

## 1.7.0

Everything new is off at first.

- Wake-up light: a sunrise behind the words before the wake-up time, also with the display switched off
- Signals: one of 23 pictures and a text for events at home, by MQTT, Home Assistant or `/do/signal`
- Energy: solar power, house battery and car, sent by the smart home
- Warning of rain: an umbrella in the morning if rain is likely
- Your own pictures: draw on the phone, live on the clock, or upload an image that the browser turns into 16 × 16 dots
- Word quiz and magic ball
- The real moon at night, and pictures for Advent, Christmas, Valentine's Day, Easter and Halloween
- High scores for Snake and Tetris

## 1.6.0

New page *Fun*. Everything there is off at first, except New Year. The arrow beside each entry shows it at once.

- New Year: countdown of the last minute of the year, then fireworks
- Secret messages: the clock spells a text with the letters of its front plate, also by MQTT and `/do/spell`
- Snake, Tetris and Pong, controlled by phone or keyboard; Pong for two players with two phones
- Real weather: rain, snow and thunderstorms behind the words when it is like that outside
- Pac-Man eats the old time at every full hour
- Ghost hour at midnight and on Halloween
- A pet that shivers, sweats, sleeps or sulks
- Comments: texts of your own at chosen times and days
- Tipsy: words that stagger in the nights at the weekend

## 1.5.0

- Browsers stay signed in when the clock restarts or gets an update. This holds for the six latest sign-ins, until you
  sign out or change the password. After the update to this version you have to sign in once more

## 1.4.1

- The degree sign of the outside temperature is a closed ring

## 1.4.0

- Outside temperature: shown every few minutes together with the word TEMPERATURE, coloured by temperature. Data by Open-Meteo, off by default
- Search for your place by name, also for sunrise and sunset
- Early ESP32 chips no longer hang for some seconds at every third restart. After an update such a hang brought the old
  version back
- 30 KB more free memory; many requests at the same time no longer crash the clock
- If the flash does not take a setting, the clock tries again

## 1.3.3

- MQTT needs much less memory when it connects
- If the clock crashes repeatedly while MQTT starts, MQTT stays off and the clock can still be reached
- After a crash, *Settings → Firmware* offers the report for download

## 1.3.0

- MQTT with discovery for Home Assistant: display, brightness, colour, effects, extra words, scrolling text, timer
- Kitchen timer with a countdown in large digits
- Day and night by the position of the sun
- Backup of all settings to a file and back
- Installation from the browser

## 1.2.0

- Calendar: an extra word lights up by itself on trash day, on birthdays and on other dates
- Falling letters, dissolve and typing when the time changes. If you had switched off the soft transitions, choose "Switch at once" again
- Favourite effects; the automatic change then uses only these
- `/do/word?...&on=0` also ends a reminder of the calendar

## 1.1.0

- A clock without WiFi explains the setup in scrolling text, independent of the front plate
- The mock server runs the real effects

## 1.0.0

- First version of the rebuild
