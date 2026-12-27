// SPDX-License-Identifier: GPL-3.0-only
#include "film_store.h"

#include <esp_partition.h>
#include <string.h>

#include <algorithm>
#include <atomic>

static constexpr size_t SECTOR = 4096;

static const esp_partition_t *partition = nullptr;
static const uint8_t *films = nullptr;
static std::atomic<int> changes{0};

const uint8_t *openFilms() {
    partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS, nullptr);
    if (!partition || partition->size < PICTURES * FILM_PLACE) return nullptr;
    const void *data;
    esp_partition_mmap_handle_t handle;
    if (esp_partition_mmap(partition, 0, PICTURES * FILM_PLACE, ESP_PARTITION_MMAP_DATA, &data, &handle) != ESP_OK) return nullptr;
    return films = static_cast<const uint8_t *>(data);
}

const uint8_t *storedFilm(int number) { return films ? films + number * FILM_PLACE : nullptr; }

int filmChanges() { return changes; }

bool eraseFilm(int number) {
    if (!films) return false;
    changes++;
    return !filmCount(storedFilm(number)) || esp_partition_erase_range(partition, number * FILM_PLACE, SECTOR) == ESP_OK;
}

void eraseFilms() {
    for (int i = 0; i < PICTURES; i++) eraseFilm(i);
}

bool FilmWriter::begin(int number, size_t length) {
    place = number * FILM_PLACE, size = length, at = 0;
    return films && length > FILM_HEAD && length <= FILM_PLACE && (length - FILM_HEAD) % FILM_PICTURE == 0;
}

bool FilmWriter::write(const uint8_t *data, size_t length) {
    if (at + length > size) return false;
    while (length) {
        if (at % SECTOR == 0 && esp_partition_erase_range(partition, place + at, SECTOR) != ESP_OK) return false;
        const size_t part = std::min(length, (at < FILM_HEAD ? FILM_HEAD : at / SECTOR * SECTOR + SECTOR) - at);
        if (at < FILM_HEAD) memcpy(head + at, data, part);  // comes last: only a complete film may count
        else if (esp_partition_write(partition, place + at, data, part) != ESP_OK) return false;
        at += part, data += part, length -= part;
    }
    return true;
}

bool FilmWriter::finish() {
    if (at != size || filmSize(filmCount(head)) != size) return false;
    const bool good = esp_partition_write(partition, place, head, FILM_HEAD) == ESP_OK;
    changes++;
    return good;
}
