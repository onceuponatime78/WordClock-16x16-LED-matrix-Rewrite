// SPDX-License-Identifier: GPL-3.0-only
#include "web.h"

#include <ESPAsyncWebServer.h>
#include <Update.h>
#include <string.h>
#include <strings.h>

#include <algorithm>
#include <memory>

#include "animation.h"
#include "auth.h"
#include "shared.h"
#include "web_page.h"  // made by scripts/embed_web.py

namespace {

constexpr size_t MAX_BODY = 2048;
constexpr char FIRMWARE_URL[] = "/api/firmware";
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

void sendJson(Request *request, const Json &json, const std::string &cookie = "") { send(request, 200, "application/json", json.str(), cookie); }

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
    auto *response = request->beginChunkedResponse("application/json", [state](uint8_t *to, size_t room, size_t) {
        size_t filled = 0;
        const int count = WledFx::effectCount();
        while (filled < room) {
            if (state->sent == state->piece.size()) {
                if (++state->next > count) break;
                state->sent = 0;
                state->piece.clear();
                if (state->next == count) {
                    state->piece = std::string("],\"palettes\":") + WledFx::paletteNames() + "}";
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

Json statusJson(const Report &report, const Settings &settings) {
    Json json;
    json.add("version", VERSION).add("time", report.time).add("timeValid", report.timeValid).add("sentence", report.sentence);
    json.add("night", report.night).add("effect", report.effect).add("limit", report.brightnessLimit);
    json.add("network", report.network).add("wifiResult", report.wifiResult).add("address", report.address);
    json.add("ssid", report.ssid).add("signal", report.signal).add("scanning", report.scanning);
    json.add("hasPassword", *settings.password != 0).add("hasApPassword", *settings.apPassword != 0);
    json.add("uptime", (int)(esp_timer_get_time() / 1000000)).add("memory", (int)ESP.getFreeHeap());
    return json;
}

void sendState(Request *request) {
    std::unique_lock<std::mutex> lock(shared.mutex);
    const auto settings = std::make_unique<Settings>(shared.settings);
    Report report = shared.report;
    const uint32_t revision = shared.revision;
    lock.unlock();

    Json values, json;
    addSettings(values, *settings);
    json.add("revision", (int)revision).raw("settings", values.str()).raw("status", statusJson(report, *settings).str());
    json.raw("networks", report.networks).add("token", settings->token).add("maxBrightness", MAX_BRIGHTNESS);
    sendJson(request, json);
}

// ---------------------------------------------------------------- changes

template <typename Change>
uint32_t change(Change apply) {
    Lock lock(shared.mutex);
    apply(shared.settings);
    shared.changed();
    return shared.revision;
}

// Returns the name of the wrong value or an empty text.
std::string applySettings(const Params &params, uint32_t *revision = nullptr) {
    Lock lock(shared.mutex);
    const auto settings = std::make_unique<Settings>(shared.settings);
    std::string wrong;
    if (!changeSettings(*settings, params, wrong)) return wrong.empty() ? "?" : wrong;
    if (!WledFx::info(settings->fxId)) return "fxId";
    if (settings->fxPalette >= WledFx::paletteCount()) return "fxPalette";
    if (findParam(params, "fxId")) loadEffectDefaults(*settings, params);
    shared.settings = *settings;
    shared.changed();
    if (revision) *revision = shared.revision;
    return "";
}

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
    return std::string(COOKIE) + id + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=" + (id.empty() ? "0" : "2592000");
}

std::string storedPassword() {
    Lock lock(shared.mutex);
    return shared.settings.password;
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
    sendJson(request, Json(), sessionCookie(auth.newSession()));
}

void setPassword(Request *request, const Params &params) {
    const std::string *old = findParam(params, "old"), *password = findParam(params, "new");
    const std::string stored = storedPassword();
    if (!password || (!password->empty() && password->size() < 8) || password->size() > 64) return sendError(request, 400, "length");
    if (!stored.empty() && !checkPassword(request, old ? *old : "", stored)) return;
    const std::string hash = password->empty() ? "" : hashPassword(*password);
    change([&](Settings &s) {
        copyText(s.password, hash);
        if (!*s.token) copyText(s.token, randomHex(16));
    });
    auth.endAll();
    sendJson(request, Json(), sessionCookie(hash.empty() ? "" : auth.newSession()));
}

std::string value(const Params &params, const char *name) {
    const std::string *text = findParam(params, name);
    return text ? *text : "";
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
    if (url == "/api/digital") return sendDone(request, sendCommand({Command::Digital}));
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

int percentToBrightness(int percent) { return (percent * MAX_BRIGHTNESS + 50) / 100; }

std::string switchWord(const Params &params) {
    bool on = true;
    if (findParam(params, "on") && !parseBool(value(params, "on"), on)) return "wrong value: on";
    uint32_t color = 0;
    const bool newColor = findParam(params, "color");
    if (newColor && !parseColor(value(params, "color"), color)) return "wrong value: color";
    const std::string name = value(params, "name");
    std::string error = "unknown word";
    change([&](Settings &s) {
        const Plate &plate = plates[s.plate];
        for (int i = 0; i < extraWordCount(plate); i++) {
            if (strcasecmp(plate.extra[i].name, name.c_str()) && name != std::to_string(i + 1)) continue;
            s.words = on ? s.words | 1 << i : s.words & ~(1 << i);
            if (newColor) s.wordColor[i] = color;
            error.clear();
        }
    });
    return error;
}

std::string scrollText(const Params &params) {
    Command command{Command::Text};
    command.text = value(params, "text");
    if (command.text.empty() || command.text.size() > 500) return "wrong value: text";
    {
        Lock lock(shared.mutex);
        command.color = shared.settings.textColor;
        command.value = shared.settings.textBri;
        if (!shared.settings.on) return "display is off";
    }
    if (findParam(params, "color") && !parseColor(value(params, "color"), command.color)) return "wrong value: color";
    if (findParam(params, "brightness")) {
        int percent;
        if (!parseNumber(value(params, "brightness"), 0, 100, percent)) return "wrong value: brightness";
        command.value = percentToBrightness(percent);
    }
    return sendCommand(std::move(command)) ? "" : "busy";
}

std::string startEffect(const Params &params) {
    const std::string name = value(params, "name");
    int id;
    if (!parseNumber(name, 0, 255, id)) id = effectByName(name);
    const std::string wrong = applySettings({{"fxId", std::to_string(id)}, {"fx", "1"}});
    return wrong.empty() ? "" : "unknown effect";
}

std::string setColors(const Params &params) {
    Params settings;
    if (const std::string *words = findParam(params, "words")) settings = {{"wordDay", *words}, {"wordNight", *words}};
    if (const std::string *back = findParam(params, "background")) {
        settings.emplace_back("backDay", *back);
        settings.emplace_back("backNight", *back);
    }
    return settings.empty() || !applySettings(settings).empty() ? "wrong value: words or background" : "";
}

std::string setBrightness(const Params &params) {
    int percent;
    if (!parseNumber(value(params, "value"), 0, 100, percent)) return "wrong value: value";
    return sendCommand({Command::Brightness, percentToBrightness(percent)}) ? "" : "busy";
}

std::string startShow(const Params &params) {
    int seconds;
    {
        Lock lock(shared.mutex);
        seconds = shared.settings.fxShow;
        if (!shared.settings.on) return "display is off";
    }
    if (findParam(params, "seconds") && !parseNumber(value(params, "seconds"), 0, 3600, seconds)) return "wrong value: seconds";
    return sendCommand({Command::Show, seconds}) ? "" : "busy";
}

void handleSmartHome(Request *request, const std::string &action, const Params &params) {
    if (action == "status") {
        std::unique_lock<std::mutex> lock(shared.mutex);
        const auto settings = std::make_unique<Settings>(shared.settings);
        const Report report = shared.report;
        lock.unlock();
        Json json = statusJson(report, *settings);
        json.add("on", settings->on).add("words", colorText(settings->wordDay)).add("background", colorText(settings->backDay));
        json.add("animation", settings->fx).add("effectName", effectName(report.effect));
        return sendJson(request, json);
    }
    if (action == "on" || action == "off") return sendText(request, applySettings({{"on", action}}));
    if (action == "brightness") return sendText(request, setBrightness(params));
    if (action == "brightness/auto") return sendText(request, sendCommand({Command::Brightness, -1}) ? "" : "busy");
    if (action == "color") return sendText(request, setColors(params));
    if (action == "word") return sendText(request, switchWord(params));
    if (action == "text") return sendText(request, scrollText(params));
    if (action == "effect") return sendText(request, startEffect(params));
    if (action == "effect/off") return sendText(request, applySettings({{"fx", "off"}}));
    if (action == "show") return sendText(request, startShow(params));
    if (action == "time") return sendText(request, sendCommand({Command::Digital}) ? "" : "busy");
    send(request, 404, "text/plain", "unknown command");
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
    int percent = -1;
} upload;

void reportUpload(int percent) {
    if (percent == upload.percent) return;
    upload.percent = percent;
    Lock lock(shared.mutex);
    shared.uploadPercent = percent;
}

void endUpload() {
    if (!upload.request) return;
    if (Update.isRunning()) Update.abort();  // the running firmware stays
    upload.request = nullptr;
    reportUpload(-1);
}

void receiveFirmware(Request *request, uint8_t *data, size_t length, size_t index, size_t total) {
    if (!index) {
        const std::string stored = storedPassword();
        if (stored.empty() || !auth.validSession(sessionId(request)) || !request->hasHeader("X-WordClock") || upload.request) return request->abort();
        upload.request = request;
        upload.error.clear();
        request->onDisconnect([request]() {
            if (upload.request == request) endUpload();
        });
        reportUpload(0);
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

// ---------------------------------------------------------------- the only handler

// Forms and multipart bodies are thrown away by the library, because isRequestHandlerTrivial() stays true.
// All other bodies arrive in handleBody() before the request is complete.
class Handler : public AsyncWebHandler {
public:
    bool canHandle(Request *) const override { return true; }

    void handleBody(Request *request, uint8_t *data, size_t length, size_t index, size_t total) override {
        if (!hostOk(request)) return request->abort();
        if (request->url() == FIRMWARE_URL) return receiveFirmware(request, data, length, index, total);
        if (total > MAX_BODY || index + length > total) return request->abort();
        if (!request->_tempObject) request->_tempObject = calloc(1, total + 1);  // freed by the library
        if (!request->_tempObject) return request->abort();
        memcpy(static_cast<char *>(request->_tempObject) + index, data, length);
    }

    void handleRequest(Request *request) override {
        const std::string url = request->url().c_str();
        if (!hostOk(request)) return refuseHost(request);

        const bool get = request->method() == HTTP_GET, post = request->method() == HTTP_POST;
        if (get && url == "/") return sendPage(request);
        if (get && url.compare(0, 4, "/do/") == 0) {
            Params params;
            for (size_t i = 0; i < request->params(); i++)
                params.emplace_back(request->getParam(i)->name().c_str(), request->getParam(i)->value().c_str());
            if (smartHomeAllowed(request, params)) handleSmartHome(request, url.substr(4), params);
            return;
        }
        if ((!get && !post) || url.compare(0, 5, "/api/")) return send(request, 404, "text/plain", "not found");
        // A foreign page cannot send this header without our permission, which it never gets.
        if (post && !request->hasHeader("X-WordClock")) return sendError(request, 403, "header");

        const char *body = static_cast<const char *>(request->_tempObject);
        const Params params = parseForm(post && body ? body : "");
        if (post && url == "/api/login") return login(request, params);
        const std::string session = sessionId(request);
        if (!storedPassword().empty() && !auth.validSession(session)) return sendError(request, 401, "login");

        if (post && url == "/api/logout") {
            auth.endSession(session);
            return sendJson(request, Json(), sessionCookie(""));
        }
        if (post && url == FIRMWARE_URL) return finishFirmware(request);
        if (post) return handlePost(request, url, params);
        if (url == "/api/state") return sendState(request);
        if (url == "/api/frame") return sendFrame(request);
        if (url == "/api/plates") return sendPlates(request);
        if (url == "/api/effects") return sendEffects(request);
        sendError(request, 404, "url");
    }

private:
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
