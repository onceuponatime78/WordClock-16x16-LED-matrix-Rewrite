// SPDX-License-Identifier: GPL-3.0-only
// When does the day begin and end: at fixed times or with the sun?
#pragma once
#include <string>

#include "settings.h"

struct DayTimes {
    int start, end;  // minutes after midnight. The same: always day. start < 0: always night.
};

bool isDay(const DayTimes &times, int minuteOfDay);

// day: days since 1970, utcOffset: minutes that the local time is ahead of UTC
DayTimes dayTimes(const Settings &settings, int day, int utcOffset);
DayTimes sunTimes(double latitude, double longitude, int day, int utcOffset);

bool parsePlace(const std::string &text, double &latitude, double &longitude);  // "52.52,13.4"
