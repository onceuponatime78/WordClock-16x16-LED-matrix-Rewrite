// SPDX-License-Identifier: GPL-3.0-only
// The question to the weather service Open-Meteo and its answer, without the connection.
#pragma once
#include <string>

std::string weatherUrl(const std::string &place);  // empty if the place is not valid
bool parseWeather(const std::string &answer, float &celsius, int &code);  // code of the WMO: rain, snow ...
