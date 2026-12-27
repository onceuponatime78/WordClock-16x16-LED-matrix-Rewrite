// SPDX-License-Identifier: GPL-3.0-only
// The hardware independent part of the firmware for mock_server.py and for the demo in the browser: one command per line,
// one answer per line.
#include <Arduino.h>
#include <esp_random.h>

#include <iostream>
#include <random>
#include <sstream>

#include "animation.h"
#include "renderer.h"
#include "scores.h"

static Renderer renderer;
static Animation animation;
static const uint32_t *effectFrame = nullptr;  // belongs to the animation
static Settings settings = defaultSettings();
static uint8_t films[PICTURES * FILM_PLACE];

unsigned long mockMillis = 0;
MockEsp ESP;
uint32_t esp_random() {
    static std::mt19937 generator{std::random_device{}()};
    return generator();
}

// The effects count their frames, so the ones between two requests are calculated as well.
static const uint32_t *drawEffect(uint32_t now) {
    constexpr uint32_t FRAME_MS = 23, MAX_PAUSE_MS = 1000;
    static uint32_t last = 0;
    if (!effectFrame || now - last > MAX_PAUSE_MS) last = now - FRAME_MS;
    while (now - last >= FRAME_MS) {
        last += FRAME_MS;
        mockMillis = last;
        effectFrame = animation.render(last, esp_random());
    }
    return effectFrame;
}

// The newer actions, without the checks of actions.cpp
static std::string runAction(const std::string &action, const Params &params) {
    static Energy energy;
    auto number = [&](const char *name, int standard) { return findParam(params, name) ? atoi(value(params, name).c_str()) : standard; };
    std::string scores = settings.scores;
    if (action == "signal") {
        const int icon = iconByName(value(params, "icon"));
        if (icon < 0) return "wrong value: icon";
        if (pictureOf(icon) >= 0 && !filmCount(films + pictureOf(icon) * FILM_PLACE)) return "this picture is empty";
        uint32_t color = settings.textColor;
        if (findParam(params, "color")) parseColor(value(params, "color"), color);
        renderer.showSignal({icon, number("seconds", 6), value(params, "text"), color});
    } else if (action == "letters") {
        renderer.showLetters(value(params, "text"));
    } else if (action == "oracle") {
        renderer.askOracle();
    } else if (action == "wake/off") {
        renderer.stopWaking();
    } else if (action == "energy") {
        energy = {number("solar", energy.solar), number("battery", energy.battery), number("car", energy.car)};
        renderer.setEnergy(energy);
    } else if (action == "score") {
        if (!nameScore(scores, value(params, "name"))) return "wrong value: name";
        copyText(settings.scores, scores);
    } else if (action == "score/reset") {
        settings.scores[0] = 0;
    }
    return "";
}

static std::string effectsJson() {
    std::string text;
    for (int i = 0; i < WledFx::effectCount(); i++)
        if (const char *info = WledFx::info(i)) text += (text.empty() ? "[" : ",[") + std::to_string(i) + "," + jsonString(info) + "]";
    std::string palettes = WledFx::paletteNames();
    palettes.erase(std::remove(palettes.begin(), palettes.end(), '\n'), palettes.end());  // an answer is one line
    return "{\"effects\":[" + text + "],\"palettes\":" + palettes + "}";
}

static std::string platesJson() {
    std::string text;
    for (const Plate &plate : plates) {
        std::string grid, words;
        for (int i = 0; i < plate.letterRows; i++) grid += (i ? "," : "") + jsonString(plate.grid[i]);
        for (int i = 0; i < extraWordCount(plate); i++) words += (i ? "," : "") + jsonString(plate.extra[i].name);
        Json json;
        json.add("id", plate.id).add("name", plate.name).raw("grid", "[" + grid + "]").raw("words", "[" + words + "]");
        text += (text.empty() ? "" : ",") + json.str();
    }
    return "[" + text + "]";
}

static std::string answer(const std::string &line) {
    static const bool ready = [] {
        renderer.configure(settings);
        animation.configure(settings, 0);
        renderer.setFilms(films);
        return true;
    }();
    (void)ready;
    std::ostringstream out;
    const std::string command = line.substr(0, line.find(' '));
    const std::string rest = line.size() > command.size() ? line.substr(command.size() + 1) : "";
    std::istringstream in(rest);
    if (command == "set") {
        std::string wrong;
        const Params params = parseForm(rest);
        const bool good = changeSettings(settings, params, wrong);
        if (good && findParam(params, "fxId")) loadEffectDefaults(settings, params);
        renderer.configure(settings);
        animation.configure(settings, mockMillis);
        out << (good ? "" : wrong);
    } else if (command == "settings") {
        Json json;
        addSettings(json, settings);
        out << json.str();
    } else if (command == "plates") {
        out << platesJson();
    } else if (command == "effects") {
        out << effectsJson();
    } else if (command == "text") {
        renderer.showText(rest, settings.textColor, settings.textBri);
    } else if (command == "show") {
        renderer.showAnimation(atoi(rest.c_str()));
    } else if (command == "digital") {
        renderer.showDigital();
    } else if (command == "temperature") {
        if (rest.empty()) renderer.showTemperature();
        else renderer.setTemperature(rest != "none", atof(rest.c_str()));
    } else if (command == "act") {
        const Act act = actByName(rest);
        if (act == Act::None && rest != "off") out << "wrong value: name";
        else renderer.startAct(act);
    } else if (command == "spell") {
        if (findLetters(plates[settings.plate], rest, 0).empty()) out << "letters are not on the plate";
        else renderer.spell(rest);
    } else if (command == "game") {
        Game::Kind kind;
        if (Game::kindByName(rest, kind)) renderer.startGame(kind);
        else out << "wrong value: name";
    } else if (command == "key") {
        std::string name;
        int player = 0;
        in >> name >> player;
        Game::Key key;
        if (Game::keyByName(name, key)) renderer.pressKey(key, player & 1);
    } else if (command == "do") {
        std::string action, query;
        in >> action >> query;
        out << runAction(action, parseForm(query));
    } else if (command == "film") {  // number and hex digits, already checked
        int number = 0;
        std::string digits;
        in >> number >> digits;
        uint8_t *film = films + (number - 1) * FILM_PLACE;
        memset(film, 0, FILM_HEAD);
        for (size_t i = 0; i < digits.size() / 2; i++) film[i] = strtoul(digits.substr(2 * i, 2).c_str(), nullptr, 16);
    } else if (command == "bored") {
        renderer.setBored(rest == "1");
    } else if (command == "sky") {
        renderer.setSky(skyFor(atoi(rest.c_str())));
    } else if (command == "timer") {
        renderer.startTimer(atoi(rest.c_str()));
    } else if (command == "dismiss") {
        renderer.dismissReminder(atoi(rest.c_str()) & 15);
    } else if (command == "limit") {
        renderer.limitBrightness(atoi(rest.c_str()));
    } else if (command == "progress") {
        renderer.setProgress(atoi(rest.c_str()), 0x4d9dff);
    } else if (command == "frame") {
        Moment m{};
        in >> m.now >> m.timeValid >> m.hour >> m.minute >> m.second >> m.random >> m.day >> m.utcOffset;
        renderer.setStatus(m.timeValid ? Renderer::Status::Connecting : Renderer::Status::Setup);
        const uint32_t *effect = nullptr;
        if (renderer.update(m)) effect = drawEffect(m.now);
        else {
            animation.release();
            effectFrame = nullptr;
        }
        mockMillis = m.now;
        renderer.compose(effect);
        std::string game, scores = settings.scores;
        int points;
        if (renderer.takeScore(game, points) && addScore(scores, game, points) >= 0) copyText(settings.scores, scores);
        out << renderer.moving() << ' ' << renderer.isNight() << ' ' << renderer.brightnessLimit() << ' ' << animation.effect() << ' ' << renderer.remindedWords() << ' ';
        out << renderer.timerLeft() << ' ' << renderer.timerEndsAt() << ' ' << renderer.alarm() << ' ' << renderer.day().start << ' ' << renderer.day().end << ' ';
        const std::string score = renderer.currentGame().score();
        out << (renderer.currentGame().running() ? renderer.currentGame().name() : "-") << ' ' << (score.empty() ? "-" : score) << ' ';
        const Energy &energy = renderer.currentEnergy();
        out << renderer.wakes() << ' ' << energy.solar << ' ' << energy.battery << ' ' << energy.car << ' ';
        for (int i = 0; i < Renderer::PIXELS; i++) out << colorText(uint32_t(renderer.frame()[i].r) << 16 | renderer.frame()[i].g << 8 | renderer.frame()[i].b).substr(1);
        out << ' ' << renderer.sentence();
    }
    return out.str();
}

#ifdef __EMSCRIPTEN__
// For demo/demo.js
extern "C" const char *command(const char *line) {
    static std::string text;
    text = answer(line);
    return text.c_str();
}
#else
int main() {
    std::string line;
    while (std::getline(std::cin, line)) std::cout << answer(line) << std::endl;
}
#endif
