// The effects of WLED as a plain renderer: no LED output, one matrix, one effect at a time.
// Part of the WordClock firmware, 2026. License: EUPL-1.2 (the effects), see ../LICENSE and ../README.md
#pragma once
#include <stdint.h>

namespace WledFx {

struct Settings {
    uint8_t effect, palette;
    uint8_t speed, intensity, custom1, custom2, custom3;  // custom3: 0..31
    bool check1, check2, check3;
    uint32_t colors[3];  // 0xRRGGBB
};

// Effect numbers are the ones of WLED. Some numbers are not used: info() returns nullptr.
// info() is WLED's "name@slider names;colors;palette;flags;defaults"
// https://kno.wled.ge/interfaces/json-api/#effect-metadata
int effectCount();
const char *info(int effect);
void loadDefaults(Settings &s);  // sliders and palette that belong to s.effect, colors are kept

int paletteCount();
const char *paletteNames();  // JSON array

// Calculates the next frame, row by row from the top left, gamma corrected.
// To be called every 23 ms, always by the same task. Returns nullptr if there is not enough memory.
const uint32_t *render(const Settings &s, int width, int height);
void release();  // frees the memory, the next render() starts the effect again

}  // namespace WledFx
