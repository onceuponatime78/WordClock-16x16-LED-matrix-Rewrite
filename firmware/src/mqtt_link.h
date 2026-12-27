// SPDX-License-Identifier: GPL-3.0-only
// Connection to an MQTT broker, with discovery for Home Assistant. Has its own task, because a slow
// network must not stop the display.
#pragma once

void startMqtt();  // once is enough; the task follows the settings from then on
bool mqttSleeps();  // it gives its memory back while the clock installs an update
