// SPDX-License-Identifier: GPL-3.0-only
// Keeps the films in the data partition of the flash. They are read directly from there, without a copy in the memory.
#pragma once
#include "films.h"

const uint8_t *openFilms();               // all places, one after the other; nullptr if the flash has no such partition
const uint8_t *storedFilm(int number);    // from 0 on, see filmCount()
int filmChanges();                        // counts them, so that the page knows when to load again

// Takes a film piece by piece. The old one is gone from the start, the new one counts from finish() on.
class FilmWriter {
public:
    bool begin(int number, size_t size);
    bool write(const uint8_t *data, size_t length);
    bool finish();

private:
    size_t place = 0, size = 0, at = 0;
    uint8_t head[FILM_HEAD];
};

bool eraseFilm(int number);
void eraseFilms();
