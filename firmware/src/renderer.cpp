// SPDX-License-Identifier: GPL-3.0-only
#include "renderer.h"

#include <math.h>
#include <string.h>

#include <algorithm>

#include "font.h"

constexpr uint32_t FADE_MS = 300, TEXT_STEP_MS = 60, DIGITAL_MS = 15000;
constexpr uint8_t EDGE_OPACITY = 225;

// Scrolls because a new clock does not know its plate yet: a word could light up the wrong letters.
static std::string setupMessage(const Settings &settings) {
    const std::string name = AP_NAME, address = " > 192.168.4.1";
    const bool isNew = !*settings.ssid && !settings.offline;
    return (isNew ? "Connect to " + name + " WiFi to set up" : "WiFi: " + name) + address;
}

static bool reached(uint32_t now, uint32_t time) { return int32_t(now - time) >= 0; }

Rgb ledColor(uint32_t color, int brightness) {
    auto channel = [brightness](uint8_t value) -> uint8_t { return lroundf(powf(value / 255.0f, 2.2f) * brightness); };
    return {channel(color >> 16), channel(color >> 8), channel(color)};
}

uint32_t readableColor(int hue) {
    auto channel = [hue](int shift) {
        const float position = fabsf(fmodf(hue / 60.0f + shift, 6.0f) - 3.0f) - 1.0f;
        return std::min(std::max(position, 0.0f), 1.0f);
    };
    const float r = channel(0), g = channel(4), b = channel(2);
    // Mix in white until the colour is bright enough: hardly any for yellow, a lot for blue.
    const float luminance = 0.21f * r + 0.72f * g + 0.07f * b;
    const float white = std::max(0.0f, (0.4f - luminance) / (1.0f - luminance));
    auto byte = [white](float value) { return uint32_t(lroundf(255 * powf(value + (1 - value) * white, 1 / 2.2f))); };
    return byte(r) << 16 | byte(g) << 8 | byte(b);
}

void Renderer::configure(const Settings &changed) {
    settings = changed;
    dirty = true;
}

void Renderer::showText(const std::string &message, uint32_t color, int brightness) {
    text = textColumns(message);
    textColor = color;
    textBrightness = std::min(brightness, MAX_BRIGHTNESS);
    textPending = true;
    setupText = false;
}

void Renderer::showAnimation(int seconds) {
    showSeconds = seconds;
    showPending = true;
}

void Renderer::showDigital() { digitalPending = true; }

void Renderer::setStatus(Status value) {
    if (status != value) dirty = true;
    status = value;
}

void Renderer::setProgress(int percent, uint32_t color) {
    if (progress != percent || progressColor != color) dirty = true;
    progress = percent;
    progressColor = color;
}

Renderer::Mode Renderer::chooseMode(const Moment &moment) {
    const bool setup = !moment.timeValid && status == Status::Setup;
    if (setupText && !setup) {
        text.clear();
        setupText = false;
    }
    if (setup && text.empty() && !textPending) {
        showText(setupMessage(settings), 0xff8c1a, settings.wordDayBri);
        setupText = true;
    }
    if (textPending) {
        textStart = now;
        textStep = -1;
        textPending = false;
    }
    if (!text.empty()) {
        const int step = (now - textStart) / TEXT_STEP_MS;
        if (step >= int(text.size()) + SIZE) {
            if (setupText) textStart = now;  // again
            else text.clear();
        }
        if (step != textStep) dirty = true;
        textStep = step;
    }

    const int minuteOfDay = moment.hour * 60 + moment.minute;
    const bool newMinute = moment.timeValid && minuteOfDay != lastMinute;
    if (newMinute) {
        // Not after a restart or a late time signal in the middle of a minute
        const bool onTime = lastMinute >= 0 && moment.second < 5;
        lastMinute = minuteOfDay;
        dirty = true;
        randomHue = (randomHue + 60 + moment.random % 240) % 360;
        randomColor = readableColor(randomHue);
        if (onTime && settings.digital && moment.minute % 30 == 0) digitalPending = true;
        if (onTime && settings.fxHourly && moment.minute == 0 && !night) showAnimation(settings.fxShow);
    }
    if (digitalPending) {
        digitalPending = false;
        digital = moment.timeValid;
        digitalUntil = now + DIGITAL_MS;
    }
    if (digital && reached(now, digitalUntil)) digital = false;
    if (showPending) {
        showPending = false;
        show = showSeconds > 0;
        showUntil = (digital ? digitalUntil : now) + showSeconds * 1000;
    }
    if (show && reached(now, showUntil)) show = false;

    if (progress >= 0) return Mode::Progress;
    if (!settings.on) return Mode::Off;
    if (!text.empty()) return Mode::Text;
    if (digital) return Mode::Digital;
    if (show) return Mode::Show;
    return moment.timeValid ? Mode::Time : Mode::Waiting;
}

bool Renderer::update(const Moment &moment) {
    now = moment.now;
    const bool nowNight = moment.timeValid && !isDay(settings, moment.hour * 60 + moment.minute);
    if (nowNight != night) dirty = true;
    night = nowNight;

    const Mode next = chooseMode(moment);
    const bool nowAnimated = next == Mode::Show || (next == Mode::Time && settings.fx && (!night || settings.fxNight));
    if (dirty || next != mode || nowAnimated != animated) {
        const bool steps = next == mode && (mode == Mode::Text || mode == Mode::Progress);
        mode = next;
        animatedBefore = animated;
        animated = nowAnimated;
        memcpy(before, visible, sizeof(before));
        buildScene(moment);
        fading = settings.soft && !steps;
        fadeStart = now;
        dirty = false;
    }
    return animated || (fading && animatedBefore);
}

void Renderer::paint(const Mask &mask, uint32_t color, int brightness) {
    const Cell cell{ledColor(color, limited(brightness)), 255};
    for (int i = 0; i < PIXELS; i++)
        if (mask.test(i / SIZE, i % SIZE)) scene[i] = cell;
}

static Mask surroundings(const Mask &mask) {
    Mask wide, out;
    for (int i = 0; i < SIZE; i++) wide.rows[i] = mask.rows[i] | mask.rows[i] << 1 | mask.rows[i] >> 1;
    for (int i = 0; i < SIZE; i++)
        out.rows[i] = (wide.rows[i] | (i ? wide.rows[i - 1] : 0) | (i < SIZE - 1 ? wide.rows[i + 1] : 0)) & ~mask.rows[i];
    return out;
}

void Renderer::buildScene(const Moment &moment) {
    const Plate &plate = plates[settings.plate];
    const int wordBrightness = night ? settings.wordNightBri : settings.wordDayBri;
    const uint32_t wordColor = night ? settings.wordNight : settings.random ? randomColor : settings.wordDay;
    std::fill(scene, scene + PIXELS, Cell{{0, 0, 0}, uint8_t(animated ? 0 : 255)});
    spoken.clear();

    switch (mode) {
        case Mode::Off:
        case Mode::Show: break;
        case Mode::Progress:
            for (int i = 0; i < PIXELS * progress / 100; i++) scene[i].color = ledColor(progressColor, 12);
            break;
        case Mode::Text: {
            Mask mask;
            for (int x = 0; x < SIZE; x++) {
                const int column = textStep - SIZE + x;
                if (column < 0 || column >= int(text.size())) continue;
                for (int row = 0; row < SIZE; row++) mask.rows[row] |= (text[column] >> row & 1) << x;
            }
            paint(mask, textColor, textBrightness);
            break;
        }
        case Mode::Digital: paint(digitalTime(moment.hour, moment.minute), wordColor, wordBrightness); break;
        case Mode::Waiting: {
            Mask mask;
            findWords(plate, plate.wifi, mask);
            paint(mask, 0x4d9dff, wordBrightness);
            break;
        }
        case Mode::Time: {
            if (!animated) {
                const Cell back{ledColor(night ? settings.backNight : settings.backDay, limited(night ? settings.backNightBri : settings.backDayBri)), 255};
                std::fill(scene, scene + PIXELS, back);
            }
            const Mask time = timeMask(plate, moment.hour, moment.minute, settings.minutes);
            Mask extra[16], all = time;
            for (int i = 0; i < extraWordCount(plate); i++) {
                if (!(settings.words >> i & 1)) continue;
                findWords(plate, plate.extra[i].words, extra[i]);
                all |= extra[i];
            }
            if (animated && settings.fxEdge) {
                const Mask edge = surroundings(all);
                for (int i = 0; i < PIXELS; i++)
                    if (edge.test(i / SIZE, i % SIZE)) scene[i].opacity = EDGE_OPACITY;
            }
            for (int i = 0; i < 16; i++) paint(extra[i], settings.wordColor[i], wordBrightness);
            paint(time, wordColor, wordBrightness);
            spoken = readWords(plate, timeWords(plate, moment.hour, moment.minute, settings.minutes));
            break;
        }
    }
}

bool Renderer::compose(const uint32_t *animation) {
    int share = 255;  // of the new scene
    if (fading) {
        const uint32_t passed = now - fadeStart;
        if (passed >= FADE_MS) fading = false;
        else share = passed * 255 / FADE_MS;
    }
    const int brightness = limited(settings.fxBri);
    bool changed = false;
    for (int i = 0; i < PIXELS; i++) {
        auto mix = [share](uint8_t from, uint8_t to) -> uint8_t { return (from * (255 - share) + to * share + 127) / 255; };
        const Cell &a = before[i], &b = scene[i];
        const Cell cell{{mix(a.color.r, b.color.r), mix(a.color.g, b.color.g), mix(a.color.b, b.color.b)}, mix(a.opacity, b.opacity)};
        visible[i] = cell;
        const uint32_t behind = animation ? animation[i] : 0;
        const int light = brightness * (255 - cell.opacity);
        auto add = [light](uint8_t front, uint8_t back) -> uint8_t {
            return std::min<int>(front + (back * light + 32512) / 65025, MAX_BRIGHTNESS);
        };
        const Rgb pixel{add(cell.color.r, behind >> 16), add(cell.color.g, behind >> 8), add(cell.color.b, behind)};
        if (!(pixel == pixels[i])) changed = true;
        pixels[i] = pixel;
    }
    return changed;
}
