// SPDX-License-Identifier: GPL-3.0-only
// Small performances: ghost, pet, Pac-Man, New Year, secret messages and the weather behind the words.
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

enum class Act : uint8_t { None, Ghost, Pet, Pacman, Tipsy, NewYear, Spell, Rain, Snow, Storm };
Act actByName(const std::string &name);  // None = unknown; Spell needs a text and cannot be started by name

constexpr uint32_t GHOST_MS = 14000, PET_MS = 11000, TIPSY_MS = 6000, SKY_PREVIEW_MS = 15000;
constexpr int COUNTDOWN_MS = 60000, FIREWORKS_MS = 45000;
extern const uint32_t PACMAN_MS;

void drawGhost(Overlay &to, uint32_t ms);

enum class Mood : uint8_t { Happy, Asleep, Cold, Hot, Bored };
void drawPet(Overlay &to, uint32_t ms, Mood mood);

void drawPacman(Overlay &to, uint32_t ms);
bool pacmanWasAt(int row, int column, uint32_t ms);  // the old letter is eaten

// ms < 0: the countdown, then fireworks and the year
void drawNewYear(Overlay &to, int ms, int year);

// Where does the light of a place come from while the clock is drunk?
struct Tipsy {
    int8_t rows[SIZE], columns[SIZE];
    explicit Tipsy(uint32_t ms);
    int source(int row, int column) const;
};

// Looks for the letters of a text on the plate. Letters that it does not have are left out.
std::vector<Mask> findLetters(const Plate &plate, const std::string &text, uint32_t random);
uint32_t spellMs(size_t letters);
void drawSpelling(Overlay &to, const std::vector<Mask> &letters, uint32_t ms, uint32_t color);

enum class Sky : uint8_t { None, Rain, Snow, Storm };
Sky skyFor(int weatherCode);  // of the World Meteorological Organization
void drawSky(uint32_t (&frame)[SIZE * SIZE], Sky sky, uint32_t now);
