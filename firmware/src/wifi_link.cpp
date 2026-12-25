// SPDX-License-Identifier: GPL-3.0-only
#include "wifi_link.h"

#include <ESPmDNS.h>
#include <WiFi.h>
#include <lwip/priv/tcp_priv.h>
#include <lwip/tcpip.h>

#include <map>

constexpr uint32_t AP_AFTER_MS = 60000;           // without the router
constexpr uint32_t AP_LINGER_MS = 60000;          // so that the phone can still read the new address
constexpr uint32_t RETRY_MS = 30000;
constexpr uint32_t RETRY_WITH_PHONE_MS = 180000;  // joining disturbs a phone at the access point
constexpr uint32_t TRIAL_MS = 25000;
constexpr int TRIAL_ATTEMPTS = 3;
constexpr int CLOSED_CONNECTIONS = 10;

void WifiLink::begin() {
    WiFi.persistent(false);  // the credentials are in our own settings
    WiFi.setHostname(HOSTNAME);
    WiFi.setAutoReconnect(false);  // update() does that
    WiFi.onEvent([this](arduino_event_id_t, arduino_event_info_t info) { lostReason = info.wifi_sta_disconnected.reason; },
                 ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    MDNS.begin(HOSTNAME);
    MDNS.addService("http", "tcp", 80);
}

void WifiLink::startAccessPoint(const char *password) {
    if (apRunning && apPassword == password) return;
    WiFi.softAP(AP_NAME, *password ? password : nullptr);
    dns.start();  // answers every name with our address
    apPassword = password;
    apRunning = true;
}

void WifiLink::stopAccessPoint() {
    if (!apRunning) return;
    dns.stop();
    WiFi.softAPdisconnect(true);
    apRunning = false;
}

void WifiLink::join(const char *ssid, const char *password, uint32_t now) {
    lostReason = 0;
    joinedAt = now;
    joinedOnce = true;
    WiFi.begin(ssid, *password ? password : nullptr);
}

void WifiLink::connect(const std::string &ssid, const std::string &password, uint32_t now) {
    trial.running = true;
    trial.ssid = ssid;
    trial.password = password;
    trial.start = now;
    trial.attempts = 1;
    trialResult = "trying";
    connected = false;
    WiFi.disconnect();
    join(ssid.c_str(), password.c_str(), now);
}

static const char *failure(int reason) {
    switch (reason) {
        case WIFI_REASON_NO_AP_FOUND:
        case WIFI_REASON_NO_AP_FOUND_IN_RSSI_THRESHOLD: return "notfound";
        case WIFI_REASON_AUTH_FAIL:
        case WIFI_REASON_AUTH_EXPIRE:
        case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
        case WIFI_REASON_HANDSHAKE_TIMEOUT:
        case WIFI_REASON_MIC_FAILURE: return "password";
        default: return "failed";
    }
}

void WifiLink::updateTrial(uint32_t now) {
    if (connected && WiFi.SSID() == trial.ssid.c_str()) {  // not the old network that is just being left
        trial.running = false;
        trialResult = "connected";
        Lock lock(shared.mutex);
        copyText(shared.settings.ssid, trial.ssid);
        copyText(shared.settings.wifiPassword, trial.password);
        shared.settings.offline = false;
        shared.changed();
        return;
    }
    const int reason = lostReason;
    const bool lost = reason && reason != WIFI_REASON_ASSOC_LEAVE && now - joinedAt > 2000;
    if (lost && trial.attempts < TRIAL_ATTEMPTS) {
        trial.attempts++;
        join(trial.ssid.c_str(), trial.password.c_str(), now);
    } else if (lost || now - trial.start > TRIAL_MS) {
        trialResult = failure(reason);
        trial.running = false;
        WiFi.disconnect();
        joinedOnce = false;  // go back to the stored network at once
    }
}

void WifiLink::updateScan(uint32_t now) {
    if (scanWanted && !scanning && !trial.running) {
        scanWanted = false;
        if (!connected && joinedOnce) WiFi.disconnect();  // no scan while the driver tries to join
        joinedAt = now;
        scanning = WiFi.scanNetworks(true) != WIFI_SCAN_FAILED;
    }
    if (!scanning) return;
    const int count = WiFi.scanComplete();
    if (count == WIFI_SCAN_RUNNING) return;
    scanning = false;

    std::map<std::string, int> best;  // access points of one network appear once
    for (int i = 0; i < count; i++) best.emplace(WiFi.SSID(i).c_str(), i);  // sorted by signal
    networks = "[";
    for (int i = 0; i < count; i++) {
        const std::string ssid = WiFi.SSID(i).c_str();
        if (ssid.empty() || best[ssid] != i) continue;
        Json entry;
        entry.add("ssid", ssid).add("signal", (int)WiFi.RSSI(i)).add("open", WiFi.encryptionType(i) == WIFI_AUTH_OPEN);
        networks += (networks.size() > 1 ? "," : "") + entry.str();
    }
    networks += "]";
    WiFi.scanDelete();
}

void WifiLink::update(const Settings &settings, uint32_t now) {
    updateScan(now);

    if (settings.offline && !trial.running) {
        if (!offline) {
            WiFi.disconnect();
            connected = false;
        }
        offline = true;
        startAccessPoint(settings.apPassword);
        return;
    }
    if (offline) {  // back to the router
        offline = false;
        joinedOnce = false;
        lostAt = now;
    }

    const bool nowConnected = WiFi.status() == WL_CONNECTED;
    if (nowConnected != connected) (nowConnected ? connectedAt : lostAt) = now;
    connected = nowConnected;
    if (trial.running) {
        updateTrial(now);
        return;
    }
    if (connected) {
        if (now - connectedAt > AP_LINGER_MS) stopAccessPoint();
        return;
    }
    if (!*settings.ssid || now - lostAt > AP_AFTER_MS) startAccessPoint("");
    const uint32_t wait = apRunning && WiFi.softAPgetStationNum() ? RETRY_WITH_PHONE_MS : RETRY_MS;
    if (*settings.ssid && !scanning && (!joinedOnce || now - joinedAt > wait)) join(settings.ssid, settings.wifiPassword, now);
}

void WifiLink::freeClosedConnections() {
    LOCK_TCPIP_CORE();
    tcp_pcb *pcb = tcp_tw_pcbs;  // the newest is the first
    for (int i = 1; pcb && i < CLOSED_CONNECTIONS; i++) pcb = pcb->next;
    while (pcb && pcb->next) tcp_abort(pcb->next);  // takes it out of the list
    UNLOCK_TCPIP_CORE();
}

std::string WifiLink::address() const {
    return (connected ? WiFi.localIP() : apRunning ? WiFi.softAPIP() : IPAddress()).toString().c_str();
}

void WifiLink::report(Report &report) const {
    report.network = offline ? "offline" : connected ? "online" : apRunning ? "setup" : "connecting";
    report.wifiResult = trialResult;
    report.address = address();
    report.ssid = connected ? WiFi.SSID().c_str() : "";
    report.signal = connected ? WiFi.RSSI() : 0;
    report.accessPoint = apRunning;
    report.scanning = scanning || scanWanted;
    report.networks = networks;
}
