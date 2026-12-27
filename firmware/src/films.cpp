// SPDX-License-Identifier: GPL-3.0-only
#include "films.h"

#include <string.h>

#include "pictures.h"

static int number(const uint8_t *at) { return at[0] | at[1] << 8; }
static uint32_t stay(const uint8_t *film, int picture) { return std::max(number(film + 8 + 2 * picture), 20); }

int filmCount(const uint8_t *film) {
    if (!film || memcmp(film, "WCF1", 4)) return 0;
    const int count = number(film + 4);
    return count <= MAX_FILM ? count : 0;
}

uint32_t filmMs(const uint8_t *film) {
    uint32_t sum = 0;
    for (int i = filmCount(film) - 1; i >= 0; i--) sum += stay(film, i);
    return sum;
}

void drawFilm(Overlay &to, const uint8_t *film, uint32_t ms) {
    to.fill(0, 255);
    const int count = filmCount(film);
    const uint32_t all = filmMs(film);
    if (!count || !all) return;  // the film may be replaced at any moment
    ms %= all;
    int picture = 0;
    while (picture < count - 1 && ms >= stay(film, picture)) ms -= stay(film, picture++);
    const uint8_t *from = film + filmSize(picture);
    for (int i = 0; i < SIZE * SIZE; i++, from += 3) to.color[i] = from[0] << 16 | from[1] << 8 | from[2];
}

std::string filmOfPaints(const std::string &paints) {
    if (paints.size() != SIZE * SIZE || paints.find_first_not_of("0123456789abcdef") != std::string::npos) return "";
    std::string film(filmSize(1), 0);
    film.replace(0, 8, std::string("WCF1\1\0\0\0", 8));
    film[8] = char(1000 & 255), film[9] = char(1000 >> 8);
    for (int i = 0; i < SIZE * SIZE; i++) {
        const uint32_t color = PAINTS[paints[i] <= '9' ? paints[i] - '0' : paints[i] - 'a' + 10];
        for (int k = 0; k < 3; k++) film[FILM_HEAD + 3 * i + k] = char(color >> (16 - 8 * k));
    }
    return film;
}
