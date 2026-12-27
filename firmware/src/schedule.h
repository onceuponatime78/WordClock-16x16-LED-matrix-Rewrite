// SPDX-License-Identifier: GPL-3.0-only
// The schedule: at chosen times the clock changes settings by itself, for example a calm effect in the morning.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

#include "text_tools.h"

// Stored as text, separated by ';': "days,minute,display,effect,color". Days as in comments.h. The last three may be
// empty = as it is: display 0 or 1, effect a number or "off", colour of the words RRGGBB.
struct Plan {
    int days, minute;  // after midnight
    Params changes;    // as for applySettings()
};

constexpr int MAX_PLANS = 12;

bool parseSchedule(const std::string &text, std::vector<Plan> &list);
bool validSchedule(const std::string &text);

// Everything that was due after `last` up to `now`, the latest change of a setting counts. Minutes since 1970, local
// time. Not more than a week is made up for.
Params dueChanges(const std::vector<Plan> &list, uint32_t last, uint32_t now);
