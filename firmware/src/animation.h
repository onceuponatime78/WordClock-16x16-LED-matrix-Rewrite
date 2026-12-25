// SPDX-License-Identifier: GPL-3.0-only
// Runs the effects of WLED. Loop task only, except for the functions without state below.
#pragma once
#include <WledFx.h>

#include <vector>

#include "settings.h"

class Animation {
public:
    void configure(const Settings &settings, uint32_t now);
    const uint32_t *render(uint32_t now, uint32_t random);  // nullptr if there is not enough memory
    void release();                                         // gives the memory back while nothing is animated
    int effect() const { return active.effect; }

private:
    WledFx::Settings chosen{}, active{};
    uint32_t effectSince = 0, changeMs = 0, retryAt = 0;
    bool running = false, failed = false;
    std::vector<uint8_t> favorites;  // empty = all effects made for a matrix
};

// Puts the default values of the chosen effect into the settings, but keeps those named in `given`.
void loadEffectDefaults(Settings &settings, const Params &given);
int effectByName(const std::string &name);  // -1 = unknown
std::string effectName(int effect);
