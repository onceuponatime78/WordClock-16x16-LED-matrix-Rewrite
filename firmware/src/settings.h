// SPDX-License-Identifier: GPL-3.0-only
// All settings. The table in settings.cpp is the only place that defines name, type, range and default.
#pragma once
#include <stddef.h>
#include <stdint.h>

#include <string>

#include "plates.h"
#include "text_tools.h"

constexpr char AP_NAME[] = "WordClock";  // the clock's own WiFi
constexpr int MAX_BRIGHTNESS = 50;  // of 255, in every mode. 256 white LEDs at 50 already take about 3 A.

// How the words change with the time
enum class Transition : uint8_t { None, Fade, Fall, Dissolve, Type, Last = Type, Pacman };  // Pacman only at the full hour

constexpr int LED_PIN = 32;  // unless the settings say something else

struct Settings {
    uint8_t plate;
    bool on, minutes;
    uint8_t transition;  // see Transition
    uint32_t wordDay, wordNight, backDay, backNight;
    uint8_t wordDayBri, wordNightBri, backDayBri, backNightBri;  // 0..MAX_BRIGHTNESS
    bool night;
    uint16_t dayStart, dayEnd;  // minutes after midnight
    bool sun;                   // sunrise and sunset instead
    char place[24];             // latitude,longitude; for the weather, too
    char placeName[96];         // only for the page
    uint8_t sunDelay;           // the night begins so many minutes after sunset
    bool random;

    uint32_t words;  // the places that are switched on, one bit each: extra words of the plate, then own texts
    uint32_t wordColor[WORD_PLACES];
    uint8_t boss;  // see Plate::boss
    char ownTexts[512];  // see own_texts.h
    uint8_t ownEvery;    // minutes
    char reminders[640];  // see reminders.h

    bool fx;
    uint8_t fxId, fxPalette, fxSpeed, fxIntensity, fxC1, fxC2, fxC3;
    bool fxO1, fxO2, fxO3;
    uint32_t fxColor1, fxColor2, fxColor3;
    uint8_t fxBri;
    bool fxEdge, fxNight;
    uint8_t fxChange;  // minutes until the next random effect, 0 = never
    char fxFavorites[65];  // 256 bits as hex digits, effect 0 is the lowest bit of the first digit; empty = none
    bool fxHourly;
    uint8_t fxShow;  // seconds

    uint32_t textColor;
    uint8_t textBri;
    uint8_t textSpeed;  // 1..10, see STEP_MS in renderer.cpp
    bool digital, showIp;
    bool sandglass;  // the timer as an hourglass instead of digits

    bool weather;          // temperature outside, from Open-Meteo
    uint8_t weatherEvery;  // minutes, 0 = only on request
    uint8_t weatherShow;   // seconds
    bool weatherColor;     // from blue to red

    bool skyFx;            // rain, snow and thunderstorms behind the words

    bool ghost, pacman, pet, tipsy, newYear;
    bool moody;
    char comments[640];  // see comments.h

    bool wake;             // the light grows before this time
    uint16_t wakeTime;
    uint8_t wakeDays;      // bit 0 = Monday
    uint8_t wakeLight;     // minutes
    uint8_t wakeBri;
    bool rainWarn;         // umbrella in the hour after rainTime
    uint16_t rainTime;
    bool moon, festive;
    bool energy;
    uint8_t energyEvery;   // minutes
    char scores[128];      // see scores.h

    char schedule[400];     // see schedule.h
    uint32_t scheduleDone;  // minutes since 1970, local time; everything before has been carried out
    bool updates;           // look for a new version once a day
    bool autoUpdate;        // and install it at night
    char triedVersion[12];  // the last one that was installed from GitHub, see installsItself()

    char ntp[64], tz[64];
    bool offline;  // own access point instead of a router
    uint8_t ledPin;  // GPIO of the data line, see LED_PINS

    bool mqtt;
    char mqttHost[64], mqttUser[65], mqttPassword[65];
    uint16_t mqttPort;

    char ssid[33], wifiPassword[65], apPassword[65];
    char password[120];  // salted hash
    char token[33];
    char sessions[193];  // browsers that are signed in, see addSession()
};

struct Field {
    enum Type : uint8_t { Bool, U8, U16, U32, Color, Text };
    enum Access : uint8_t { User, ReadOnly, WriteOnly, Secret };  // the last two never leave the clock
    const char *name;  // in the API and in the flash, at most 15 characters
    Type type;
    Access access;
    uint16_t offset;
    uint32_t min, max, standard;  // Text: max is the size of the buffer
    const char *standardText;
    bool (*valid)(const std::string &);
};

extern const Field fields[];
extern const int fieldCount;

uint32_t fieldNumber(const Settings &s, const Field &f);
const char *fieldText(const Settings &s, const Field &f);
bool setField(Settings &s, const Field &f, uint32_t value);  // false: out of range
bool setField(Settings &s, const Field &f, const std::string &text);
bool sameField(const Settings &a, const Settings &b, const Field &f);

Settings defaultSettings();

// Changes all or nothing. On failure `wrong` is the first name that is unknown or has an invalid value.
bool changeSettings(Settings &s, const Params &params, std::string &wrong);
void addSettings(Json &json, const Settings &s);

template <size_t N>
bool copyText(char (&to)[N], const std::string &from) {
    if (from.size() >= N) return false;
    from.copy(to, from.size());
    to[from.size()] = 0;
    return true;
}

bool isFavorite(const Settings &s, int effect);
