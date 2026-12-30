// SPDX-License-Identifier: GPL-3.0-only
// What the installation page on GitHub says about the latest version; scripts/release.py writes it.
#pragma once
#include <stddef.h>

#include <string>

constexpr char UPDATE_SITE[] = "https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/";
constexpr char RELEASES[] = "https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite/releases";

struct Release {
    std::string version;  // empty = not known
    std::string notes;
    int size = 0;         // of the file, see updateFile()
};

bool parseRelease(const std::string &json, Release &release);
bool isNewer(const std::string &version, const std::string &than);  // "1.10.0" is newer than "1.9.2"
// At night, and only once for each version: if it did not start properly and the old one came back, it would do so every night.
// hour = -1: not now
bool installsItself(const std::string &latest, const std::string &current, const std::string &tried, int hour);
std::string updateFile(const std::string &version);
