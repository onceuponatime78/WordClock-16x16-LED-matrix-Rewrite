// SPDX-License-Identifier: GPL-3.0-only
// Asks Open-Meteo for the temperature outside every 15 minutes, in a short-lived task of its own.
#pragma once
#include <stdint.h>

#include "settings.h"

struct Weather {
    bool known;          // and not too old
    float celsius;
    int code;            // of the weather, see skyFor()
    const char *status;  // off, waiting, ok, failed
    int rain = -1;       // see parseWeather()
    int tomorrow = -1;   // the day the next value is for, -1 = not known
    float tomorrowCelsius = 0;
};

// Only for the loop task
Weather updateWeather(const Settings &settings, bool online, uint32_t now);
