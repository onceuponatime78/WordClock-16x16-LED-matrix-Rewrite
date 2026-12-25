// SPDX-License-Identifier: GPL-3.0-only
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

#include "font.h"
#include "plates.h"
#include "renderer.h"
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

static void testNight() {
    Settings s = defaultSettings();
    s.dayStart = 7 * 60, s.dayEnd = 22 * 60;
    check(!isDay(s, 419) && isDay(s, 420) && isDay(s, 1319) && !isDay(s, 1320) && !isDay(s, 0), "day from 7 to 22");
    s.dayStart = 10 * 60, s.dayEnd = 90;
    check(isDay(s, 0) && isDay(s, 89) && !isDay(s, 90) && !isDay(s, 599) && isDay(s, 600) && isDay(s, 1439), "day over midnight");
    s.dayEnd = s.dayStart;
    check(isDay(s, 0) && isDay(s, 700), "same start and end: always day");
    s.dayEnd = 90, s.night = false;
    check(isDay(s, 300), "night mode switched off");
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
                            "nothing=1", "password=x", "token=x", "ssid=x", "offline=1", "wifiPassword=x", "tz=", "tz=Berlin", "tz=C1", "tz=CET-1;x", "ntp=", "ntp=a%20b", "ntp=%3Cb%3E"})
        check(!changeSettings(s, parseForm(bad), wrong), std::string("refuses ") + bad);
    for (const char *good : {"tz=UTC0", "tz=%3C%2B0330%3E-3%3A30", "tz=EST5EDT%2CM3.2.0%2CM11.1.0", "ntp=192.168.1.1", "ntp=fritz.box"})
        check(changeSettings(s, parseForm(good), wrong), std::string("accepts ") + good);
    check(!changeSettings(s, {{"ntp", std::string(64, 'a')}}, wrong) && changeSettings(s, {{"ntp", std::string(63, 'a')}}, wrong), "length of texts");

    changeSettings(s, parseForm("words=3"), wrong);
    changeSettings(s, parseForm("plate=1"), wrong);
    check(s.words == 0, "another plate has other extra words");

    copyText(s.wifiPassword, "secret1"), copyText(s.password, "secret2"), copyText(s.token, "secret3"), copyText(s.apPassword, "secret4"), copyText(s.ssid, "a\"b<\n");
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
    s.soft = false;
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
    testNight();
    testSettings();
    testTextTools();
    testFont();
    testRenderer();
    testSetupText();
    writeSentences(arguments[1]);
    printf("%d checks, %d failures\n", checks, failures);
    return failures > 0;
}
