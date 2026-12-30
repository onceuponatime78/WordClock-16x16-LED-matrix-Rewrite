// SPDX-License-Identifier: GPL-3.0-only
#include "own_texts.h"

#include <string.h>

#include <algorithm>

std::string ownText(const char *texts, const Plate &plate, int place) {
    if (place < extraWordCount(plate) || place >= WORD_PLACES) return "";
    for (int line = WORD_PLACES - 1 - place; line > 0; line--) {
        texts = strchr(texts, '\n');
        if (!texts) return "";
        texts++;
    }
    return std::string(texts, strcspn(texts, "\n"));
}

std::string ownKey(int place) { return "#" + std::to_string(WORD_PLACES - place); }

uint32_t ownPlaces(const char *texts, const Plate &plate) {
    uint32_t places = 0;
    for (int i = extraWordCount(plate); i < WORD_PLACES; i++)
        if (!ownText(texts, plate, i).empty()) places |= 1u << i;
    return places;
}

bool validOwnTexts(const std::string &text) {
    return std::count(text.begin(), text.end(), '\n') < WORD_PLACES &&
           std::none_of(text.begin(), text.end(), [](char c) { return uint8_t(c) < 0x20 && c != '\n'; });
}
