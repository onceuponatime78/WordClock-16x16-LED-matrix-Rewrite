# Changes

This firmware has its own version numbers. They have nothing to do with the V1 to V5 of the original project.
The last number stands for corrections, the middle one for new functions, the first one for changes after which the
clock has to be set up again.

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
