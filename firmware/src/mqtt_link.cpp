// SPDX-License-Identifier: GPL-3.0-only
#include "mqtt_link.h"

#include <Arduino.h>
#include <esp_attr.h>
#include <esp_system.h>
#include <mqtt_client.h>

#include <atomic>
#include <deque>
#include <memory>
#include <new>

#include "actions.h"
#include "animation.h"
#include "free_memory.h"
#include "mqtt_messages.h"
#include "shared.h"
#include "update_link.h"

namespace {

constexpr uint32_t PERIOD_MS = 200;
constexpr size_t MAX_WAITING = 16;
constexpr int KEEPALIVE_S = 60;
constexpr uint32_t STABLE_MS = 60000, MAX_CRASHES = 2;
constexpr size_t MEMORY_FOR_DISCOVERY = 24 * 1024;

// Survives a crash, but not a loss of power. If the clock crashes again and again while MQTT is starting, MQTT stays
// off, so that the clock can still be reached.
constexpr uint32_t STARTING = 0x4d515454;
__NOINIT_ATTR uint32_t phase, crashes;

struct Message {
    std::string command, payload;
};

// Written by the task of the MQTT library
std::atomic<bool> connected{false}, newConnection{false};
std::atomic<const char *> problem{nullptr};
std::atomic<bool> sleeping{true};  // written by our own task
std::mutex inboxMutex;
std::deque<Message> inbox;

// Only for our own task
esp_mqtt_client_handle_t client = nullptr;
std::string id, base, broker, sentDiscovery, sentState, sentUpdate, pausedBroker;
bool paused = false;
uint32_t startedAt = 0;

void takeEvent(int32_t type, void *data) {
    const auto *event = static_cast<esp_mqtt_event_handle_t>(data);
    switch (type) {
        case MQTT_EVENT_CONNECTED:
            problem = nullptr;
            newConnection = true;
            connected = true;
            break;
        case MQTT_EVENT_DISCONNECTED:
            connected = false;
            break;
        case MQTT_EVENT_ERROR: {
            const auto &error = *event->error_handle;
            const bool refused = error.error_type == MQTT_ERROR_TYPE_CONNECTION_REFUSED;
            const bool login = refused && (error.connect_return_code == MQTT_CONNECTION_REFUSE_BAD_USERNAME || error.connect_return_code == MQTT_CONNECTION_REFUSE_NOT_AUTHORIZED);
            problem = login ? "password" : "unreachable";
            break;
        }
        case MQTT_EVENT_DATA: {
            // A stored command would be repeated at every connection. Long messages arrive in pieces, no command needs that.
            if (event->retain || event->data_len != event->total_data_len) break;
            const std::string topic(event->topic, event->topic_len), prefix = base + "/set/";
            if (topic.compare(0, prefix.size(), prefix)) break;
            std::lock_guard<std::mutex> lock(inboxMutex);
            if (inbox.size() < MAX_WAITING) inbox.push_back({topic.substr(prefix.size()), std::string(event->data, event->data_len)});
            break;
        }
        default: break;
    }
}

void onEvent(void *, esp_event_base_t, int32_t type, void *data) {
    try {
        takeEvent(type, data);
    } catch (const std::bad_alloc &) {  // the command is lost
    }
}

void publish(const std::string &topic, const std::string &text) { esp_mqtt_client_publish(client, topic.c_str(), text.data(), text.size(), 0, true); }

std::string discoveryTopic() { return "homeassistant/device/" + id + "/config"; }

void connect(const Settings &settings) {
    const std::string will = base + "/available";
    esp_mqtt_client_config_t config{};
    config.broker.address.hostname = settings.mqttHost;
    config.broker.address.port = settings.mqttPort;
    config.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
    config.credentials.client_id = id.c_str();
    if (*settings.mqttUser) config.credentials.username = settings.mqttUser;
    if (*settings.mqttPassword) config.credentials.authentication.password = settings.mqttPassword;
    config.session.last_will.topic = will.c_str();
    config.session.last_will.msg = "offline";
    config.session.last_will.retain = 1;
    config.session.keepalive = KEEPALIVE_S;
    problem = nullptr;
    client = esp_mqtt_client_init(&config);  // copies the texts
    if (!client) return;
    esp_mqtt_client_register_event(client, MQTT_EVENT_ANY, onEvent, nullptr);
    esp_mqtt_client_start(client);
}

void stop() {
    if (!client) return;
    esp_mqtt_client_stop(client);
    esp_mqtt_client_destroy(client);
    client = nullptr;
    connected = newConnection = false;
}

void disconnect(bool forget) {
    if (!client) return;
    if (connected) {
        if (forget) publish(discoveryTopic(), "");  // Home Assistant removes the clock
        publish(base + "/available", "offline");
    }
    stop();
}

std::string updateText(int percent) {
    const UpdateState found = updateState();
    static const Release unknown;
    const Release &latest = found.latest ? *found.latest : unknown;
    return mqttUpdate(VERSION, latest.version, latest.notes, percent);
}

void runCommands(bool night) {
    std::deque<Message> messages;
    {
        std::lock_guard<std::mutex> lock(inboxMutex);
        messages.swap(inbox);
    }
    for (const Message &message : messages) {
        std::string action;
        Params params;
        if (!mqttCommand(message.command, message.payload, night, action, params)) continue;
        if (action.empty()) applySettings(params);
        else runAction(action, params);
    }
}

void tell(const char *status) {
    Lock lock(shared.mutex);
    if (shared.mqtt == status) return;
    shared.mqtt = status;
    shared.changed();
}

void step() {
    bool online;
    std::string address;
    MqttStatus status;
    int percent;
    std::unique_ptr<const Settings> copy;  // too large for the stack, and not worth keeping
    {
        Lock lock(shared.mutex);
        if (sleeping && shared.memoryNeeded && shared.uploadPercent >= 0) return;
        copy = std::make_unique<Settings>(shared.settings);
        const Settings &settings = *copy;
        const Report &report = shared.report;
        online = !strcmp(report.network, "online");
        address = report.address;
        percent = shared.uploadPercent;
        status = {report.night, "", report.reminded, report.timer, report.alarm, report.energy.solar, report.energy.battery, report.energy.car, report.sky};
        if (settings.fx) status.effect = effectName(report.effect);
    }
    const Settings &settings = *copy;
    const std::string wanted = settings.mqtt && *settings.mqttHost && online
                                   ? std::string(settings.mqttHost) + '\n' + std::to_string(settings.mqttPort) + '\n' + settings.mqttUser + '\n' + settings.mqttPassword
                                   : "";
    if (paused) {
        if (settings.mqtt && wanted.empty()) return tell("off");  // only the WiFi is away
        // New settings are a new attempt.
        if (pausedBroker.empty()) pausedBroker = wanted;
        if (wanted == pausedBroker && settings.mqtt) return tell("paused");
        paused = false;
        crashes = 0;
    }
    if (shared.memoryNeeded && percent >= 0) {
        // Without "offline": Home Assistant goes on showing that the update is being installed.
        if (connected) publish(base + "/update", updateText(0));
        stop();
        broker.clear();
        phase = 0;
        sleeping = true;
        return tell("connecting");
    }
    sleeping = false;
    if (wanted != broker) {
        disconnect(!settings.mqtt);
        broker = wanted;
        phase = broker.empty() ? 0 : STARTING;
        startedAt = millis();
        if (!broker.empty()) connect(settings);
    }
    if (broker.empty()) return tell("off");
    if (phase == STARTING && connected && millis() - startedAt > STABLE_MS) phase = crashes = 0;
    if (!connected) {
        const char *reason = problem;
        return tell(reason ? reason : "connecting");
    }
    tell("connected");

    if (newConnection.exchange(false)) {
        esp_mqtt_client_subscribe(client, (base + "/set/#").c_str(), 0);
        sentDiscovery.clear();
        sentState.clear();
        sentUpdate.clear();
    }
    runCommands(status.night);
    const std::string about = std::to_string(settings.plate) + address + '\n' + settings.ownTexts;
    if (about != sentDiscovery && largestBlock() >= MEMORY_FOR_DISCOVERY) {  // otherwise a little later
        publish(discoveryTopic(), mqttDiscovery(settings, id, base, VERSION, address, WledFx::effectCount(), effectName));
        publish(base + "/available", "online");
        sentDiscovery = about;
    }
    const std::string state = mqttState(settings, status);
    if (state != sentState) publish(base + "/state", state);
    sentState = state;
    const std::string update = updateText(percent);
    if (update != sentUpdate) publish(base + "/update", update);
    sentUpdate = update;
}

void run(void *) {
    for (;;) {
        try {
            step();
        } catch (const std::bad_alloc &) {  // again a little later
        }
        delay(PERIOD_MS);
    }
}

}  // namespace

bool mqttSleeps() { return sleeping; }

void startMqtt() {
    static bool started = false;
    if (started) return;
    const esp_reset_reason_t reason = esp_reset_reason();
    const bool crashed = reason == ESP_RST_PANIC || reason == ESP_RST_INT_WDT || reason == ESP_RST_TASK_WDT || reason == ESP_RST_WDT;
    crashes = crashed && phase == STARTING ? crashes + 1 : 0;
    phase = 0;
    paused = crashes >= MAX_CRASHES;
    char name[24];
    snprintf(name, sizeof(name), "wordclock-%06x", unsigned(ESP.getEfuseMac() >> 24 & 0xffffff));  // the part that differs between boards
    id = name;
    base = "wordclock/" + id.substr(10);
    started = xTaskCreatePinnedToCore(run, "mqtt", 8192, nullptr, 1, nullptr, 0) == pdPASS;
}
