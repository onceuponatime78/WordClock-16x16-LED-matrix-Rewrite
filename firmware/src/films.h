// SPDX-License-Identifier: GPL-3.0-only
// The user's own pictures: one picture in all colours, or several that move like a film.
#pragma once
#include <stddef.h>
#include <stdint.h>

#include <string>

#include "acts.h"

constexpr int PICTURES = 4;  // places for them

// A film: "WCF1", number of pictures (2 bytes, low one first), 2 unused, how long each picture stays (42 x 2 bytes,
// milliseconds), unused up to 256. Then 256 x RGB for each picture. The page writes the same format, see app.js.
constexpr size_t FILM_PLACE = 32768, FILM_HEAD = 256, FILM_PICTURE = 3 * SIZE * SIZE;
constexpr int MAX_FILM = (FILM_PLACE - FILM_HEAD) / FILM_PICTURE;

inline size_t filmSize(int count) { return FILM_HEAD + count * FILM_PICTURE; }
int filmCount(const uint8_t *film);                             // pictures; 0 = there is no film. nullptr is allowed.
uint32_t filmMs(const uint8_t *film);                           // once from the beginning to the end
void drawFilm(Overlay &to, const uint8_t *film, uint32_t ms);   // again and again

// Up to version 1.8 a picture was a setting of 256 hex digits, see PAINTS. Empty if the text is something else.
std::string filmOfPaints(const std::string &paints);
