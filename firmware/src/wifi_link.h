// SPDX-License-Identifier: GPL-3.0-only
// WiFi: joins the router, offers the own access point when that is not possible or not wanted.
// Loop task only.
#pragma once
#include <DNSServer.h>

#include <atomic>
#include <string>

#include "shared.h"

class WifiLink {
public:
    void begin();
    void update(const Settings &settings, uint32_t now);

    void scan() { scanWanted = true; }
    // Tries new credentials. The stored ones stay in use until the new ones have worked.
    void connect(const std::string &ssid, const std::string &password, uint32_t now);

    void report(Report &report) const;
    bool online() const { return connected; }
    bool accessPoint() const { return apRunning; }
    std::string address() const;

    // lwIP remembers every closed connection for two minutes, 250 bytes each. A page that shows the moving
    // clock makes six of them per second. The newest ones are enough.
    static void freeClosedConnections();

private:
    void startAccessPoint(const char *password);
    void stopAccessPoint();
    void join(const char *ssid, const char *password, uint32_t now);
    void updateTrial(uint32_t now);
    void updateScan(uint32_t now);

    DNSServer dns;
    std::atomic<int> lostReason{0};  // set by the WiFi task
    bool connected = false, apRunning = false, offline = false;
    std::string apPassword;
    uint32_t connectedAt = 0, lostAt = 0, joinedAt = 0;
    bool joinedOnce = false;

    struct {
        bool running = false;
        std::string ssid, password;
        uint32_t start = 0;
        int attempts = 0;
    } trial;
    const char *trialResult = "";

    bool scanWanted = false, scanning = false;
    std::string networks = "[]";
};
