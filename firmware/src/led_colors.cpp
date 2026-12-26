// SPDX-License-Identifier: GPL-3.0-only
#include "led_colors.h"

#include <math.h>

#include <algorithm>

Rgb ledColor(uint32_t color, int brightness) {
    static float curve[256];  // the exact curve takes too long for moving pictures
    if (!curve[255])
        for (int i = 0; i < 256; i++) curve[i] = powf(i / 255.0f, 2.2f);
    auto channel = [brightness](uint8_t value) -> uint8_t { return lroundf(curve[value] * brightness); };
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

uint32_t temperatureColor(int celsius) {
    if (celsius <= 0) return readableColor(215);
    return readableColor(195 - std::min(celsius, 30) * 195 / 30);
}

uint32_t scatter(uint32_t number, uint32_t seed) {
    uint32_t x = (number + 1) * 2654435761u ^ seed;
    x = (x ^ x >> 15) * 2246822519u;
    return x ^ x >> 13;
}
