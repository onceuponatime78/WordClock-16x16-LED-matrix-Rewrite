// SPDX-License-Identifier: GPL-3.0-only
#include "weather.h"

#include <stdio.h>
#include <stdlib.h>

#include "sun.h"

std::string weatherUrl(const std::string &place) {
    double latitude, longitude;
    if (!parsePlace(place, latitude, longitude)) return "";
    char url[128];  // two decimals are exact to a kilometre, nobody has to know more
    snprintf(url, sizeof(url), "http://api.open-meteo.com/v1/forecast?latitude=%.2f&longitude=%.2f&current=temperature_2m", latitude, longitude);
    return url;
}

bool parseTemperature(const std::string &answer, float &celsius) {
    const std::string name = "\"temperature_2m\":";
    const size_t current = answer.find("\"current\":{");  // the units before it use the same name
    if (current == std::string::npos) return false;
    const size_t at = answer.find(name, current);
    if (at == std::string::npos) return false;
    const char *start = answer.c_str() + at + name.size();
    char *end;
    const float number = strtof(start, &end);
    if (end == start || (*end != ',' && *end != '}') || !(number > -95 && number < 65)) return false;
    celsius = number;
    return true;
}
