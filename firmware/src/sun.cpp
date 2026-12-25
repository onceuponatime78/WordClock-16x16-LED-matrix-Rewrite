// SPDX-License-Identifier: GPL-3.0-only
#include "sun.h"

#include <math.h>
#include <stdlib.h>

constexpr int MINUTES = 1440;

bool isDay(const DayTimes &times, int minute) {
    if (times.start < 0) return false;
    if (times.start == times.end) return true;
    if (times.start < times.end) return minute >= times.start && minute < times.end;
    return minute >= times.start || minute < times.end;
}

bool parsePlace(const std::string &text, double &latitude, double &longitude) {
    if (text.find_first_not_of("0123456789.,-") != std::string::npos) return false;
    char *end;
    latitude = strtod(text.c_str(), &end);
    if (end == text.c_str() || *end != ',') return false;
    const char *second = end + 1;
    longitude = strtod(second, &end);
    return end != second && !*end && fabs(latitude) <= 90 && fabs(longitude) <= 180;
}

// The usual sunrise equation, right to about two minutes
DayTimes sunTimes(double latitude, double longitude, int day, int utcOffset) {
    constexpr double RAD = M_PI / 180, TILT = 23.44, HORIZON = -0.833;
    const double date = day - 10957;  // 1 January 2000
    const double noon = date - longitude / 360;
    const double anomaly = fmod(357.5291 + 0.98560028 * noon, 360) * RAD;
    const double center = 1.9148 * sin(anomaly) + 0.02 * sin(2 * anomaly) + 0.0003 * sin(3 * anomaly);
    const double ecliptic = anomaly + (center + 180 + 102.9372) * RAD;
    const double transit = noon + 0.0053 * sin(anomaly) - 0.0069 * sin(2 * ecliptic);
    const double sinDeclination = sin(ecliptic) * sin(TILT * RAD), cosDeclination = sqrt(1 - sinDeclination * sinDeclination);
    const double height = (sin(HORIZON * RAD) - sin(latitude * RAD) * sinDeclination) / (fmax(cos(latitude * RAD), 1e-9) * cosDeclination);
    if (height >= 1) return {-1, -1};  // the sun does not rise
    if (height <= -1) return {0, 0};   // it does not set
    const double half = acos(height) / (2 * M_PI);
    auto minute = [&](double time) { return ((int)lround((time - date) * MINUTES + MINUTES / 2 + utcOffset) % MINUTES + MINUTES) % MINUTES; };
    return {minute(transit - half), minute(transit + half)};
}

DayTimes dayTimes(const Settings &s, int day, int utcOffset) {
    double latitude, longitude;
    if (!s.night) return {0, 0};
    if (!s.sun || !parsePlace(s.place, latitude, longitude)) return {s.dayStart, s.dayEnd};
    const DayTimes sun = sunTimes(latitude, longitude, day, utcOffset);
    if (sun.start < 0 || sun.start == sun.end) return sun;
    const int length = (sun.end - sun.start + MINUTES) % MINUTES + s.sunDelay;
    if (length >= MINUTES) return {0, 0};
    return {sun.start, (sun.start + length) % MINUTES};
}
