// Replaces WLED's own wled.h: only what the effects need, without WiFi, files, usermods etc.
// Part of the WordClock firmware, 2026. Constants from WLED v16.1.0 (const.h), EUPL-1.2.
#pragma once
#include <Arduino.h>
#include <esp_random.h>
#include <time.h>

#include <algorithm>
#include <vector>

using std::max;
using std::min;

#define DEBUG_PRINT(x)
#define DEBUG_PRINTLN(x)
#define DEBUG_PRINTF_P(...)

// The effects run from flash, IRAM is needed for WiFi.
#define IRAM_ATTR_YN
#define WLED_O2_ATTR __attribute__((optimize("O2")))
#define WLED_O3_ATTR __attribute__((optimize("O3")))

// ---- const.h
constexpr size_t FASTLED_PALETTE_COUNT = 7;
constexpr size_t GRADIENT_PALETTE_COUNT = 60;
constexpr size_t DYNAMIC_PALETTE_COUNT = 6;
constexpr size_t FIXED_PALETTE_COUNT = DYNAMIC_PALETTE_COUNT + FASTLED_PALETTE_COUNT + GRADIENT_PALETTE_COUNT;
constexpr uint8_t WLED_USERMOD_PALETTE_ID_BASE = 255;
constexpr uint8_t WLED_CUSTOM_PALETTE_ID_BASE = 200;
#define DEFAULT_LED_COUNT 256
#define WLED_MAX_SEGNAME_LEN 64
#define SEG_CAPABILITY_RGB 0x01
#define ERR_NOT_IMPL 4
#define ERR_NORAM_PX 7
#define ERR_NORAM 8
#define SEG_OPTION_ON 2
#define USERMOD_ID_AUDIOREACTIVE 32

// ---- wled.h: globals
typedef uint8_t byte;
extern byte errorFlag, lastRandomIndex;
extern bool stateChanged;
extern uint8_t blendingStyle, paletteBlend, randomPaletteChangeTime;
extern bool useHarmonicRandomPalette;

// ---- memory
#define BFRALLOC_NOBYTEACCESS (1 << 0)
#define BFRALLOC_PREFER_DRAM (1 << 1)
#define BFRALLOC_ENFORCE_DRAM (1 << 2)
#define BFRALLOC_PREFER_PSRAM (1 << 3)
#define BFRALLOC_CLEAR (1 << 5)
void *allocate_buffer(size_t size, uint32_t type);  // nullptr if the heap would get too small
inline void d_free(void *p) { free(p); }
inline void p_free(void *p) { free(p); }
inline void *p_malloc(size_t size) { return malloc(size); }
inline void *d_malloc(size_t size) { return malloc(size); }

// ---- time for "Analog Clock"
#define localTime time(nullptr)
inline tm localParts(time_t t) {
    tm parts;
    localtime_r(&t, &parts);
    return parts;
}
inline int hour(time_t t) { return localParts(t).tm_hour; }
inline int minute(time_t t) { return localParts(t).tm_min; }
inline int second(time_t t) { return localParts(t).tm_sec; }

#define HW_RND_REGISTER esp_random()
#define inoise8 perlin8
#define inoise16 perlin16
#include "fcn_declare.h"

// There is no microphone: the audio effects use simulateSound().
struct UsermodManager {
    static bool getUMData(um_data_t **, uint8_t) { return false; }
};

int16_t extractModeDefaults(uint8_t mode, const char *segVar);

#include "colors.h"
#include "FX.h"

extern WS2812FX strip;
