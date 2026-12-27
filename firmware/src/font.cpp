// SPDX-License-Identifier: GPL-3.0-only
#include "font.h"

#include <stdlib.h>
#include <string.h>

#include "text_tools.h"

namespace {

constexpr int WIDTH = 5, HEIGHT = 7;
constexpr int TOP = 5;  // row of the plate where a capital letter starts

struct Band {
    const char *characters;
    const char *rows[HEIGHT];
};

// Small letters stand for special ones: a = Æ, d = Đ, e = €, g = °, l = Ł, o = Œ, q = Ø, s = ß, t = Þ
const Band bands[] = {
    {"ABCDEFGHIJKLM",
     {".###. ####. .###. ####. ##### ##### .###. #...# .###. ..### #...# #.... #...#",
      "#...# #...# #...# #...# #.... #.... #...# #...# ..#.. ...#. #..#. #.... ##.##",
      "#...# #...# #.... #...# #.... #.... #.... #...# ..#.. ...#. #.#.. #.... #.#.#",
      "##### ####. #.... #...# ####. ####. #.### ##### ..#.. ...#. ##... #.... #.#.#",
      "#...# #...# #.... #...# #.... #.... #...# #...# ..#.. ...#. #.#.. #.... #...#",
      "#...# #...# #...# #...# #.... #.... #...# #...# ..#.. #..#. #..#. #.... #...#",
      "#...# ####. .###. ####. ##### #.... .###. #...# .###. .##.. #...# ##### #...#"}},
    {"NOPQRSTUVWXYZ",
     {"#...# .###. ####. .###. ####. .#### ##### #...# #...# #...# #...# #...# #####",
      "##..# #...# #...# #...# #...# #.... ..#.. #...# #...# #...# #...# #...# ....#",
      "##..# #...# #...# #...# #...# #.... ..#.. #...# #...# #...# .#.#. .#.#. ...#.",
      "#.#.# #...# ####. #...# ####. .###. ..#.. #...# #...# #.#.# ..#.. ..#.. ..#..",
      "#..## #...# #.... #.#.# #.#.. ....# ..#.. #...# .#.#. #.#.# .#.#. ..#.. .#...",
      "#..## #...# #.... #..#. #..#. ....# ..#.. #...# .#.#. ##.## #...# ..#.. #....",
      "#...# .###. #.... .##.# #...# ####. ..#.. .###. ..#.. #...# #...# ..#.. #####"}},
    {"0123456789?!&",
     {".###. ..#.. .###. ##### ...#. ##### .###. ##### .###. .###. .###. ..#.. .##..",
      "#...# .##.. #...# ....# ..##. #.... #.... ....# #...# #...# #...# ..#.. #..#.",
      "#...# ..#.. ....# ...#. .#.#. ####. #.... ...#. #...# #...# ....# ..#.. #.#..",
      "#...# ..#.. ..##. ..##. #..#. ....# ####. ..#.. .###. .#### ...#. ..#.. .#...",
      "#...# ..#.. .#... ....# ##### ....# #...# ..#.. #...# ....# ..#.. ..#.. #.#.#",
      "#...# ..#.. #.... #...# ...#. #...# #...# ..#.. #...# ....# ..... ..... #..#.",
      ".###. .###. ##### .###. ...#. .###. .###. ..#.. .###. .###. ..#.. ..#.. .##.#"}},
    {".,:;'\"-_+=/()",
     {"..... ..... ..... ..... ..#.. .#.#. ..... ..... ..... ..... ....# ...#. .#...",
      "..... ..... ..... ..... ..#.. .#.#. ..... ..... ..#.. ..... ....# ..#.. ..#..",
      "..... ..... ..#.. ..#.. ..... ..... ..... ..... ..#.. ##### ...#. .#... ...#.",
      "..... ..... ..... ..... ..... ..... .###. ..... ##### ..... ..#.. .#... ...#.",
      "..... ..#.. ..... ..... ..... ..... ..... ..... ..#.. ##### .#... .#... ...#.",
      "..... ..#.. ..#.. ..#.. ..... ..... ..... ..... ..#.. ..... #.... ..#.. ..#..",
      "..#.. .#... ..... .#... ..... ..... ..... ##### ..... ..... #.... ...#. .#..."}},
    {"%#*@<>$[]|\\",
     {"##..# .#.#. ..... .###. ...#. .#... ..#.. .###. .###. ..#.. #....",
      "##..# .#.#. #.#.# #...# ..#.. ..#.. .#### .#... ...#. ..#.. #....",
      "...#. ##### .###. #.### .#... ...#. #.#.. .#... ...#. ..#.. .#...",
      "..#.. .#.#. ##### #.#.# #.... ....# .###. .#... ...#. ..#.. ..#..",
      ".#... ##### .###. #.### .#... ...#. ..#.# .#... ...#. ..#.. ...#.",
      "#..## .#.#. #.#.# #.... ..#.. ..#.. ####. .#... ...#. ..#.. ....#",
      "#..## .#.#. ..... .###. ...#. .#... ..#.. .###. .###. ..#.. ....#"}},
    {"adegloqst",
     {".#### ####. ..### .##.. .#... .#### .##.# .##.. #....",
      "#.#.. .#..# .#... #..#. .#... #.#.. #..#. #..#. ####.",
      "#.#.. .#..# ####. #..#. .#.#. #.#.. #.#.# #..#. #...#",
      "##### ###.# .#... .##.. .##.. #.##. #.#.# #.#.. #...#",
      "#.#.. .#..# ####. ..... ##... #.#.. #.#.# #..#. ####.",
      "#.#.. .#..# .#... ..... .#... #.#.. .#..# #..#. #....",
      "#.### ####. ..### ..... .#### .#### #.##. #.#.. #...."}},
};

struct Accent {
    char name;
    int row;  // of the plate
    const char *rows[3];
};

const Accent accents[] = {
    {'`', 2, {".#...", "..#..", "....."}},  {'/', 2, {"...#.", "..#..", "....."}},
    {'^', 2, {"..#..", ".#.#.", "....."}},  {'v', 2, {".#.#.", "..#..", "....."}},
    {'~', 2, {".##.#", "#.##.", "....."}},  {':', 2, {".....", ".#.#.", "....."}},
    {'"', 2, {"..#.#", ".#.#.", "....."}},  {'-', 2, {".....", ".###.", "....."}},
    {'u', 2, {".#.#.", "..#..", "....."}},  {'.', 2, {".....", "..#..", "....."}},
    {'o', 2, {"..#..", ".#.#.", "..#.."}},  {',', 12, {"..#..", ".#...", "....."}},
    {';', 12, {"...#.", "...##", "....."}},
};

// Letter and accent for the capital letters from U+00C0 and for all from U+0100
const char LATIN1[] = "AAAAAAaCEEEEIIIIdNOOOOO*qUUUUYts";
const char LATIN1_ACCENTS[] = "`/^~:o ,`/^:`/^: ~`/^~:  `/^:/  ";
const char LATIN_A[] =
    "AAAAAACCCCCCCCDDddEEEEEEEEEEGGGGGGGGHHHHIIIIIIIIIIYYJJKKKLLLLLLLLllNNNNNNNNNOOOOOOoo"
    "RRRRRRSSSSSSSSTTTTTTUUUUUUUUUUUUWWYYYZZZZZZS";
const char LATIN_A_ACCENTS[] =
    "--uu;;//^^..vvvv  --uu..;;vv^^uu..,,^^  ~~--uu;;. ::^^,, //,,vv    //,,vv   --uu\"\"  "
    "//,,vv//^^,,vv,,vv  ~~--uuoo\"\";;^^^^://..vv ";
static_assert(sizeof(LATIN1) == 33 && sizeof(LATIN1_ACCENTS) == 33, "32 letters");
static_assert(sizeof(LATIN_A) == 129 && sizeof(LATIN_A_ACCENTS) == 129, "128 letters");

struct Letter {
    char base = 0, accent = ' ';
};

Letter letterFor(uint32_t code) {
    if (code >= 'a' && code <= 'z') return {char(code - 0x20)};
    if (code < 0x80) return {char(code)};
    if (code == 0xF7) return {'/'};
    if (code == 0xFF) return {'Y', ':'};
    if (code >= 0xC0 && code < 0x100) return {LATIN1[code & 31], LATIN1_ACCENTS[code & 31]};
    if (code >= 0x100 && code < 0x180) return {LATIN_A[code - 0x100], LATIN_A_ACCENTS[code - 0x100]};
    switch (code) {
        case 0xA0: return {' '};
        case 0xA1: return {'!'};
        case 0xBF: return {'?'};
        case 0xB0: return {'g'};
        case 0x1E9E: return {'s'};
        case 0x20AC: return {'e'};
        case 0x2010: case 0x2011: case 0x2012: case 0x2013: case 0x2014: return {'-'};
        case 0x2018: case 0x2019: case 0x201A: return {'\''};
        case 0x201C: case 0x201D: case 0x201E: return {'"'};
        default: return {};
    }
}

// The five characters of one row of a glyph
const char *glyphRow(char base, int row) {
    for (const Band &band : bands) {
        const char *at = base ? strchr(band.characters, base) : nullptr;
        if (at) return band.rows[row] + (at - band.characters) * (WIDTH + 1);
    }
    return nullptr;
}

void addRow(uint16_t (&columns)[WIDTH], const char *pixels, int row) {
    for (int x = 0; x < WIDTH; x++)
        if (pixels[x] == '#') columns[x] |= 1u << row;
}

}  // namespace

bool hasGlyph(uint32_t code) {
    const char base = letterFor(code).base;
    return base == ' ' || glyphRow(base, 0);
}

std::vector<uint16_t> textColumns(const std::string &text) {
    std::vector<uint16_t> out;
    for (uint32_t code : decodeUtf8(text)) {
        if (code == 0x2026) {  // …
            for (uint16_t column : textColumns("...")) out.push_back(column);
            continue;
        }
        Letter letter = letterFor(code);
        if (letter.base == ' ') {
            out.insert(out.end(), 3, 0);
            continue;
        }
        if (!glyphRow(letter.base, 0)) letter = {'?'};
        uint16_t columns[WIDTH] = {};
        for (int row = 0; row < HEIGHT; row++) addRow(columns, glyphRow(letter.base, row), TOP + row);
        for (const Accent &accent : accents)
            if (accent.name == letter.accent)
                for (int row = 0; row < 3; row++) addRow(columns, accent.rows[row], accent.row + row);
        // Proportional: no empty columns at the sides, one between two letters
        int first = 0, last = WIDTH - 1;
        while (first < last && !columns[first]) first++;
        while (last > first && !columns[last]) last--;
        out.insert(out.end(), columns + first, columns + last + 1);
        out.push_back(0);
    }
    return out;
}

Mask digitalTime(int hour, int minute) {
    Mask mask;
    const int digits[4] = {hour / 10, hour % 10, minute / 10, minute % 10};
    for (int i = 0; i < 4; i++) {
        const int left = i % 2 ? 9 : 1, top = i / 2 ? 9 : 0;
        for (int row = 0; row < HEIGHT; row++) {
            const char *pixels = glyphRow('0' + digits[i], row);
            for (int x = 0; x < WIDTH; x++)
                if (pixels[x] == '#') mask.rows[top + row] |= 3u << (left + x);  // strokes of two LEDs
        }
    }
    return mask;
}

Mask temperatureDigits(int celsius, int top) {
    std::vector<uint16_t> columns;
    if (celsius < 0) columns.assign({1 << 3, 1 << 3, 0});
    for (uint16_t column : textColumns(std::to_string(abs(celsius)))) columns.push_back(column >> TOP);
    if (columns.size() + 3 <= SIZE) columns.insert(columns.end(), {0b111, 0b101, 0b111});
    else columns.pop_back();  // the gap
    Mask mask;
    const int left = (SIZE - int(columns.size())) / 2;
    for (int x = 0; x < int(columns.size()); x++)
        for (int row = 0; row < HEIGHT; row++) mask.rows[top + row] |= (columns[x] >> row & 1) << (left + x);
    return mask;
}

Mask bigNumber(int number) {
    Mask mask;
    const bool two = number > 9;
    for (int row = 0; row < 2 * HEIGHT; row++) {
        const char *ones = glyphRow('0' + number % 10, row / 2), *tens = glyphRow('0' + number / 10 % 10, row / 2);
        for (int x = 0; x < WIDTH; x++) {
            if (two && tens[x] == '#') mask.rows[row + 1] |= 3u << (1 + x);
            if (ones[x] == '#') mask.rows[row + 1] |= two ? 3u << (9 + x) : 3u << (3 + 2 * x);
        }
    }
    return mask;
}

bool sameLetter(uint32_t a, uint32_t b, bool withAccent) {
    const Letter first = letterFor(a), second = letterFor(b);
    if (!first.base || first.base == ' ') return false;
    if (first.base == second.base) return !withAccent || first.accent == second.accent;
    return !withAccent && first.base == 'S' && second.base == 's';  // ß
}
