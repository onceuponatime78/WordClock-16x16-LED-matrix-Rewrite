// SPDX-License-Identifier: GPL-3.0-only
#include "pictures.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>

#include "font.h"
#include "led_colors.h"
#include "reminders.h"

const uint32_t PAINTS[16] = {0x000000, 0xffffff, 0x8a8a8a, 0xff2d2d, 0xff8c1a, 0xffd800, 0xa6ff4d, 0x1fc24a,
                             0x1fd6c0, 0x5ec8ff, 0x2f6bff, 0x9a4dff, 0xff5fb0, 0x9a5420, 0x3c3c3c, 0xffc58a};

namespace {

struct Icon {
    const char *name;
    const char *rows[SIZE];
};

// clang-format off
const Icon icons[] = {
    {"washer", {".1111111111.", ".1a.2222.31.", ".1111111111.", ".1..2222..1.", ".1.299992.1.", ".1299999921.", ".1299119921.",
                ".1299999921.", ".1.299992.1.", ".1..2222..1.", ".1111111111.", "..2......2.."}},
    {"bell", {".....55.....", "....5555....", "...555555...", "..55555555..", "..55555555..", "..55555555..", "..55555555..",
              ".5555555555.", ".4444444444.", "............", ".....44.....", ".....44....."}},
    {"window", {"222222222222", "299992299992", "299992299992", "299992299992", "299992299992", "222222222222", "299992299992",
                "299992299992", "299992299992", "299992299992", "222222222222", "dddddddddddd"}},
    {"door", {"..dddddddd..", "..d444444d..", "..d444444d..", "..d444444d..", "..d444444d..", "..d444454d..", "..d444454d..",
              "..d444444d..", "..d444444d..", "..d444444d..", "..d444444d..", "222222222222"}},
    {"mail", {"111111111111", "131111111131", "113111111311", "111311113111", "111131131111", "111113311111", "111111111111",
              "111111111111", "111111111111"}},
    {"phone", {"22222222", "29999992", "29999992", "29999992", "29977992", "29777792", "29777792", "29977992", "29999992",
               "29999992", "22222222", "22211222", "22222222"}},
    {"car", {"....aaaaa.....", "...a99a99a....", "..a999a999a...", ".aaaaaaaaaaaa.", "aaaaaaaaaaaaa5", "3aaaaaaaaaaaaa",
             "aa22aaaaaa22aa", "..22......22.."}},
    {"battery", {"111111111111.", "1..........1.", "1.77.77.77.11", "1.77.77.77.11", "1.77.77.77.11", "1.77.77.77.11",
                 "1..........1.", "111111111111."}},
    {"sun", {".....55.....", ".5...55...5.", "..5......5..", "....5555....", "...555555...", "55.555555.55", "55.555555.55",
             "...555555...", "....5555....", "..5......5..", ".5...55...5.", ".....55....."}},
    {"umbrella", {"......3......", "....33333....", "..333333333..", ".33333333333.", "3333333333333", "3.33.333.33.3",
                  "......2......", "......2......", "......2......", "......2......", "......2..2...", "......2222..."}},
    {"drop", {"....99....", "....99....", "...9999...", "...9999...", "..999999..", ".99999999.", ".91999999.", "9919999999",
              "9911999999", ".91199999.", ".99999999.", "...9999..."}},
    {"fire", {".....3.....", "....33.....", "....333..3.", ".3.3343.33.", ".333444333.", "33344443333", "33444544433",
              "33445554433", "33445554433", ".334555433.", "..3345433.."}},
    {"warning", {"......5......", ".....555.....", ".....535.....", "....55355....", "....55355....", "...5553555...",
                 "...5553555...", "..555535555..", "..555555555..", ".55555355555.", "5555555555555"}},
    {"trash", {"....2222....", ".2222222222.", "............", ".7777777777.", "..77177177..", "..77177177..", "..77177177..",
               "..77177177..", "..77177177..", "..77777777..", "..77777777.."}},
    {"coffee", {"...2..2....", "..2..2.....", "...2..2....", "...........", "111111111..", "1ddddddd111", "111111111.1",
                "111111111.1", "11111111111", ".1111111...", "..11111....", "222222222.."}},
    {"check", {"..........77", ".........777", "........777.", "77.....777..", "777...777...", ".777.777....", "..77777.....",
               "...777......", "....7......."}},
    {"star", {".....55.....", ".....55.....", "....5555....", "....5555....", "555555555555", ".5555555555.", "..55555555..",
              "...555555...", "...555555...", "..555..555..", "..55....55..", ".55......55."}},
    {"cake", {"..5...5...5..", "..1...1...1..", "..1...1...1..", ".ccccccccccc.", ".c1cc1cc1ccc.", ".ddddddddddd.",
              ".ddddddddddd.", ".11111111111.", ".ddddddddddd.", ".ddddddddddd.", "2222222222222"}},
    {"heart", {"..33...33..", ".3333.3333.", "33133333333", "31333333333", "33333333333", "33333333333", ".333333333.",
               "..3333333..", "...33333...", "....333....", ".....3....."}},
    {"egg", {"....cc....", "...cccc...", "..cccccc..", "..5c55c5..", ".55c55c55.", ".cccccccc.", "c99cc99cc9", "9cc99cc99c",
             "cccccccccc", "c5c55c55cc", ".55c55c55.", ".cccccccc.", "..cccccc..", "...cccc..."}},
    {"pumpkin", {"......77.....", ".....77......", "..444444444..", ".44444444444.", "4445444445444", "4455544455544", "4444444444444",
                 "4444445444444", "4454444444544", "4455454545544", "4445555555444", ".44444444444.", "..444444444.."}},
    {"tree", {"......5......", ".....555.....", "......7......", ".....777.....", "....73777....", "...7777757...", ".....777.....",
              "....77a77....", "...7777777...", "..757777737..", "....77777....", "...7737777...", "..777777a77..", ".77577777777.",
              "......d......", "......d......"}},
};
// clang-format on
constexpr int ICONS = sizeof(icons) / sizeof(icons[0]), MOON = ICONS, FIRST_PICTURE = ICONS + 1;

int digit(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; }

int widthOf(const Icon &icon) { return strlen(icon.rows[0]); }

int heightOf(const Icon &icon) {
    int rows = 0;
    while (rows < SIZE && icon.rows[rows]) rows++;
    return rows;
}

const Icon &iconNamed(const char *name) { return icons[iconByName(name)]; }

void drawRows(Overlay &to, const Icon &icon, int top, int left) {
    for (int row = 0; row < heightOf(icon); row++)
        for (int x = 0; x < widthOf(icon); x++)
            if (const int paint = digit(icon.rows[row][x]); paint > 0) to.set(top + row, left + x, PAINTS[paint]);
}

void drawNumber(Overlay &to, const std::string &text, int bottom, uint32_t color) {
    std::vector<uint16_t> columns = textColumns(text);
    if (!columns.empty()) columns.pop_back();  // the gap after the last letter
    int lowest = 0;
    for (const uint16_t column : columns)
        for (int row = 0; row < SIZE; row++)
            if (column >> row & 1) lowest = std::max(lowest, row);
    const int left = (SIZE - int(columns.size())) / 2;
    for (int x = 0; x < int(columns.size()); x++)
        for (int row = 0; row < SIZE; row++)
            if (columns[x] >> row & 1) to.set(row + bottom - lowest, left + x, color);
}

}  // namespace

int iconByName(const std::string &name) {
    for (int i = 0; i < ICONS; i++)
        if (name == icons[i].name) return i;
    if (name == "moon") return MOON;
    for (int i = 0; i < PICTURES; i++)
        if (name == "picture" + std::to_string(i + 1)) return FIRST_PICTURE + i;
    return -1;
}

const char *iconName(int icon) { return icon < ICONS ? icons[icon].name : icon == MOON ? "moon" : nullptr; }

bool isMoon(int icon) { return icon == MOON; }

int pictureOf(int icon) { return icon >= FIRST_PICTURE ? icon - FIRST_PICTURE : -1; }

void drawIcon(Overlay &to, int icon, uint32_t ms) {
    to.fill(0, 255);
    if (icon < 0 || icon >= ICONS) return;
    const Icon &picture = icons[icon];
    const bool tree = !strcmp(picture.name, "tree");
    if (tree) {
        for (int flake = 0; flake < 12; flake++) {
            const uint32_t chance = scatter(flake, 24);
            to.set((ms / (200 + chance % 150) + (chance >> 8)) % SIZE, (chance >> 16) % SIZE, 0x9aa4b8);
        }
    }
    // Jumps up at the beginning, so that somebody looks
    const int jump = ms < 900 ? int(fabsf(sinf(ms * 0.0105f)) * 3 * (900 - ms) / 900) : 0;
    const int top = (SIZE - heightOf(picture)) / 2 - (tree ? 0 : jump), left = (SIZE - widthOf(picture)) / 2;
    drawRows(to, picture, top, left);
    if (!tree) return;
    for (int i = 0; i < SIZE * SIZE; i++)  // the lights twinkle
        if (to.color[i] == PAINTS[3] || to.color[i] == PAINTS[5] || to.color[i] == PAINTS[10])
            if (i > SIZE * 2 && scatter(i, ms / 500) % 3 == 0) to.color[i] = 0xffffff;
}

bool validPicture(const std::string &pixels) {
    return pixels.empty() || (pixels.size() == PICTURE_PIXELS && pixels.find_first_not_of("0123456789abcdef") == std::string::npos);
}

void drawPicture(Overlay &to, const char *pixels) {
    to.fill(0, 255);
    for (int i = 0; i < PICTURE_PIXELS && pixels[i]; i++) to.color[i] = PAINTS[std::max(0, digit(pixels[i]))];
}

// ---------------------------------------------------------------- moon

double moonPhase(double days) {
    constexpr double NEW_MOON = 10962.76, MONTH = 29.530588853;  // 6 January 2000, 18:14; right to about half a day
    const double phase = fmod((days - NEW_MOON) / MONTH, 1);
    return phase < 0 ? phase + 1 : phase;
}

void drawMoon(Overlay &to, double phase, bool south) {
    static const uint8_t craters[][2] = {{4, 5}, {4, 6}, {5, 5}, {5, 10}, {8, 7}, {8, 8}, {9, 7}, {10, 11}, {11, 5}, {7, 3}};
    to.fill(0, 255);
    const double edge = cos(2 * M_PI * phase);
    for (int row = 0; row < SIZE; row++) {
        for (int column = 0; column < SIZE; column++) {
            const double y = (row - 7.5) / 7.4, seen = (column - 7.5) / 7.4, x = south ? -seen : seen;
            if (x * x + y * y > 1) continue;
            const double border = edge * sqrt(1 - y * y);
            to.set(row, column, (phase < 0.5 ? x > border : x < -border) ? 0xfff0cc : 0x2a3040);
        }
    }
    for (const auto &crater : craters)
        if (uint32_t &color = to.color[crater[0] * SIZE + crater[1]]; color == 0xfff0cc) color = 0xc8b48c;
}

// ---------------------------------------------------------------- holidays

int easterSunday(int year) {  // Gregorian calendar, the usual rule
    const int a = year % 19, b = year / 100, c = year % 100, d = (19 * a + b - b / 4 - (b - (b + 8) / 25 + 1) / 3 + 15) % 30;
    const int e = (32 + 2 * (b % 4) + 2 * (c / 4) - d - c % 4) % 7, f = d + e - 7 * ((a + 11 * d + 22 * e) / 451) + 114;
    return dayNumber(year, f / 31, f % 31 + 1);
}

int festivalIcon(int day) {
    int year, month, date;
    dateOf(day, year, month, date);
    const int easter = easterSunday(year);
    if (month == 12 && date <= 26) return iconByName("tree");
    if (month == 2 && date == 14) return iconByName("heart");
    if (month == 10 && date == 31) return iconByName("pumpkin");
    return day == easter || day == easter + 1 ? iconByName("egg") : -1;
}

bool isChristmas(int day) {
    int year, month, date;
    dateOf(day, year, month, date);
    return month == 12 && date >= 24 && date <= 26;
}

// ---------------------------------------------------------------- energy

void drawEnergy(Overlay &to, const Energy &energy, uint32_t ms) {
    to.fill(0, 255);
    if (!energy.count()) return;
    int page = ms / ENERGY_PAGE_MS % energy.count();
    if (energy.solar >= 0 && page-- == 0) {
        static const uint8_t rays[][2] = {{0, 7}, {0, 8}, {1, 4}, {1, 11}, {4, 3}, {4, 12}, {7, 4}, {7, 11}};
        const uint32_t sun = energy.solar >= 100 ? 0xffd800 : 0x5a4a20;
        for (int row = 2; row < 7; row++)
            for (int column = row == 2 || row == 6 ? 6 : 5; column < (row == 2 || row == 6 ? 10 : 11); column++) to.set(row, column, sun);
        const int shining = std::min(8, energy.solar / 500 + (energy.solar >= 100));
        for (int i = 0; i < shining; i++) to.set(rays[i][0], rays[i][1], ms / 400 % 2 ? 0xffd800 : 0xff8c1a);
        char text[8];  // kilowatts
        if (energy.solar < 9950) snprintf(text, sizeof(text), "%.1f", energy.solar / 1000.0);
        else snprintf(text, sizeof(text), "%d", std::min(99, (energy.solar + 500) / 1000));
        return drawNumber(to, text, SIZE - 1, 0xffd800);
    }
    const bool house = energy.battery >= 0 && page-- == 0;
    const int percent = house ? energy.battery : energy.car;
    const uint32_t color = percent < 20 ? 0xff2d2d : percent < 50 ? 0xffd800 : 0x1fc24a;
    if (house) {
        for (int row = 0; row < 7; row++)
            for (int column = 1; column < 14; column++)
                if (row == 0 || row == 6 || column == 1 || column == 13) to.set(row, column, 0xffffff);
        for (int row = 2; row < 5; row++) to.set(row, 14, 0xffffff);
        for (int column = 0; column < (percent * 9 + 50) / 100; column++)
            for (int row = 2; row < 5; row++) to.set(row, 3 + column, color);
    } else {
        drawRows(to, iconNamed("car"), 0, 1);
    }
    drawNumber(to, std::to_string(percent), SIZE - 1, color);
}
