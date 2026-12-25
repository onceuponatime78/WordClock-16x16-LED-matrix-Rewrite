// SPDX-License-Identifier: GPL-3.0-only
#include <math.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

#include "font.h"
#include "plates.h"
#include "renderer.h"
#include "mqtt_messages.h"
#include "sun.h"
#include "weather.h"
#include "settings.h"
#include "sketch_2023.h"
#include "text_tools.h"

static int checks = 0, failures = 0;

static void check(bool good, const std::string &what) {
    checks++;
    if (good) return;
    failures++;
    printf("FAILED: %s\n", what.c_str());
}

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
    const std::pair<const char *, const char *> files[] = {{"../plates/2025.txt", "2025"}, {"../plates/2024-pl.txt", "2024"}};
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
        check(sections == (strcmp(file.second, "2025") ? 1 : 7), std::string("sections in ") + file.first);
    }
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
        {"de2025", "ES IST FÜNF NACH HALB ZWEI"}, {"en2025", "IT IS TWENTY FIVE TO TWO"}, {"es2025", "SON LAS DOS MENOS VEINTICINCO"},
        {"fr2025", "IL EST DEUX HEURES MOINS VINGT-CINQ"}, {"it2025", "È L'UNA E TRENTACINQUE"}, {"nl2025", "HET IS VIJF OVER HALF TWEE"},
        {"sv2025", "KLOCKAN ÄR FEM ÖVER HALV TVÅ"}, {"pl2024", "JEST ZA DWADZIEŚCIA PIĘĆ DRUGA"}, {"de2023", "ES IST FÜNF NACH HALB ZWEI"},
        {"en2023", "IT IS TWENTY FIVE TO TWO"}, {"nl2023", "HET IS VIJF OVER HALF TWEE"}, {"sv2023", "KLOCKAN ÄR FEM ÖVER HALV TVÅ"}};
    for (const auto &pair : expected) check(sentence(plateById(pair[0]), 13, 35) == pair[1], std::string(pair[0]) + " 13:35 " + sentence(plateById(pair[0]), 13, 35));
}

static void testSingular() {
    const char *one[][3] = {{"de2025", "+ 1 MINUTE", "+ 2 MINUTEN"}, {"en2025", "+ 1 MINUTE", "+ 2 MINUTES"}, {"es2025", "+ 1 MINUTO", "+ 2 MINUTOS"},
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
        if (fields[i].valid) check(fields[i].valid(fields[i].standardText), std::string("valid default ") + fields[i].name);
    }
    check((int)names.size() == fieldCount, "setting names are different");
    check(s.wordDayBri == 25 && s.dayStart == 420 && !strcmp(s.ntp, "pool.ntp.org") && s.wordColor[15] == 0xff3b30, "defaults");

    check(changeSettings(s, parseForm("wordDay=%23FF8000&dayStart=390&fx=on&wordColor15=010203"), wrong), "change");
    check(s.wordDay == 0xff8000 && s.dayStart == 390 && s.fx && s.wordColor[15] == 0x010203 && s.wordColor[14] == 0xff3b30, "changed values");
    check(!changeSettings(s, parseForm("dayEnd=100&wordDayBri=51"), wrong) && wrong == "wordDayBri" && s.dayEnd == 1320, "all or nothing");
    for (const char *bad : {"dayStart=1440", "dayStart=-1", "dayStart=", "dayStart=7x", "wordDay=12345", "wordDay=gggggg", "on=maybe", "plate=12", "plate=99999999999",
                            "nothing=1", "soft=1", "transition=5", "fxFavorites=12", "fxFavorites=g", "reminders=x", "password=x", "token=x", "sessions=x", "ssid=x", "offline=1", "wifiPassword=x", "tz=", "tz=Berlin", "tz=C1", "tz=CET-1;x", "ntp=", "ntp=a%20b", "ntp=%3Cb%3E"})
        check(!changeSettings(s, parseForm(bad), wrong), std::string("refuses ") + bad);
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
}

static void testMqtt() {
    Settings s = defaultSettings();
    s.plate = 1, s.words = 1, s.wordDayBri = 25;
    const MqttStatus status{false, "Polar Lights", 2, 61, false};
    check(mqttState(s, status).find("{\"light\":\"ON\",\"brightness\":50,\"color\":\"255,197,138\",\"effect\":\"off\",\"word1\":\"ON\",\"word2\":\"ON\",\"word3\":\"OFF\"") == 0, mqttState(s, status));
    check(mqttState(s, status).find("\"timer\":2,\"alarm\":\"OFF\"}") != std::string::npos, "minutes are rounded up");
    s.fx = true;
    check(mqttState(s, status).find("\"effect\":\"Polar Lights\"") != std::string::npos, "effect in the state");

    std::string action;
    Params params;
    auto run = [&](const char *command, const char *payload, bool night = false) {
        if (!mqttCommand(command, payload, night, action, params)) return std::string("-");
        std::string text = action;
        for (const auto &p : params) text += " " + p.first + "=" + p.second;
        return text;
    };
    check(run("light", "ON") == "on" && run("light", "OFF") == "off" && run("light", "x") == "-", "light");
    check(run("brightness", "40") == " wordDayBri=20" && run("brightness", "1", true) == " wordNightBri=1" && run("brightness", "101") == "-", "brightness");
    check(run("color", "255,128,0") == " wordDay=#ff8000 random=0" && run("color", "1,2,3", true) == " wordNight=#010203", "colour");
    check(run("color", "1,2") == "-" && run("color", "1,2,300") == "-" && run("color", "") == "-", "wrong colours");
    check(run("effect", "Polar Lights") == "effect name=Polar Lights" && run("effect", "off").find("effect/off") == 0, "effect");
    check(run("word/3", "ON") == "word name=3 on=1" && run("word/17", "ON") == "-" && run("word/", "ON") == "-", "word");
    check(run("text", "Hi") == "text text=Hi" && run("timer", "5") == "timer minutes=5" && run("show", "PRESS") == "show" && run("digits", "PRESS") == "time" && run("temperature", "PRESS") == "temperature" && run("reset", "1") == "-", "others");
    for (int brightness = 0; brightness <= MAX_BRIGHTNESS; brightness++) {
        s.wordDayBri = brightness;
        const int percent = brightness * 100 / MAX_BRIGHTNESS;
        check(run("brightness", std::to_string(percent).c_str()) == " wordDayBri=" + std::to_string(brightness), "brightness comes back unchanged");
    }
    // For the check with a real JSON parser in run.sh
    FILE *file = fopen("build/discovery.jsonl", "w");
    for (int i = 0; i < PLATE_COUNT; i++) {
        s.plate = i;
        fprintf(file, "%s\n", mqttDiscovery(s, "wordclock-a1b2c3", "wordclock/a1b2c3", "1.2.0", "192.168.1.2", 209, [](int i) { return i == 5 ? "" : "\"FX\" " + std::to_string(i); }).c_str());
    }
    fclose(file);
}

static void testWeather() {
    check(weatherUrl("52.524,-13.4") == "http://api.open-meteo.com/v1/forecast?latitude=52.52&longitude=-13.40&current=temperature_2m", "rounded place");
    check(weatherUrl("").empty() && weatherUrl("91,0").empty(), "no place, no question");
    float t = 99;
    const std::string units = "{\"current_units\":{\"temperature_2m\":\"C\"},";
    check(parseTemperature(units + "\"current\":{\"interval\":900,\"temperature_2m\":-6.4}}", t) && fabsf(t + 6.4f) < 0.01f, "temperature");
    for (const char *bad : {"", "\"current\":{\"temperature_2m\":null}}", "\"current\":{\"temperature_2m\":", "\"current\":{\"temperature_2m\":6", "\"current\":{\"temperature_2m\":900}}", "\"current\":{\"temperature_2m\":nan}}", "\"current\":{}}"})
        check(!parseTemperature(units + bad, t), std::string("bad answer ") + bad);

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
            if (!strncmp(plates[plate].extra[i].name, "TEMPERATUR", 10)) has = findWords(plates[plate], plates[plate].extra[i].words, word);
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

int main(int, char **arguments) {
    testGrids();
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
    testTransitions();
    testFavorites();
    testTimer();
    testMqtt();
    testWeather();
    writeSentences(arguments[1]);
    printf("%d checks, %d failures\n", checks, failures);
    return failures > 0;
}
