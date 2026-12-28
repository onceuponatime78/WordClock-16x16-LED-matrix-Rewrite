// SPDX-License-Identifier: GPL-3.0-only
// Small performances: ghost, pet, Pac-Man, New Year, secret messages, the oracle and the weather behind the words.
// Every picture depends only on the time since the start, so nothing has to be remembered between two frames.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

#include "plates.h"

// Lies in front of everything else. Cover 0 = transparent, 255 = hides what is behind.
struct Overlay {
    uint32_t color[SIZE * SIZE];
    uint8_t cover[SIZE * SIZE];

    void fill(uint32_t value, uint8_t opacity);
    void set(int row, int column, uint32_t value, uint8_t opacity = 255);  // ignores places outside
    void paint(const Mask &mask, uint32_t value);
};

enum class Act : uint8_t { None, Ghost, Pet, Pacman, Tipsy, NewYear, Spell, Image, Energy, Letters, Oracle, Rain, Snow, Storm, Sunrise };
Act actByName(const std::string &name);  // None = unknown; some need more than a name

constexpr uint32_t GHOST_MS = 14000, PET_MS = 11000, TIPSY_MS = 6000, SKY_PREVIEW_MS = 15000;
constexpr uint32_t ORACLE_MS = 2600;  // before the answer
constexpr int COUNTDOWN_MS = 60000, FIREWORKS_MS = 45000;
extern const uint32_t PACMAN_MS;

void drawGhost(Overlay &to, uint32_t ms);

enum class Mood : uint8_t { Happy, Asleep, Cold, Hot, Bored };
void drawPet(Overlay &to, uint32_t ms, Mood mood);

void drawPacman(Overlay &to, uint32_t ms);
bool pacmanWasAt(int row, int column, uint32_t ms);  // the old letter is eaten

// ms < 0: the countdown, then fireworks and the year
void drawNewYear(Overlay &to, int ms, int year);

// passed / total = how much of the sand has run through
void drawSandglass(Overlay &to, uint32_t passed, uint32_t total);

// Where does the light of a place come from while the clock is drunk?
struct Tipsy {
    int8_t rows[SIZE], columns[SIZE];
    explicit Tipsy(uint32_t ms);
    int source(int row, int column) const;
};

// Looks for the letters of a text on the plate. Letters that it does not have are left out.
// `apart`: every letter at a place of its own.
std::vector<Mask> findLetters(const Plate &plate, const std::string &text, uint32_t random, bool apart = false);
uint32_t spellMs(size_t letters);
void drawSpelling(Overlay &to, const std::vector<Mask> &letters, uint32_t ms, uint32_t color);

void drawLetters(Overlay &to, const std::vector<Mask> &letters, uint32_t ms, uint32_t color);  // all at once

std::string oracleAnswer(const Plate &plate, uint32_t random);  // yes, no or maybe in the language of the plate
void drawOracle(Overlay &to, const std::vector<Mask> &letters, uint32_t ms);

enum class Sky : uint8_t { None, Rain, Snow, Storm, Sunrise };  // same order as in Act
Sky skyFor(int weatherCode);  // of the World Meteorological Organization
const char *skyName(Sky sky);  // "" for None
void drawSky(uint32_t (&frame)[SIZE * SIZE], Sky sky, uint32_t now);
void drawSunrise(uint32_t (&frame)[SIZE * SIZE], float level);  // 0 = night ... 1 = day
