// SPDX-License-Identifier: GPL-3.0-only
#include "leds.h"

#include <Arduino.h>
#include <driver/rmt_encoder.h>
#include <driver/rmt_tx.h>
#include <string.h>

#include "renderer.h"

constexpr uint32_t TICKS_PER_S = 10000000;           // 0.1 microseconds
constexpr int SHORT = 3, LONG = 9;                   // a pulse, in ticks: 0.3 + 0.9 us = 0, 0.8 + 0.4 us = 1; suits old and new WS2812B
constexpr size_t MEMORY_SYMBOLS = 512;               // all there is: a late interrupt repeats old bits, which flashes blue
constexpr int LONGEST_MS = 50;
constexpr uint32_t PICTURE_US = 8000;                // 7.4 ms for the data and the pause that ends the picture

static rmt_channel_handle_t channel = nullptr;
static rmt_encoder_handle_t encoder = nullptr;
static uint8_t data[Renderer::PIXELS * 3];           // green, red, blue
static uint32_t startedAt = 0;
static bool sending = false;
static int usedPin = -1;

void beginLeds(int pin) {
    rmt_tx_channel_config_t output{};
    output.gpio_num = gpio_num_t(pin);
    output.clk_src = RMT_CLK_SRC_DEFAULT;
    output.resolution_hz = TICKS_PER_S;
    output.mem_block_symbols = MEMORY_SYMBOLS;
    output.trans_queue_depth = 1;
    rmt_bytes_encoder_config_t bits{};
    bits.bit0.duration0 = SHORT, bits.bit0.level0 = 1, bits.bit0.duration1 = LONG, bits.bit0.level1 = 0;
    bits.bit1.duration0 = LONG - 1, bits.bit1.level0 = 1, bits.bit1.duration1 = SHORT + 1, bits.bit1.level1 = 0;
    bits.flags.msb_first = 1;
    if (rmt_new_tx_channel(&output, &channel) != ESP_OK || rmt_new_bytes_encoder(&bits, &encoder) != ESP_OK || rmt_enable(channel) != ESP_OK) {
        log_e("no output for the LEDs");
        channel = nullptr;
        return;
    }
    usedPin = pin;
    showLeds();
}

static void waitUntilSent() {
    if (!sending) return;
    rmt_tx_wait_all_done(channel, LONGEST_MS);
    while (micros() - startedAt < PICTURE_US) delay(1);
    sending = false;
}

void setLed(int index, uint8_t red, uint8_t green, uint8_t blue) {
    waitUntilSent();
    data[index * 3] = green;
    data[index * 3 + 1] = red;
    data[index * 3 + 2] = blue;
}

void showLeds() {
    if (!channel) return;
    waitUntilSent();
    const rmt_transmit_config_t once{};
    startedAt = micros();
    sending = rmt_transmit(channel, encoder, data, sizeof(data), &once) == ESP_OK;
}

void moveLeds(int pin) {
    if (!channel || pin == usedPin) return;
    waitUntilSent();
    uint8_t picture[sizeof(data)];
    memcpy(picture, data, sizeof(data));
    memset(data, 0, sizeof(data));
    showLeds();
    waitUntilSent();
    memcpy(data, picture, sizeof(data));
    rmt_disable(channel);  // the driver moves only a channel that is off
    if (rmt_tx_switch_gpio(channel, gpio_num_t(pin), false) == ESP_OK) {
        pinMode(usedPin, INPUT_PULLDOWN);
        usedPin = pin;
    } else {
        log_e("the LEDs stay on pin %d", usedPin);
    }
    rmt_enable(channel);
    showLeds();
}
