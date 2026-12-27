// SPDX-License-Identifier: GPL-3.0-only
// Looks for a new version on GitHub and installs it, both in a short-lived task of its own. Only when asked to, or once
// a day if the user has switched that on.
#pragma once
#include <stdint.h>

#include <memory>

#include "updates.h"

struct UpdateState {
    const char *status = "";  // searching, ok, failed (GitHub cannot be reached), loading, broken (the file), restart
    std::shared_ptr<const Release> latest;  // nullptr = not known
    bool newer = false;       // than this version
};

UpdateState updateState();
bool startUpdate(bool install);  // false = busy. Installs only what is newer.
void watchUpdates(bool wanted, bool online, uint32_t now);  // for the loop task
