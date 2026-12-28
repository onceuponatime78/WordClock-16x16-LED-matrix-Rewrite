// SPDX-License-Identifier: GPL-3.0-only
#include "weather.h"

#include <stdio.h>
#include <stdlib.h>

#include "reminders.h"
#include "sun.h"

std::string weatherUrl(const std::string &place) {
    double latitude, longitude;
    if (!parsePlace(place, latitude, longitude)) return "";
    char url[256];  // two decimals are exact to a kilometre, nobody has to know more
    snprintf(url, sizeof(url), "http://api.open-meteo.com/v1/forecast?latitude=%.2f&longitude=%.2f&current=temperature_2m,weather_code&hourly=precipitation_probability&forecast_hours=12&daily=temperature_2m_max&forecast_days=2&timezone=auto", latitude, longitude);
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

bool parseWeather(const std::string &answer, float &celsius, int &code, int &rain) {
    float degrees, weather;
    if (!findNumber(answer, "\"temperature_2m\":", degrees) || !(degrees > -95 && degrees < 65)) return false;
    if (!findNumber(answer, "\"weather_code\":", weather) || !(weather >= 0 && weather < 100)) return false;
    celsius = degrees;
    code = int(weather);
    rain = -1;
    static const std::string LIST = "\"precipitation_probability\":[";
    const size_t start = answer.find(LIST);
    if (start == std::string::npos) return true;
    for (const char *at = answer.c_str() + start + LIST.size(); *at && *at != ']';) {
        char *end;
        const long percent = strtol(at, &end, 10);
        if (end != at && percent >= 0 && percent <= 100 && percent > rain) rain = percent;
        at = end == at ? at + 1 : end;  // skips commas and "null"
    }
    return true;
}

bool parseTomorrow(const std::string &answer, float &celsius, int &day) {
    const size_t daily = answer.find("\"daily\":{");  // lists for today and tomorrow
    if (daily == std::string::npos) return false;
    const size_t dates = answer.find("\"time\":[", daily), highest = answer.find("\"temperature_2m_max\":[", daily);
    if (dates == std::string::npos || highest == std::string::npos) return false;
    int year, month, date;
    float degrees;
    if (sscanf(answer.c_str() + dates, "\"time\":[\"%*10[0-9-]\",\"%4d-%2d-%2d\"", &year, &month, &date) != 3) return false;
    if (sscanf(answer.c_str() + highest, "\"temperature_2m_max\":[%*[^],],%f", &degrees) != 1 || !(degrees > -95 && degrees < 65)) return false;
    celsius = degrees;
    day = dayNumber(year, month, date);
    return true;
}
