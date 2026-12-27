// SPDX-License-Identifier: GPL-3.0-only
#include "web.h"

#include <ESPAsyncWebServer.h>
#include <Update.h>
#include <esp_core_dump.h>
#include <esp_flash.h>
#include <esp_system.h>
#include <string.h>
#include <strings.h>

#include <algorithm>
#include <memory>
#include <new>

#include "actions.h"
#include "animation.h"
#include "auth.h"
#include "film_store.h"
#include "free_memory.h"
#include "shared.h"
#include "update_link.h"
#include "web_page.h"  // made by scripts/embed_web.py

namespace {

constexpr size_t MAX_BODY = 4096;
constexpr size_t MIN_FREE = 20 * 1024, MIN_BLOCK = 10 * 1024;  // below that a request is refused, the browser tries again
constexpr size_t MIN_FREE_SMALL = 8 * 1024, MIN_BLOCK_SMALL = 4 * 1024;  // for the progress of an update, which itself needs a lot
constexpr char FIRMWARE_URL[] = "/api/firmware", FILM_URL[] = "/api/film";
constexpr char COOKIE[] = "session=";

using Request = AsyncWebServerRequest;

// ---------------------------------------------------------------- answers

void addHeaders(AsyncWebServerResponse *response) {
    response->addHeader("Cache-Control", "no-store");
    response->addHeader("X-Content-Type-Options", "nosniff");
}

// The text stays in memory until it is sent, without a second copy.
void send(Request *request, int code, const char *type, std::string text, const std::string &cookie = "") {
    auto body = std::make_shared<std::string>(std::move(text));
    auto *response = request->beginResponse(type, body->size(), [body](uint8_t *to, size_t room, size_t index) {
        return body->copy(reinterpret_cast<char *>(to), room, index);
    });
    response->setCode(code);
    addHeaders(response);
    if (!cookie.empty()) response->addHeader("Set-Cookie", cookie.c_str());
    request->send(response);
}

void sendJson(Request *request, Json json, const std::string &cookie = "") { send(request, 200, "application/json", json.take(), cookie); }

void sendError(Request *request, int code, const std::string &error) {
    Json json;
    send(request, code, "application/json", json.add("error", error).str());
}

void sendPage(Request *request) {
    const auto *known = request->getHeader("If-None-Match");
    const bool same = known && known->value() == WEB_PAGE_ETAG;
    auto *response = same ? request->beginResponse(304) : request->beginResponse(200, "text/html; charset=utf-8", WEB_PAGE, sizeof(WEB_PAGE));
    if (!same) response->addHeader("Content-Encoding", "gzip");
    response->addHeader("ETag", WEB_PAGE_ETAG);
    response->addHeader("Cache-Control", "no-cache");
    response->addHeader("Content-Security-Policy", WEB_PAGE_CSP);
    response->addHeader("X-Content-Type-Options", "nosniff");
    response->addHeader("Referrer-Policy", "no-referrer");
    request->send(response);
}

// Creates the list piece by piece, because it is too long for one block of memory.
void sendEffects(Request *request) {
    struct State {
        int next = -1;
        size_t sent = 0;
        std::string piece = "{\"effects\":[";
        bool first = true;
    };
    auto state = std::make_shared<State>();
    auto *response = request->beginChunkedResponse("application/json", [state](uint8_t *to, size_t room, size_t) -> size_t {
        size_t filled = 0;
        try {
            const int count = WledFx::effectCount();
            while (filled < room) {
                if (state->sent == state->piece.size()) {
                    if (++state->next > count) break;
                    state->sent = 0;
                    state->piece.clear();
                    if (state->next == count) {
                        state->piece = "],\"palettes\":";
                        state->piece += WledFx::paletteNames();
                        state->piece += '}';
                    } else if (const char *info = WledFx::info(state->next)) {
                        state->piece = (state->first ? "[" : ",[") + std::to_string(state->next) + "," + jsonString(info) + "]";
                        state->first = false;
                    }
                    continue;
                }
                const size_t copied = state->piece.copy(reinterpret_cast<char *>(to) + filled, room - filled, state->sent);
                state->sent += copied;
                filled += copied;
            }
        } catch (const std::bad_alloc &) {  // the list ends too early, and the page asks again
            return 0;
        }
        return filled;
    });
    addHeaders(response);
    request->send(response);
}

void sendPlates(Request *request) {
    std::string text = "[";
    for (const Plate &plate : plates) {
        std::string grid, words;
        for (int i = 0; i < plate.letterRows; i++) grid += (i ? "," : "") + jsonString(plate.grid[i]);
        for (int i = 0; i < extraWordCount(plate); i++) words += (i ? "," : "") + jsonString(plate.extra[i].name);
        Json json;
        json.add("id", plate.id).add("name", plate.name).raw("grid", "[" + grid + "]").raw("words", "[" + words + "]");
        text += (text.size() > 1 ? "," : "") + json.str();
    }
    send(request, 200, "application/json", text + "]");
}

// Revision (4 bytes, little endian), flags (1 = moving), 3 bytes unused, 256 x RGB
void sendFrame(Request *request) {
    std::string data(8, 0);
    {
        Lock lock(shared.mutex);
        for (int i = 0; i < 4; i++) data[i] = shared.revision >> (8 * i);
        data[4] = shared.report.moving;
        data.append(reinterpret_cast<const char *>(shared.frame), sizeof(shared.frame));
    }
    send(request, 200, "application/octet-stream", std::move(data));
}

// The report of the last crash as the system has stored it. It is only copied: reading it here could crash as well.
// It contains parts of the memory, so it is for the owner of the clock only.
size_t crashReport(size_t &address) {
    size_t size = 0;
    return esp_core_dump_image_get(&address, &size) == ESP_OK ? size : 0;
}

void sendCrashReport(Request *request) {
    size_t address = 0;
    const size_t size = crashReport(address);
    if (!size) return sendError(request, 404, "crash");
    auto *response = request->beginResponse("application/octet-stream", size, [address, size](uint8_t *to, size_t room, size_t index) -> size_t {
        const size_t length = std::min(room, size - index);
        return esp_flash_read(nullptr, to, address + index, length) == ESP_OK ? length : 0;
    });
    addHeaders(response);
    response->addHeader("Content-Disposition", "attachment; filename=\"wordclock-crash.bin\"");
    request->send(response);
}

void addStatus(Json &json, const Report &report, const Settings &settings) {
    size_t crashAddress;
    json.add("version", VERSION).add("time", report.time).add("timeValid", report.timeValid).add("sentence", report.sentence);
    json.add("night", report.night).add("effect", report.effect).add("limit", report.brightnessLimit).add("reminded", report.reminded);
    json.add("timer", report.timer).add("alarm", report.alarm).add("dayStart", report.day.start).add("dayEnd", report.day.end);
    json.raw("temperature", report.temperature).add("weather", report.weather).add("game", report.game).add("score", report.score);
    json.add("waking", report.waking).add("solar", report.energy.solar).add("battery", report.energy.battery).add("car", report.energy.car);
    json.add("mqtt", report.mqtt).add("hasMqttPassword", *settings.mqttPassword != 0);
    json.add("network", report.network).add("wifiResult", report.wifiResult).add("address", report.address);
    json.add("ssid", report.ssid).add("signal", report.signal).add("scanning", report.scanning);
    json.add("hasPassword", *settings.password != 0).add("hasApPassword", *settings.apPassword != 0);
    json.add("uptime", (int)(esp_timer_get_time() / 1000000)).add("memory", (int)freeMemory());
    json.add("memoryLow", (int)lowestMemory()).add("memoryBlock", (int)largestBlock());
    json.add("restartReason", (int)esp_reset_reason()).add("crash", crashReport(crashAddress) > 0);
    std::string films;
    for (int i = 0; i < PICTURES; i++) films += (i ? "," : "[") + std::to_string(filmCount(storedFilm(i)));
    json.raw("films", films + "]").add("filmChanges", filmChanges());
    const UpdateState update = updateState();
    json.add("update", update.status).add("latest", update.latest ? update.latest->version : "").add("newer", update.newer);
}

void sendState(Request *request) {
    std::unique_lock<std::mutex> lock(shared.mutex);
    const auto settings = std::make_unique<Settings>(shared.settings);
    Report report = shared.report;
    report.mqtt = shared.mqtt;
    const uint32_t revision = shared.revision;
    shared.visitedAt = millis();
    lock.unlock();

    static size_t usual = 3000;  // as long as the last one: a text that has to grow needs three times the memory
    Json json;
    json.reserve(usual + 100);
    json.add("revision", (int)revision).open("settings");
    addSettings(json, *settings);
    json.close().open("status");
    addStatus(json, report, *settings);
    json.close().raw("networks", report.networks).add("token", settings->token).add("maxBrightness", MAX_BRIGHTNESS);
    usual = json.size();
    sendJson(request, std::move(json));
}

// ---------------------------------------------------------------- changes

Auth auth;

std::string sessionId(Request *request) {
    const auto *header = request->getHeader("Cookie");
    const std::string cookies = header ? header->value().c_str() : "";
    const size_t at = cookies.find(COOKIE);
    if (at == std::string::npos) return "";
    const size_t start = at + strlen(COOKIE);
    return cookies.substr(start, cookies.find(';', start) - start);
}

std::string sessionCookie(const std::string &id) {
    return std::string(COOKIE) + id + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=" + (id.empty() ? "0" : "34560000");  // 400 days, more is not allowed
}

std::string storedPassword() {
    Lock lock(shared.mutex);
    return shared.settings.password;
}

bool validSession(const std::string &id) {
    if (id.empty()) return false;
    std::string sessions;
    {
        Lock lock(shared.mutex);
        sessions = shared.settings.sessions;
    }
    return hasSession(sessions, hashSession(id));
}

bool checkPassword(Request *request, const std::string &password, const std::string &stored) {
    switch (auth.checkPassword(password, stored)) {
        case Auth::Result::Ok: return true;
        case Auth::Result::TooEarly: sendError(request, 429, "wait"); return false;
        default: sendError(request, 401, "password"); return false;
    }
}

void login(Request *request, const Params &params) {
    const std::string *password = findParam(params, "password");
    const std::string stored = storedPassword();
    if (!stored.empty() && !checkPassword(request, password ? *password : "", stored)) return;
    const std::string id = randomHex(24), session = hashSession(id);
    change([&](Settings &s) { copyText(s.sessions, addSession(s.sessions, session)); });
    sendJson(request, Json(), sessionCookie(id));
}

void setPassword(Request *request, const Params &params) {
    const std::string *old = findParam(params, "old"), *password = findParam(params, "new");
    const std::string stored = storedPassword();
    if (!password || (!password->empty() && password->size() < 8) || password->size() > 64) return sendError(request, 400, "length");
    if (!stored.empty() && !checkPassword(request, old ? *old : "", stored)) return;
    const std::string hash = password->empty() ? "" : hashPassword(*password);
    const std::string id = hash.empty() ? "" : randomHex(24), session = id.empty() ? "" : hashSession(id);
    change([&](Settings &s) {
        copyText(s.password, hash);
        copyText(s.sessions, session);  // all others have to sign in again
        if (!*s.token) copyText(s.token, randomHex(16));
    });
    sendJson(request, Json(), sessionCookie(id));
}

void sendDone(Request *request, bool accepted) {
    if (accepted) sendJson(request, Json());
    else sendError(request, 503, "busy");
}

void handlePost(Request *request, const std::string &url, const Params &params) {
    if (url == "/api/settings") {
        uint32_t revision;
        const std::string wrong = applySettings(params, &revision);
        if (!wrong.empty()) return sendError(request, 400, wrong);
        Json json;
        return sendJson(request, json.add("revision", (int)revision));
    }
    if (url == "/api/show") {
        int seconds;
        if (!parseNumber(value(params, "seconds"), 0, 3600, seconds)) return sendError(request, 400, "seconds");
        return sendDone(request, sendCommand({Command::Show, seconds}));
    }
    static const char *const same[] = {"act", "spell", "letters", "oracle", "signal", "wake/off", "score", "score/reset", "game", "key", "update", "update/check"};  // as under /do/
    if (std::any_of(std::begin(same), std::end(same), [&](const char *name) { return url.compare(5, std::string::npos, name) == 0; })) {
        const std::string wrong = runAction(url.substr(5), params);
        return wrong.empty() ? sendJson(request, Json()) : sendError(request, 400, wrong);
    }
    if (url == "/api/timer") {
        int seconds;
        if (!parseNumber(value(params, "seconds"), 0, MAX_TIMER, seconds)) return sendError(request, 400, "seconds");
        return sendDone(request, sendCommand({Command::Timer, seconds}));
    }
    if (url == "/api/digital") return sendDone(request, sendCommand({Command::Digital}));
    if (url == "/api/temperature") return sendDone(request, sendCommand({Command::Temperature}));
    if (url == "/api/dismiss") {
        int word;
        if (!parseNumber(value(params, "word"), 0, 15, word)) return sendError(request, 400, "word");
        return sendDone(request, sendCommand({Command::Dismiss, word}));
    }
    if (url == "/api/brightness") {
        int limit;
        if (!parseNumber(value(params, "limit"), -1, MAX_BRIGHTNESS, limit)) return sendError(request, 400, "limit");
        return sendDone(request, sendCommand({Command::Brightness, limit}));
    }
    if (url == "/api/text") {
        Command command{Command::Text};
        command.text = value(params, "text");
        if (command.text.size() > 500) return sendError(request, 400, "text");
        {
            Lock lock(shared.mutex);
            command.color = shared.settings.textColor;
            command.value = shared.settings.textBri;
        }
        return sendDone(request, sendCommand(std::move(command)));
    }
    if (url == "/api/time") {
        const long long seconds = atoll(value(params, "time").c_str());
        if (seconds < 1700000000LL || seconds > 4100000000LL) return sendError(request, 400, "time");
        {
            Lock lock(shared.mutex);  // the time server knows better
            if (shared.report.timeValid && !shared.settings.offline) return sendError(request, 409, "time");
        }
        Command command{Command::SetTime};
        command.time = seconds;
        return sendDone(request, sendCommand(std::move(command)));
    }
    if (url == "/api/scan") return sendDone(request, sendCommand({Command::Scan}));
    if (url == "/api/wifi") {
        Command command{Command::Connect};
        command.text = value(params, "ssid");
        command.secret = value(params, "password");
        const size_t length = command.secret.size();
        if (command.text.empty() || command.text.size() > 32) return sendError(request, 400, "ssid");
        if (length && (length < 8 || length > 63)) return sendError(request, 400, "password");
        return sendDone(request, sendCommand(std::move(command)));
    }
    if (url == "/api/offline") {
        bool on;
        if (!parseBool(value(params, "on"), on)) return sendError(request, 400, "on");
        Command command{Command::Offline, on};
        command.secret = value(params, "password");
        const size_t length = command.secret.size();
        if (length && (length < 8 || length > 63)) return sendError(request, 400, "password");
        return sendDone(request, sendCommand(std::move(command)));
    }
    if (url == "/api/token") {
        const std::string token = randomHex(16);
        change([&](Settings &s) { copyText(s.token, token); });
        Json json;
        return sendJson(request, json.add("token", token));
    }
    if (url == "/api/password") return setPassword(request, params);
    if (url == "/api/restart") return sendDone(request, sendCommand({Command::Restart}));
    if (url == "/api/reset") return sendDone(request, sendCommand({Command::FactoryReset}));
    sendError(request, 404, "url");
}

// ---------------------------------------------------------------- Smart-Home

void sendText(Request *request, const std::string &error) { send(request, error.empty() ? 200 : 400, "text/plain; charset=utf-8", error.empty() ? "OK" : error); }

void handleSmartHome(Request *request, const std::string &action, const Params &params) {
    if (action == "status") {
        std::unique_lock<std::mutex> lock(shared.mutex);
        const auto settings = std::make_unique<Settings>(shared.settings);
        Report report = shared.report;
        report.mqtt = shared.mqtt;
        lock.unlock();
        Json json;
        addStatus(json, report, *settings);
        json.add("on", settings->on).add("words", colorText(settings->wordDay)).add("background", colorText(settings->backDay));
        json.add("animation", settings->fx).add("effectName", effectName(report.effect));
        return sendJson(request, std::move(json));
    }
    const std::string error = runAction(action, params);
    if (error == UNKNOWN_ACTION) return send(request, 404, "text/plain", error);
    sendText(request, error);
}

bool smartHomeAllowed(Request *request, const Params &params) {
    std::string stored, token;
    {
        Lock lock(shared.mutex);
        stored = shared.settings.password;
        token = shared.settings.token;
    }
    if (stored.empty()) return true;
    const std::string *given = findParam(params, "token");
    if (given && !token.empty() && sameSecret(*given, token)) return true;

    const auto *header = request->getHeader("Authorization");
    const std::string authorization = header ? header->value().c_str() : "";
    if (!strncasecmp(authorization.c_str(), "Basic ", 6)) {
        const std::string login = decodeBase64(authorization.substr(6));
        const size_t colon = login.find(':');  // any user name
        if (colon != std::string::npos) return checkPassword(request, login.substr(colon + 1), stored);
    }
    auto *response = request->beginResponse(401, "text/plain", "token or password needed");
    response->addHeader("WWW-Authenticate", "Basic realm=\"WordClock\", charset=\"UTF-8\"");
    request->send(response);
    return false;
}

// ---------------------------------------------------------------- firmware upload

struct {
    Request *request = nullptr;  // the running upload
    std::string error;
} upload;

void endUpload() {
    if (!upload.request) return;
    if (Update.isRunning()) Update.abort();  // the running firmware stays
    upload.request = nullptr;
    reportUpload(-1);
}

void receiveFirmware(Request *request, uint8_t *data, size_t length, size_t index, size_t total) {
    if (!index) {
        const std::string stored = storedPassword();
        if (stored.empty() || !validSession(sessionId(request)) || !request->hasHeader("X-WordClock") || !claimUpload()) return request->abort();
        upload.request = request;
        upload.error.clear();
        request->onDisconnect([request]() {
            if (upload.request == request) endUpload();
        });
        if (!Update.begin(total, U_FLASH)) upload.error = Update.errorString();
    }
    if (upload.request != request || !upload.error.empty()) return;
    if (index + length > total || Update.write(data, length) != length) {
        upload.error = Update.hasError() ? Update.errorString() : "size";
        return;
    }
    reportUpload(uint64_t(index + length) * 100 / total);
}

void finishFirmware(Request *request) {
    if (upload.request != request) return sendError(request, 400, "file");
    // end() checks the whole image before the other partition becomes the active one.
    if (upload.error.empty() && !Update.end()) upload.error = Update.errorString();
    const std::string error = upload.error;
    if (!error.empty()) {
        endUpload();
        return sendError(request, 400, error);
    }
    upload.request = nullptr;
    sendJson(request, Json());
    sendCommand({Command::Restart});
}

// ---------------------------------------------------------------- films

bool signedIn(Request *request) { return storedPassword().empty() || validSession(sessionId(request)); }

// The number in the address: /api/film?number=1. Returns -1 if it is wrong.
int filmNumber(Request *request) {
    int number;
    return request->hasParam("number") && parseNumber(request->getParam("number")->value().c_str(), 1, PICTURES, number) ? number - 1 : -1;
}

void sendFilm(Request *request) {
    const int number = filmNumber(request);
    if (number < 0) return sendError(request, 400, "number");
    const uint8_t *film = storedFilm(number);
    const int count = filmCount(film);
    if (!count) return sendError(request, 404, "empty");
    const size_t size = filmSize(count);
    auto *response = request->beginResponse("application/octet-stream", size, [film, size](uint8_t *to, size_t room, size_t index) -> size_t {
        const size_t length = std::min(room, size - index);
        memcpy(to, film + index, length);
        return length;
    });
    addHeaders(response);
    request->send(response);
}

struct {
    Request *request = nullptr;  // the running upload
    FilmWriter writer;
    bool good = false;
} filmUpload;

void receiveFilm(Request *request, uint8_t *data, size_t length, size_t index, size_t total) {
    if (!index) {
        const int number = filmNumber(request);
        if (number < 0 || !signedIn(request) || !request->hasHeader("X-WordClock") || filmUpload.request) return request->abort();
        filmUpload.request = request;
        request->onDisconnect([request]() {
            if (filmUpload.request == request) filmUpload.request = nullptr;
        });
        filmUpload.good = filmUpload.writer.begin(number, total);
    }
    if (filmUpload.request == request) filmUpload.good = filmUpload.good && filmUpload.writer.write(data, length);
}

void finishFilm(Request *request) {
    bool good;
    if (filmUpload.request == request) {
        filmUpload.request = nullptr;
        good = filmUpload.good && filmUpload.writer.finish();
    } else {  // without a body: remove it
        const int number = filmNumber(request);
        good = number >= 0 && eraseFilm(number);
    }
    {
        Lock lock(shared.mutex);
        shared.changed();
    }
    Json json;
    if (good) sendJson(request, json.add("changes", filmChanges()));
    else sendError(request, 400, "film");
}

void sendUpdate(Request *request) {
    const UpdateState update = updateState();
    int percent;
    {
        Lock lock(shared.mutex);
        percent = shared.uploadPercent;
    }
    Json json;
    json.add("status", update.status).add("newer", update.newer).add("percent", percent);
    if (update.latest) json.add("version", update.latest->version).add("notes", update.latest->notes);
    sendJson(request, std::move(json));
}

// ---------------------------------------------------------------- the only handler

// Forms and multipart bodies are thrown away by the library, because isRequestHandlerTrivial() stays true.
// All other bodies arrive in handleBody() before the request is complete.
class Handler : public AsyncWebHandler {
public:
    bool canHandle(Request *) const override { return true; }

    void handleBody(Request *request, uint8_t *data, size_t length, size_t index, size_t total) override {
        if (!hostOk(request)) return request->abort();
        if (request->url() == FIRMWARE_URL) return receiveFirmware(request, data, length, index, total);
        if (request->url() == FILM_URL) return receiveFilm(request, data, length, index, total);
        if (total > MAX_BODY || index + length > total) return request->abort();
        if (!request->_tempObject) request->_tempObject = calloc(1, total + 1);  // freed by the library
        if (!request->_tempObject) return request->abort();
        memcpy(static_cast<char *>(request->_tempObject) + index, data, length);
    }

    void handleRequest(Request *request) override {
        const bool upload = request->url() == FIRMWARE_URL, small = request->url() == "/api/update";
        if (!upload && (freeMemory() < (small ? MIN_FREE_SMALL : MIN_FREE) || largestBlock() < (small ? MIN_BLOCK_SMALL : MIN_BLOCK))) return request->abort();
        try {
            answer(request);
        } catch (const std::bad_alloc &) {
            request->abort();
        }
    }

private:
    static void answer(Request *request) {
        const std::string url = request->url().c_str();
        if (!hostOk(request)) return refuseHost(request);

        const bool get = request->method() == HTTP_GET, post = request->method() == HTTP_POST;
        if (get && url == "/") return sendPage(request);
        if (get && url.compare(0, 4, "/do/") == 0) {
            const Params params = addressParams(request);
            if (smartHomeAllowed(request, params)) handleSmartHome(request, url.substr(4), params);
            return;
        }
        if ((!get && !post) || url.compare(0, 5, "/api/")) return send(request, 404, "text/plain", "not found");
        // A foreign page cannot send this header without our permission, which it never gets.
        if (post && !request->hasHeader("X-WordClock")) return sendError(request, 403, "header");

        const char *body = static_cast<const char *>(request->_tempObject);
        // The keys of a game stand in the address: a body comes in a second packet, and that costs a quarter of a second.
        const Params params = url == "/api/key" ? addressParams(request) : parseForm(post && body ? body : "");
        if (post && url == "/api/login") return login(request, params);
        const std::string session = sessionId(request);
        if (!signedIn(request)) return sendError(request, 401, "login");

        if (post && url == "/api/logout") {
            const std::string ended = hashSession(session);
            change([&](Settings &s) { copyText(s.sessions, removeSession(s.sessions, ended)); });
            return sendJson(request, Json(), sessionCookie(""));
        }
        if (post && url == FIRMWARE_URL) return finishFirmware(request);
        if (post && url == FILM_URL) return finishFilm(request);
        if (post) return handlePost(request, url, params);
        if (url == "/api/state") return sendState(request);
        if (url == "/api/frame") return sendFrame(request);
        if (url == FILM_URL) return sendFilm(request);
        if (url == "/api/update") return sendUpdate(request);
        if (url == "/api/crash") return sendCrashReport(request);
        if (url == "/api/plates") return sendPlates(request);
        if (url == "/api/effects") return sendEffects(request);
        sendError(request, 404, "url");
    }

    static Params addressParams(Request *request) {
        Params params;
        for (size_t i = 0; i < request->params(); i++)
            params.emplace_back(request->getParam(i)->name().c_str(), request->getParam(i)->value().c_str());
        return params;
    }

    static bool hostOk(Request *request) { return hostAllowed(request->host().c_str(), HOSTNAME); }

    // Phones look for the setup page of a WiFi by opening any address: send them to ours.
    static void refuseHost(Request *request) {
        bool accessPoint;
        {
            Lock lock(shared.mutex);
            accessPoint = shared.report.accessPoint;
        }
        if (accessPoint) request->redirect("http://192.168.4.1/");
        else send(request, 403, "text/plain", "unknown host name");
    }
};

AsyncWebServer server(80);

}  // namespace

void startWebServer() {
    server.addHandler(new Handler());
    server.begin();
}
