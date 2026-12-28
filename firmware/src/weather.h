// SPDX-License-Identifier: GPL-3.0-only
// The question to the weather service Open-Meteo and its answer, without the connection.
#pragma once
#include <string>

std::string weatherUrl(const std::string &place);  // empty if the place is not valid
bool parseWeather(const std::string &answer, float &celsius, int &code, int &rain);
bool parseTomorrow(const std::string &answer, float &celsius, int &day);  // the highest temperature; day: since 1970
// code: of the WMO, for rain, snow ...; rain: the highest probability of the next twelve hours in percent, -1 = not known
