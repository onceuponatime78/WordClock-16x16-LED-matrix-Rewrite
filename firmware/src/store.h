// SPDX-License-Identifier: GPL-3.0-only
// Settings in the flash (NVS). Used by the loop task only.
#pragma once
#include "settings.h"

class Store {
public:
    Settings load();
    // Writes changes after a quiet moment, so that a slider does not wear out the flash.
    void changed(uint32_t now);
    void update(const Settings &current, uint32_t now);
    bool save(const Settings &current);  // false: the flash did not take everything
    void erase();

private:
    Settings saved;
    uint32_t changedAt = 0, firstChangeAt = 0;
    bool waiting = false, failed = false;
};
