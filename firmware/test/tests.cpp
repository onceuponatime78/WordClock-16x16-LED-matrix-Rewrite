// SPDX-License-Identifier: GPL-3.0-only
#include <math.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

#include "comments.h"
#include "films.h"
#include "font.h"
#include "games.h"
#include "led_colors.h"
#include "mqtt_messages.h"
#include "own_texts.h"
#include "plates.h"
#include "renderer.h"
#include "schedule.h"
#include "scores.h"
#include "settings.h"
#include "sketch_2023.h"
#include "sun.h"
#include "text_tools.h"
#include "updates.h"
#include "weather.h"

static int checks = 0, failures = 0;

static void check(bool good, const std::string &what) {
    checks++;
    if (good) return;
    failures++;
    printf("FAILED: %s\n", what.c_str());
}

static bool litPixel(const Renderer &r, int i) { return r.frame()[i].r || r.frame()[i].g || r.frame()[i].b; }

static const Plate &plateById(const std::string &id) {
    for (const Plate &plate : plates)
        if (id == plate.id) return plate;
    check(false, "plate " + id);
    return plates[0];
}

static std::string sentence(const Plate &plate, int hour, int minute, bool single = false) {
    return readWords(plate, timeWords(plate, hour, minute, single));
}

static void testGrids() {
    std::set<std::string> ids;
    for (const Plate &plate : plates) {
        ids.insert(plate.id);
        for (int row = 0; row < plate.letterRows; row++)
            check(decodeUtf8(plate.grid[row]).size() == SIZE, std::string(plate.id) + " row length " + plate.grid[row]);
    }
    check(ids.size() == PLATE_COUNT, "plate ids are different");

    // The grids in the program are the transcribed ones.
    const std::pair<const char *, const char *> files[] = {{"../plates/2025.txt", "2025"}, {"../plates/2024-pl.txt", "2024"}, {"../plates/2026.txt", "2026"}, {"../plates/2026full.txt", "2026full"}, {"../plates/2026office.txt", "2026office"}, {"../plates/own.txt", ""}};
    for (const auto &file : files) {
        std::ifstream in(file.first);
        std::string line;
        const Plate *plate = nullptr;
        int row = 0, sections = 0;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            if (line[0] == '[') {
                const std::string language = line.substr(1, line.size() - 2);
                plate = &plateById((language == "swe" ? "sv" : language) + file.second);
                row = 0;
                sections++;
            } else {
                check(plate && row < SIZE && line == plate->grid[row], "grid " + line);
                row++;
            }
        }
        if (*file.second) check(sections == (!strcmp(file.second, "2024") ? 1 : !strcmp(file.second, "2025") ? 7 : 8), std::string("sections in ") + file.first);
    }
}

// Printed fronts have these letters and clocks save the number of their plate: neither may ever change.
static void testLockedPlates() {
    std::ifstream in("../plates/locked.txt");
    std::string line;
    int count = 0;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream text(line);
        int number = -1;
        std::string id, letters;
        text >> number >> id >> letters;
        check(number == count++, "locked.txt: number of " + id);
        if (number < 0 || number >= PLATE_COUNT || id != plates[number].id) {
            check(false, id + " has to stay plate number " + std::to_string(number) + ", new ones belong at the end");
            continue;
        }
        if (letters == "-") continue;
        uint32_t hash = 0x811c9dc5;  // FNV-1a
        for (const char *row : plates[number].grid)
            for (; *row; row++) hash = (hash ^ uint8_t(*row)) * 0x01000193;
        char now[9];
        snprintf(now, sizeof(now), "%08x", unsigned(hash));
        check(letters == now, id + ": letters changed, but this front is fixed. A changed front has to be a new plate, see adapt.py");
    }
    check(count == PLATE_COUNT, "every plate is in locked.txt");
}

static void checkWords(const Plate &plate, const char *words) {
    Mask mask;
    std::string missing;
    check(findWords(plate, words, mask, &missing), std::string(plate.id) + ": '" + missing + "' of '" + words + "'");
}

static void testWords() {
    for (const Plate &plate : plates) {
        checkWords(plate, plate.always);
        for (const char *words : plate.hours) checkWords(plate, words);
        for (const char *words : plate.steps) checkWords(plate, words);
        for (const char *words : plate.minutes) checkWords(plate, words);
        if (plate.oneOClock) checkWords(plate, plate.oneOClock);
        checkWords(plate, plate.wifi);
        check(extraWordCount(plate) > 0, "extra words");
        for (int i = 0; i < extraWordCount(plate); i++) {
            checkWords(plate, plate.extra[i].words);
            Mask mask;
            findWords(plate, plate.extra[i].words, mask);
            check(mask.rows[0] || memcmp(&mask, "\0\0", 2) == 0, "mask");
            check(!plate.extra[i].boss || plate.boss[0], "a plate with BOSS");
        }
    }
    Mask mask;
    check(!findWords(plates[0], "1:URLAUB", mask), "a word that is not there is reported");
    check(!findWords(plateById("nl2025"), "13:UUR", mask), "an ambiguous word is reported");
}

// The words have to be read in the order of the sentence: "ZEHN VOR EINS", not "VOR ZEHN EINS".
static void testReadingOrder() {
    for (const Plate &plate : plates) {
        for (int hour = 0; hour < 24; hour++) {
            for (int minute = 0; minute < 60; minute++) {
                Mask mask = timeMask(plate, hour, minute, true);
                int lit = 0;
                for (uint16_t row : mask.rows) lit += __builtin_popcount(row);
                check(lit > 5, "something is lit");
            }
        }
    }
    const char *expected[][2] = {
        {"de2025", "ES IST FÜNF NACH HALB ZWEI"}, {"en2025", "IT IS TWENTY FIVE TO TWO"}, {"en2026", "IT IS TWENTY FIVE TO TWO"}, {"en2026full", "IT IS TWENTY FIVE TO TWO"}, {"en2026office", "IT IS TWENTY FIVE TO TWO"}, {"es2025", "SON LAS DOS MENOS VEINTICINCO"},
        {"fr2025", "IL EST DEUX HEURES MOINS VINGT-CINQ"}, {"it2025", "È L'UNA E TRENTACINQUE"}, {"nl2025", "HET IS VIJF OVER HALF TWEE"},
        {"sv2025", "KLOCKAN ÄR FEM ÖVER HALV TVÅ"}, {"pl2024", "JEST ZA DWADZIEŚCIA PIĘĆ DRUGA"}, {"de2023", "ES IST FÜNF NACH HALB ZWEI"},
        {"en2023", "IT IS TWENTY FIVE TO TWO"}, {"nl2023", "HET IS VIJF OVER HALF TWEE"}, {"sv2023", "KLOCKAN ÄR FEM ÖVER HALV TVÅ"}};
    for (const auto &pair : expected) check(sentence(plateById(pair[0]), 13, 35) == pair[1], std::string(pair[0]) + " 13:35 " + sentence(plateById(pair[0]), 13, 35));
}

static void testSingular() {
    const char *one[][3] = {{"de2025", "+ 1 MINUTE", "+ 2 MINUTEN"}, {"en2025", "+ 1 MINUTE", "+ 2 MINUTES"}, {"en2026", "+ 1 MINUTE", "+ 2 MINUTES"}, {"en2026full", "+ 1 MINUTE", "+ 2 MINUTES"}, {"en2026office", "+ 1 MINUTE", "+ 2 MINUTES"}, {"es2025", "+ 1 MINUTO", "+ 2 MINUTOS"},
                            {"fr2025", "+ 1 MINUTE", "+ 2 MINUTES"}, {"sv2025", "+ 1 MINUT", "+ 2 MINUTER"}, {"pl2024", "+ 1 MIN", "+ 2 MIN"},
                            {"de2023", "+ 1 MINUTE", "+ 2 MINUTEN"}, {"sv2023", "+ 1 MINUT", "+ 2 MINUTER"}};
    auto endsWith = [](const std::string &text, const std::string &end) {
        return text.size() > end.size() && text.compare(text.size() - end.size(), end.size(), end) == 0;
    };
    for (const auto &row : one) {
        const Plate &plate = plateById(row[0]);
        check(endsWith(sentence(plate, 9, 41, true), std::string(" ") + row[1]), std::string(row[0]) + " one minute");
        check(endsWith(sentence(plate, 9, 42, true), std::string(" ") + row[2]), std::string(row[0]) + " two minutes");
        check(sentence(plate, 9, 41, false) == sentence(plate, 9, 40, true), "minutes switched off");
    }
    const Plate &de = plateById("de2025"), &fr = plateById("fr2025");
    check(sentence(de, 13, 0) == "ES IST EIN UHR", "EIN UHR");
    check(sentence(de, 13, 5) == "ES IST FÜNF NACH EINS", "NACH EINS");
    check(sentence(fr, 1, 0) == "IL EST UNE HEURE", "UNE HEURE");
    check(sentence(fr, 2, 0) == "IL EST DEUX HEURES", "DEUX HEURES");
    check(sentence(fr, 12, 0) == "IL EST MIDI", "MIDI");
    check(sentence(fr, 23, 45) == "IL EST MINUIT MOINS QUART", "MINUIT");
    check(sentence(plateById("es2025"), 0, 35) == "ES LA UNA MENOS VEINTICINCO", "ES LA UNA");
    check(sentence(plateById("it2025"), 13, 0) == "È L'UNA", "È L'UNA");
}

// The plates of 2023 light the same LEDs as the original sketch.
static void testSketch2023() {
    std::set<std::string> names;
    for (const Plate &plate : plates) names.insert(plate.name);
    check(names.size() == std::size(plates), "every plate has a name of its own");
    const char *ids[] = {"de2023", "en2023", "nl2023", "sv2023"};
    for (int language = 0; language < 4; language++) {
        const Plate &plate = plateById(ids[language]);
        for (int time = 0; time < 24 * 60; time++) {
            const std::vector<bool> old = sketch2023::show(language, time / 60, time % 60, true);
            const Mask mask = timeMask(plate, time / 60, time % 60, true);
            std::vector<bool> now(256);
            for (int i = 0; i < 256; i++) now[ledIndex(i / SIZE, i % SIZE)] = mask.test(i / SIZE, i % SIZE);
            std::vector<bool> wanted = old;
            // The sketch lights only the last letter of the lower row of FYRA.
            if (language == 3 && old[197] && old[200]) wanted[215] = wanted[216] = wanted[217] = true;
            check(now == wanted, std::string(ids[language]) + " like the sketch at " + std::to_string(time / 60) + ":" + std::to_string(time % 60));
        }
    }
}

static void testLeds() {
    check(ledIndex(0, 0) == 15 && ledIndex(0, 15) == 0, "row 0 runs from right to left");
    check(ledIndex(1, 0) == 16 && ledIndex(1, 15) == 31, "row 1 runs from left to right");
    check(ledIndex(15, 0) == 240 && ledIndex(15, 15) == 255, "last row");
    std::set<int> all;
    for (int i = 0; i < 256; i++) all.insert(ledIndex(i / 16, i % 16));
    check(all.size() == 256 && *all.begin() == 0 && *all.rbegin() == 255, "every LED once");
}

static void testDay() {
    Settings s = defaultSettings();
    auto day = [&s](int minute) { return isDay(dayTimes(s, 0, 0), minute); };
    s.dayStart = 7 * 60, s.dayEnd = 22 * 60;
    check(!day(419) && day(420) && day(1319) && !day(1320) && !day(0), "day from 7 to 22");
    s.dayStart = 10 * 60, s.dayEnd = 90;
    check(day(0) && day(89) && !day(90) && !day(599) && day(600) && day(1439), "day over midnight");
    s.dayEnd = s.dayStart;
    check(day(0) && day(700), "same start and end: always day");
    s.dayEnd = 90, s.night = false;
    check(day(300), "night mode switched off");

    auto near = [](const char *place, int date, int offset, int rise, int set) {
        double latitude, longitude;
        check(parsePlace(place, latitude, longitude), place);
        const DayTimes t = sunTimes(latitude, longitude, date, offset);
        check(abs(t.start - rise) <= 4 && abs(t.end - set) <= 4, std::string("sun in ") + place + ": " + std::to_string(t.start) + " " + std::to_string(t.end));
    };
    near("52.52,13.4", dayNumber(2026, 12, 25), 60, 8 * 60 + 16, 15 * 60 + 57);
    near("52.52,13.4", dayNumber(2026, 6, 21), 120, 4 * 60 + 43, 21 * 60 + 33);
    near("-33.87,151.21", dayNumber(2026, 12, 21), 660, 5 * 60 + 41, 20 * 60 + 5);
    near("40.71,-74.01", dayNumber(2026, 3, 20), -240, 7 * 60 + 0, 19 * 60 + 8);
    check(sunTimes(69.65, 18.96, dayNumber(2026, 12, 21), 60).start < 0 && !isDay({-1, -1}, 720), "polar night");
    const DayTimes summer = sunTimes(69.65, 18.96, dayNumber(2026, 6, 21), 120);
    check(isDay(summer, 0) && isDay(summer, 720), "midnight sun");
    check(sunTimes(90, 0, 20000, 0).start >= -1, "pole");

    s = defaultSettings();
    s.sun = true;
    check(!isDay(dayTimes(s, 20812, 60), 419) && isDay(dayTimes(s, 20812, 60), 420), "without a place: the fixed times");
    std::string wrong;
    check(changeSettings(s, {{"place", "52.52,13.4"}, {"sunDelay", "60"}}, wrong), "accepts a place");
    const DayTimes late = dayTimes(s, 20812, 60);
    check(abs(late.start - 496) <= 4 && abs(late.end - 1017) <= 4, "night begins an hour after sunset");
    changeSettings(s, {{"place", "64.1,-21.9"}, {"sunDelay", "240"}}, wrong);
    check(isDay(dayTimes(s, dayNumber(2026, 6, 21), 0), 120), "no night left");
    for (const char *bad : {"52.52", "91,0", "0,181", "a,b", "1,2,3", "1, 2", ",", "1,", "nan,1", "1-,2"})
        check(!changeSettings(s, {{"place", bad}}, wrong), std::string("refuses place ") + bad);
}

static void testSettings() {
    Settings s = defaultSettings();
    std::string wrong;
    std::set<std::string> names;
    for (int i = 0; i < fieldCount; i++) {
        names.insert(fields[i].name);
        check(strlen(fields[i].name) <= 15, std::string("short name ") + fields[i].name);
        if (fields[i].valid) check(fields[i].valid(fields[i].type == Field::Text ? fields[i].standardText : std::to_string(fields[i].standard)), std::string("valid default ") + fields[i].name);
    }
    check((int)names.size() == fieldCount, "setting names are different");
    check(s.wordDayBri == 25 && s.dayStart == 420 && !strcmp(s.ntp, "pool.ntp.org") && s.wordColor[15] == 0xff3b30, "defaults");

    check(changeSettings(s, parseForm("wordDay=%23FF8000&dayStart=390&fx=on&wordColor15=010203"), wrong), "change");
    check(s.wordDay == 0xff8000 && s.dayStart == 390 && s.fx && s.wordColor[15] == 0x010203 && s.wordColor[14] == 0xff3b30, "changed values");
    check(!changeSettings(s, parseForm("dayEnd=100&wordDayBri=51"), wrong) && wrong == "wordDayBri" && s.dayEnd == 1320, "all or nothing");
    for (const char *bad : {"dayStart=1440", "dayStart=-1", "dayStart=", "dayStart=7x", "wordDay=12345", "wordDay=gggggg", "on=maybe", "boss=3", "plate=99999999999",
                            "nothing=1", "soft=1", "transition=5", "fxFavorites=12", "fxFavorites=g", "reminders=x", "password=x", "token=x", "sessions=x", "ssid=x", "offline=1", "wifiPassword=x", "tz=", "tz=Berlin", "tz=C1", "tz=CET-1;x", "ntp=", "ntp=a%20b", "ntp=%3Cb%3E"})
        check(!changeSettings(s, parseForm(bad), wrong), std::string("refuses ") + bad);
    check(!changeSettings(s, {{"plate", std::to_string(PLATE_COUNT)}}, wrong), "refuses a plate behind the last one");
    for (const char *good : {"tz=UTC0", "tz=%3C%2B0330%3E-3%3A30", "tz=EST5EDT%2CM3.2.0%2CM11.1.0", "ntp=192.168.1.1", "ntp=fritz.box"})
        check(changeSettings(s, parseForm(good), wrong), std::string("accepts ") + good);
    check(!changeSettings(s, {{"ntp", std::string(64, 'a')}}, wrong) && changeSettings(s, {{"ntp", std::string(63, 'a')}}, wrong), "length of texts");

    changeSettings(s, parseForm("words=3"), wrong);
    changeSettings(s, parseForm("plate=1"), wrong);
    check(s.words == 0, "another plate has other extra words");
    changeSettings(s, parseForm("plate=2&words=5"), wrong);
    check(s.words == 5, "a backup brings the plate and its words");
    check(changeSettings(s, parseForm("mqttPassword=secret0&mqttHost=homeassistant.local&mqttPort=1884"), wrong) && !strcmp(s.mqttPassword, "secret0") && s.mqttPort == 1884, "MQTT settings");
    check(!changeSettings(s, parseForm("mqttPort=0"), wrong) && !changeSettings(s, parseForm("mqttHost=a%20b"), wrong) && changeSettings(s, parseForm("mqttHost="), wrong), "MQTT limits");
    check(s.ledPin == 32 && changeSettings(s, parseForm("ledPin=16"), wrong) && s.ledPin == 16, "LED pin");
    for (const char *pin : {"0", "1", "3", "6", "11", "12", "15", "20", "34", "39", "255", "", "x"})
        check(!changeSettings(s, parseForm(std::string("ledPin=") + pin), wrong) && s.ledPin == 16, std::string("no LEDs on pin ") + pin);

    copyText(s.wifiPassword, "secret1"), copyText(s.password, "secret2"), copyText(s.token, "secret3"), copyText(s.apPassword, "secret4"), copyText(s.sessions, "secret5"), copyText(s.ssid, "a\"b<\n");
    Json json;
    addSettings(json, s);
    check(json.str().find("secret") == std::string::npos, "no secrets in the JSON");
    check(json.str().find("\"ssid\":\"a\\\"b<\\u000a\"") != std::string::npos, "escaped text in the JSON");
    check(json.str().find("\"wordDay\":\"#ff8000\"") != std::string::npos && json.str().find("\"fx\":true") != std::string::npos, "values in the JSON");
}

static void testTextTools() {
    const Params p = parseForm("a=1&b=x+y%26z&c&=q&d=%C3%84%zz%4");
    check(p.size() == 5 && *findParam(p, "b") == "x y&z" && findParam(p, "c")->empty() && *findParam(p, "d") == "Ä%zz%4" && !findParam(p, "e"), "form");
    check(parseForm("").empty() && parseForm("&&").empty(), "empty form");
    for (const char *host : {"192.168.4.1", "192.168.1.20:80", "wordclock", "WordClock.local", "wordclock.local:80", "wordclock.fritz.box"})
        check(hostAllowed(host, "wordclock"), std::string("host ") + host);
    for (const char *host : {"", "evil.com", "wordclock.evil.com", "wordclock.local.evil.com", "192.168.1.2.evil.com", "xwordclock", "captive.apple.com"})
        check(!hostAllowed(host, "wordclock"), std::string("foreign host ") + host);
    check(decodeBase64("dXNlcjpwYXNzd8O2cmQ=") == "user:passwörd" && decodeBase64("").empty(), "base64");
    const auto key = [](char c) { return std::string(32, c); };
    std::string signedIn;
    for (char c = 'a'; c <= 'g'; c++) signedIn = addSession(signedIn, key(c));
    check(signedIn.size() == 192 && signedIn.size() < sizeof(Settings::sessions) && !hasSession(signedIn, key('a')) && hasSession(signedIn, key('b')) && hasSession(signedIn, key('g')), "six sessions");
    signedIn = removeSession(signedIn, key('d'));
    check(signedIn.size() == 160 && !hasSession(signedIn, key('d')) && hasSession(signedIn, key('c')) && hasSession(signedIn, key('e')), "signed out");
    check(!hasSession("", "") && !hasSession(signedIn, "") && !hasSession(signedIn, "b") && !hasSession(signedIn, std::string(16, 'b') + std::string(16, 'c')), "no session");
    check(sameSecret("abc", "abc") && !sameSecret("abc", "abd") && !sameSecret("abc", "ab") && !sameSecret("", "a"), "secrets");
    using Codes = std::vector<uint32_t>;
    check(decodeUtf8("AÄ€😀") == Codes({'A', 0xC4, 0x20AC, 0x1F600}), "UTF-8");
    check(decodeUtf8("\xC3") == Codes({0xFFFD}) && decodeUtf8("\xC3" "A") == Codes({0xFFFD, 'A'}) && decodeUtf8("\xFF" "A") == Codes({0xFFFD, 'A'}), "broken UTF-8");
}

static void testFont() {
    for (const Plate &plate : plates)
        for (int row = 0; row < plate.letterRows; row++)
            for (uint32_t code : decodeUtf8(plate.grid[row])) check(hasGlyph(code), "letter " + std::to_string(code) + " on " + plate.id);
    for (uint32_t code = 0x20; code < 0x7f; code++)
        if (!strchr("^`{}~", code)) check(hasGlyph(code), "ASCII " + std::to_string(code));
    for (uint32_t code : decodeUtf8("äöüßéèêëàâçîïôûùñáíóúåąćęłńóśźżĄĆĘŁŃÓŚŹŻ€°„“–")) check(hasGlyph(code), "letter " + std::to_string(code));
    for (uint32_t code = 0xC0; code < 0x180; code++) check(hasGlyph(code), "Latin letter " + std::to_string(code));
    check(textColumns("ą") == textColumns("Ą") && textColumns("ä") == textColumns("Ä"), "small letters become capitals");
    // All letters with accents differ from each other and from the plain letter.
    std::set<std::vector<uint16_t>> shapes;
    const std::vector<std::string> letters = {"A", "Ä", "Å", "À", "Ą", "C", "Ç", "Ć", "E", "È", "É", "Ê", "Ë", "Ę", "L", "Ł", "N", "Ñ", "Ń", "O", "Ö", "Ó", "S", "Ś", "ß", "U", "Ü", "Z", "Ź", "Ż", "I", "Í", "1"};
    for (const std::string &letter : letters) shapes.insert(textColumns(letter));
    check(shapes.size() == letters.size(), "all letters look different");
    check(textColumns("😀") == textColumns("?") && textColumns("").empty(), "unknown letters");
    int lit = 0;
    for (uint16_t row : digitalTime(23, 59).rows) lit += __builtin_popcount(row);
    check(lit > 60 && !digitalTime(12, 34).rows[7] && !digitalTime(12, 34).rows[8], "large digits");
}

static int litPixels(const Renderer &renderer) {
    return std::count_if(renderer.frame(), renderer.frame() + Renderer::PIXELS, [](const Rgb &p) { return p.r || p.g || p.b; });
}

static void testRenderer() {
    Settings s = defaultSettings();
    static Renderer r;
    static uint32_t effect[Renderer::PIXELS];
    std::fill(effect, effect + Renderer::PIXELS, 0xffffff);
    Moment m{0xffffff00u, true, 10, 1, 0, 7};  // the milliseconds overflow during the test
    auto step = [&](uint32_t ms) {
        m.now += ms;
        const bool animated = r.update(m);
        return r.compose(animated ? effect : nullptr);
    };
    r.configure(s);
    step(0);
    step(150);
    check(r.moving(), "fades in");
    step(200);
    check(!r.moving() && r.sentence() == "ES IST ZEHN UHR + 1 MINUTE", "shows the time: " + r.sentence());
    check(litPixels(r) == 20, "only the letters of the sentence are lit");
    check(!step(23) && !step(5000), "nothing changes without a reason");

    m.minute = 5, m.second = 1;
    check(step(23) || step(100), "next sentence");
    step(400);
    check(r.sentence() == "ES IST FÜNF NACH ZEHN", "five past");

    s.backDay = 0x0000ff, s.words = 1;
    r.configure(s);
    step(0), step(400);
    check(litPixels(r) == 256 && r.frame()[0].r > 0 && r.frame()[0].b < r.frame()[0].r && r.frame()[15].b > 0, "background and extra word");
    s.wordDay = 0xffffff, s.wordDayBri = MAX_BRIGHTNESS, s.fx = true, s.fxBri = MAX_BRIGHTNESS;
    r.configure(s);
    step(0), step(400);
    check(r.moving(), "animation");
    for (int i = 0; i < Renderer::PIXELS; i++) check(r.frame()[i].r <= MAX_BRIGHTNESS && r.frame()[i].g <= MAX_BRIGHTNESS && r.frame()[i].b <= MAX_BRIGHTNESS, "never too bright");
    check(r.frame()[3 * 16 + 2].r == MAX_BRIGHTNESS && r.frame()[3 * 16 + 13].r < MAX_BRIGHTNESS / 4, "dark edge");
    r.limitBrightness(5);
    step(0), step(400);
    check(r.frame()[3 * 16 + 2].r == 5 && r.frame()[3 * 16 + 14].r == 5, "brightness limit");
    r.limitBrightness(-1);

    m.hour = 23;
    step(0), step(400);
    check(r.isNight() && !r.moving(), "no animation at night");
    m.hour = 10;

    s = defaultSettings();
    s.transition = 0;
    r.configure(s);
    r.showText("Hi", 0xff0000, 100);
    step(0);
    int most = 0, steps = 0;
    while (r.moving() && steps < 1000) {
        step(30);
        most = std::max(most, litPixels(r));
        steps++;
    }
    check(most > 15 && steps > 30 && steps < 200, "text runs through and ends");
    check(r.sentence() == "ES IST FÜNF NACH ZEHN", "back to the time");

    s.digital = s.fxHourly = true;
    r.configure(s);
    step(0);
    m.hour = 11, m.minute = 0, m.second = 0;
    step(23);
    check(r.sentence().empty() && !r.moving(), "digital time at the full hour");
    step(15100);
    check(r.moving() && litPixels(r) == 256, "then the show");
    step(s.fxShow * 1000);
    check(!r.moving() && !r.sentence().empty(), "then the words");
    r.showAnimation(10), step(0);
    check(r.moving(), "show on request");
    r.showAnimation(0), step(0);
    check(!r.moving(), "show stopped");

    s.on = false;
    r.configure(s);
    r.showText("Hi", 0xffffff, 50);
    step(23);
    check(litPixels(r) == 0 && !r.moving(), "display off");

    static Renderer fresh;
    s = defaultSettings();
    s.digital = true;
    fresh.configure(s);
    Moment boot{1000, false, 1, 0, 0, 1};
    fresh.update(boot), fresh.compose(nullptr);
    boot.now += 400;
    fresh.update(boot), fresh.compose(nullptr);
    check(litPixels(fresh) == 4, "WLAN while there is no time");
    boot.timeValid = true, boot.hour = 12;
    fresh.update(boot);
    check(!fresh.sentence().empty(), "no digital time right after the start");

    std::set<uint32_t> colors;
    for (int hue = 0; hue < 360; hue++) {
        const Rgb c = ledColor(readableColor(hue), 255);
        check(0.21 * c.r + 0.72 * c.g + 0.07 * c.b > 90, "readable colour " + std::to_string(hue));
        colors.insert(readableColor(hue));
    }
    check(colors.size() > 200, "many colours");
}

// A new clock without time explains the setup in scrolling text, again and again, on every plate the same.
static void testSetupText() {
    static Renderer clocks[2];
    for (int i = 0; i < 2; i++) {
        Settings s = defaultSettings();
        s.plate = i;
        clocks[i].configure(s);
        clocks[i].setStatus(Renderer::Status::Setup);
    }
    Moment m{};
    int lit = 0;
    bool same = true, moving = true;
    for (m.now = 1000; m.now < 60000; m.now += 23) {
        for (Renderer &r : clocks) r.update(m), r.compose(nullptr);
        same &= std::equal(clocks[0].frame(), clocks[0].frame() + Renderer::PIXELS, clocks[1].frame());
        moving &= clocks[0].moving();
        if (m.now > 40000) lit += litPixels(clocks[0]) > 0;
    }
    check(same, "setup text does not depend on the plate");
    check(moving && lit > 400, "setup text is repeated");

    // Without the router a clock that is already set up shows a shorter text.
    auto frames = [](const char *ssid) {
        Renderer clock;
        Settings s = defaultSettings();
        copyText(s.ssid, ssid);
        clock.configure(s);
        clock.setStatus(Renderer::Status::Setup);
        Moment moment{};
        std::vector<Rgb> all;
        for (moment.now = 1000; moment.now < 9000; moment.now += 60) {
            clock.update(moment), clock.compose(nullptr);
            all.insert(all.end(), clock.frame(), clock.frame() + Renderer::PIXELS);
        }
        return all;
    };
    check(!(frames("") == frames("Home")), "different text with and without a stored WiFi");

    Renderer &r = clocks[0];
    r.showText("Hi", 0x00ff00, 50);
    bool green = false;
    const uint32_t end = m.now + 5000;
    for (; m.now < end; m.now += 23) {
        r.update(m), r.compose(nullptr);
        green |= std::any_of(r.frame(), r.frame() + Renderer::PIXELS, [](const Rgb &p) { return p.g && !p.r; });
    }
    check(green, "another text comes first");
    r.update(m), r.compose(nullptr);
    check(litPixels(r) > 0 && r.moving(), "then the setup text again");

    m.timeValid = true, m.hour = 13;
    r.update(m), r.compose(nullptr);
    check(!r.sentence().empty(), "the time ends the setup text at once");
}

static void testReminders() {
    check(dayNumber(1970, 1, 1) == 0 && dayNumber(2000, 3, 1) == 11017 && dayNumber(2026, 12, 25) == 20812, "day numbers");
    auto one = [](const std::string &text) {
        std::vector<Reminder> list;
        check(parseReminders(text, list) && list.size() == 1, "reads " + text);
        return list.empty() ? Reminder() : list[0];
    };
    const int tuesday = dayNumber(2026, 12, 29);
    Reminder r = one("GARBAGE,2,20261229,-360,540,ffd400");
    check(!r.activeAt(tuesday - 1, 1079) && r.activeAt(tuesday - 1, 1080) && r.activeAt(tuesday - 1, 1439), "starts on the evening before");
    check(r.activeAt(tuesday, 0) && r.activeAt(tuesday, 539) && !r.activeAt(tuesday, 540) && !r.activeAt(tuesday, 1200), "ends in the morning");
    check(!r.activeAt(tuesday + 7, 100) && r.activeAt(tuesday + 14, 100) && r.activeAt(tuesday + 13, 1200) && !r.activeAt(tuesday - 14, 100), "every 2 weeks from the first date on");
    r = one("GARBAGE,1,20261229,480,1440,ffd400");
    check(r.activeAt(tuesday + 7, 1439) && !r.activeAt(tuesday + 8, 0) && !r.activeAt(tuesday + 6, 1000), "every week, whole day");
    r = one("BIRTHDAY,0,20270101,0,1440,ff0000");
    check(r.activeAt(dayNumber(2027, 1, 1), 5) && !r.activeAt(dayNumber(2028, 1, 1), 5), "once");
    r = one("BIRTHDAY,12,19800101,-60,1440,ff0000");
    check(r.activeAt(dayNumber(2026, 12, 31), 1390) && r.activeAt(dayNumber(2030, 1, 1), 5) && !r.activeAt(dayNumber(2030, 1, 2), 5), "every year, over new year");
    r = one("BIRTHDAY,12,20240229,0,1440,ff0000");
    check(r.activeAt(dayNumber(2028, 2, 29), 5) && !r.activeAt(dayNumber(2028, 2, 28), 5) && r.activeAt(dayNumber(2027, 2, 28), 5), "29 February");
    for (const char *bad : {";", "A", "A,1,20261229,0,1,ff", ",1,20261229,0,1,ffffff", "A,5,20261229,0,1,ffffff", "A,1,20260231,0,1,ffffff", "A,1,20261300,0,1,ffffff", "A,1,20260010,0,1,ffffff",
                            "A,1,20261229,5,5,ffffff", "A,1,20261229,-1441,5,ffffff", "A,1,20261229,0,1441,ffffff", "A,1,20261229,0,1,ffffff;", "A\n,1,20261229,0,1,ffffff"})
        check(!validReminders(bad), std::string("refuses reminder ") + bad);
    std::string many = "A,1,20261229,0,1,ffffff";
    for (int i = 1; i < MAX_REMINDERS; i++) many += ";A,1,20261229,0,1,ffffff";
    check(validReminders(many) && !validReminders(many + ";A,1,20261229,0,1,ffffff"), "number of reminders");

    static Renderer clock;
    Settings s = defaultSettings();
    s.plate = 1, s.transition = 0;
    copyText(s.reminders, "GARBAGE,1,20261229,-360,540,00ff00;GARBAGE,2,20261229,-360,540,0000ff;NOTHING,1,20261229,-360,540,0000ff");
    clock.configure(s);
    Moment m{1000, true, 17, 59, 0, 1, tuesday - 1};
    auto at = [&](int day, int hour, int minute) {
        m.now += 60000, m.day = day, m.hour = hour, m.minute = minute;
        clock.update(m), clock.compose(nullptr);
        int green = 0, blue = 0;
        for (int i = 0; i < Renderer::PIXELS; i++) green += clock.frame()[i].g && !clock.frame()[i].r, blue += clock.frame()[i].b && !clock.frame()[i].r;
        return green * 100 + blue;
    };
    check(at(tuesday - 1, 17, 59) == 0 && !clock.remindedWords(), "not yet");
    check(at(tuesday - 1, 18, 0) == 403 || at(tuesday - 1, 18, 0) == 304, "two bins share the letters of GARBAGE");
    const int word = __builtin_ctz(clock.remindedWords());
    check(!strcmp(plates[1].extra[word].name, "GARBAGE"), "tells the word");
    clock.dismissReminder(word);
    check(at(tuesday - 1, 18, 1) == 0 && at(tuesday, 8, 0) == 0, "done");
    at(tuesday, 9, 0);
    check(at(tuesday + 6, 18, 0) == 700, "comes back at the next date, one bin only");
    check(at(tuesday + 7, 9, 0) == 0, "over");
    at(tuesday + 13, 18, 0), clock.dismissReminder(word);
    s.wordDay = 0xff0000, clock.configure(s);
    check(at(tuesday + 13, 18, 1) == 0, "other settings keep it done");
    copyText(s.reminders, "GARBAGE,1,20261229,-360,540,00ff00");
    clock.configure(s);
    check(at(tuesday + 13, 18, 2) == 700, "a changed calendar counts afresh");
}

// Time and extra words are mixed on these plates: a gap has to stay between them, or they read as one word.
static void testSpreadPlates() {
    for (const Plate &plate : plates) {
        if (!strstr(plate.id, "2026")) continue;
        std::vector<std::pair<std::string, std::string>> phrases;
        for (int i = 0; i < extraWordCount(plate); i++)
            for (int boss = 0; boss < (plate.extra[i].boss ? 3 : 1); boss++)
                phrases.emplace_back(plate.extra[i].name, plate.extra[i].words + (plate.extra[i].boss ? std::string(" ") + plate.boss[boss] : ""));
        for (const auto &phrase : phrases) {
            std::string wanted = phrase.first;
            const size_t at = wanted.find("BOSS");
            if (at != std::string::npos && phrase.second.find(":LADY") != std::string::npos) wanted.replace(at, 4, phrase.second.find(":BOSS") != std::string::npos ? "LADY BOSS" : "LADY");
            check(readWords(plate, {phrase.second.c_str()}) == wanted, std::string(plate.id) + ": order of " + wanted);
        }
        if (plate.today) phrases.emplace_back("today", plate.today), phrases.emplace_back("tomorrow", plate.tomorrow);
        for (const auto &phrase : phrases) {
            checkWords(plate, phrase.second.c_str());
            Mask words;
            findWords(plate, phrase.second.c_str(), words);
            bool apart = true;
            for (int time = 0; time < 24 * 60; time++) {
                const Mask mask = timeMask(plate, time / 60, time % 60, true);
                for (int row = 0; row < SIZE; row++) apart = apart && !((mask.rows[row] | mask.rows[row] << 1 | mask.rows[row] >> 1) & words.rows[row]);
            }
            check(apart, std::string(plate.id) + ": gap around " + phrase.first);
        }
    }
}

// Every language says the time as on its older plate, and the own plates of one language say the same.
static void testSameSentences() {
    for (const Plate &plate : plates) {
        const std::string id = plate.id;
        if (id.find("2026") != 2) continue;
        const std::string language = id.substr(0, 2);
        const Plate &old = plateById(language + (language == "pl" ? "2024" : "2025"));
        for (int time = 0; time < 24 * 60; time += 5) {
            const std::string text = sentence(plate, time / 60, time % 60);
            check(text == sentence(old, time / 60, time % 60), id + " " + text);
        }
        if (!plate.today) continue;
        for (int i = 0; i < extraWordCount(plate); i++)
            for (const char *day : {plate.today, plate.tomorrow})
                if (plate.extra[i].dated || isTemperature(plate.extra[i]))
                    check(readWords(plate, {day, plate.extra[i].words}) == readWords(plate, {day}) + " " + plate.extra[i].name, id + ": " + readWords(plate, {day, plate.extra[i].words}));
    }
}

// The plate for the office: one phrase at a time, about the BOSS, the LADY or the LADY BOSS.
static void testOffice() {
    const int tuesday = dayNumber(2026, 12, 29);
    int plate = 0;
    while (strcmp(plates[plate].id, "en2026office")) plate++;
    const Plate &own = plates[plate];
    auto bit = [&](const char *name) {
        int i = 0;
        while (strcmp(own.extra[i].name, name)) i++;
        return 1 << i;
    };
    static Renderer clock;
    Settings s = defaultSettings();
    s.plate = plate, s.transition = 0;
    Moment m{1000, true, 10, 0, 0, 1, tuesday};
    auto shows = [&](const char *words) {
        clock.configure(s);
        m.now += 60000, clock.update(m), clock.compose(nullptr);
        Mask mask = timeMask(own, 10, 0, s.minutes);
        findWords(own, words, mask);
        for (int i = 0; i < Renderer::PIXELS; i++)
            if (mask.test(i / SIZE, i % SIZE) != litPixel(clock, i)) return false;
        return true;
    };
    check(shows(""), "only the time");
    s.words = bit("BLAME THE BOSS");
    check(shows("5:BLAME 6:THE 11:BOSS"), "BLAME THE BOSS");
    s.boss = 1;
    check(shows("5:BLAME 6:THE 8:LADY"), "BLAME THE LADY");
    s.boss = 2;
    check(shows("5:BLAME 6:THE 8:LADY 11:BOSS"), "BLAME THE LADY BOSS");
    s.words = bit("COFFEE TIME") | bit("SEND HELP");
    check(shows("10:COFFEE 14:TIME"), "never two phrases");
    copyText(s.reminders, "PIZZA TIME,1,20261229,0,1440,00ff00");
    check(shows("8:PIZZA 14:TIME"), "the calendar goes first");
    clock.dismissReminder(8);
    check(shows("10:COFFEE 14:TIME"), "and then the chosen phrase again");
}

// Texts of the owner in the places that the phrases leave free
static void testOwnTexts() {
    const Plate &plate = plateById("en2026office");
    const int number = &plate - plates, count = extraWordCount(plate), tuesday = dayNumber(2026, 12, 29);
    for (const Plate &other : plates) check(extraWordCount(other) <= MAX_PHRASES && MAX_PHRASES < WORD_PLACES, "free places");
    check(ownText("ONE\n\nTHREE", plate, 29) == "ONE" && ownText("ONE\n\nTHREE", plate, 28).empty() && ownText("ONE\n\nTHREE", plate, 27) == "THREE" && ownText("ONE", plate, 28).empty(), "one line for each place, from the end");
    check(ownText("A\nB\nC\nD\nE\nF\nG", plate, count).size() == 1 && ownText("A\nB\nC\nD\nE\nF\nG", plate, count - 1).empty(), "phrases go first");
    check(ownPlaces("ONE\n\nTHREE", plate) == (1u << 29 | 1u << 27) && ownKey(29) == "#1" && ownKey(27) == "#3", "places");
    check(validOwnTexts("") && validOwnTexts("Käse, bitte;\n") && !validOwnTexts("a\tb") && validOwnTexts(std::string(29, '\n')) && !validOwnTexts(std::string(30, '\n')), "valid texts");

    Settings s = defaultSettings();
    std::string wrong;
    const std::string change = "plate=" + std::to_string(number) + "&ownTexts=ONE%0ATWO&words=" + std::to_string(1u << 29 | 1u << 28 | 1u << 27 | 1);
    check(changeSettings(s, parseForm(change), wrong) && s.words == (1u << 29 | 1u << 28 | 1), "a place without text cannot be on " + wrong);
    check(changeSettings(s, parseForm("ownTexts=ONE"), wrong) && s.words == (1u << 29 | 1), "a deleted text is off");
    check(!changeSettings(s, parseForm("words=1073741824"), wrong) && !changeSettings(s, parseForm("textSpeed=0"), wrong) && !changeSettings(s, parseForm("textSpeed=11"), wrong), "limits");

    // Counts how long a text is on the clock and when the next one begins.
    auto run = [&](Settings wanted, int from, int seconds) {
        static Renderer clock;
        clock = Renderer();
        Settings off = wanted;
        off.words = 0;
        clock.configure(off);
        std::vector<int> starts;
        int length = 0;
        for (int ms = 0; ms < seconds * 1000; ms += 20) {
            const int second = from + ms / 1000;
            Moment m{uint32_t(ms) + 1000, true, 10 + second / 3600, second / 60 % 60, second % 60, 1, tuesday};
            if (ms == 2000) clock.configure(wanted);
            clock.update(m), clock.compose(nullptr);
            const bool scrolls = clock.scrolling();
            if (scrolls && !length) starts.push_back(second);
            length = scrolls ? length + 1 : 0;
        }
        return starts;
    };
    s.transition = 0, s.words = 1u << 29, s.ownEvery = 5;
    check(run(s, 120, 700) == std::vector<int>({122, 315, 615}), "at once, then every five minutes");
    s.on = false;
    check(run(s, 120, 700).empty(), "not with the display switched off");
    s.on = true, s.words = 0;
    check(run(s, 120, 700).empty(), "not without being switched on");
    copyText(s.reminders, "#1,1,20261229,0,1440,00ff00");
    check(run(s, 120, 700) == std::vector<int>({315, 615}), "the calendar switches it on");
}

// Another speed changes how long the same text takes.
static void testTextSpeed() {
    auto length = [](int speed) {
        static Renderer clock;
        clock = Renderer();
        Settings s = defaultSettings();
        s.textSpeed = speed;
        clock.configure(s);
        clock.showText("HELLO", 0xffffff, 20);
        int ms = 0;
        for (; !ms || clock.scrolling(); ms += 10) {
            Moment m{uint32_t(ms) + 1000, true, 10, 0, 10, 1, 20000};
            clock.update(m), clock.compose(nullptr);
        }
        return ms;
    };
    const int usual = length(5);
    check(length(1) > 2 * usual && length(10) < usual / 2, "speed of texts");
}

// The plate with TODAY and TOMORROW: they belong to the dates of the calendar and to the temperature.
static void testDatedWords() {
    const int tuesday = dayNumber(2026, 12, 29);
    int plate = 0;
    while (strcmp(plates[plate].id, "en2026")) plate++;
    const Plate &own = plates[plate];
    static Renderer clock;
    Settings s = defaultSettings();
    s.plate = plate, s.transition = 0, s.weather = true, s.weatherEvery = 0, s.weatherShow = 5;
    Moment m{1000, true, 18, 0, 0, 1, tuesday - 1};
    auto frame = [&] { clock.update(m), clock.compose(nullptr); };
    auto shows = [&](int hour, const char *words) {
        Mask mask = timeMask(own, hour, m.minute, s.minutes);
        checkWords(own, words), findWords(own, words, mask);
        for (int i = 0; i < Renderer::PIXELS; i++)
            if (mask.test(i / SIZE, i % SIZE) != litPixel(clock, i)) return false;
        return true;
    };
    auto at = [&](int day, int hour, const char *calendar) {
        copyText(s.reminders, calendar);
        clock.configure(s);
        m.now += 60000, m.day = day, m.hour = hour;
        frame();
    };
    const char *paper = "PAPER BIN,1,20261229,-360,540,00ff00";
    at(tuesday - 1, 18, paper);
    check(shows(18, "2:TOMORROW 4:PAPER 5:BIN"), "TOMORROW PAPER BIN");
    at(tuesday, 8, paper);
    check(shows(8, "1:TODAY 4:PAPER 5:BIN"), "TODAY PAPER BIN");
    clock.dismissReminder(0), frame();
    check(shows(8, ""), "done, without TODAY");
    at(tuesday, 10, "PAPER BIN,0,20261229,0,1440,00ff00;TRASH,0,20261230,-1440,0,ffffff");
    check(shows(10, "4:PAPER 5:BIN 4:TRASH"), "neither word for two different days");
    at(tuesday, 10, "GOOD MORNING,1,20261229,0,1440,00ff00");
    check(shows(10, "1:GOOD 2:MORNING"), "no TODAY with a greeting");

    auto temperature = [&](const char *day, int celsius) {
        Mask mask = temperatureDigits(celsius, 6);
        findWords(own, day, mask), findWords(own, "3:TEMPERATURE", mask);
        for (int i = 0; i < Renderer::PIXELS; i++)
            if (mask.test(i / SIZE, i % SIZE) != litPixel(clock, i)) return false;
        return true;
    };
    at(tuesday, 10, "");
    clock.setTemperature(true, 3), clock.setTomorrow(tuesday + 1, 8.6f), clock.showTemperature(), frame();
    check(temperature("1:TODAY", 3), "TODAY TEMPERATURE");
    m.now += 4900, frame();
    check(temperature("1:TODAY", 3), "still today");
    m.now += 100, frame();
    check(temperature("2:TOMORROW", 9), "TOMORROW TEMPERATURE");
    m.now += 5000, frame();
    check(shows(10, ""), "and back to the time");
    for (int old : {-1, tuesday}) {  // not known, or from before midnight
        clock.setTomorrow(old, 8.6f), clock.showTemperature(), frame();
        check(temperature("1:TODAY", 3), "today only");
        m.now += 5000, frame();
        check(shows(10, ""), "no old value for tomorrow");
    }
}

static void testTransitions() {
    for (int style = 0; style <= int(Transition::Last); style++) {
        static Renderer clocks[5];
        Renderer &r = clocks[style];
        const std::string name = "transition " + std::to_string(style);
        Settings s = defaultSettings();
        s.transition = style, s.wordDay = 0xffffff, s.wordDayBri = MAX_BRIGHTNESS;
        r.configure(s);
        Moment m{1000, true, 10, 4, 59, 99};
        r.update(m), r.compose(nullptr);
        m.now += 5000;
        r.update(m), r.compose(nullptr);
        const int old = litPixels(r);
        m.minute = 5, m.second = 0, m.now += 23;
        const uint32_t start = m.now;
        std::set<int> counts;
        do {
            r.update(m), r.compose(nullptr);
            counts.insert(litPixels(r));
            for (int i = 0; i < Renderer::PIXELS; i++)
                if (r.frame()[i].r > MAX_BRIGHTNESS) check(false, name + " is too bright");
            m.now += 23;
        } while (r.moving() && m.now - start < 10000);
        const uint32_t length = m.now - start;
        check(style ? length > 250 && length < 3000 : length < 50, name + " takes " + std::to_string(length));
        check(style < 2 || counts.size() > 6, name + " has steps");
        Renderer fresh;
        fresh.configure(s);
        fresh.update(m), fresh.compose(nullptr);
        m.now += 5000;
        fresh.update(m), fresh.compose(nullptr);
        check(std::equal(r.frame(), r.frame() + Renderer::PIXELS, fresh.frame()) && old != litPixels(r), name + " ends with the right picture");

        s.wordDay = 0xff0000;  // a changed colour must not start it
        r.configure(s);
        int most = 0;
        const uint32_t change = m.now;
        do {
            r.update(m), r.compose(nullptr);
            most = std::max(most, litPixels(r));
            m.now += 23;
        } while (r.moving());
        check(m.now - change < 400 && most == litPixels(fresh), name + " only for the time");
        s.transition = (style + 1) % 5;
        r.configure(s);
        r.update(m), r.compose(nullptr);
        m.now += 100;
        r.update(m), r.compose(nullptr);
        check(s.transition < 2 || litPixels(r) < most + 60, name + " preview");
        if (s.transition >= 2) check(r.moving(), name + " preview runs");
    }
}

static void testFavorites() {
    Settings s = defaultSettings();
    std::string wrong;
    check(!isFavorite(s, 0) && !isFavorite(s, 255), "no favourites");
    std::string text(64, '0');
    text[0] = '2', text[63] = '8', text[38] = 'c';
    check(changeSettings(s, {{"fxFavorites", text}}, wrong), "accepts favourites");
    int count = 0;
    for (int i = 0; i < 256; i++) count += isFavorite(s, i);
    check(count == 4 && isFavorite(s, 1) && isFavorite(s, 255) && isFavorite(s, 154) && isFavorite(s, 155), "bits of the favourites");
}

static void testTimer() {
    static Renderer r;
    Settings s = defaultSettings();
    s.transition = 0, s.showIp = false;
    r.configure(s);
    Moment m{0xffffff00u, true, 10, 1, 30, 7};
    auto step = [&](uint32_t ms) {
        m.now += ms;
        const bool animated = r.update(m);
        r.compose(nullptr);
        return animated;
    };
    auto shows = [&](int minutes, int seconds) {
        const Mask digits = digitalTime(minutes, seconds);
        for (int i = 0; i < Renderer::PIXELS; i++)
            if (digits.test(i / 16, i % 16) != (r.frame()[i].r > 0)) return false;
        return true;
    };
    step(0);
    check(!r.timerLeft() && !r.alarm() && !r.sentence().empty(), "no timer");
    r.startTimer(90);
    step(23);
    check(r.timerLeft() == 90 && shows(1, 30), "timer starts");
    step(999);
    check(r.timerLeft() == 90, "a second is not over yet");
    step(1);
    check(r.timerLeft() == 89 && shows(1, 29), "counts down");
    s.on = false;
    r.configure(s);
    step(1000);
    check(shows(1, 28), "runs with the display off");
    step(87999);
    check(r.timerLeft() == 1 && !r.alarm(), "last second");
    check(step(1) && r.alarm() && !r.timerLeft() && !r.timerEndsAt(), "alarm with animation");
    std::set<int> pictures;
    for (int i = 0; i < 10; i++) step(250), pictures.insert(litPixels(r));
    check(pictures.size() == 2, "zeros blink");
    step(58000);
    check(!r.alarm() && !litPixels(r), "alarm ends, display is off again");
    r.startTimer(1), step(23), step(1000);
    check(r.alarm(), "second alarm");
    r.startTimer(0), step(23);
    check(!r.alarm() && !r.timerLeft(), "stopped");
    r.startTimer(100000), step(23);
    check(r.timerLeft() == MAX_TIMER, "longest timer");

    // The hourglass: the sand only runs downwards, and none gets lost.
    s.sandglass = true;
    r.configure(s);
    r.startTimer(300), step(23);
    auto light = [&](int first, int last) {
        int sum = 0;
        for (int i = first * 16; i < last * 16; i++) {
            const Rgb &p = r.frame()[i];
            sum += p.r > p.b * 3 ? p.r : 0;  // only the sand
        }
        return sum;
    };
    const int full = light(1, 8);
    check(full > 0 && !shows(5, 0), "hourglass instead of digits");
    int above = full;
    bool sinks = true;
    for (int i = 0; i < 28; i++) {
        step(10000);
        sinks &= light(1, 8) <= above;
        above = light(1, 8);
    }
    check(sinks && above < full / 5 && light(8, 15) > full * 3 / 4, "the sand runs down");
    step(10000);
    check(r.timerLeft() == 10 && shows(0, 10), "the last seconds in digits");
    step(10000);
    check(r.alarm(), "alarm after the hourglass");

    static Overlay glass;
    auto sandIn = [&](uint32_t passed, uint32_t total) {
        drawSandglass(glass, passed, total);
        int count = 0;
        for (uint32_t color : glass.color) count += (color >> 16 & 255) > 180 && (color & 255) < 90;
        return count;
    };
    check(sandIn(1000, 1000) == 42 && sandIn(5000, 1000) == 42 && sandIn(0, 0) == 42, "all the sand is below");
    check(sandIn(0, 1000) >= 42, "all the sand is above");
}

static void testMqtt() {
    Settings s = defaultSettings();
    s.plate = 1, s.words = 1, s.wordDayBri = 25;
    const MqttStatus status{false, "Polar Lights", 2, 61, false};
    check(mqttState(s, status).find("{\"light\":\"ON\",\"brightness\":50,\"color\":\"255,197,138\",\"effect\":\"off\",\"word1\":\"ON\",\"word2\":\"ON\",\"word3\":\"OFF\"") == 0, mqttState(s, status));
    check(mqttState(s, status).find("\"timer\":2,\"alarm\":\"OFF\",\"wake\":\"OFF\",\"solar\":null") != std::string::npos, "minutes are rounded up");
    s.fx = true;
    check(mqttState(s, status).find("\"effect\":\"Polar Lights\"") != std::string::npos, "effect in the state");
    MqttStatus wet = status;
    wet.sky = skyName(Sky::Rain);
    check(mqttState(s, wet).find("\"effect\":\"Sky: rain\"") != std::string::npos, "rain hides the effect");

    std::string action;
    Params params;
    auto run = [&](const char *command, const char *payload, bool night = false) {
        if (!mqttCommand(command, payload, night, action, params)) return std::string("-");
        std::string text = action;
        for (const auto &p : params) text += " " + p.first + "=" + p.second;
        return text;
    };
    Settings texts = s;
    copyText(texts.ownTexts, "Fika?");
    texts.words = 1u << 29;
    check(mqttState(texts, status).find("\"word16\":\"OFF\"") != std::string::npos && mqttState(texts, status).find("\"word30\":\"ON\"") != std::string::npos && mqttState(texts, status).find("\"word29\"") == std::string::npos, "state of own texts");
    check(run("word/30", "ON") == "word name=30 on=1" && run("word/31", "ON") == "-", "thirty places");
    check(run("light", "ON") == "on" && run("light", "OFF") == "off" && run("light", "x") == "-", "light");
    check(run("brightness", "40") == " wordDayBri=20" && run("brightness", "1", true) == " wordNightBri=1" && run("brightness", "101") == "-", "brightness");
    check(run("color", "255,128,0") == " wordDay=#ff8000 random=0" && run("color", "1,2,3", true) == " wordNight=#010203", "colour");
    check(run("color", "1,2") == "-" && run("color", "1,2,300") == "-" && run("color", "") == "-", "wrong colours");
    check(run("effect", "Polar Lights") == "effect name=Polar Lights" && run("effect", "off").find("effect/off") == 0, "effect");
    check(run("word/3", "ON") == "word name=3 on=1" && run("word/0", "ON") == "-" && run("word/", "ON") == "-", "word");
    check(run("text", "Hi") == "text text=Hi" && run("timer", "5") == "timer minutes=5" && run("show", "PRESS") == "show" && run("digits", "PRESS") == "time" && run("temperature", "PRESS") == "temperature" && run("spell", "HI") == "spell text=HI" && run("reset", "1") == "-", "others");
    for (int brightness = 0; brightness <= MAX_BRIGHTNESS; brightness++) {
        s.wordDayBri = brightness;
        const int percent = brightness * 100 / MAX_BRIGHTNESS;
        check(run("brightness", std::to_string(percent).c_str()) == " wordDayBri=" + std::to_string(brightness), "brightness comes back unchanged");
    }
    check(run("signal", "washer: Done: 1") == "signal icon=washer text=Done: 1" && run("signal", "bell") == "signal icon=bell" && run("signal", "bell #ff0000 : X") == "signal icon=bell color=#ff0000 text=X" && run("signal", "Hello") == "-" && run("signal", "") == "-" && run("signal", "bell:") == "signal icon=bell", "signal");
    check(run("solar", "812.5") == "energy solar=812.5" && run("wake", "ON") == "wake on=1" && run("wake", "06:45") == "wake time=06:45" && run("wake", "stop") == "wake/off", "energy and wake-up light");
    check(run("update", "install") == "update" && run("update", "check") == "update/check" && run("update", "") == "-", "update");
    check(mqttUpdate("1.9.0", "", "", -1).find("latest_version") == std::string::npos && mqttUpdate("1.9.0", "", "", -1).find("\"in_progress\":false,\"update_percentage\":null") != std::string::npos, "update not known");
    const std::string news = mqttUpdate("1.9.0", "1.10.0", std::string(249, 'x') + "ä and more", 40);
    check(news.find("\"latest_version\":\"1.10.0\"") != std::string::npos && news.find("xxx...\"") != std::string::npos && news.find("\"in_progress\":true,\"update_percentage\":40") != std::string::npos, news);
    // For the check with a real JSON parser in run.sh
    FILE *file = fopen("build/discovery.jsonl", "w");
    std::string full;
    for (int i = 0; i < WORD_PLACES; i++) full += (i ? "\n" : "") + std::string("\"Text\" number ") + std::to_string(i + 1);
    check(copyText(s.ownTexts, full), "thirty texts fit");
    for (int i = 0; i < PLATE_COUNT; i++) {
        s.plate = i;
        fprintf(file, "%s\n", mqttDiscovery(s, "wordclock-a1b2c3", "wordclock/a1b2c3", "1.2.0", "192.168.1.2", 209, [](int i) { return i == 5 ? "" : "\"FX\" " + std::to_string(i); }).c_str());
    }
    fclose(file);
}

static void testWeather() {
    check(weatherUrl("52.524,-13.4") == "http://api.open-meteo.com/v1/forecast?latitude=52.52&longitude=-13.40&current=temperature_2m,weather_code&hourly=precipitation_probability&forecast_hours=12&daily=temperature_2m_max&forecast_days=2&timezone=auto", "rounded place");
    check(weatherUrl("").empty() && weatherUrl("91,0").empty(), "no place, no question");
    float t = 99;
    int code = 0, rain = 0;
    const std::string units = "{\"current_units\":{\"temperature_2m\":\"C\"},";
    check(parseWeather(units + "\"current\":{\"interval\":900,\"temperature_2m\":-6.4,\"weather_code\":73}}", t, code, rain) && code == 73 && fabsf(t + 6.4f) < 0.01f, "temperature");
    for (const char *bad : {"", "\"current\":{\"temperature_2m\":null}}", "\"current\":{\"temperature_2m\":", "\"current\":{\"temperature_2m\":6", "\"current\":{\"temperature_2m\":900,\"weather_code\":1}}", "\"current\":{\"temperature_2m\":9}}", "\"current\":{\"temperature_2m\":9,\"weather_code\":null}}", "\"current\":{\"temperature_2m\":nan}}", "\"current\":{}}"})
        check(!parseWeather(units + bad, t, code, rain), std::string("bad answer ") + bad);

    for (int celsius = -60; celsius <= 60; celsius++) {
        const Mask digits = temperatureDigits(celsius, 9);
        int lit = 0;
        for (int row = 0; row < SIZE; row++) lit += (row < 9 ? 100 : 1) * __builtin_popcount(digits.rows[row]);
        check(lit > 6 && lit < 100, "digits in their rows " + std::to_string(celsius));
        // Lit in the last column means that something may be cut off: only the widest numbers get there.
        check(celsius <= -10 || !digits.test(9, 15), "room at the side " + std::to_string(celsius));
    }

    const Mask mild = temperatureDigits(16, 8);  // on the English plate of 2025 the ring has C, T, G and T in its corners
    check((mild.rows[8] >> 11 & 7) == 7 && (mild.rows[9] >> 11 & 7) == 5 && (mild.rows[10] >> 11 & 7) == 7, "degree sign");

    for (int plate = 0; plate < PLATE_COUNT; plate++) {
        Renderer r;
        Settings s = defaultSettings();
        s.plate = plate, s.transition = 0, s.weather = true, s.weatherEvery = 5, s.weatherShow = 8;
        r.configure(s);
        Moment m{1000, true, 10, 4, 58, 7};
        auto shows = [&] { r.update(m), r.compose(nullptr); return r.sentence().empty(); };
        const std::string name = plates[plate].id;
        r.setTemperature(true, -0.4f);
        check(!shows(), name + " time first");
        m.minute = 5, m.second = 0, m.now += 2000;
        check(!shows(), name + " new minute shows the time");
        m.second = 30, m.now += 30000;
        check(shows() && litPixels(r) > 10, name + " temperature in the middle of the minute");
        Mask word;
        bool has = false;
        for (int i = 0; i < extraWordCount(plates[plate]); i++)
            if (isTemperature(plates[plate].extra[i])) has = findWords(plates[plate], plates[plate].extra[i].words, word);
        if (plates[plate].today) findWords(plates[plate], plates[plate].today, word);
        for (int top = 0, found = 0; has && top <= SIZE - 7; top++) {
            Mask both = temperatureDigits(0, top);
            bool apart = true, same = true;
            for (int row = 0; row < SIZE; row++) apart &= !(word.rows[row] && both.rows[row]);
            both |= word;
            for (int i = 0; i < Renderer::PIXELS; i++) same &= both.test(i / SIZE, i % SIZE) == (r.frame()[i].r || r.frame()[i].g || r.frame()[i].b);
            found += same && apart;
            if (top == SIZE - 7) check(found == 1, name + " word and number do not touch");
        }
        m.second = 38, m.now += 8000;
        check(!shows(), name + " back to the time");
        m.second = 39, m.now += 1000;
        r.showTemperature();
        check(shows(), name + " on request");
        r.setTemperature(false, 0);
        check(!shows(), name + " not known any more");
        r.showTemperature();
        check(!shows(), name + " nothing to show");
    }
    check((temperatureColor(-10) & 255) > (temperatureColor(-10) >> 16) && (temperatureColor(35) >> 16) > (temperatureColor(35) & 255), "blue in frost, red in heat");
}

static void testComments() {
    std::vector<Comment> list;
    check(parseComments("1,420,MONDAY? / ALREADY, REALLY\n31,60,GO TO BED", list) && list.size() == 2 && list[1].minute == 60, "comments");
    const int monday = dayNumber(2026, 12, 28), saturday = dayNumber(2027, 1, 2);
    check(weekday(monday) == 0 && weekday(saturday) == 5, "weekdays");
    check(commentFor(list, monday, 420, 0) == "MONDAY?" && commentFor(list, monday, 420, 1) == "ALREADY, REALLY", "texts take turns");
    check(commentFor(list, monday + 1, 420, 0).empty() && commentFor(list, saturday, 60, 0).empty() && commentFor(list, monday, 61, 0).empty(), "only at its time");
    for (const char *bad : {"x", "1,2", "0,5,A", "128,5,A", "1,1440,A", "1,-1,A", "1,5,", "1,5,A\n\n1,6,B", "1,5,A\tB"}) check(!validComments(bad), std::string("bad comment ") + bad);
    std::string many;
    for (int i = 0; i < 13; i++) many += (i ? "\n" : "") + std::string("1,5,A");
    check(!validComments(many) && validComments(many.substr(6)) && validComments(""), "at most twelve");
}

// A clock whose time runs on, 50 pictures per second

struct Run {
    Renderer r;
    Settings s = defaultSettings();
    Moment m{1000, true, 10, 24, 0, 7, dayNumber(2026, 7, 15), 120};
    long long start;
    explicit Run(int day, int hour, int minute, int second) {
        s.plate = 1, s.night = false, s.newYear = false;
        start = (day * 1440LL + hour * 60 + minute) * 60 + second;
        at(0);
    }
    void at(uint32_t ms) {
        const long long seconds = start + ms / 1000;
        m.now = 1000 + ms, m.day = seconds / 86400, m.hour = seconds / 3600 % 24, m.minute = seconds / 60 % 60, m.second = seconds % 60, m.random = ms * 7919 + 5;
    }
    void play(uint32_t from, uint32_t to) {
        for (uint32_t ms = from; ms < to; ms += 20) at(ms), r.update(m), r.compose(nullptr);
    }
    void begin() { r.configure(s), play(0, 20); }
    bool shows(const Mask &mask) const {  // exactly these letters
        for (int i = 0; i < Renderer::PIXELS; i++)
            if (mask.test(i / SIZE, i % SIZE) != (r.frame()[i].r || r.frame()[i].g || r.frame()[i].b)) return false;
        return true;
    }
    bool showsTime() const { return shows(timeMask(plates[s.plate], m.hour, m.minute, s.minutes)); }
};

static void testActs() {
    const int summer = dayNumber(2026, 7, 15);  // a Wednesday
    for (const char *name : {"ghost", "pet", "pacman", "tipsy", "newyear", "rain", "snow", "storm", "sunrise"}) {
        Run run(summer, 10, 24, 1);
        run.begin();
        run.play(20, 1000);
        const Act act = actByName(name);
        check(act != Act::None && run.showsTime(), std::string(name) + " starts with the time");
        run.r.startAct(act);
        int different = 0, bright = 0;
        for (uint32_t ms = 1000; ms < 57000; ms += 20) {
            run.play(ms, ms + 20);
            different += !run.showsTime();
            for (int i = 0; i < Renderer::PIXELS; i++) bright = std::max({bright, int(run.r.frame()[i].r), int(run.r.frame()[i].g), int(run.r.frame()[i].b)});
        }
        check(different > 100 && bright <= MAX_BRIGHTNESS, std::string(name) + " is to be seen");
        check(run.showsTime() && !run.r.moving(), std::string(name) + " ends with the time");
    }
    check(actByName("spell") == Act::None && actByName("") == Act::None, "unknown act");

    // By itself: when does it begin?
    const auto begins = [](bool Settings::*what, int day, int hour, int minute, bool night = false) {
        Run run(day, hour, minute, 50);
        run.s.*what = true;
        run.s.night = night, run.s.dayStart = 420, run.s.dayEnd = 1320;
        run.s.wordNightBri = 20;
        run.begin();
        run.play(20, 9900);
        run.play(9900, 13000);
        const bool result = !run.showsTime() || run.r.moving();
        run.play(13000, 31000);
        return result && run.showsTime();
    };
    const int saturday = dayNumber(2026, 7, 18), halloween = dayNumber(2026, 10, 31);
    check(begins(&Settings::ghost, summer, 23, 59, true) && !begins(&Settings::ghost, summer, 20, 59) && begins(&Settings::ghost, halloween, 20, 59) && !begins(&Settings::ghost, halloween, 14, 59), "ghost hour");
    check(begins(&Settings::pacman, summer, 14, 59) && !begins(&Settings::pacman, summer, 14, 58) && !begins(&Settings::pacman, summer, 23, 59, true), "Pac-Man at the full hour");
    check(begins(&Settings::tipsy, saturday, 2, 10) && !begins(&Settings::tipsy, summer, 2, 10) && !begins(&Settings::tipsy, saturday, 14, 10), "drunk at the weekend");
    {
        Run run(summer, 14, 12, 0);
        run.s.pet = true;
        run.begin();
        run.play(20, 14000);
        check(run.showsTime(), "no pet yet");
        run.play(14000, 20000);
        check(!run.showsTime(), "the pet drops in");
        run.play(20000, 40000);
        check(run.showsTime(), "the pet has gone");
    }
    {
        Run run(summer, 0, 59, 50);
        run.s.moody = true;
        copyText(run.s.comments, "4,60,BED");
        run.begin();
        run.play(20, 11200);
        check(!run.showsTime() && run.r.sentence().empty(), "comment scrolls");
        run.play(11200, 25000);
        check(run.showsTime(), "comment is over");
    }
    {  // digits and Pac-Man at the same minute: one after the other
        Run run(summer, 13, 59, 55);
        run.s.pacman = run.s.digital = true;
        run.begin();
        run.play(20, 5000 + PACMAN_MS + 1000);
        check(run.shows(digitalTime(14, 0)), "digits after Pac-Man");
    }
}

static void testNewYear() {
    Run run(dayNumber(2026, 12, 31), 23, 58, 55);
    run.s.newYear = true;
    run.begin();
    run.play(20, 4500);
    check(run.showsTime(), "still the old year");
    run.play(4500, 5500);
    check(run.shows(bigNumber(60)), "sixty");
    run.play(5500, 60500);
    check(run.shows(bigNumber(5)), "five");
    run.play(60500, 64900);
    check(run.shows(bigNumber(1)), "one");
    run.play(64900, 70000);
    int digits = 0;
    const Mask year = digitalTime(20, 27);
    for (int i = 0; i < Renderer::PIXELS; i++) digits += year.test(i / SIZE, i % SIZE) && run.r.frame()[i].r && run.r.frame()[i].r == run.r.frame()[i].b;
    int wanted = 0;
    for (uint16_t row : year.rows) wanted += __builtin_popcount(row);
    check(digits == wanted, "the new year in digits");
    run.play(70000, 112000);
    check(run.showsTime(), "time after the fireworks");

    Run off(dayNumber(2026, 12, 31), 23, 59, 30);
    off.begin();
    off.play(20, 5000);
    check(off.showsTime(), "switched off");
    Run late(dayNumber(2027, 1, 1), 0, 0, 20);
    late.s.newYear = true;
    late.begin();
    late.play(20, 24000);
    check(!late.showsTime(), "switched on during the fireworks");
    late.play(24000, 26000);
    check(late.showsTime(), "and they end in time");
    for (int number = 0; number < 100; number++) {
        const Mask mask = bigNumber(number);
        check(!mask.rows[0] && !mask.rows[15] && mask.rows[1] && mask.rows[14], "big number");
    }
}

static void testSpelling() {
    for (const Plate &plate : plates) {
        std::vector<uint32_t> grid;
        for (int row = 0; row < plate.letterRows; row++)
            for (uint32_t code : decodeUtf8(plate.grid[row])) grid.push_back(code);
        check(grid.size() == size_t(plate.letterRows * SIZE), std::string(plate.id) + " 16 letters in every row");
        const std::string text = "Restaurant";
        const auto letters = findLetters(plate, text, 12345);
        check(letters.size() == text.size(), std::string(plate.id) + " spells");
        for (size_t i = 0; i < letters.size(); i++) {
            int lit = 0, place = 0;
            for (int row = SIZE - 1; row >= 0; row--)
                for (int column = 0; column < SIZE; column++)
                    if (letters[i].test(row, column)) lit++, place = row * plate.letterRows / SIZE * SIZE + column;
            check(lit == SIZE / plate.letterRows && sameLetter(grid[place], text[i], false), std::string(plate.id) + " right letter");
        }
    }
    const Plate &en = plateById("en2025");
    check(findLetters(en, "é ß", 1).size() == 2 && findLetters(en, "€ ~", 1).empty() && findLetters(en, "", 1).empty(), "other letters");
    const auto twice = findLetters(en, "EE", 3);
    check(twice.size() == 2 && memcmp(&twice[0], &twice[1], sizeof(Mask)), "a double letter moves");
    Run run(dayNumber(2026, 7, 15), 10, 24, 1);
    run.begin();
    run.r.spell("HI");
    run.play(20, 400);
    check(litPixels(run.r) == 1, "one letter");
    run.play(400, 2500);
    check(litPixels(run.r) == 2, "both at the end");
    run.play(2500, 6000);
    check(run.showsTime(), "time after the message");
}

static void testSky() {
    check(skyFor(0) == Sky::None && skyFor(3) == Sky::None && skyFor(45) == Sky::None && skyFor(53) == Sky::None && skyFor(57) == Sky::None && skyFor(61) == Sky::Rain && skyFor(80) == Sky::Rain && skyFor(75) == Sky::Snow && skyFor(86) == Sky::Snow && skyFor(95) == Sky::Storm, "weather codes");
    Run run(dayNumber(2026, 7, 15), 10, 24, 1);
    run.s.skyFx = true;
    run.begin();
    run.r.setSky(Sky::Rain);
    bool effect = false;
    for (uint32_t ms = 20; ms < 2000; ms += 20) run.at(ms), effect |= run.r.update(run.m), run.r.compose(nullptr);
    check(!run.showsTime() && run.r.moving() && !effect, "rain without the effects of WLED");
    check(run.r.skyBehind() == Sky::Rain, "rain is reported");
    const Mask time = timeMask(plates[1], 10, 24, true);
    int words = 0, wanted = 0;
    const Rgb color = ledColor(run.s.wordDay, run.s.wordDayBri);
    for (int i = 0; i < Renderer::PIXELS; i++) wanted += time.test(i / SIZE, i % SIZE), words += time.test(i / SIZE, i % SIZE) && run.r.frame()[i] == color;
    check(words == wanted, "the words stay in front of the rain");
    run.r.setSky(Sky::None);
    run.play(2000, 3000);
    check(run.showsTime() && !run.r.moving(), "dry again");
    check(run.r.skyBehind() == Sky::None, "no rain is reported");
    run.s.night = true, run.s.dayStart = 1200, run.s.dayEnd = 1201, run.s.wordNightBri = 20;
    run.r.configure(run.s);
    run.r.setSky(Sky::Snow);
    run.play(3000, 5000);
    check(run.showsTime(), "not at night");
}

static void testGames() {
    using Key = Game::Key;
    Game::Kind kind;
    Key key;
    check(Game::kindByName("off", kind) && kind == Game::Kind::None && !Game::kindByName("chess", kind) && Game::keyByName("drop", key) && key == Key::Drop && !Game::keyByName("x", key), "names");
    // Random keys for many games: they must always end, stay in their memory (the sanitizers watch) and give a result.
    for (int which = 1; which <= 3; which++) {
        for (uint32_t seed = 1; seed <= 40; seed++) {
            Game game;
            uint32_t now = 4294967000u;  // the milliseconds overflow during the game
            game.start(Game::Kind(which), now, seed);
            Overlay overlay;
            uint32_t dice = seed;
            int steps = 0;
            for (; game.running() && steps < 200000; steps++) {
                now += 23;
                dice = dice * 1664525u + 1013904223u;
                if (dice >> 28 < 3) game.press(Key(dice >> 8 & 7 ? (dice >> 8 & 7) % 6 : 0), dice >> 16 & 1, now);
                game.step(now);
                if (steps % 50 == 0) game.draw(overlay, now);
            }
            const std::string result = game.takeResult();
            check(!game.running() && !result.empty() && (which == 3) == (result.find(':') != std::string::npos), std::string("game ends ") + game.name() + std::to_string(which));
            check(game.takeResult().empty(), "one result only");
        }
        Game game;
        game.start(Game::Kind(which), 0, 5);
        for (uint32_t now = 0; now < 62000; now += 20) game.step(now);
        check(!game.running() && game.score().empty(), "ends without a player");
    }
    Game snake;
    snake.start(Game::Kind::Snake, 0, 9);
    snake.press(Key::Left, 0, 0);  // cannot turn round
    for (uint32_t now = 0; now < 20000; now += 20) snake.step(now);
    check(snake.running() && snake.score() != "", "the snake runs through the edges");

    Run run(dayNumber(2026, 7, 15), 10, 24, 1);
    run.begin();
    run.r.startGame(Game::Kind::Tetris);
    run.play(20, 200);
    check(run.r.currentGame().running() && !run.showsTime() && run.r.moving(), "game on the clock");
    run.r.showText("HI", 0xffffff, 20);
    run.play(200, 1000);
    check(run.r.currentGame().running(), "a text waits");
    run.r.startGame(Game::Kind::None);
    run.play(1000, 9000);
    check(run.showsTime(), "time after the game");
    run.r.startGame(Game::Kind::Snake);
    run.play(9000, 9500);
    run.s.on = false;
    run.r.configure(run.s);
    run.play(9500, 11000);
    check(!run.r.currentGame().running() && !litPixels(run.r), "switched off");
}

static void writeSentences(const char *file) {
    std::ofstream out(file);
    for (const Plate &plate : plates) {
        out << "[" << plate.id << "]\n";
        for (int time = 0; time < 24 * 60; time += 5) {
            char text[8];
            snprintf(text, sizeof(text), "%02d:%02d ", time / 60, time % 60);
            out << text << sentence(plate, time / 60, time % 60) << "\n";
        }
    }
}

static void testPictures() {
    for (int icon = 0; iconName(icon); icon++) {
        check(iconByName(iconName(icon)) == icon, "name of an icon");
        for (const uint32_t ms : {0u, 300u, 3000u}) {
            Overlay overlay;
            if (isMoon(icon)) drawMoon(overlay, 0.3, false);
            else drawIcon(overlay, icon, ms);
            int lit = 0;
            for (const uint32_t color : overlay.color) lit += color != 0;
            check(lit > 25, std::string(iconName(icon)) + " is to be seen");
        }
    }
    check(iconByName("") == -1 && iconByName("picture0") == -1 && iconByName("picture5") == -1 && pictureOf(iconByName("picture4")) == 3 && pictureOf(iconByName("bell")) == -1, "unknown icons");

    auto phaseOn = [](int year, int month, int day, double hour) { return moonPhase(dayNumber(year, month, day) + hour / 24); };
    check(fabs(phaseOn(2026, 12, 24, 1.5) - 0.5) < 0.03, "full moon at Christmas 2026");
    const double eclipse = phaseOn(2026, 8, 12, 17.6);
    check(eclipse < 0.03 || eclipse > 0.97, "new moon at the solar eclipse of 2026");
    auto light = [](double phase, bool south, bool right) {
        Overlay overlay;
        drawMoon(overlay, phase, south);
        int count = 0;
        for (int i = 0; i < 256; i++) count += (i % 16 >= 8) == right && (overlay.color[i] >> 16 & 255) > 100;
        return count;
    };
    check(light(0.25, false, true) > 70 && light(0.25, false, false) == 0 && light(0.75, false, false) > 70 && light(0.75, false, true) == 0 && light(0.25, true, false) > 70, "half moons");
    check(!light(0, false, true) && !light(0, false, false) && light(0.5, false, true) == light(0.5, true, false), "new and full moon");

    check(easterSunday(2026) == dayNumber(2026, 4, 5) && easterSunday(2027) == dayNumber(2027, 3, 28) && easterSunday(2038) == dayNumber(2038, 4, 25) && easterSunday(2000) == dayNumber(2000, 4, 23), "Easter");
    check(festivalIcon(dayNumber(2027, 3, 29)) == iconByName("egg") && festivalIcon(dayNumber(2026, 12, 6)) == iconByName("tree") && festivalIcon(dayNumber(2027, 2, 14)) == iconByName("heart") && festivalIcon(dayNumber(2026, 7, 1)) == -1, "holidays");

    for (const Energy energy : {Energy{0, -1, -1}, Energy{9949, 0, -1}, Energy{99000, 100, 100}, Energy{-1, -1, 55}})
        for (int page = 0; page < energy.count(); page++) {
            Overlay overlay;
            drawEnergy(overlay, energy, page * ENERGY_PAGE_MS + 100);
            int above = 0, below = 0;
            for (int i = 0; i < 256; i++) (i < 128 ? above : below) += overlay.color[i] != 0;
            check(above > 10 && below > 10 && !overlay.color[7 * 16 + 15] , "energy with picture and number");
        }
}

static void testFilms() {
    auto bytes = [](const std::string &text) { return reinterpret_cast<const uint8_t *>(text.data()); };
    check(filmOfPaints("").empty() && filmOfPaints(std::string(255, '0')).empty() && filmOfPaints(std::string(256, 'g')).empty(), "wrong paints");
    const std::string one = filmOfPaints("3f" + std::string(254, '0'));
    Overlay overlay;
    drawFilm(overlay, bytes(one), 123456);
    check(one.size() == filmSize(1) && filmCount(bytes(one)) == 1 && filmMs(bytes(one)) == 1000, "a picture is a short film");
    check(overlay.color[0] == PAINTS[3] && overlay.color[1] == PAINTS[15] && !overlay.color[2] && overlay.cover[2] == 255, "colours of the old pictures");

    std::string film(FILM_PLACE, 0);
    film.replace(0, 4, "WCF1");
    film[4] = MAX_FILM;
    for (int i = 0; i < MAX_FILM; i++) {
        film[8 + 2 * i] = char(200), film[9 + 2 * i] = 0;
        std::fill_n(film.begin() + filmSize(i), FILM_PICTURE, char(i + 1));
    }
    film[8] = 0;  // no time at all: as short as possible
    auto shown = [&](uint32_t ms) { return drawFilm(overlay, bytes(film), ms), int(overlay.color[255] & 255); };
    const uint32_t all = 20 + (MAX_FILM - 1) * 200;
    check(MAX_FILM == 42 && filmMs(bytes(film)) == all, "length of a film");
    check(shown(0) == 1 && shown(19) == 1 && shown(20) == 2 && shown(219) == 2 && shown(220) == 3 && shown(all - 1) == MAX_FILM && shown(all) == 1 && shown(all * 1000 + 25) == 2, "pictures of a film");
    film[4] = MAX_FILM + 1;
    check(!filmCount(bytes(film)) && !filmCount(nullptr) && !shown(5) && !filmCount(bytes(std::string(filmSize(1), char(0xff)))), "what is no film");
}

static void testSchedule() {
    std::vector<Plan> list;
    check(validSchedule("") && validSchedule("31,420,1,174,") && validSchedule("127,0,,off,ffc58a;96,1439,0,,"), "schedule");
    for (const char *wrong : {"31,420,,,", "0,420,1,,", "128,420,1,,", "31,1440,1,,", "31,420,2,,", "31,420,1,256,", "31,420,1,on,", "31,420,1,1,12345", "31,420,1", "31,420,1,1,,", ";", "x"})
        check(!validSchedule(wrong), wrong);
    std::string many;
    for (int i = 0; i < MAX_PLANS; i++) many += "127,1,1,255,ffffff;";
    check(validSchedule(many) && !validSchedule(many + "127,1,1,,") && many.size() < sizeof(Settings::schedule), "twelve entries");
    Settings s = defaultSettings();

    parseSchedule("31,420,1,174,;127,1320,,off,ff9a3d;96,540,1,9,", list);
    const int monday = dayNumber(2026, 12, 28);
    auto at = [&](int day, int hour, int minute) { return uint32_t((monday + day) * 1440 + hour * 60 + minute); };
    auto due = [&](uint32_t last, uint32_t now) {
        const Params changes = dueChanges(list, last, now);
        std::string text, wrong;
        for (const auto &change : changes) text += change.first + "=" + change.second + " ";
        check(changeSettings(s, changes, wrong), "the schedule changes settings");
        return text;
    };
    const std::string evening = "fx=0 wordDay=ff9a3d wordNight=ff9a3d random=0 ";
    check(due(at(0, 6, 59), at(0, 7, 0)) == "on=1 fx=1 fxId=174 " && due(at(0, 7, 0), at(0, 7, 1)).empty() && due(at(0, 6, 58), at(0, 6, 59)).empty(), "in its minute, once");
    check(due(at(5, 6, 59), at(5, 7, 0)).empty() && due(at(5, 8, 59), at(5, 9, 0)) == "on=1 fx=1 fxId=9 ", "days");
    check(due(at(0, 21, 59), at(0, 22, 0)) == evening, "evening");
    check(due(at(0, 6, 0), at(0, 23, 0)) == "on=1 fx=0 fxId=174 wordDay=ff9a3d wordNight=ff9a3d random=0 ", "the latest change counts");
    check(due(at(0, 23, 0), at(1, 6, 0)).empty() && due(at(0, 12, 0), at(1, 6, 0)) == evening, "over midnight");
    check(due(at(0, 12, 0) - 5000000, at(0, 12, 0)) == due(at(-7, 12, 0), at(0, 12, 0)), "at most a week");
}

static void testUpdates() {
    Release release;
    const std::string good = "{\n  \"version\": \"1.10.0\",\n  \"file\": \"x.bin\",\n  \"size\": 1660960,\n  \"notes\": \"- Say \\\"version\\\": \\u201ehi\\u201c\\n- B\\u00e4r\"\n}";
    check(parseRelease(good, release) && release.version == "1.10.0" && release.size == 1660960 && release.notes == "- Say \"version\": „hi“\n- Bär", release.notes);
    auto with = [&](const std::string &from, const std::string &to) { std::string text = good; return text.replace(text.find(from), from.size(), to); };
    for (const std::string &wrong : {std::string(), std::string("<html>"), with("1.10.0", "1.10"), with("1.10.0", "../../a"), with("1.10.0", "1.1.0\\n"), with("1660960", "5"), with("1660960", "99999999"), with("\"notes\"", "\"other\""), good.substr(0, good.size() - 5)})
        check(!parseRelease(wrong, release) && release.version == "1.10.0", "wrong answer: " + wrong);
    check(installsItself("1.15.0", "1.14.1", "", 3) && installsItself("1.15.0", "1.14.1", "1.14.1", 4), "installs itself at night");
    check(!installsItself("1.15.0", "1.14.1", "", 2) && !installsItself("1.15.0", "1.14.1", "", 5) && !installsItself("1.15.0", "1.14.1", "", -1), "not by day, not while busy");
    check(!installsItself("1.15.0", "1.14.1", "1.15.0", 3) && !installsItself("1.14.1", "1.14.1", "", 3) && !installsItself("", "1.14.1", "", 3), "each version once, only newer ones");
    check(isNewer("1.10.0", "1.9.2") && isNewer("2.0.0", "1.9.9") && isNewer("1.9.1", "1.9.0") && !isNewer("1.9.0", "1.9.0") && !isNewer("1.8.9", "1.9.0") && !isNewer("", "1.0.0") && !isNewer("1.x.0", "1.0.0"), "newer versions");
    check(updateFile("1.9.0") == "wordclock-1.9.0-update.bin", "name of the file");
}

static void testScores() {
    std::string text;
    check(addScore(text, "snake", 0) == -1 && text.empty(), "nothing is no result");
    check(addScore(text, "snake", 12) == 0 && text == "snake,???,12", text);
    check(!nameScore(text, "") && !nameScore(text, "A,B") && !nameScore(text, "ABCD") && nameScore(text, "ann") && text == "snake,ANN,12" && !nameScore(text, "BOB"), "initials");
    check(addScore(text, "tetris", 5) == 0 && addScore(text, "snake", 12) == 1 && addScore(text, "snake", 20) == 0, "places");
    check(addScore(text, "snake", 12) == -1 && addScore(text, "snake", 13) == 1, "only three places");
    int snake = 0, unnamed = 0, before = 99999;
    for (const Score &score : parseScores(text)) {
        unnamed += score.name == NO_NAME;
        if (score.game != "snake") continue;
        check(score.points <= before, "best first");
        before = score.points, snake++;
    }
    check(snake == 3 && unnamed == 1, text);
    for (int i = 0; i < 200; i++) addScore(text, i % 2 ? "snake" : "tetris", 99000 + i * 37 % 1000);
    check(text.size() < sizeof(Settings::scores), "fits into the setting");
}

static void testHelpers() {  // light to get up, signals, umbrella, moon, energy
    const int friday = dayNumber(2026, 7, 17);
    auto brightest = [](const Run &run) { int most = 0; for (int i = 0; i < 256; i++) most = std::max(most, int(run.r.frame()[i].r)); return most; };
    {
        Run run(friday, 6, 29, 0);
        run.s.wake = true, run.s.on = false;
        run.begin();
        run.play(20, 50000);
        check(!litPixels(run.r) && !run.r.wakes(), "dark before");
        run.play(50000, 20 * 60000);
        const int early = brightest(run);
        check(run.r.wakes() && early > 3, "light grows with the display off");
        run.play(20 * 60000, 32 * 60000);
        Mask alarm;
        findWords(plates[1], "3:ALARM", alarm);
        bool rings = true;
        for (int i = 0; i < 256; i++) rings &= !alarm.test(i / 16, i % 16) || (run.r.frame()[i].r > 20 && run.r.frame()[i].g < 20);
        check(brightest(run) >= run.s.wakeBri - 2 && brightest(run) <= MAX_BRIGHTNESS && rings, "full light and the word ALARM");
        run.play(32 * 60000, 42 * 60000);
        check(!run.r.wakes() && !litPixels(run.r), "off again after ten minutes");
    }
    {
        Run run(friday, 6, 40, 0);
        run.s.wake = true;
        run.begin();
        run.play(20, 1000);
        check(run.r.wakes(), "begins in the middle after a restart");
        run.r.stopWaking();
        run.play(1000, 120000);
        check(!run.r.wakes() && run.showsTime(), "stopped until the next time");
    }
    for (const auto &when : {std::make_pair(friday + 1, false), std::make_pair(friday + 3, true)}) {  // Saturday, Monday
        Run run(when.first, 6, 50, 0);
        run.s.wake = true;
        run.begin();
        check(run.r.wakes() == when.second, "only on its days");
    }
    {  // over midnight: the light for Monday 00:10 begins on Sunday
        Run run(friday + 2, 23, 50, 0);
        run.s.wake = true, run.s.wakeTime = 10, run.s.wakeDays = 1;
        run.begin();
        check(run.r.wakes(), "begins on the day before");
        run.play(20, 31 * 60000);
        check(!run.r.wakes(), "over");
    }
    {
        Run run(friday, 10, 24, 0);
        run.begin();
        run.r.showSignal({iconByName("washer"), 4, "OK", 0xffffff});
        run.r.showSignal({iconByName("bell"), 4});
        run.play(20, 3000);
        Overlay washer, bell;
        drawIcon(washer, iconByName("washer"), 2000);
        drawIcon(bell, iconByName("bell"), 2000);
        auto same = [&](const Overlay &o) { for (int i = 0; i < 256; i++) if ((o.color[i] != 0) != (litPixel(run.r, i))) return false; return true; };
        check(same(washer), "first signal");
        run.play(3000, 5000);
        check(!same(washer) && !same(bell) && !run.showsTime(), "then its text");
        run.play(5000, 9000);
        check(same(bell), "then the second signal");
        run.play(9000, 12000);
        check(run.showsTime(), "and the time");
        std::string films(PICTURES * FILM_PLACE, 0);
        films.replace(FILM_PLACE, filmSize(1), filmOfPaints(std::string(256, '1')));
        run.r.setFilms(reinterpret_cast<const uint8_t *>(films.data()));
        run.r.configure(run.s);
        run.r.showSignal({iconByName("picture2"), 600});
        run.play(12000, 14000);
        check(litPixels(run.r) == 256, "own picture");
        run.r.showSignal({iconByName("bell"), 4});
        run.play(14000, 16500);
        check(same(bell), "a signal does not wait for a picture");
        run.r.startAct(Act::None);
        run.play(16500, 17500);
        check(run.showsTime(), "ended by hand");
        run.r.startGame(Game::Kind::Snake);
        run.play(17500, 18000);
        run.r.showSignal({iconByName("bell"), 4});
        run.play(18000, 19000);
        check(run.r.currentGame().running(), "a signal waits for the game");
    }
    auto counts = [&](auto prepare, int hour, int minute, int minutes) {  // seconds in which something else than the time is shown
        Run run(friday, hour, minute, 0);
        prepare(run);
        run.begin();
        int seconds = 0;
        for (int i = 0; i < minutes * 60; i++) run.play(i ? i * 1000 - 400 : 20, i * 1000 + 600), seconds += !run.showsTime();
        return seconds;
    };
    const auto rainy = [](Run &run) { run.s.rainWarn = true, run.r.setRain(80); };
    check(counts(rainy, 6, 30, 30) == 0 && counts(rainy, 7, 0, 60) > 100 && counts(rainy, 8, 0, 60) == 0, "umbrella in its hour");
    check(counts([](Run &run) { run.s.rainWarn = true, run.r.setRain(20); }, 7, 0, 30) == 0, "no umbrella without rain");
    check(counts([](Run &run) { run.s.moon = true; }, 12, 0, 60) == 0 && counts([](Run &run) { run.s.moon = run.s.night = true, run.s.dayStart = 600, run.s.dayEnd = 601, run.s.wordNightBri = 25; }, 12, 0, 60) >= 18, "moon only at night");
    check(counts([](Run &run) { run.s.energy = true, run.r.setEnergy({2300, 80, -1}); }, 12, 1, 20) >= 14 && counts([](Run &run) { run.s.energy = true; }, 12, 1, 20) == 0, "energy only with values");
    {
        Run run(dayNumber(2026, 12, 25), 12, 0, 0);
        run.s.festive = true;
        run.begin();
        run.play(20, 3000);
        check(!run.showsTime() && run.r.moving(), "snow at Christmas");
    }
    for (int plate = 0; plate < PLATE_COUNT; plate++) {  // spelled, or as scrolling text if the plate lacks a letter
        std::set<std::string> answers;
        for (uint32_t random = 0; random < 40; random++) answers.insert(oracleAnswer(plates[plate], random));
        check(answers.size() == 3, std::string(plates[plate].id) + " has three answers");
        Run run(friday, 10, 24, 0);
        run.s.plate = plate, run.s.minutes = false;
        run.begin();
        run.r.askOracle();
        run.play(20, ORACLE_MS + 1400);
        check(!run.showsTime() && litPixels(run.r) > 0, std::string(plates[plate].id) + " answers");
        run.play(ORACLE_MS + 1400, 22000);
        check(run.showsTime(), std::string(plates[plate].id) + " has answered");
    }
    {
        const std::vector<Mask> letters = findLetters(plates[1], "PIZZA", 5, true);
        Mask all;
        int lit = 0;
        for (const Mask &letter : letters) all |= letter;
        for (int row = 0; row < SIZE; row++) lit += __builtin_popcount(all.rows[row]);
        check(lit == int(letters.size()) && lit >= 4, "every letter has its own place");
        Run run(friday, 10, 24, 0);
        run.begin();
        run.r.askOracle();
        run.play(20, 2000);
        check(!run.showsTime(), "the oracle thinks");
        run.play(2000, 20000);
        check(run.showsTime(), "and is done");
        run.r.showLetters("PIZZA");
        run.play(20000, 22000);
        check(litPixels(run.r) == lit, "letters of the riddle");
    }
    float t;
    int code, rain;
    const std::string now = "{\"current\":{\"temperature_2m\":9,\"weather_code\":1},\"hourly_units\":{\"precipitation_probability\":\"%\"},\"hourly\":{\"precipitation_probability\":";
    check(parseWeather(now + "[0,null,63,12]}}", t, code, rain) && rain == 63 && parseWeather(now + "[]}}", t, code, rain) && rain == -1 && parseWeather(now + "[7", t, code, rain) && rain == 7, "probability of rain");
    int day = 0;
    const std::string units = "{\"daily_units\":{\"time\":\"iso8601\",\"temperature_2m_max\":\"C\"},\"daily\":{\"time\":[\"2026-12-31\",\"2027-01-01\"],\"temperature_2m_max\":[";
    check(parseTomorrow(units + "9.2,-3.5]}}", t, day) && t == -3.5f && day == dayNumber(2027, 1, 1), "tomorrow");
    check(parseTomorrow(units + "null,4]}}", t, day) && t == 4, "only tomorrow known");
    for (const std::string &bad : {std::string(), now, units, units + "9.2]}}", units + "9.2,null]}}", units + "9.2,900]}}"}) check(!parseTomorrow(bad, t, day), "tomorrow is not known: " + bad);
}

int main(int, char **arguments) {
    testPictures();
    testFilms();
    testSchedule();
    testUpdates();
    testScores();
    testHelpers();
    testComments();
    testActs();
    testNewYear();
    testSpelling();
    testSky();
    testGames();
    testGrids();
    testLockedPlates();
    testWords();
    testReadingOrder();
    testSingular();
    testSketch2023();
    testLeds();
    testDay();
    testSettings();
    testTextTools();
    testFont();
    testRenderer();
    testSetupText();
    testReminders();
    testDatedWords();
    testSpreadPlates();
    testSameSentences();
    testOffice();
    testOwnTexts();
    testTextSpeed();
    testTransitions();
    testFavorites();
    testTimer();
    testMqtt();
    testWeather();
    writeSentences(arguments[1]);
    printf("%d checks, %d failures\n", checks, failures);
    return failures > 0;
}
