// SPDX-License-Identifier: GPL-3.0-only
// The best three results of each game, stored as text: "snake,ANN,12;snake,BOB,9;tetris,ANN,40", best first.
#pragma once
#include <string>
#include <vector>

struct Score {
    std::string game, name;
    int points;
};

constexpr char NO_NAME[] = "???";  // until the player has entered the initials

std::vector<Score> parseScores(const std::string &text);

// Returns the place from 0 on, or -1 if the result is not good enough.
int addScore(std::string &text, const std::string &game, int points);

// Gives the newest result its name: one to three letters or digits. False: wrong name or no result is waiting.
bool nameScore(std::string &text, const std::string &name);
