// SPDX-License-Identifier: GPL-3.0-only
// Decides what the clock shows and calculates the frame. Knows nothing about LEDs, WiFi or the library
// with the effects, so it also runs in the host tests and in the mock server.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

#include "plates.h"
#include "settings.h"

struct Rgb {
    uint8_t r, g, b;
    bool operator==(const Rgb &o) const { return r == o.r && g == o.g && b == o.b; }
};

struct Moment {
    uint32_t now;  // milliseconds, may overflow
    bool timeValid;
    int hour, minute, second;
    uint32_t random;
};

class Renderer {
public:
    static constexpr int PIXELS = SIZE * SIZE;
    enum class Status : uint8_t { None, Connecting, Setup };  // what is shown while there is no time

    void configure(const Settings &settings);

    void showText(const std::string &text, uint32_t color, int brightness);
    void showAnimation(int seconds);  // without words; 0 ends it
    void showDigital();
    void limitBrightness(int value) { limit = value, dirty = true; }  // -1 = back to the settings
    void setStatus(Status value);
    void setProgress(int percent, uint32_t color);  // -1 = no progress bar

    // First step of a frame: what is to be shown? Returns true if an animation is needed for compose().
    bool update(const Moment &moment);
    // Second step: calculates the frame, returns true if it has changed. The animation may be nullptr.
    bool compose(const uint32_t *animation);

    const Rgb *frame() const { return pixels; }
    bool moving() const { return animated || fading || mode == Mode::Text; }
    bool isNight() const { return night; }
    int brightnessLimit() const { return limit; }
    const std::string &sentence() const { return spoken; }

private:
    enum class Mode : uint8_t { Off, Progress, Text, Digital, Show, Time, Waiting };

    // What lies in front of the animation. Opacity 255 hides it; the colour is already multiplied by it.
    struct Cell {
        Rgb color;
        uint8_t opacity;
    };

    Mode chooseMode(const Moment &moment);
    void buildScene(const Moment &moment);
    void paint(const Mask &mask, uint32_t color, int brightness);
    int limited(int brightness) const { return limit >= 0 && brightness > limit ? limit : brightness; }

    Settings settings{};
    int limit = -1;
    Status status = Status::None;
    int progress = -1;
    uint32_t progressColor = 0;

    std::vector<uint16_t> text;
    uint32_t textColor = 0, textStart = 0;
    int textBrightness = 0, textStep = 0;
    bool textPending = false, setupText = false;

    bool digitalPending = false, digital = false, showPending = false, show = false;
    uint32_t digitalUntil = 0, showUntil = 0;
    int showSeconds = 0;

    Mode mode = Mode::Off;
    bool dirty = true, animated = false, animatedBefore = false, night = false, fading = false;
    int lastMinute = -1;
    uint32_t randomColor = 0xffffff;
    int randomHue = 0;
    std::string spoken;

    uint32_t now = 0, fadeStart = 0;
    Cell scene[PIXELS] = {}, before[PIXELS] = {}, visible[PIXELS] = {};
    Rgb pixels[PIXELS] = {};
};

// Values for the LED: gamma corrected and dimmed.
Rgb ledColor(uint32_t color, int brightness);
uint32_t readableColor(int hue);  // 0..359, bright enough on a dark plate
