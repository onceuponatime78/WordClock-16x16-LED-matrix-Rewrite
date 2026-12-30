// SPDX-License-Identifier: GPL-3.0-only
#include "settings.h"

#include <string.h>

#include <memory>

#include "comments.h"
#include "own_texts.h"
#include "plates.h"
#include "reminders.h"
#include "schedule.h"
#include "sun.h"

static const char LETTERS[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

static bool validHost(const std::string &text) {
    return !text.empty() && text.find_first_not_of(std::string(LETTERS) + "0123456789.-:") == std::string::npos;
}

static bool validBroker(const std::string &text) { return text.empty() || validHost(text); }

static bool validPlace(const std::string &text) {
    double latitude, longitude;
    return text.empty() || parsePlace(text, latitude, longitude);
}

// Pins of the ESP32 that can send and are free on usual boards. Not: 0 (button), 1 and 3 (USB), 6 to 11 (flash),
// 12 and 15 (read at the start), 34 to 39 (only inputs). The page has the same list.
static const int LED_PINS[] = {2, 4, 5, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33};

static bool validLedPin(const std::string &text) {
    int pin;
    if (!parseNumber(text, 0, 255, pin)) return false;
    for (const int known : LED_PINS)
        if (pin == known) return true;
    return false;
}

static bool validFavorites(const std::string &text) {
    return text.empty() || (text.size() == 64 && text.find_first_not_of("0123456789abcdef") == std::string::npos);
}

// A POSIX time zone such as CET-1CEST,M3.5.0,M10.5.0/3 or <+0330>-3:30
static bool validTimeZone(const std::string &text) {
    if (text.empty() || text.find_first_not_of(std::string(LETTERS) + "0123456789<>+-,./:") != std::string::npos) return false;
    size_t offset;
    if (text[0] == '<') {
        offset = text.find('>');
        if (offset == std::string::npos) return false;
        offset++;
    } else {
        offset = text.find_first_not_of(LETTERS);
        if (offset == std::string::npos || offset < 3) return false;
    }
    if (offset < text.size() && (text[offset] == '+' || text[offset] == '-')) offset++;
    return offset < text.size() && text[offset] >= '0' && text[offset] <= '9';
}

#define FIELD(name, type, access, min, max, standard) \
    {#name, Field::type, Field::access, offsetof(Settings, name), min, max, standard, nullptr, nullptr}
#define TEXT(name, access, standard, valid) \
    {#name, Field::Text, Field::access, offsetof(Settings, name), 0, sizeof(Settings::name), 0, standard, valid}
#define SWITCH(name, standard) FIELD(name, Bool, User, 0, 1, standard)
#define BRIGHTNESS(name, standard) FIELD(name, U8, User, 0, MAX_BRIGHTNESS, standard)
#define COLOR(name, standard) FIELD(name, Color, User, 0, 0xffffff, standard)
#define WORD_COLOR(n) \
    {"wordColor" #n, Field::Color, Field::User, offsetof(Settings, wordColor) + n * 4, 0, 0xffffff, 0xff3b30, nullptr, nullptr}

const Field fields[] = {
    FIELD(plate, U8, User, 0, PLATE_COUNT - 1, 0),
    SWITCH(on, true),
    SWITCH(minutes, true),
    FIELD(transition, U8, User, 0, uint32_t(Transition::Last), uint32_t(Transition::Fade)),
    COLOR(wordDay, 0xffc58a),
    COLOR(wordNight, 0xff9a3d),
    COLOR(backDay, 0x000000),
    COLOR(backNight, 0x000000),
    BRIGHTNESS(wordDayBri, 25),
    BRIGHTNESS(wordNightBri, 5),
    BRIGHTNESS(backDayBri, 5),
    BRIGHTNESS(backNightBri, 0),
    SWITCH(night, true),
    FIELD(dayStart, U16, User, 0, 1439, 7 * 60),
    FIELD(dayEnd, U16, User, 0, 1439, 22 * 60),
    SWITCH(sun, false),
    TEXT(place, User, "", validPlace),
    TEXT(placeName, User, "", nullptr),
    FIELD(sunDelay, U8, User, 0, 240, 0),
    SWITCH(random, false),

    FIELD(words, U32, User, 0, (1u << WORD_PLACES) - 1, 0),
    WORD_COLOR(0), WORD_COLOR(1), WORD_COLOR(2), WORD_COLOR(3), WORD_COLOR(4), WORD_COLOR(5),
    WORD_COLOR(6), WORD_COLOR(7), WORD_COLOR(8), WORD_COLOR(9), WORD_COLOR(10), WORD_COLOR(11),
    WORD_COLOR(12), WORD_COLOR(13), WORD_COLOR(14), WORD_COLOR(15), WORD_COLOR(16), WORD_COLOR(17),
    WORD_COLOR(18), WORD_COLOR(19), WORD_COLOR(20), WORD_COLOR(21), WORD_COLOR(22), WORD_COLOR(23),
    WORD_COLOR(24), WORD_COLOR(25), WORD_COLOR(26), WORD_COLOR(27), WORD_COLOR(28), WORD_COLOR(29),
    FIELD(boss, U8, User, 0, 2, 0),

    TEXT(ownTexts, User, "", validOwnTexts),
    FIELD(ownEvery, U8, User, 1, 60, 5),
    TEXT(reminders, User, "", validReminders),

    // Effect and palette: WLED's numbers for "Polar Lights" in the colours of "Aurora"
    SWITCH(fx, false),
    FIELD(fxId, U8, User, 0, 255, 174),
    FIELD(fxPalette, U8, User, 0, 255, 50),
    FIELD(fxSpeed, U8, User, 0, 255, 128),
    FIELD(fxIntensity, U8, User, 0, 255, 128),
    FIELD(fxC1, U8, User, 0, 255, 128),
    FIELD(fxC2, U8, User, 0, 255, 128),
    FIELD(fxC3, U8, User, 0, 31, 16),
    SWITCH(fxO1, false),
    SWITCH(fxO2, false),
    SWITCH(fxO3, false),
    COLOR(fxColor1, 0xff7a00),
    COLOR(fxColor2, 0x001a4d),
    COLOR(fxColor3, 0x00b3a4),
    BRIGHTNESS(fxBri, 15),
    SWITCH(fxEdge, true),
    SWITCH(fxNight, false),
    TEXT(fxFavorites, User, "", validFavorites),
    FIELD(fxChange, U8, User, 0, 240, 0),
    SWITCH(fxHourly, false),
    FIELD(fxShow, U8, User, 5, 120, 20),

    COLOR(textColor, 0x7fd4ff),
    BRIGHTNESS(textBri, 25),
    FIELD(textSpeed, U8, User, 1, 10, 5),
    SWITCH(digital, false),
    SWITCH(showIp, true),
    SWITCH(sandglass, false),

    SWITCH(weather, false),
    FIELD(weatherEvery, U8, User, 0, 60, 5),
    FIELD(weatherShow, U8, User, 3, 30, 8),
    SWITCH(weatherColor, true),
    SWITCH(skyFx, false),

    SWITCH(ghost, false),
    SWITCH(pacman, false),
    SWITCH(pet, false),
    SWITCH(tipsy, false),
    SWITCH(newYear, true),
    SWITCH(moody, false),
    TEXT(comments, User, "", validComments),

    SWITCH(wake, false),
    FIELD(wakeTime, U16, User, 0, 1439, 7 * 60),
    FIELD(wakeDays, U8, User, 1, 127, 31),
    FIELD(wakeLight, U8, User, 5, 60, 30),
    BRIGHTNESS(wakeBri, 40),
    SWITCH(rainWarn, false),
    FIELD(rainTime, U16, User, 0, 1439, 7 * 60),
    SWITCH(moon, false),
    SWITCH(festive, false),
    SWITCH(energy, false),
    FIELD(energyEvery, U8, User, 1, 60, 10),
    TEXT(scores, ReadOnly, "", nullptr),

    TEXT(schedule, User, "", validSchedule),
    FIELD(scheduleDone, U32, Secret, 0, UINT32_MAX, 0),
    SWITCH(updates, false),
    SWITCH(autoUpdate, false),
    TEXT(triedVersion, Secret, "", nullptr),

    TEXT(ntp, User, "pool.ntp.org", validHost),
    TEXT(tz, User, "CET-1CEST,M3.5.0,M10.5.0/3", validTimeZone),
    FIELD(offline, Bool, ReadOnly, 0, 1, false),
    {"ledPin", Field::U8, Field::User, offsetof(Settings, ledPin), 0, 33, LED_PIN, nullptr, validLedPin},

    SWITCH(mqtt, false),
    TEXT(mqttHost, User, "", validBroker),
    FIELD(mqttPort, U16, User, 1, 65535, 1883),
    TEXT(mqttUser, User, "", nullptr),
    TEXT(mqttPassword, WriteOnly, "", nullptr),

    TEXT(ssid, ReadOnly, "", nullptr),
    TEXT(wifiPassword, Secret, "", nullptr),
    TEXT(apPassword, Secret, "", nullptr),
    TEXT(password, Secret, "", nullptr),
    TEXT(token, Secret, "", nullptr),
    TEXT(sessions, Secret, "", nullptr),
};
const int fieldCount = sizeof(fields) / sizeof(fields[0]);

static char *data(Settings &s, const Field &f) { return reinterpret_cast<char *>(&s) + f.offset; }

uint32_t fieldNumber(const Settings &s, const Field &f) {
    const void *from = data(const_cast<Settings &>(s), f);
    switch (f.type) {
        case Field::Bool: return *static_cast<const bool *>(from);
        case Field::U8: return *static_cast<const uint8_t *>(from);
        case Field::U16: return *static_cast<const uint16_t *>(from);
        case Field::U32:
        case Field::Color: return *static_cast<const uint32_t *>(from);
        default: return 0;
    }
}

const char *fieldText(const Settings &s, const Field &f) { return data(const_cast<Settings &>(s), f); }

bool setField(Settings &s, const Field &f, uint32_t value) {
    if (value < f.min || value > f.max) return false;
    void *to = data(s, f);
    switch (f.type) {
        case Field::Bool: *static_cast<bool *>(to) = value; return true;
        case Field::U8: *static_cast<uint8_t *>(to) = value; return true;
        case Field::U16: *static_cast<uint16_t *>(to) = value; return true;
        case Field::U32:
        case Field::Color: *static_cast<uint32_t *>(to) = value; return true;
        default: return false;
    }
}

bool setField(Settings &s, const Field &f, const std::string &text) {
    int number;
    uint32_t color;
    bool on;
    if (f.valid && !f.valid(text)) return false;
    switch (f.type) {
        case Field::Bool: return parseBool(text, on) && setField(s, f, uint32_t(on));
        case Field::Color: return parseColor(text, color) && setField(s, f, color);
        case Field::Text:
            if (text.size() >= f.max) return false;
            strcpy(data(s, f), text.c_str());
            return true;
        default: return parseNumber(text, f.min, f.max, number) && setField(s, f, uint32_t(number));
    }
}

bool sameField(const Settings &a, const Settings &b, const Field &f) {
    return f.type == Field::Text ? !strcmp(fieldText(a, f), fieldText(b, f)) : fieldNumber(a, f) == fieldNumber(b, f);
}

Settings defaultSettings() {
    Settings s{};
    for (int i = 0; i < fieldCount; i++) {
        if (fields[i].type == Field::Text) strcpy(data(s, fields[i]), fields[i].standardText);
        else setField(s, fields[i], fields[i].standard);
    }
    return s;
}

bool changeSettings(Settings &s, const Params &params, std::string &wrong) {
    const auto copy = std::make_unique<Settings>(s);  // too large for the stack of a small task
    Settings &changed = *copy;
    for (const auto &param : params) {
        const Field *field = nullptr;
        for (int i = 0; i < fieldCount && !field; i++)
            if ((fields[i].access == Field::User || fields[i].access == Field::WriteOnly) && param.first == fields[i].name) field = &fields[i];
        if (!field || !setField(changed, *field, param.second)) {
            wrong = param.first;
            return false;
        }
    }
    if (changed.plate != s.plate && !findParam(params, "words")) changed.words = 0;  // the bits mean other words now
    const Plate &plate = plates[changed.plate];
    changed.words &= ((1u << extraWordCount(plate)) - 1) | ownPlaces(changed.ownTexts, plate);  // a deleted text is off
    s = changed;
    return true;
}

void addSettings(Json &json, const Settings &s) {
    for (int i = 0; i < fieldCount; i++) {
        const Field &f = fields[i];
        if (f.access == Field::Secret || f.access == Field::WriteOnly) continue;
        if (f.type == Field::Text) json.add(f.name, fieldText(s, f));
        else if (f.type == Field::Color) json.add(f.name, colorText(fieldNumber(s, f)));
        else if (f.type == Field::Bool) json.add(f.name, fieldNumber(s, f) != 0);
        else json.add(f.name, (int)fieldNumber(s, f));
    }
}

bool isFavorite(const Settings &s, int effect) {
    if (!*s.fxFavorites) return false;
    const char digit = s.fxFavorites[effect / 4];
    return (digit <= '9' ? digit - '0' : digit - 'a' + 10) >> effect % 4 & 1;
}
