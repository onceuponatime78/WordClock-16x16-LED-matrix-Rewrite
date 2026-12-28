// SPDX-License-Identifier: GPL-3.0-only
// The only data that the loop task and the web server task both use. Everything is protected by the mutex,
// which is held for copying only. The loop task draws and controls the WiFi, the web server leaves commands.
#pragma once
#include <atomic>
#include <deque>
#include <mutex>
#include <string>

#include "renderer.h"
#include "settings.h"

constexpr char HOSTNAME[] = "wordclock";
constexpr char VERSION[] = "1.13.1";  // see CHANGELOG.md

struct Command {
    enum Type : uint8_t {
        Text,         // text, color, value = brightness
        Show,         // value = seconds
        Digital,
        Temperature,
        Act,          // value = see Act
        Spell,        // text
        Signal,       // value = icon, time = seconds, text, color
        Letters,      // text
        Oracle,
        Energy,       // value = 0 solar, 1 battery, 2 car; time = watts or percent
        StopWaking,
        Game,         // value = Game::Kind
        Key,          // value = Game::Key, time = player
        Timer,        // value = seconds, 0 = stop
        Dismiss,      // value = extra word whose reminder is done
        Brightness,   // value = limit or -1
        SetTime,      // time
        Scan,
        Connect,      // text = SSID, secret = password
        Offline,      // value = on/off, secret = password of the access point, empty = open
        Restart,
        FactoryReset,
    } type;
    int value = 0;
    uint32_t color = 0;
    int64_t time = 0;
    std::string text = {}, secret = {};
};

// What the loop task reports for the web page
struct Report {
    const char *network = "connecting";   // online, connecting, setup, offline
    const char *wifiResult = "";          // of the last Connect: trying, connected, password, notfound, failed
    std::string address, ssid;
    int signal = 0;
    bool accessPoint = false, scanning = false;
    std::string networks = "[]";          // JSON
    bool timeValid = false;
    std::string time, sentence;
    bool night = false, moving = false;
    int brightnessLimit = -1;
    int reminded = 0;                     // extra words that the calendar switches on, one bit each
    int timer = 0;                        // seconds left
    uint32_t timerEnd = 0;
    bool alarm = false;
    DayTimes day{};
    std::string temperature = "null";     // JSON, degrees Celsius
    bool waking = false;
    Energy energy;
    const char *game = "";                // the one that runs
    std::string score;
    const char *weather = "off";          // off, waiting, ok, failed
    const char *mqtt = "";                // copied from Shared::mqtt
    int effect = 0;                       // the one that runs, may differ from the setting
    const char *sky = "";                 // what hides it, see skyName()
};

struct Shared {
    std::mutex mutex;
    Settings settings;
    uint32_t revision = 0;                // counts changes of settings and report
    std::deque<Command> commands;
    Report report;
    Rgb frame[Renderer::PIXELS] = {};
    const char *mqtt = "off";             // off, connecting, connected, password, unreachable, paused; by the MQTT task
    uint32_t visitedAt = 0;               // when somebody last had the page open, milliseconds
    std::atomic<bool> memoryNeeded{false};  // the effect pauses and gives its memory back; needs no mutex
    int uploadPercent = -1;               // of a new firmware, by the owner of claimUpload()

    // Called with the mutex held
    void changed() { revision++; }
};

extern Shared shared;

using Lock = std::lock_guard<std::mutex>;

// Changes the settings, returns the new revision.
template <typename Change>
uint32_t change(Change apply) {
    Lock lock(shared.mutex);
    apply(shared.settings);
    shared.changed();
    return shared.revision;
}

// Only one new firmware at a time, from the page or from GitHub. False = one is on its way already.
inline bool claimUpload() {
    Lock lock(shared.mutex);
    if (shared.uploadPercent >= 0) return false;
    shared.uploadPercent = 0;
    return true;
}
inline void reportUpload(int percent) {  // -1 = the end
    Lock lock(shared.mutex);
    shared.uploadPercent = percent;
}

inline bool sendCommand(Command command) {
    Lock lock(shared.mutex);
    if (shared.commands.size() >= 16) return false;
    shared.commands.push_back(std::move(command));
    return true;
}
