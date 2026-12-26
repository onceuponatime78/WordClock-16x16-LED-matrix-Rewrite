// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdint.h>

struct Rgb {
    uint8_t r, g, b;
    bool operator==(const Rgb &o) const { return r == o.r && g == o.g && b == o.b; }
};

// Values for the LED: gamma corrected and dimmed.
Rgb ledColor(uint32_t color, int brightness);
uint32_t readableColor(int hue);  // 0..359, bright enough on a dark plate
uint32_t temperatureColor(int celsius);  // blue in frost, green, yellow, red in heat

uint32_t scatter(uint32_t number, uint32_t seed);  // looks random, but is always the same for the same numbers
