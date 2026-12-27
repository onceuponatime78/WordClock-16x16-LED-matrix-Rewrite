// SPDX-License-Identifier: GPL-3.0-only
// The few parts of Arduino that lib/wled_fx and src/animation.cpp need, for mock_core.cpp only.
#pragma once
#include <sys/types.h>  // uint

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <type_traits>

#define ARDUINO_ARCH_ESP32 1
#define ESP32 1
#define IRAM_ATTR
#define PROGMEM
#define PSTR(x) x
#define F(x) x
#define FPSTR(x) x
#define pgm_read_byte(p) (*(const uint8_t *)(p))
#define pgm_read_byte_near pgm_read_byte
#define pgm_read_word(p) (*(const uint16_t *)(p))
#define pgm_read_dword(p) readFlash(p)
#define memcpy_P memcpy
#define strcpy_P strcpy
#define strncpy_P strncpy
#define strncmp_P strncmp
#define sprintf_P sprintf

#define PI 3.1415926535897932384626433832795
#define HALF_PI (PI / 2)
#define TWO_PI (2 * PI)
#define M_TWOPI TWO_PI
#define DEG_TO_RAD (PI / 180)
#define radians(d) ((d) * DEG_TO_RAD)
#define sq(x) ((x) * (x))
#define constrain(a, l, h) ((a) < (l) ? (l) : ((a) > (h) ? (h) : (a)))
#define bitRead(v, b) (((v) >> (b)) & 1)
#define bitSet(v, b) ((v) |= (1UL << (b)))
#define bitClear(v, b) ((v) &= ~(1UL << (b)))
#define bitWrite(v, b, x) ((x) ? bitSet(v, b) : bitClear(v, b))

// Also used for pointers, which have 8 bytes on this computer
template <class T>
auto readFlash(T *p) {
    if constexpr (std::is_pointer_v<T>) return *p;
    else return *reinterpret_cast<const uint32_t *>(p);
}

using String = std::string;

extern unsigned long mockMillis;
inline unsigned long millis() { return mockMillis; }
inline unsigned long micros() { return mockMillis * 1000; }
inline void yield() {}
inline void delay(int) {}
inline long map(long x, long a, long b, long c, long d) { return a == b ? c : (x - a) * (d - c) / (b - a) + c; }

struct MockEsp {
    size_t getMaxAllocHeap() { return 100000; }
    size_t getFreeHeap() { return 200000; }
};
extern MockEsp ESP;
