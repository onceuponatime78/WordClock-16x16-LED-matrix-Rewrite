// SPDX-License-Identifier: GPL-3.0-only
// Capital letters for the scrolling text and the digital time, drawn for this clock.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

#include "plates.h"

// One value per column, bit n = row n of the plate. Lower case letters become capitals.
std::vector<uint16_t> textColumns(const std::string &text);

// Hours above minutes, each digit 6 x 7.
Mask digitalTime(int hour, int minute);

// A number with a degree sign, 7 rows high from row `top`, centred. The degree sign is left out from -20 on.
Mask temperatureDigits(int celsius, int top);

// One or two digits as large as possible
Mask bigNumber(int number);

bool hasGlyph(uint32_t code);
bool sameLetter(uint32_t a, uint32_t b, bool withAccent);  // ignores upper and lower case
