// SPDX-License-Identifier: GPL-3.0-only
// What other devices can ask for, by the addresses under /do/ or by MQTT. For every task.
#pragma once
#include <string>

#include "text_tools.h"

constexpr char UNKNOWN_ACTION[] = "unknown command";

// Returns the name of the wrong value or an empty text.
std::string applySettings(const Params &params, uint32_t *revision = nullptr);

// "on", "word", "text" ... Returns an empty text or what is wrong.
std::string runAction(const std::string &action, const Params &params);
