// SPDX-License-Identifier: GPL-3.0-only
#include "weather_link.h"

#include <Arduino.h>
#include <esp_http_client.h>

#include <atomic>
#include <new>

#include "weather.h"

namespace {

constexpr uint32_t PERIOD_MS = 15 * 60000, RETRY_MS = 2 * 60000, MAX_AGE_MS = 2 * 3600000;
constexpr int TIMEOUT_MS = 10000;
constexpr size_t MAX_ANSWER = 2047;  // the real one has about 1100 bytes

enum class Request : uint8_t { None, Running, Good, Failed };

// The task reads `url` and writes `answer` while the request is running, the loop task uses them only when it is not.
std::atomic<Request> request{Request::None};
std::string url;
float answer = 0;
int answerCode = 0, answerRain = -1, answerTomorrow = -1;
float answerHighest = 0;

bool fetch() {
    esp_http_client_config_t config{};
    config.url = url.c_str();
    config.timeout_ms = TIMEOUT_MS;
    config.disable_auto_redirect = true;
    const esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) return false;
    std::string text(MAX_ANSWER, 0);
    int length = -1;
    if (esp_http_client_open(client, 0) == ESP_OK && esp_http_client_fetch_headers(client) >= 0 && esp_http_client_get_status_code(client) == 200)
        length = esp_http_client_read_response(client, &text[0], text.size());
    esp_http_client_cleanup(client);
    if (length <= 0) return false;
    text.resize(length);
    if (!parseTomorrow(text, answerHighest, answerTomorrow)) answerTomorrow = -1;
    return parseWeather(text, answer, answerCode, answerRain);
}

void run(void *) {
    bool good = false;
    try {
        good = fetch();
    } catch (const std::bad_alloc &) {
    }
    request = good ? Request::Good : Request::Failed;
    vTaskDelete(nullptr);
}

}  // namespace

Weather updateWeather(const Settings &settings, bool online, uint32_t now) {
    static std::string wanted, asked;
    static Weather weather{false, 0, 0, "off"};
    static uint32_t askedAt = 0, pause = 0, goodAt = 0;

    const char *place = settings.weather || settings.skyFx || settings.pet || settings.rainWarn ? settings.place : "";
    if (wanted != place) {
        wanted = place;
        weather = {false, 0, 0, wanted.empty() ? "off" : "waiting"};
        pause = 0;
    }
    if (request == Request::Good || request == Request::Failed) {
        const bool good = request == Request::Good;
        request = Request::None;
        if (asked == wanted && !wanted.empty()) {  // otherwise the place has changed in the meantime
            pause = good ? PERIOD_MS : RETRY_MS;
            weather.status = good ? "ok" : "failed";
            if (good) {
                weather.known = true;
                weather.celsius = answer;
                weather.code = answerCode;
                weather.rain = answerRain;
                weather.tomorrow = answerTomorrow;
                weather.tomorrowCelsius = answerHighest;
                goodAt = now;
            }
        }
    }
    if (weather.known && now - goodAt > MAX_AGE_MS) weather.known = false;
    if (wanted.empty() || !online || request != Request::None || now - askedAt < pause) return weather;

    asked = wanted;
    askedAt = now;
    url = weatherUrl(wanted);
    request = Request::Running;
    if (xTaskCreatePinnedToCore(run, "weather", 6144, nullptr, 1, nullptr, 0) != pdPASS) request = Request::Failed;
    return weather;
}
