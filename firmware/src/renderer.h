// SPDX-License-Identifier: GPL-3.0-only
// Decides what the clock shows and calculates the frame. Knows nothing about LEDs, WiFi or the library
// with the effects, so it also runs in the host tests and in the mock server.
#pragma once
#include <stdint.h>

#include <algorithm>
#include <deque>
#include <string>
#include <vector>

#include "acts.h"
#include "comments.h"
#include "games.h"
#include "led_colors.h"
#include "pictures.h"
#include "plates.h"
#include "reminders.h"
#include "settings.h"
#include "sun.h"

struct Moment {
    uint32_t now;  // milliseconds, may overflow
    bool timeValid;
    int hour, minute, second;
    uint32_t random;
    int day = 0;        // days since 1970, local date
    int utcOffset = 0;  // minutes that the local time is ahead of UTC
};

// A picture for some seconds, then perhaps a text
struct Signal {
    int icon;  // see pictures.h
    int seconds;
    std::string text = {};
    uint32_t color = 0;
};
constexpr int MAX_SIGNAL_S = 3600;

constexpr int MAX_TIMER = 99 * 60 + 59;  // seconds

class Renderer {
public:
    static constexpr int PIXELS = SIZE * SIZE;
    static constexpr int LAST_SECONDS = 10;  // of the timer: in digits, also with the hourglass
    enum class Status : uint8_t { None, Connecting, Setup };  // what is shown while there is no time

    void configure(const Settings &settings);
    const Settings &currentSettings() const { return settings; }

    void showText(const std::string &text, uint32_t color, int brightness);
    void showAnimation(int seconds);  // without words; 0 ends it
    void showDigital();
    void showTemperature();           // if it is known
    void setTemperature(bool known, float celsius);
    void setTomorrow(int day, float celsius);  // the highest temperature of that day, -1 = not known; for plates with TOMORROW
    void setSky(Sky value) { if (sky != value) dirty = true, sky = value; }  // the weather outside
    void setBored(bool value) { bored = value; }                             // nobody has visited the page for a long time
    void setRain(int percent) { rain = percent; }                            // probability, -1 = not known
    void setEnergy(const Energy &values);
    void setFilms(const uint8_t *all) { films = all; }  // see films.h; may change while the clock draws
    void startAct(Act wanted);         // None ends the one that runs
    void showSignal(const Signal &signal);  // several wait in a queue
    void showLetters(const std::string &text);  // all at once at random places
    void askOracle();
    void stopWaking() { wakeStopped = true; }  // until the next time
    void spell(const std::string &text);
    void startGame(Game::Kind kind);
    void pressKey(Game::Key key, int player) { game.press(key, player, now); }
    const Game &currentGame() const { return game; }
    bool takeScore(std::string &name, int &points);  // once after the end of a game
    bool wakes() const { return waking; }
    Sky skyBehind() const { return skyTime; }  // what is behind the time instead of the effect; stays while something else is shown
    const Energy &currentEnergy() const { return energy; }
    void startTimer(int seconds);     // 0 stops it, and the alarm
    void limitBrightness(int value) { limit = value, dirty = true; }  // -1 = back to the settings
    void setStatus(Status value);
    void dismissReminder(int word);  // done: off until the next date
    void setProgress(int percent, uint32_t color);  // -1 = no progress bar

    // First step of a frame: what is to be shown? Returns true if an animation is needed for compose().
    bool update(const Moment &moment);
    // Second step: calculates the frame, returns true if it has changed. The animation may be nullptr.
    bool compose(const uint32_t *animation);

    const Rgb *frame() const { return pixels; }
    bool moving() const { return animated || fading || mode == Mode::Text || mode == Mode::Timer || act != Act::None || game.running(); }
    bool scrolling() const { return mode == Mode::Text; }
    bool isNight() const { return night; }
    const DayTimes &day() const { return times; }
    int timerLeft() const { return timer ? secondsLeft : 0; }
    uint32_t timerEndsAt() const { return timer ? timerEnd : 0; }
    bool alarm() const { return ringing; }
    int brightnessLimit() const { return limit; }
    uint32_t remindedWords() const { return reminded & ~dismissed; }  // one bit per extra word
    const std::string &sentence() const { return spoken; }

private:
    enum class Mode : uint8_t { Off, Progress, Game, Act, Text, Digital, Temperature, Timer, Alarm, Show, Time, Waiting };

    // What lies in front of the animation. Opacity 255 hides it; the colour is already multiplied by it.
    struct Cell {
        Rgb color;
        uint8_t opacity;
    };

    void updateTimer();
    void updateWake(const Moment &moment);
    void updateSignals();
    void actByItself(const Moment &moment, bool onTime);
    void begin(Act wanted);
    void beginSignal(const Signal &wanted);
    Sky chooseSky(Mode next, const Moment &moment) const;
    void updateActs(const Moment &moment, bool onTime);
    uint32_t actMs() const;
    bool showsSandglass() const { return settings.sandglass && secondsLeft > LAST_SECONDS; }
    bool drawOverlay();  // false: there is nothing in front
    Mode chooseMode(const Moment &moment);
    void buildScene(const Moment &moment);
    void collectReminders(const Moment &moment);
    void showOwnText(int place);
    bool showNextOwnText(int turn);  // false: none is switched on
    int textLight() const { return night ? std::min(settings.textBri, settings.wordNightBri) : settings.textBri; }
    void startTransition(Transition style, uint32_t random);
    int transitionAt(int pixel, uint32_t passed) const;  // 0 = still the old scene ... 255 = the new one
    int trailAt(int pixel, uint32_t passed) const;       // light of a falling letter, 0..255
    void buildTemperature(uint32_t wordColor, int brightness);
    void paint(const Mask &mask, uint32_t color, int brightness);
    int limited(int brightness) const { return limit >= 0 && brightness > limit ? limit : brightness; }

    Settings settings{};
    int limit = -1;
    Status status = Status::None;
    int progress = -1;
    uint32_t progressColor = 0;

    std::vector<uint16_t> text;
    uint32_t textColor = 0, textStart = 0;
    int textBrightness = 0, textStep = 0, textStepMs = 0;
    bool textPending = false, setupText = false;

    bool digitalPending = false, digital = false, showPending = false, show = false;
    uint32_t digitalUntil = 0, showUntil = 0;
    int showSeconds = 0;

    bool temperatureKnown = false, temperaturePending = false, temperature = false;
    int degrees = 0, temperatureMinute = -1;  // the minute in which it was shown by itself
    uint32_t temperatureUntil = 0;
    int tomorrowDay = -1, tomorrowDegrees = 0;
    uint32_t tomorrowFrom = 0;  // the second part of the temperature
    bool tomorrow = false;

    bool timer = false, ringing = false, blink = false;
    uint32_t timerStart = 0, timerEnd = 0, alarmEnd = 0;
    int timerPending = -1, secondsLeft = 0;

    Act act = Act::None, actPending = Act::None;
    uint32_t actStart = 0;
    int actSlot = -1;  // quarter of a minute in which something last began by itself
    int year = 0;  // that begins
    bool hungry = false;  // Pac-Man eats the old time during the next transition
    std::string spellPending, lettersPending, oracleText;
    bool oraclePending = false;
    std::deque<Signal> signals;
    Signal signal{0, 0};
    Energy energy;
    const uint8_t *films = nullptr;
    int rain = -1;
    double days = 0;  // since 1970, UTC, with the time of the day
    std::string finishedGame;
    int finishedPoints = 0;
    bool waking = false, wakeRings = false, wakeStopped = false;
    float wakeLevel = 0;  // 0..1
    std::vector<Mask> spelling;
    std::vector<Comment> comments;
    Game game;
    Game::Kind gamePending = Game::Kind::None;
    bool gameChange = false, bored = false;
    Sky sky = Sky::None, skyPreview = Sky::None, skyNow = Sky::None, skyShown = Sky::None, skyTime = Sky::None;
    uint32_t skyUntil = 0;
    Overlay overlay;
    uint32_t skyFrame[PIXELS] = {};

    DayTimes times{0, 0};
    int timesMinute = -1;  // for which they were calculated

    std::vector<Reminder> reminders;
    std::vector<uint32_t> reminderColors[WORD_PLACES];  // of the active ones, for each extra word
    uint32_t reminded = 0, dismissed = 0;
    uint32_t dueToday = 0, dueTomorrow = 0;    // those that TODAY and TOMORROW belong to

    Transition transition = Transition::Fade;  // the one that runs or ran last
    uint32_t transitionMs = 0, transitionSeed = 0;
    uint16_t typePlace[PIXELS] = {};  // order of the new letters, from 1
    uint16_t fallColumns = 0;
    Mask letters;                     // all words of the current scene
    Rgb letterColor{};
    bool newMinute = false, preview = false;

    Mode mode = Mode::Off;
    bool dirty = true, animated = false, animatedBefore = false, night = false, fading = false;
    int lastMinute = -1;
    uint32_t randomColor = 0xffffff;
    int randomHue = 0;
    std::string spoken;

    uint32_t now = 0, fadeStart = 0;
    Cell scene[PIXELS] = {}, before[PIXELS] = {}, visible[PIXELS] = {};
    Rgb pixels[PIXELS] = {};
};
