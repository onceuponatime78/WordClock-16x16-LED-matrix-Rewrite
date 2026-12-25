// SPDX-License-Identifier: GPL-3.0-only
// The front plates: letters, words and how each language tells the time.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

constexpr int SIZE = 16;  // LEDs per row and column

// One bit per LED as seen from the front, bit 0 is the left column.
struct Mask {
    uint16_t rows[SIZE] = {};
    bool test(int row, int column) const { return rows[row] >> column & 1; }
    Mask &operator|=(const Mask &other) {
        for (int i = 0; i < SIZE; i++) rows[i] |= other.rows[i];
        return *this;
    }
};

// Words are written as "row:LETTERS", rows count from 1. "row:LETTERS#2" is the second occurrence in the
// row; it has to be given whenever the letters occur more than once. Several words are separated by spaces.
struct ExtraWord {
    const char *name;
    const char *words;
};

struct Plate {
    const char *id, *name;
    int letterRows;           // 16, or 8 when a letter covers two LEDs
    const char *grid[SIZE];   // '.' = letter not known, the LED is still used
    const char *always;       // words of every sentence
    const char *hours[13];    // 0 = midnight, 12 = noon
    const char *oneOClock;    // replaces hours[1] at :00 or nullptr
    const char *steps[12];    // every 5 minutes; with '*' = this hour or '+' = next hour
    const char *minutes[4];   // "+ 1 minute" ... "+ 4 minutes"
    const char *wifi;         // status word while there is no connection
    ExtraWord extra[16];
};

constexpr int PLATE_COUNT = 12;
extern const Plate plates[PLATE_COUNT];

int extraWordCount(const Plate &plate);

// Finds the words in the grid. Returns false and sets `missing` if one is not there or ambiguous.
bool findWords(const Plate &plate, const char *words, Mask &mask, std::string *missing = nullptr);

std::vector<const char *> timeWords(const Plate &plate, int hour, int minute, bool singleMinutes);
Mask timeMask(const Plate &plate, int hour, int minute, bool singleMinutes);
std::string readWords(const Plate &plate, const std::vector<const char *> &words);  // from top left to bottom right

inline int ledIndex(int row, int column) { return row * SIZE + (row % 2 ? column : SIZE - 1 - column); }
