// SPDX-License-Identifier: GPL-3.0-only
// The hardware independent part of the firmware for mock_server.py: one command per line, one answer per line.
#include <math.h>
#include <stdio.h>

#include <iostream>
#include <sstream>

#include "renderer.h"

static Renderer renderer;
static Settings settings = defaultSettings();

static const uint32_t *fakeEffect(uint32_t now) {
    static uint32_t frame[Renderer::PIXELS];
    const float t = now / 1000.0f * (0.3f + settings.fxSpeed / 128.0f);
    for (int i = 0; i < Renderer::PIXELS; i++) {
        const float x = i % SIZE, y = i / SIZE;
        const float v = sinf(x / 3 + t) + sinf(y / 4 - t * 0.7f) + sinf((x + y) / 5 + t * 0.5f + settings.fxId);
        const uint32_t g = 90 + 70 * sinf(v * 1.4f), b = 120 + 100 * sinf(v * 1.4f + 1.5f), r = 60 + 60 * sinf(v * 1.4f + 3);
        frame[i] = r << 16 | g << 8 | b;
    }
    return frame;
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

int main() {
    renderer.configure(settings);
    std::string line;
    while (std::getline(std::cin, line)) {
        const std::string command = line.substr(0, line.find(' '));
        const std::string rest = line.size() > command.size() ? line.substr(command.size() + 1) : "";
        std::istringstream in(rest);
        if (command == "set") {
            std::string wrong;
            const bool good = changeSettings(settings, parseForm(rest), wrong);
            renderer.configure(settings);
            std::cout << (good ? "" : wrong);
        } else if (command == "settings") {
            Json json;
            addSettings(json, settings);
            std::cout << json.str();
        } else if (command == "plates") {
            std::cout << platesJson();
        } else if (command == "text") {
            renderer.showText(rest, settings.textColor, settings.textBri);
        } else if (command == "show") {
            renderer.showAnimation(atoi(rest.c_str()));
        } else if (command == "digital") {
            renderer.showDigital();
        } else if (command == "limit") {
            renderer.limitBrightness(atoi(rest.c_str()));
        } else if (command == "progress") {
            renderer.setProgress(atoi(rest.c_str()), 0x4d9dff);
        } else if (command == "frame") {
            Moment m{};
            in >> m.now >> m.timeValid >> m.hour >> m.minute >> m.second >> m.random;
            const bool animated = renderer.update(m);
            renderer.compose(animated ? fakeEffect(m.now) : nullptr);
            printf("%d %d %d ", renderer.moving(), renderer.isNight(), renderer.brightnessLimit());
            for (int i = 0; i < Renderer::PIXELS; i++) printf("%02x%02x%02x", renderer.frame()[i].r, renderer.frame()[i].g, renderer.frame()[i].b);
            printf(" %s", renderer.sentence().c_str());
            fflush(stdout);
        }
        std::cout << std::endl;
    }
}
