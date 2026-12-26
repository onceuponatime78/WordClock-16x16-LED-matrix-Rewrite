// SPDX-License-Identifier: GPL-3.0-only
// The clock says something by itself, for example "GO TO BED" at one in the morning.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

// Stored as text, one per line: "days,minute,text". Days: 1 = Monday, 2 = Tuesday, 4 = Wednesday ... 64 = Sunday, added up.
// Several texts separated by " / " take turns at random.
struct Comment {
    int days, minute;  // after midnight
    std::string text;
};

constexpr int MAX_COMMENTS = 12;

bool parseComments(const std::string &text, std::vector<Comment> &list);
bool validComments(const std::string &text);
std::string commentFor(const std::vector<Comment> &list, int day, int minute, uint32_t random);  // empty = none now
