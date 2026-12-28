// SPDX-License-Identifier: GPL-3.0-only
// The WS2812B chain. The RMT unit makes the signal from the colours while it is sending, so that no list with all
// pulses is needed (24 KB).
#pragma once
#include <stdint.h>

void beginLeds(int pin);
void moveLeds(int pin);  // to another pin; the LEDs on the old one go dark
void setLed(int index, uint8_t red, uint8_t green, uint8_t blue);  // waits until the last picture has been sent
void showLeds();                                                   // returns at once
