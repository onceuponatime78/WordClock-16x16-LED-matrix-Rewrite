// SPDX-License-Identifier: GPL-3.0-only
// The places that the phrases of a plate leave free hold texts of the owner. They scroll across the clock.
#pragma once
#include <stdint.h>

#include <string>

#include "plates.h"

// Stored as text, one per line, empty lines count. The first line belongs to the last place, the second one to the place before
// it and so on: so the texts keep their places when a new version brings more phrases.
std::string ownText(const char *texts, const Plate &plate, int place);  // empty = none, or the plate needs the place itself
std::string ownKey(int place);  // for the calendar, which cannot store every character: "#1" is the first line
uint32_t ownPlaces(const char *texts, const Plate &plate);  // those with a text, one bit each
bool validOwnTexts(const std::string &text);
