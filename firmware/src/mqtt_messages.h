// SPDX-License-Identifier: GPL-3.0-only
// The MQTT messages, without the connection, so that the host tests can check them.
//
//   <base>/available      online or offline
//   <base>/state          JSON, see mqttState()
//   <base>/set/<command>  light, brightness, color, effect, word/<n>, text, timer, show, digits, temperature
#pragma once
#include <string>

#include "settings.h"
#include "text_tools.h"

struct MqttStatus {
    bool night;
    std::string effect;  // name of the running effect
    int reminded, timer;
    bool alarm;
    int solar = -1, battery = -1, car = -1;  // -1 = not known
};

constexpr size_t MAX_DISCOVERY = 11000;

std::string mqttState(const Settings &settings, const MqttStatus &status);

// Tells Home Assistant about all entities. `effect` gives the name of an effect or "", for the numbers below `effects`.
// The message has about 10 KB. It is written into one block of memory, because the clock has little to spare.
std::string mqttDiscovery(const Settings &settings, const std::string &id, const std::string &base, const std::string &version,
                          const std::string &address, int effects, std::string (*effect)(int));

// What a message to <base>/set/... means: an action for runAction() or, if `action` is empty, new settings.
// Returns false if the command is unknown or its value is wrong.
bool mqttCommand(const std::string &command, const std::string &payload, bool night, std::string &action, Params &params);
