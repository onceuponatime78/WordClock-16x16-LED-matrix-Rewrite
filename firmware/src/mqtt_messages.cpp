// SPDX-License-Identifier: GPL-3.0-only
#include "mqtt_messages.h"

#include <stdio.h>

#include <algorithm>

#include "own_texts.h"
#include "pictures.h"
#include "plates.h"
#include "updates.h"

static const char *onOff(bool on) { return on ? "ON" : "OFF"; }

std::string mqttState(const Settings &s, const MqttStatus &status) {
    const uint32_t color = status.night ? s.wordNight : s.wordDay;
    const int brightness = status.night ? s.wordNightBri : s.wordDayBri;
    char rgb[12];
    snprintf(rgb, sizeof(rgb), "%u,%u,%u", unsigned(color >> 16 & 255), unsigned(color >> 8 & 255), unsigned(color & 255));
    Json json;
    json.add("light", onOff(s.on)).add("brightness", brightness * 100 / MAX_BRIGHTNESS).add("color", rgb);
    json.add("effect", *status.sky ? std::string("Sky: ") + status.sky : s.fx ? status.effect : "off");  // WLED has an effect "Rain" too
    const Plate &plate = plates[s.plate];
    const uint32_t places = ((1u << extraWordCount(plate)) - 1) | ownPlaces(s.ownTexts, plate);
    for (int i = 0; i < WORD_PLACES; i++)
        if (places >> i & 1) json.add(("word" + std::to_string(i + 1)).c_str(), onOff((s.words | status.reminded) >> i & 1));
    json.add("timer", (status.timer + 59) / 60).add("alarm", onOff(status.alarm)).add("wake", onOff(s.wake));
    auto known = [&json](const char *name, int number) { json.raw(name, number < 0 ? "null" : std::to_string(number)); };
    known("solar", status.solar);
    known("battery", status.battery);
    known("car", status.car);
    return json.str();
}

std::string mqttUpdate(const std::string &version, const std::string &latest, const std::string &notes, int percent) {
    Json json;
    json.add("installed_version", version).add("title", "WordClock 16x16 Studio").add("release_url", RELEASES);
    if (!latest.empty()) json.add("latest_version", latest);
    if (!notes.empty()) {
        size_t length = std::min<size_t>(notes.size(), 250);  // Home Assistant takes 255 characters
        while (length < notes.size() && length && (notes[length] & 0xc0) == 0x80) length--;
        json.add("release_summary", notes.substr(0, length) + (length < notes.size() ? "..." : ""));
    }
    json.add("in_progress", percent >= 0).raw("update_percentage", percent <= 0 ? "null" : std::to_string(percent));
    return json.str();
}

std::string mqttDiscovery(const Settings &s, const std::string &id, const std::string &base, const std::string &version,
                          const std::string &address, int effects, std::string (*effect)(int)) {
    const std::string set = base + "/set/", state = base + "/state";
    const Plate &plate = plates[s.plate];
    std::string text;
    text.reserve(MAX_DISCOVERY);

    Json device, origin, head;
    device.add("identifiers", id).add("name", "WordClock").add("manufacturer", "AWSW").add("model", "WordClock 16x16").add("sw_version", version);
    if (!address.empty()) device.add("configuration_url", "http://" + address + "/");
    origin.add("name", "WordClock 16x16 Studio").add("sw_version", version).add("support_url", "https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite");
    head.raw("device", device.str()).raw("origin", origin.str()).add("state_topic", state).add("availability_topic", base + "/available");
    text += head.str();  // keeps the reserved block
    text.pop_back();  // the brace; the entities follow
    text += ",\"components\":{";

    auto entity = [&](const char *platform, const std::string &name) {
        Json json;
        json.add("platform", platform).add("unique_id", id + "_" + name);
        return json;
    };
    auto value = [](const std::string &name) { return "{{ value_json." + name + " }}"; };
    auto append = [&text](const std::string &name, const Json &json) {
        text += '"' + name + "\":";
        text += json.str();
        text += ',';
    };

    for (int i = 0; i < WORD_PLACES; i++) {
        const bool own = i >= extraWordCount(plate);
        const std::string text = own ? ownText(s.ownTexts, plate, i) : plate.extra[i].name;
        const std::string name = "word" + std::to_string(i + 1);
        Json word;
        if (!text.empty()) {
            word = entity("switch", name);
            word.add("name", text).add("icon", own ? "mdi:message-text" : "mdi:format-letter-case");
            word.add("command_topic", set + "word/" + std::to_string(i + 1)).add("value_template", value(name));
        } else {
            word.add("platform", "switch");  // removes the word of another plate, or a text that was deleted
        }
        append(name, word);
    }
    append("text", entity("text", "text").add("name", "Message").add("icon", "mdi:message-text").add("command_topic", set + "text").add("max", 255));
    append("spell", entity("text", "spell").add("name", "Secret message").add("icon", "mdi:ghost").add("command_topic", set + "spell").add("max", 80));
    append("signal", entity("text", "signal").add("name", "Signal").add("icon", "mdi:bell").add("command_topic", set + "signal").add("max", 255));
    append("wake", entity("switch", "wake").add("name", "Wake-up light").add("icon", "mdi:weather-sunset-up").add("command_topic", set + "wake").add("value_template", value("wake")));
    auto number = [&](const std::string &name, const char *title, const char *icon, int max, const char *unit) {
        append(name, entity("number", name).add("name", title).add("icon", icon).add("command_topic", set + name).add("value_template", value(name))
                         .add("min", 0).add("max", max).add("mode", "box").add("unit_of_measurement", unit));
    };
    number("solar", "Solar power", "mdi:solar-power", 99000, "W");
    number("battery", "House battery", "mdi:home-battery", 100, "%");
    number("car", "Car battery", "mdi:car-electric", 100, "%");
    append("timer", entity("number", "timer").add("name", "Timer").add("icon", "mdi:timer-outline").add("command_topic", set + "timer")
                        .add("value_template", value("timer")).add("min", 0).add("max", 99).add("mode", "box").add("unit_of_measurement", "min"));
    append("alarm", entity("binary_sensor", "alarm").add("name", "Timer finished").add("icon", "mdi:timer-alert").add("value_template", value("alarm")));
    append("show", entity("button", "show").add("name", "Show").add("icon", "mdi:creation").add("command_topic", set + "show"));
    append("digits", entity("button", "digits").add("name", "Time in digits").add("icon", "mdi:numeric").add("command_topic", set + "digits"));
    append("temperature", entity("button", "temperature").add("name", "Outside temperature").add("icon", "mdi:thermometer").add("command_topic", set + "temperature"));

    append("update", entity("update", "update").add("name", "Firmware").add("device_class", "firmware").add("state_topic", base + "/update").add("command_topic", set + "update").add("payload_install", "install"));

    Json light = entity("light", "light");
    light.raw("name", "null").add("icon", "mdi:clock-digital");  // no name of its own: the main function of the device
    light.add("command_topic", set + "light").add("state_value_template", value("light"));
    light.add("brightness_command_topic", set + "brightness").add("brightness_state_topic", state);
    light.add("brightness_value_template", value("brightness")).add("brightness_scale", 100);
    light.add("rgb_command_topic", set + "color").add("rgb_state_topic", state).add("rgb_value_template", value("color"));
    light.add("effect_command_topic", set + "effect").add("effect_state_topic", state).add("effect_value_template", value("effect"));
    text += "\"light\":" + light.str();
    text.pop_back();
    text += ",\"effect_list\":[\"off\"";
    for (int i = 0; i < effects; i++) {
        const std::string name = effect(i);
        if (name.empty()) continue;
        text += ',';
        text += jsonString(name);
    }
    return text += "]}}}";
}

static bool parseRgb(const std::string &text, std::string &color) {
    const size_t first = text.find(','), second = text.find(',', first + 1);
    int r, g, b;
    if (first == std::string::npos || second == std::string::npos) return false;
    if (!parseNumber(text.substr(0, first), 0, 255, r) || !parseNumber(text.substr(first + 1, second - first - 1), 0, 255, g) || !parseNumber(text.substr(second + 1), 0, 255, b)) return false;
    color = colorText(r << 16 | g << 8 | b);
    return true;
}

// "washer", "washer: Washing machine done" or "washer #7fd4ff: Washing machine done"
static bool parseSignal(const std::string &payload, std::string &action, Params &params) {
    const size_t colon = std::min(payload.find(':'), payload.size());
    std::string icon = payload.substr(0, colon), color;
    const size_t hash = icon.find('#');
    if (hash != std::string::npos) {
        color = icon.substr(hash);
        icon.resize(hash);
        while (!color.empty() && color.back() == ' ') color.pop_back();
    }
    while (!icon.empty() && icon.back() == ' ') icon.pop_back();
    if (iconByName(icon) < 0) return false;
    action = "signal";
    params = {{"icon", icon}};
    if (!color.empty()) params.emplace_back("color", color);
    const size_t text = payload.find_first_not_of(' ', colon + 1);
    if (text != std::string::npos && colon < payload.size()) params.emplace_back("text", payload.substr(text));
    return true;
}

bool mqttCommand(const std::string &command, const std::string &payload, bool night, std::string &action, Params &params) {
    action.clear();
    params.clear();
    bool on;
    int number;
    if (command == "light") {
        if (!parseBool(payload == "ON" ? "on" : payload == "OFF" ? "off" : payload, on)) return false;
        action = on ? "on" : "off";
    } else if (command == "brightness") {
        if (!parseNumber(payload, 0, 100, number)) return false;
        params = {{night ? "wordNightBri" : "wordDayBri", std::to_string((number * MAX_BRIGHTNESS + 50) / 100)}};
    } else if (command == "color") {
        std::string color;
        if (!parseRgb(payload, color)) return false;
        if (night) params = {{"wordNight", color}};
        else params = {{"wordDay", color}, {"random", "0"}};
    } else if (command == "effect") {
        action = payload == "off" ? "effect/off" : "effect";
        params = {{"name", payload}};
    } else if (command.compare(0, 5, "word/") == 0) {
        if (!parseNumber(command.substr(5), 1, WORD_PLACES, number)) return false;
        if (!parseBool(payload == "ON" ? "on" : payload == "OFF" ? "off" : payload, on)) return false;
        action = "word";
        params = {{"name", std::to_string(number)}, {"on", on ? "1" : "0"}};
    } else if (command == "text") {
        action = "text";
        params = {{"text", payload}};
    } else if (command == "spell") {
        action = "spell";
        params = {{"text", payload}};
    } else if (command == "signal") {
        return parseSignal(payload, action, params);
    } else if (command == "wake") {
        if (payload == "stop") return action = "wake/off", true;
        action = "wake";
        if (payload.find(':') != std::string::npos) params = {{"time", payload}};
        else params = {{"on", payload == "ON" ? "1" : payload == "OFF" ? "0" : payload}};
    } else if (command == "solar" || command == "battery" || command == "car") {
        action = "energy";
        params = {{command, payload}};
    } else if (command == "timer") {
        action = "timer";
        params = {{"minutes", payload}};
    } else if (command == "update") {
        if (payload != "install" && payload != "check") return false;
        action = payload == "install" ? "update" : "update/check";
    } else if (command == "show") {
        action = "show";
    } else if (command == "digits") {
        action = "time";
    } else if (command == "temperature") {
        action = "temperature";
    } else {
        return false;
    }
    return true;
}
