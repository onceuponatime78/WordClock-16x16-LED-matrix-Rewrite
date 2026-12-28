// SPDX-License-Identifier: GPL-3.0-only
// Runs the original time functions of ../legacy/Code.ino (AWSW, GPL-3.0) without a clock.
#pragma once
#include <stdlib.h>

#include <vector>

namespace sketch2023 {

struct {
    uint32_t Color(int, int, int) { return 1; }
    void show() {}
} strip;
struct {
    template <typename T> void print(T) {}
    template <typename T> void println(T) {}
} Serial;

int iHour, iMinute, iSecond, langLEDlayout, Display = 1, RandomColor = 0, usesinglemin, debugtexts = 0;
int redVal_time, greenVal_time, blueVal_time;
bool updatenow;
std::vector<bool> leds;

long random(long) { return 0; }
void back_color() {}
void showMinutes(int minutes);
void setLEDcol(int from, int to, uint32_t) {
    for (int i = from; i <= to; i++) leds[i] = true;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wparentheses"
#include "sketch_2023.inc"
#pragma GCC diagnostic pop

std::vector<bool> show(int language, int hour, int minute, bool singleMinutes) {
    leds.assign(256, false);
    langLEDlayout = language;
    usesinglemin = singleMinutes;
    updatenow = true;
    show_time(hour, minute);
    return leds;
}

}  // namespace sketch2023
