// SPDX-License-Identifier: GPL-3.0-only
#include "actions.h"

#include <math.h>
#include <stdlib.h>
#include <strings.h>

#include <algorithm>
#include <memory>

#include "animation.h"
#include "film_store.h"
#include "own_texts.h"
#include "scores.h"
#include "shared.h"
#include "update_link.h"

std::string applySettings(const Params &params, uint32_t *revision) {
    Lock lock(shared.mutex);
    const auto settings = std::make_unique<Settings>(shared.settings);
    std::string wrong;
    if (!changeSettings(*settings, params, wrong)) return wrong.empty() ? "?" : wrong;
    if (!WledFx::info(settings->fxId)) return "fxId";
    if (settings->fxPalette >= WledFx::paletteCount()) return "fxPalette";
    if (findParam(params, "fxId")) loadEffectDefaults(*settings, params);
    shared.settings = *settings;
    shared.changed();
    if (revision) *revision = shared.revision;
    return "";
}

namespace {

int percentToBrightness(int percent) { return (percent * MAX_BRIGHTNESS + 50) / 100; }

std::string switchWord(const Params &params) {
    bool on = true;
    if (findParam(params, "on") && !parseBool(value(params, "on"), on)) return "wrong value: on";
    uint32_t color = 0;
    const bool newColor = findParam(params, "color");
    if (newColor && !parseColor(value(params, "color"), color)) return "wrong value: color";
    const std::string name = value(params, "name");
    std::string error = "unknown word";
    int found = -1;
    change([&](Settings &s) {
        const Plate &plate = plates[s.plate];
        const uint32_t phrases = (1u << extraWordCount(plate)) - 1;
        for (int i = 0; i < WORD_PLACES; i++) {
            const std::string text = 1u << i & phrases ? plate.extra[i].name : ownText(s.ownTexts, plate, i);
            if (text.empty() || (strcasecmp(text.c_str(), name.c_str()) && name != std::to_string(i + 1))) continue;
            if (on && plate.single && 1u << i & phrases) s.words &= ~phrases;  // they share words
            s.words = on ? s.words | 1u << i : s.words & ~(1u << i);
            if (newColor) s.wordColor[i] = color;
            error.clear();
            found = i;
        }
    });
    if (!on && found >= 0 && !sendCommand({Command::Dismiss, found})) return "busy";  // also ends a reminder
    return error;
}

std::string scrollText(const Params &params) {
    Command command{Command::Text};
    command.text = value(params, "text");
    if (command.text.empty() || command.text.size() > 500) return "wrong value: text";
    {
        Lock lock(shared.mutex);
        command.color = shared.settings.textColor;
        command.value = shared.settings.textBri;
        if (!shared.settings.on) return "display is off";
    }
    if (findParam(params, "color") && !parseColor(value(params, "color"), command.color)) return "wrong value: color";
    if (findParam(params, "brightness")) {
        int percent;
        if (!parseNumber(value(params, "brightness"), 0, 100, percent)) return "wrong value: brightness";
        command.value = percentToBrightness(percent);
    }
    return sendCommand(std::move(command)) ? "" : "busy";
}

std::string startEffect(const Params &params) {
    const std::string name = value(params, "name");
    int id;
    if (!parseNumber(name, 0, 255, id)) id = effectByName(name);
    const std::string wrong = applySettings({{"fxId", std::to_string(id)}, {"fx", "1"}});
    return wrong.empty() ? "" : "unknown effect";
}

std::string setColors(const Params &params) {
    Params settings;
    if (const std::string *words = findParam(params, "words")) settings = {{"wordDay", *words}, {"wordNight", *words}};
    if (const std::string *back = findParam(params, "background")) {
        settings.emplace_back("backDay", *back);
        settings.emplace_back("backNight", *back);
    }
    return settings.empty() || !applySettings(settings).empty() ? "wrong value: words or background" : "";
}

std::string setBrightness(const Params &params) {
    int percent;
    if (!parseNumber(value(params, "value"), 0, 100, percent)) return "wrong value: value";
    return sendCommand({Command::Brightness, percentToBrightness(percent)}) ? "" : "busy";
}

std::string startShow(const Params &params) {
    int seconds;
    {
        Lock lock(shared.mutex);
        seconds = shared.settings.fxShow;
        if (!shared.settings.on) return "display is off";
    }
    if (findParam(params, "seconds") && !parseNumber(value(params, "seconds"), 0, 3600, seconds)) return "wrong value: seconds";
    return sendCommand({Command::Show, seconds}) ? "" : "busy";
}

bool displayOn() {
    Lock lock(shared.mutex);
    return shared.settings.on;
}

std::string startAct(const Params &params) {
    const std::string name = value(params, "name");
    const Act act = actByName(name);
    if (act == Act::None && name != "off") return "wrong value: name";
    if (!displayOn()) return "display is off";
    if (act == Act::Energy) {
        Lock lock(shared.mutex);
        if (!shared.report.energy.count()) return "no values yet";
    }
    return sendCommand({Command::Act, int(act)}) ? "" : "busy";
}

std::string spellText(const Params &params, Command::Type type) {
    Command command{type};
    command.text = value(params, "text");
    if (command.text.empty() || command.text.size() > 80) return "wrong value: text";
    if (!displayOn()) return "display is off";
    int plate;
    {
        Lock lock(shared.mutex);
        plate = shared.settings.plate;
    }
    if (findLetters(plates[plate], command.text, 0).empty()) return "letters are not on the plate";
    return sendCommand(std::move(command)) ? "" : "busy";
}

std::string showSignal(const Params &params) {
    Command command{Command::Signal};
    command.value = iconByName(value(params, "icon"));
    if (command.value < 0) return "wrong value: icon";
    command.text = value(params, "text");
    if (command.text.size() > 500) return "wrong value: text";
    const uint8_t *film = nullptr;
    if (const int number = pictureOf(command.value); number >= 0) {
        film = storedFilm(number);
        if (!filmCount(film)) return "this picture is empty";
    }
    int seconds = std::min(std::max<int>((filmMs(film) + 999) / 1000, 6), 60);  // the whole film, if nobody says how long
    if (findParam(params, "seconds") && !parseNumber(value(params, "seconds"), 1, MAX_SIGNAL_S, seconds)) return "wrong value: seconds";
    command.time = seconds;
    {
        Lock lock(shared.mutex);
        command.color = shared.settings.textColor;
        if (!shared.settings.on) return "display is off";
    }
    if (findParam(params, "color") && !parseColor(value(params, "color"), command.color)) return "wrong value: color";
    return sendCommand(std::move(command)) ? "" : "busy";
}

std::string setEnergy(const Params &params) {
    static const char *const names[] = {"solar", "battery", "car"};
    bool any = false;
    for (int i = 0; i < 3; i++) {
        const std::string *text = findParam(params, names[i]);
        if (!text) continue;
        char *end;
        const double number = strtod(text->c_str(), &end);  // sensors like to send decimals
        if (end == text->c_str() || *end || !(number > -100000 && number <= (i ? 100 : 99000))) return std::string("wrong value: ") + names[i];
        Command command{Command::Energy, i};
        command.time = lround(fmax(number, 0));  // at night an inverter takes a few watts itself
        if (!sendCommand(std::move(command))) return "busy";
        any = true;
    }
    return any ? "" : "wrong value: solar, battery or car";
}

std::string setWaking(const Params &params) {
    Params settings;
    if (const std::string *on = findParam(params, "on")) settings.emplace_back("wake", *on);
    if (const std::string *time = findParam(params, "time")) {
        int hour, minute;
        const size_t colon = time->find(':');
        if (colon == std::string::npos || !parseNumber(time->substr(0, colon), 0, 23, hour) || !parseNumber(time->substr(colon + 1), 0, 59, minute)) return "wrong value: time";
        settings.emplace_back("wakeTime", std::to_string(hour * 60 + minute));
    }
    return settings.empty() || !applySettings(settings).empty() ? "wrong value: on or time" : "";
}

std::string changeScores(const std::string *name) {  // nullptr = delete all
    Lock lock(shared.mutex);
    std::string scores = shared.settings.scores;
    if (!name) scores.clear();
    else if (!nameScore(scores, *name)) return "wrong value: name";
    copyText(shared.settings.scores, scores);
    shared.changed();
    return "";
}

std::string startGame(const Params &params) {
    Game::Kind kind;
    if (!Game::kindByName(value(params, "name"), kind)) return "wrong value: name";
    if (!displayOn()) return "display is off";
    return sendCommand({Command::Game, int(kind)}) ? "" : "busy";
}

std::string pressKey(const Params &params) {
    Game::Key key;
    int player = 0;
    if (!Game::keyByName(value(params, "key"), key)) return "wrong value: key";
    if (findParam(params, "player") && !parseNumber(value(params, "player"), 0, 1, player)) return "wrong value: player";
    Command command{Command::Key, int(key)};
    command.time = player;
    return sendCommand(std::move(command)) ? "" : "busy";
}

std::string startTimer(const Params &params) {
    int minutes = 0, seconds = 0;
    if (findParam(params, "minutes") && !parseNumber(value(params, "minutes"), 0, MAX_TIMER / 60, minutes)) return "wrong value: minutes";
    if (findParam(params, "seconds") && !parseNumber(value(params, "seconds"), 0, 59, seconds)) return "wrong value: seconds";
    return sendCommand({Command::Timer, minutes * 60 + seconds}) ? "" : "busy";
}

}  // namespace

std::string runAction(const std::string &action, const Params &params) {
    if (action == "on" || action == "off") return applySettings({{"on", action}});
    if (action == "brightness") return setBrightness(params);
    if (action == "brightness/auto") return sendCommand({Command::Brightness, -1}) ? "" : "busy";
    if (action == "color") return setColors(params);
    if (action == "word") return switchWord(params);
    if (action == "text") return scrollText(params);
    if (action == "effect") return startEffect(params);
    if (action == "effect/off") return applySettings({{"fx", "off"}});
    if (action == "show") return startShow(params);
    if (action == "time") return sendCommand({Command::Digital}) ? "" : "busy";
    if (action == "temperature") {
        {
            Lock lock(shared.mutex);
            if (shared.report.temperature == "null") return "temperature is not known";
        }
        return sendCommand({Command::Temperature}) ? "" : "busy";
    }
    if (action == "act") return startAct(params);
    if (action == "spell") return spellText(params, Command::Spell);
    if (action == "letters") return spellText(params, Command::Letters);
    if (action == "oracle") return !displayOn() ? "display is off" : sendCommand({Command::Oracle}) ? "" : "busy";
    if (action == "signal") return showSignal(params);
    if (action == "energy") return setEnergy(params);
    if (action == "wake") return setWaking(params);
    if (action == "wake/off") return sendCommand({Command::StopWaking}) ? "" : "busy";
    if (action == "score") {
        const std::string name = value(params, "name");
        return changeScores(&name);
    }
    if (action == "score/reset") return changeScores(nullptr);
    if (action == "game") return startGame(params);
    if (action == "key") return pressKey(params);
    if (action == "timer") return startTimer(params);
    if (action == "update") return startUpdate(true) ? "" : "busy";
    if (action == "update/check") return startUpdate(false) ? "" : "busy";
    if (action == "timer/off") return sendCommand({Command::Timer, 0}) ? "" : "busy";
    return UNKNOWN_ACTION;
}
