// SPDX-License-Identifier: GPL-3.0-only
#include "weather.h"

#include <stdio.h>
#include <stdlib.h>

#include "sun.h"

std::string weatherUrl(const std::string &place) {
    double latitude, longitude;
    if (!parsePlace(place, latitude, longitude)) return "";
    char url[128];  // two decimals are exact to a kilometre, nobody has to know more
    snprintf(url, sizeof(url), "http://api.open-meteo.com/v1/forecast?latitude=%.2f&longitude=%.2f&current=temperature_2m,weather_code", latitude, longitude);
    return url;
}

static bool findNumber(const std::string &answer, const std::string &name, float &number) {
    const size_t current = answer.find("\"current\":{");  // the units before it use the same names
    if (current == std::string::npos) return false;
    const size_t at = answer.find(name, current);
    if (at == std::string::npos) return false;
    const char *start = answer.c_str() + at + name.size();
    char *end;
    number = strtof(start, &end);
    return end != start && (*end == ',' || *end == '}');
}

bool parseWeather(const std::string &answer, float &celsius, int &code) {
    float degrees, weather;
    if (!findNumber(answer, "\"temperature_2m\":", degrees) || !(degrees > -95 && degrees < 65)) return false;
    if (!findNumber(answer, "\"weather_code\":", weather) || !(weather >= 0 && weather < 100)) return false;
    celsius = degrees;
    code = int(weather);
    return true;
}
