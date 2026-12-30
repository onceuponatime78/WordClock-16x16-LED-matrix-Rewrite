// SPDX-License-Identifier: GPL-3.0-only
#include "update_link.h"

#include <Arduino.h>
#include <Update.h>
#include <esp_crt_bundle.h>
#include <esp_http_client.h>

#include <functional>
#include <memory>
#include <mutex>
#include <new>

#include "mqtt_link.h"
#include "shared.h"

namespace {

constexpr uint32_t FIRST_MS = 2 * 60000, PERIOD_MS = 24 * 3600000, RETRY_MS = 3600000;
constexpr int TIMEOUT_MS = 15000, ATTEMPTS = 3, PAUSE_MS = 500;
constexpr size_t MAX_ANSWER = 6000, PIECE = 4096;

std::mutex stateMutex;
UpdateState state;
bool running = false;  // protected by stateMutex

void tell(const char *status, const std::shared_ptr<const Release> &latest = nullptr) {
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        state.status = status;
        if (latest) state.latest = latest, state.newer = isNewer(latest->version, VERSION);
    }
    Lock lock(shared.mutex);
    shared.changed();
}

// One connection for all files: setting up the encryption needs most of the free memory, so it is done only once.
class Site {
public:
    // Hands over the file piece by piece. False if anything is wrong or `take` returns false.
    bool load(const std::string &file, const std::function<bool(const uint8_t *, size_t)> &take) {
        const std::string url = UPDATE_SITE + file;
        if (!client) {
            esp_http_client_config_t config{};
            config.url = url.c_str();
            config.timeout_ms = TIMEOUT_MS;
            config.disable_auto_redirect = true;
            config.crt_bundle_attach = esp_crt_bundle_attach;  // nobody else may deliver a firmware
            config.buffer_size = 2048;
            client.reset(esp_http_client_init(&config));
        } else if (esp_http_client_set_url(client.get(), url.c_str()) != ESP_OK) {
            return false;
        }
        if (!client || !open()) return false;
        const auto buffer = std::make_unique<uint8_t[]>(PIECE);
        for (;;) {
            const int length = esp_http_client_read(client.get(), reinterpret_cast<char *>(buffer.get()), PIECE);
            if (length <= 0) return length == 0 && esp_http_client_is_complete_data_received(client.get());
            if (!take(buffer.get(), length)) return false;
        }
    }

private:
    // Memory may be short just for a moment, and the server may have closed the connection in the meantime.
    bool open() {
        for (int attempt = 0; attempt < ATTEMPTS; attempt++) {
            if (attempt) delay(PAUSE_MS);
            if (esp_http_client_open(client.get(), 0) == ESP_OK && esp_http_client_fetch_headers(client.get()) >= 0)
                return esp_http_client_get_status_code(client.get()) == 200;
            esp_http_client_close(client.get());
        }
        return false;
    }

    struct Cleanup {
        void operator()(esp_http_client_handle_t client) const { esp_http_client_cleanup(client); }
    };
    std::unique_ptr<esp_http_client, Cleanup> client;
};

bool search(Site &site, Release &latest) {
    std::string text;
    return site.load("update.json", [&text](const uint8_t *data, size_t length) {
        text.append(reinterpret_cast<const char *>(data), length);
        return text.size() <= MAX_ANSWER;
    }) && parseRelease(text, latest);
}

// Update.end() checks the whole image before the other partition becomes the active one.
bool install(Site &site, const Release &latest) {
    size_t done = 0;
    const size_t size = latest.size;
    const bool good = Update.begin(size, U_FLASH) && site.load(updateFile(latest.version), [&](const uint8_t *data, size_t length) {
        done += length;
        if (done > size || Update.write(const_cast<uint8_t *>(data), length) != length) return false;
        reportUpload(uint64_t(done) * 100 / size);
        return true;
    }) && done == size && Update.end();
    if (!good && Update.isRunning()) Update.abort();  // the running firmware stays
    return good;
}

void work(bool wanted) {
    struct Claim {
        bool held;  // the display shows the progress
        bool restarts = false;
        ~Claim() {
            if (restarts) return;
            if (held) reportUpload(-1);
            shared.memoryNeeded = false;
        }
    } claim{wanted && claimUpload()};
    if (wanted && !claim.held) return;
    const auto latest = std::make_shared<Release>();
    tell("searching");
    shared.memoryNeeded = true;
    delay(PAUSE_MS);  // until the effect has stopped
    for (int i = 0; wanted && i < 50 && !mqttSleeps(); i++) delay(100);
    Site site;
    if (!search(site, *latest)) return tell("failed");
    if (!wanted || !isNewer(latest->version, VERSION)) return tell("ok", latest);
    tell("loading", latest);
    if (!install(site, *latest)) return tell("broken");
    claim.restarts = true;
    change([&latest](Settings &s) { copyText(s.triedVersion, latest->version); });  // saved before the restart
    tell("restart");
    sendCommand({Command::Restart});
}

void run(void *wanted) {
    try {
        work(wanted != nullptr);
    } catch (const std::bad_alloc &) {
        tell("failed");
    }
    log_i("update: %u bytes of the stack were never used", unsigned(uxTaskGetStackHighWaterMark(nullptr)));
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        running = false;
    }
    vTaskDelete(nullptr);
}

}  // namespace

UpdateState updateState() {
    std::lock_guard<std::mutex> lock(stateMutex);
    return state;
}

bool startUpdate(bool install) {
    std::lock_guard<std::mutex> lock(stateMutex);
    if (running) return false;
    running = xTaskCreatePinnedToCore(run, "update", 10240, install ? &state : nullptr, 1, nullptr, 0) == pdPASS;
    return running;
}

static void installAtNight(const Settings &settings, int hour, uint32_t now) {
    static uint32_t startedAt = 0;
    static bool started = false;
    if (hour < 0 || (started && now - startedAt < RETRY_MS)) return;
    const auto latest = updateState().latest;
    if (!latest || !installsItself(latest->version, VERSION, settings.triedVersion, hour) || !startUpdate(true)) return;
    started = true;
    startedAt = now;
}

void watchUpdates(const Settings &settings, bool online, int hour, uint32_t now) {
    static uint32_t askedAt = 0;
    static bool asked = false;
    if (!online) return;
    if (settings.autoUpdate) installAtNight(settings, hour, now);
    if (!(settings.updates || settings.autoUpdate) || now - askedAt < FIRST_MS) return;
    const uint32_t pause = !asked ? 0 : !strcmp(updateState().status, "failed") ? RETRY_MS : PERIOD_MS;
    if (now - askedAt < pause || !startUpdate(false)) return;
    asked = true;
    askedAt = now;
}
