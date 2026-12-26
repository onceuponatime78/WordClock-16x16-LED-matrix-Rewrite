// SPDX-License-Identifier: GPL-3.0-only
// Pixel pictures: icons for signals and holidays, the user's own pictures, the moon and the energy display.
#pragma once
#include <stdint.h>

#include <string>

#include "acts.h"

// The 16 colours of all pictures; a pixel is one hex digit, 0 is dark. The page has the same list.
extern const uint32_t PAINTS[16];

constexpr int PICTURES = 4;  // that the user can draw
constexpr int PICTURE_PIXELS = SIZE * SIZE;

// Icons come first, then the moon, then the pictures of the user: "picture1" ...
int iconByName(const std::string &name);  // -1 = unknown
const char *iconName(int icon);           // nullptr after the last icon that is always there
bool isMoon(int icon);
int pictureOf(int icon);                  // 0..PICTURES-1, or -1 if it is not a picture of the user

void drawIcon(Overlay &to, int icon, uint32_t ms);
bool validPicture(const std::string &pixels);           // empty, or 256 hex digits
void drawPicture(Overlay &to, const char *pixels);

double moonPhase(double days);  // since 1970, UTC. 0 = new moon, 0.5 = full moon
void drawMoon(Overlay &to, double phase, bool south);

int festivalIcon(int day);      // for this date, or -1
bool isChristmas(int day);      // it snows behind the words
int easterSunday(int year);     // days since 1970

struct Energy {
    int solar = -1;              // watts, -1 = not known
    int battery = -1, car = -1;  // percent
    int count() const { return (solar >= 0) + (battery >= 0) + (car >= 0); }
};
constexpr uint32_t ENERGY_PAGE_MS = 4000;
void drawEnergy(Overlay &to, const Energy &energy, uint32_t ms);
