// SPDX-License-Identifier: GPL-3.0-only
// WordClock 16x16. The loop task owns the LEDs, the WiFi, the time and the flash.
#include <Arduino.h>
#include <esp_core_dump.h>
#include <esp_ota_ops.h>
#include <esp_random.h>
#include <esp_sntp.h>
#include <sys/time.h>
#include <time.h>

#include <algorithm>
#include <memory>
#include <new>

#include "animation.h"
#include "film_store.h"
#include "leds.h"
#include "actions.h"
#include "mqtt_link.h"
#include "wifi_link.h"
#include "renderer.h"
#include "schedule.h"
#include "scores.h"
#include "shared.h"
#include "store.h"
#include "update_link.h"
#include "weather_link.h"
#include "web.h"

constexpr int BUTTON_PIN = 0;
constexpr uint32_t FRAME_MS = 23, REPORT_MS = 500, BUTTON_MS = 10000, RESTART_DELAY_MS = 1000, PROBATION_MS = 30000;
constexpr time_t VALID_TIME = 1700000000;  // the clock starts in 1970

SET_LOOP_TASK_STACK_SIZE(16 * 1024);  // some effects need it

Shared shared;

static Renderer renderer;
static Animation animation;
static WifiLink network;
static Store store;
static Weather weather{false, 0, 0, "off"};
static Energy energy;
static uint32_t energyAt[3];  // when the values came
static const Settings &settings = renderer.currentSettings();  // the copy of shared.settings for this task
static uint32_t knownRevision = 0, restartAt = 0;
static bool erased = false;  // by the factory reset: nothing may be saved any more

// Keeps the new firmware on probation: see confirmFirmware()
extern "C" bool verifyRollbackLater() { return true; }

// Up to version 1.8 the pictures were settings. The old ones stay until it is certain that this version does, too.
static std::string oldPicture(int number) { return "picture" + std::to_string(number + 1); }
static void takeOldPictures() {
    for (int i = 0; i < PICTURES; i++) {
        if (filmCount(storedFilm(i))) continue;
        const std::string film = filmOfPaints(store.old(oldPicture(i).c_str()));
        FilmWriter writer;
        if (!film.empty() && writer.begin(i, film.size()) && writer.write(reinterpret_cast<const uint8_t *>(film.data()), film.size())) writer.finish();
    }
}

// The clock has to draw and to be reachable for a while. If it restarts earlier, the old firmware returns.
static void confirmFirmware(uint32_t now) {
    static bool confirmed = false;
    if (confirmed || now < PROBATION_MS || !(network.online() || network.accessPoint())) return;
    confirmed = true;
    esp_ota_img_states_t state;
    const bool isNew = esp_ota_get_state_partition(esp_ota_get_running_partition(), &state) == ESP_OK && state == ESP_OTA_IMG_PENDING_VERIFY;
    esp_ota_mark_app_valid_cancel_rollback();
    if (isNew) esp_core_dump_image_erase();  // a crash of the old firmware does not matter any more
    for (int i = 0; i < PICTURES; i++) store.forgetOld(oldPicture(i).c_str());
}

static void applyTime() {
    static std::string server, zone;
    static bool offline = true;  // no time server until this has been called
    if (zone != settings.tz) {
        zone = settings.tz;
        setenv("TZ", zone.c_str(), 1);
        tzset();
    }
    if (offline == settings.offline && server == settings.ntp) return;
    esp_sntp_stop();  // it uses the text in `server`
    offline = settings.offline;
    server = settings.ntp;
    if (!offline) configTzTime(zone.c_str(), server.c_str());
}

static void applySettings(const Settings &changed, uint32_t now) {
    renderer.configure(changed);
    moveLeds(changed.ledPin);
    animation.configure(settings, now);
    applyTime();
    if (settings.mqtt) startMqtt();
}

static void restart() {
    if (!erased) store.save(settings);
    ESP.restart();
}

static void execute(const Command &command, uint32_t now) {
    switch (command.type) {
        case Command::Text: renderer.showText(command.text, command.color, command.value); break;
        case Command::Show: renderer.showAnimation(command.value); break;
        case Command::Digital: renderer.showDigital(); break;
        case Command::Temperature: renderer.showTemperature(); break;
        case Command::Act: renderer.startAct(Act(command.value)); break;
        case Command::Spell: renderer.spell(command.text); break;
        case Command::Signal: renderer.showSignal({command.value, int(command.time), command.text, command.color}); break;
        case Command::Letters: renderer.showLetters(command.text); break;
        case Command::Oracle: renderer.askOracle(); break;
        case Command::Energy:
            (command.value == 0 ? energy.solar : command.value == 1 ? energy.battery : energy.car) = command.time;
            energyAt[command.value] = now;
            break;
        case Command::StopWaking: renderer.stopWaking(); break;
        case Command::Game: renderer.startGame(Game::Kind(command.value)); break;
        case Command::Key: renderer.pressKey(Game::Key(command.value), command.time); break;
        case Command::Timer: renderer.startTimer(command.value); break;
        case Command::Dismiss: renderer.dismissReminder(command.value); break;
        case Command::Brightness: renderer.limitBrightness(command.value); break;
        case Command::SetTime: {
            const timeval time{time_t(command.time), 0};
            settimeofday(&time, nullptr);
            break;
        }
        case Command::Scan: network.scan(); break;
        case Command::Connect: network.connect(command.text, command.secret, now); break;
        case Command::Offline: {
            Lock lock(shared.mutex);
            shared.settings.offline = command.value;
            copyText(shared.settings.apPassword, command.secret);
            shared.changed();
            break;
        }
        case Command::Restart: restartAt = now + RESTART_DELAY_MS; break;
        case Command::FactoryReset:
            store.erase();
            eraseFilms();
            erased = true;
            restartAt = now + RESTART_DELAY_MS;  // the web page gets its answer first
            break;
    }
}

static void takeOver(uint32_t now) {
    std::deque<Command> commands;
    std::unique_ptr<Settings> changed;
    {
        Lock lock(shared.mutex);
        if (shared.revision != knownRevision) changed = std::make_unique<Settings>(shared.settings);  // first, because it may fail
        commands.swap(shared.commands);
        knownRevision = shared.revision;
    }
    if (changed) {
        applySettings(*changed, now);
        store.changed(now);
    }
    for (const Command &command : commands) execute(command, now);
}

// The BOOT button, held for ten seconds, removes a forgotten password. Returns the percentage or -1.
static int watchButton(uint32_t now) {
    static uint32_t since = 0;
    static bool done = false;
    if (digitalRead(BUTTON_PIN) == HIGH) {
        since = now;
        done = false;
        return -1;
    }
    const uint32_t held = now - since;
    if (held >= BUTTON_MS && !done) {
        done = true;
        Lock lock(shared.mutex);
        shared.settings.password[0] = 0;
        shared.settings.token[0] = 0;
        shared.settings.sessions[0] = 0;
        shared.changed();
    }
    return held < 1000 ? -1 : min<uint32_t>(held * 100 / BUTTON_MS, 100);
}

static void showProgress(uint32_t now) {
    const int button = watchButton(now);
    int upload;
    {
        Lock lock(shared.mutex);
        upload = shared.uploadPercent;
    }
    if (button >= 0) renderer.setProgress(button, button < 100 ? 0xff8c1a : 0x33d17a);
    else renderer.setProgress(upload, 0x4d9dff);
}

static Moment currentMoment(uint32_t now) {
    const time_t seconds = time(nullptr);
    tm local, utc;
    localtime_r(&seconds, &local);
    gmtime_r(&seconds, &utc);
    auto day = [](const tm &t) { return dayNumber(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday); };
    const int offset = (day(local) - day(utc)) * 1440 + (local.tm_hour - utc.tm_hour) * 60 + local.tm_min - utc.tm_min;
    return {now, seconds > VALID_TIME, local.tm_hour, local.tm_min, local.tm_sec, esp_random(), day(local), offset};
}

static void draw(const Moment &moment) {
    if (moment.timeValid || network.online()) renderer.setStatus(Renderer::Status::Connecting);
    else renderer.setStatus(network.accessPoint() ? Renderer::Status::Setup : Renderer::Status::Connecting);

    const uint32_t *frame = nullptr;
    if (renderer.update(moment) && !shared.memoryNeeded) frame = animation.render(moment.now, moment.random);
    else animation.release();
    if (!renderer.compose(frame)) return;

    const Rgb *pixels = renderer.frame();
    for (int row = 0; row < SIZE; row++) {
        for (int column = 0; column < SIZE; column++) {
            const Rgb &pixel = pixels[row * SIZE + column];
            setLed(ledIndex(row, column), pixel.r, pixel.g, pixel.b);
        }
    }
    showLeds();
    Lock lock(shared.mutex);
    memcpy(shared.frame, pixels, sizeof(shared.frame));
}

static void report(const Moment &moment) {
    Report report;
    network.report(report);
    report.timeValid = moment.timeValid;
    if (moment.timeValid) {
        char text[6];
        snprintf(text, sizeof(text), "%02u:%02u", moment.hour % 100u, moment.minute % 100u);
        report.time = text;
    }
    report.sentence = renderer.sentence();
    report.night = renderer.isNight();
    report.brightnessLimit = renderer.brightnessLimit();
    report.effect = animation.effect();
    report.sky = skyName(renderer.skyBehind());
    report.reminded = renderer.remindedWords();
    report.moving = renderer.moving();
    report.timer = renderer.timerLeft();
    report.timerEnd = renderer.timerEndsAt();
    report.alarm = renderer.alarm();
    report.day = renderer.day();
    report.weather = weather.status;
    report.waking = renderer.wakes();
    report.energy = energy;
    report.game = renderer.currentGame().name();
    report.score = renderer.currentGame().score();
    if (weather.known) {
        char text[12];
        snprintf(text, sizeof(text), "%.1f", weather.celsius);
        report.temperature = text;
    }

    Lock lock(shared.mutex);
    const Report &old = shared.report;
    const bool news = strcmp(old.network, report.network) || strcmp(old.wifiResult, report.wifiResult) || old.address != report.address ||
                      old.scanning != report.scanning || old.networks != report.networks || old.timeValid != report.timeValid ||
                      old.time != report.time || old.sentence != report.sentence || old.night != report.night ||
                      old.brightnessLimit != report.brightnessLimit || old.effect != report.effect || strcmp(old.sky, report.sky) ||
                      old.reminded != report.reminded || old.timerEnd != report.timerEnd || old.alarm != report.alarm ||
                      old.day.start != report.day.start || old.day.end != report.day.end ||
                      old.waking != report.waking || old.energy.solar != report.energy.solar || old.energy.battery != report.energy.battery ||
                      old.energy.car != report.energy.car || old.temperature != report.temperature || strcmp(old.weather, report.weather) ||
                      strcmp(old.game, report.game) || old.score != report.score;
    // Settings stay as they are, so this task does not have to take them over again.
    if (news && knownRevision == shared.revision) knownRevision++;
    if (news) shared.changed();
    shared.report = std::move(report);
}

// Values that nobody renews are forgotten after an hour.
static void updateEnergy(uint32_t now) {
    int *const values[] = {&energy.solar, &energy.battery, &energy.car};
    for (int i = 0; i < 3; i++)
        if (now - energyAt[i] > 3600000) *values[i] = -1;
    renderer.setEnergy(energy);
}

static void followSchedule(const Moment &moment) {
    static std::vector<Plan> plans;
    static std::string known;
    static uint32_t last = 0;
    if (!moment.timeValid) return;
    const uint32_t minute = moment.day * 1440u + moment.hour * 60 + moment.minute;
    const bool start = !last;
    if (start) last = settings.scheduleDone;
    const bool changed = known != settings.schedule;
    if (changed) parseSchedule(known = settings.schedule, plans);
    // A new schedule begins now, and so does one whose clock was set back. An hour back is the end of summer time.
    const bool anew = (changed && !start) || !last || last > minute + 90;
    if (!anew && minute <= last) return;
    Params changes = anew ? Params() : dueChanges(plans, last, minute);
    last = minute;
    if (plans.empty() || (!anew && changes.empty())) return;
    // The effect keeps its own controls if it is the one that runs already.
    const std::string *effect = findParam(changes, "fxId");
    if (effect && *effect == std::to_string(settings.fxId)) changes.erase(std::find_if(changes.begin(), changes.end(), [](const auto &entry) { return entry.first == "fxId"; }));
    if (!changes.empty()) applySettings(changes);
    change([minute](Settings &s) { s.scheduleDone = minute; });
}

static void keepScore() {
    std::string game;
    int points;
    if (!renderer.takeScore(game, points)) return;
    int place;
    {
        Lock lock(shared.mutex);
        std::string scores = shared.settings.scores;
        place = addScore(scores, game, points);
        if (place < 0 || !copyText(shared.settings.scores, scores)) return;
        shared.changed();
    }
    if (place == 0) renderer.showText("HIGH SCORE " + std::to_string(points), 0xffd400, settings.wordDayBri);
}

// Nobody has opened the page for three days. Stays true until somebody does, even when the milliseconds overflow.
static bool isBored(uint32_t now) {
    static uint32_t visit = 0;
    static bool bored = false;
    uint32_t last;
    {
        Lock lock(shared.mutex);
        last = shared.visitedAt;
    }
    if (last != visit) bored = false;
    else if (now - last > 3 * 24 * 3600000u && int32_t(now - last) > 0) bored = true;
    visit = last;
    return bored;
}

static void showAddressOnce() {
    static bool shown = false;
    if (shown || !network.online()) return;
    shown = true;
    if (settings.showIp) renderer.showText(network.address(), settings.textColor, settings.textBri);
}

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    shared.settings = store.load();
    beginLeds(shared.settings.ledPin);

    renderer.setFilms(openFilms());
    takeOldPictures();
    network.begin();
    applySettings(shared.settings, millis());
    startWebServer();
}

static void step(uint32_t now) {
    static uint32_t reportAt = 0;
    takeOver(now);
    network.update(settings, now);
    weather = updateWeather(settings, network.online(), now);
    renderer.setTemperature(weather.known, weather.celsius);
    renderer.setTomorrow(weather.known ? weather.tomorrow : -1, weather.tomorrowCelsius);
    renderer.setSky(weather.known ? skyFor(weather.code) : Sky::None);
    renderer.setRain(weather.known ? weather.rain : -1);
    renderer.setBored(isBored(now));
    updateEnergy(now);
    showAddressOnce();
    showProgress(now);
    const Moment moment = currentMoment(now);
    draw(moment);
    followSchedule(moment);
    keepScore();
    // A restart must not end a timer, an alarm, the wake-up light or a game.
    const bool busy = !moment.timeValid || renderer.timerLeft() || renderer.alarm() || renderer.wakes() || *renderer.currentGame().name();
    watchUpdates(settings, network.online(), busy ? -1 : moment.hour, now);
    if (now - reportAt >= REPORT_MS) {
        reportAt = now;
        report(moment);
        network.freeClosedConnections();
    }
    if (!erased) store.update(settings, now);
    confirmFirmware(now);
    if (restartAt && int32_t(now - restartAt) >= 0) restart();
}

void loop() {
    static uint32_t frameAt = 0;
    const uint32_t now = millis();
    const uint32_t passed = now - frameAt;
    if (passed < FRAME_MS) return delay(FRAME_MS - passed);
    frameAt = passed < 2 * FRAME_MS ? frameAt + FRAME_MS : now;
    try {
        step(now);
    } catch (const std::bad_alloc &) {  // one picture less; the memory is short only for a moment
        log_e("out of memory");
    }
}
