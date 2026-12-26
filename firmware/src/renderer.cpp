// SPDX-License-Identifier: GPL-3.0-only
#include "renderer.h"

#include <math.h>
#include <string.h>

#include <algorithm>

#include "font.h"

constexpr uint32_t FADE_MS = 300, DISSOLVE_MS = 900, OLD_LETTERS_MS = 250, TYPE_MS = 70, FALL_ROW_MS = 55, FALL_DELAY_MS = 500;
constexpr int TRAIL_ROWS = 5;
constexpr uint32_t TEXT_STEP_MS = 60, DIGITAL_MS = 15000, ALARM_MS = 60000, BLINK_MS = 500;
constexpr uint8_t EDGE_OPACITY = 225;

// Scrolls because a new clock does not know its plate yet: a word could light up the wrong letters.
static std::string setupMessage(const Settings &settings) {
    const std::string name = AP_NAME, address = " > 192.168.4.1";
    const bool isNew = !*settings.ssid && !settings.offline;
    return (isNew ? "Connect to " + name + " WiFi to set up" : "WiFi: " + name) + address;
}

static bool reached(uint32_t now, uint32_t time) { return int32_t(now - time) >= 0; }

void Renderer::configure(const Settings &changed) {
    if (changed.transition != settings.transition && mode == Mode::Time) preview = true;
    if (strcmp(changed.reminders, settings.reminders)) dismissed = 0;  // a new calendar counts afresh
    settings = changed;
    parseReminders(settings.reminders, reminders);
    parseComments(settings.comments, comments);
    timesMinute = -1;
    dirty = true;
}

void Renderer::showText(const std::string &message, uint32_t color, int brightness) {
    text = textColumns(message);
    textColor = color;
    textBrightness = std::min(brightness, MAX_BRIGHTNESS);
    textPending = true;
    setupText = false;
}

void Renderer::showAnimation(int seconds) {
    showSeconds = seconds;
    showPending = true;
}

void Renderer::showDigital() { digitalPending = true; }

void Renderer::showTemperature() { temperaturePending = true; }

void Renderer::setTemperature(bool known, float celsius) {
    const int rounded = known ? lroundf(celsius) : 0;
    if (known != temperatureKnown || rounded != degrees) dirty = true;
    temperatureKnown = known;
    degrees = rounded;
}

void Renderer::startAct(Act wanted) { actPending = wanted; }

void Renderer::spell(const std::string &message) { spellPending = message; }

void Renderer::startGame(Game::Kind kind) {
    gamePending = kind;
    gameChange = true;
}

uint32_t Renderer::actMs() const {
    switch (act) {
        case Act::Ghost: return GHOST_MS;
        case Act::Pet: return PET_MS;
        case Act::Pacman: return PACMAN_MS;
        case Act::Tipsy: return TIPSY_MS;
        case Act::NewYear: return FIREWORKS_MS;
        case Act::Spell: return spellMs(spelling.size());
        default: return 0;
    }
}

// What the clock does by itself, and what has been asked for. `onTime`: a new minute has just begun.
void Renderer::updateActs(const Moment &moment, bool onTime) {
    if (gameChange) {
        gameChange = false;
        game.start(settings.on ? gamePending : Game::Kind::None, now, moment.random);
        act = Act::None;
    }
    if (!settings.on) {
        if (game.running()) game.start(Game::Kind::None, now, 0);
        act = Act::None;
        actPending = Act::None;
        spellPending.clear();
        skyPreview = Sky::None;
        return;
    }
    game.step(now);
    const std::string result = game.takeResult();
    if (!result.empty()) showText(result, 0xffd400, settings.wordDayBri);

    if (act != Act::None && int32_t(now - actStart) >= int32_t(actMs())) {
        act = Act::None;
        hungry = false;
        dirty = true;
    }
    if (skyPreview != Sky::None && reached(now, skyUntil)) {
        skyPreview = Sky::None;
        dirty = true;
    }

    // Asked for: ends what is running at the moment
    if (!spellPending.empty()) {
        spelling = findLetters(plates[settings.plate], spellPending, moment.random);
        spellPending.clear();
        if (!spelling.empty()) actPending = Act::Spell;
    }
    const auto begin = [&](Act wanted) {
        act = wanted;
        actStart = now;
        if (wanted == Act::Pacman) hungry = true;
        dirty = true;
    };
    if (actPending != Act::None) {
        const Act wanted = actPending;
        actPending = Act::None;
        text.clear();
        setupText = digital = show = temperature = false;
        if (game.running()) game.start(Game::Kind::None, now, 0);
        if (wanted >= Act::Rain) {
            skyPreview = Sky(int(wanted) - int(Act::Rain) + int(Sky::Rain));
            skyUntil = now + SKY_PREVIEW_MS;
            act = Act::None;
            dirty = true;
        } else {
            begin(wanted);
        }
        if (wanted == Act::NewYear) {
            int month, day;
            dateOf(moment.day, year, month, day);
            if (month > 1) year++;
            actStart = now + 10000;  // only the last ten seconds
        }
        return;
    }
    if (!moment.timeValid || game.running()) return;

    int thisYear, month, day;
    dateOf(moment.day, thisYear, month, day);
    const bool before = month == 12 && day == 31 && moment.hour == 23 && moment.minute == 59;
    const bool after = month == 1 && day == 1 && !moment.hour && !moment.minute && moment.second * 1000 < FIREWORKS_MS;
    if (settings.newYear && (before || after)) {
        if (act == Act::NewYear) return;
        begin(Act::NewYear);
        year = before ? thisYear + 1 : thisYear;
        actStart = before ? now + (60 - moment.second) * 1000 : now - moment.second * 1000;
        return;
    }

    const int minuteOfDay = moment.hour * 60 + moment.minute;
    if (act != Act::None || !text.empty() || timer || ringing || digital || show || temperature) return;
    if (onTime) {
        const std::string comment = settings.moody ? commentFor(comments, moment.day, minuteOfDay, moment.random) : "";
        if (!comment.empty()) showText(comment, settings.textColor, night ? std::min(settings.textBri, settings.wordNightBri) : settings.textBri);
        const bool halloween = (month == 10 && day >= 25) || (month == 11 && day == 1);
        const bool sharp = !moment.minute, late = moment.hour >= 18 || moment.hour < 6;
        if (settings.ghost && sharp && (!moment.hour || (halloween && late))) begin(Act::Ghost);
        else if (settings.pacman && sharp && !night) begin(Act::Pacman);
        else if (settings.tipsy && moment.hour < 5 && weekday(moment.day) >= 5) begin(Act::Tipsy);
    } else if (settings.pet && !night && moment.minute % 30 == 12 && moment.second >= 15 && moment.second < 20 && petMinute != minuteOfDay) {
        petMinute = minuteOfDay;
        begin(Act::Pet);
    }
}

void Renderer::startTimer(int seconds) { timerPending = std::min(seconds, MAX_TIMER); }

void Renderer::updateTimer() {
    if (timerPending >= 0) {
        timer = timerPending > 0;
        ringing = false;
        timerEnd = now + timerPending * 1000;
        timerPending = -1;
        dirty = true;
    }
    if (timer && reached(now, timerEnd)) {
        timer = false;
        ringing = true;
        alarmEnd = now + ALARM_MS;
    }
    if (ringing && reached(now, alarmEnd)) ringing = false;
    const int left = timer ? (timerEnd - now + 999) / 1000 : 0;
    const bool on = ringing && (alarmEnd - now) / BLINK_MS % 2;
    if (left != secondsLeft || on != blink) dirty = true;
    secondsLeft = left;
    blink = on;
}

void Renderer::setStatus(Status value) {
    if (status != value) dirty = true;
    status = value;
}

void Renderer::setProgress(int percent, uint32_t color) {
    if (progress != percent || progressColor != color) dirty = true;
    progress = percent;
    progressColor = color;
}

void Renderer::dismissReminder(int word) {
    dismissed |= 1 << word;
    dirty = true;
}

// Which extra words does the calendar switch on, and in which colours?
void Renderer::collectReminders(const Moment &moment) {
    const Plate &plate = plates[settings.plate];
    reminded = 0;
    for (auto &colors : reminderColors) colors.clear();
    for (const Reminder &reminder : reminders) {
        if (!reminder.activeAt(moment.day, moment.hour * 60 + moment.minute)) continue;
        for (int i = 0; i < extraWordCount(plate); i++) {
            if (reminder.word != plate.extra[i].name) continue;
            reminded |= 1 << i;
            reminderColors[i].push_back(reminder.color);
        }
    }
    dismissed &= reminded;  // the next date counts again
}

Renderer::Mode Renderer::chooseMode(const Moment &moment) {
    const bool setup = !moment.timeValid && status == Status::Setup;
    if (setupText && !setup) {
        text.clear();
        setupText = false;
    }
    if (setup && text.empty() && !textPending) {
        showText(setupMessage(settings), 0xff8c1a, settings.wordDayBri);
        setupText = true;
    }
    // Texts and digits wait for the end of a performance or a game.
    const bool busy = act != Act::None || game.running();
    if (textPending && !busy) {
        textStart = now;
        textStep = -1;
        textPending = false;
    }
    if (!text.empty() && !textPending) {
        const int step = (now - textStart) / TEXT_STEP_MS;
        if (step >= int(text.size()) + SIZE) {
            if (setupText) textStart = now;  // again
            else text.clear();
        }
        if (step != textStep) dirty = true;
        textStep = step;
    }

    const int minuteOfDay = moment.hour * 60 + moment.minute;
    newMinute = moment.timeValid && minuteOfDay != lastMinute;
    // Not after a restart or a late time signal in the middle of a minute
    const bool onTime = newMinute && lastMinute >= 0 && moment.second < 5;
    updateActs(moment, onTime);
    if (newMinute) {
        lastMinute = minuteOfDay;
        dirty = true;
        randomHue = (randomHue + 60 + moment.random % 240) % 360;
        randomColor = readableColor(randomHue);
        if (onTime && settings.digital && moment.minute % 30 == 0) digitalPending = true;
        if (onTime && settings.fxHourly && moment.minute == 0 && !night) showAnimation(settings.fxShow);
    }
    const bool performing = act != Act::None || game.running();
    if (digitalPending && !performing) {
        digitalPending = false;
        digital = moment.timeValid;
        digitalUntil = now + DIGITAL_MS;
    }
    if (digital && reached(now, digitalUntil)) digital = false;
    // In the middle of a minute: the new time and the digits of the full hour have had their turn.
    if (settings.weather && settings.weatherEvery && moment.timeValid && moment.second >= 30 && moment.second < 35 &&
        minuteOfDay % settings.weatherEvery == 0 && minuteOfDay != temperatureMinute) {
        temperatureMinute = minuteOfDay;
        temperaturePending = true;
    }
    if (temperaturePending && !performing) {
        temperaturePending = false;
        temperature = true;
        temperatureUntil = now + settings.weatherShow * 1000;
    }
    if (temperature && (!temperatureKnown || reached(now, temperatureUntil))) temperature = false;
    if (showPending && !performing) {
        showPending = false;
        show = showSeconds > 0;
        showUntil = (digital ? digitalUntil : now) + showSeconds * 1000;
    }
    if (show && reached(now, showUntil)) show = false;

    updateTimer();

    if (progress >= 0) return Mode::Progress;
    if (ringing) return Mode::Alarm;  // the timer runs with the display switched off, too
    if (game.running()) return Mode::Game;
    if (act == Act::Pet || act == Act::NewYear || act == Act::Spell) return Mode::Act;
    if (settings.on && !text.empty() && !textPending) return Mode::Text;
    if (timer) return Mode::Timer;
    if (!settings.on) return Mode::Off;
    if (temperature) return Mode::Temperature;
    if (digital) return Mode::Digital;
    if (show) return Mode::Show;
    return moment.timeValid ? Mode::Time : Mode::Waiting;
}

bool Renderer::update(const Moment &moment) {
    now = moment.now;
    const int minuteOfDay = moment.hour * 60 + moment.minute;
    if (timesMinute != minuteOfDay) times = dayTimes(settings, moment.day, moment.utcOffset);
    timesMinute = minuteOfDay;
    const bool nowNight = moment.timeValid && !isDay(times, minuteOfDay);
    if (nowNight != night) dirty = true;
    night = nowNight;

    const Mode next = chooseMode(moment);
    const bool quiet = night && !settings.fxNight;
    const Sky above = next != Mode::Time ? Sky::None : skyPreview != Sky::None ? skyPreview : settings.skyFx && !quiet ? sky : Sky::None;
    const bool nowAnimated = next == Mode::Show || next == Mode::Alarm || above != Sky::None || (next == Mode::Time && settings.fx && !quiet);
    if (above != skyNow) dirty = true;
    skyNow = above;
    if (dirty || next != mode || nowAnimated != animated) {
        const bool steps = next == mode && (mode == Mode::Text || mode == Mode::Progress || mode == Mode::Timer || mode == Mode::Alarm);
        const bool eaten = hungry && next == Mode::Time;
        const bool sameWords = next == Mode::Time && mode == Mode::Time && !newMinute && !preview;
        const bool styled = next == Mode::Time && mode == Mode::Time && !sameWords;
        mode = next;
        animatedBefore = animated;
        animated = nowAnimated;
        memcpy(before, visible, sizeof(before));
        buildScene(moment);
        if (preview && styled) {  // shows the chosen transition at once
            for (int i = 0; i < PIXELS; i++)
                if (letters.test(i / SIZE, i % SIZE)) before[i] = Cell{{0, 0, 0}, uint8_t(animated ? 0 : 255)};
        }
        const Transition chosen = Transition(settings.transition);
        startTransition(eaten ? Transition::Pacman : steps ? Transition::None : styled || chosen == Transition::None ? chosen : Transition::Fade, moment.random);
        dirty = preview = hungry = false;
    }
    if (above != Sky::None) skyShown = above;
    else if (!fading || !animatedBefore || animated) skyShown = Sky::None;  // otherwise it fades away
    if (skyShown != Sky::None) drawSky(skyFrame, skyShown, now);
    return skyShown == Sky::None && (animated || (fading && animatedBefore));
}

void Renderer::startTransition(Transition style, uint32_t random) {
    transition = style;
    transitionSeed = random;
    fadeStart = now;
    fading = style != Transition::None;
    fallColumns = 0;
    int typed = 0;
    for (int i = 0; i < PIXELS; i++) {
        const Cell &a = before[i], &b = scene[i];
        const bool changed = !(a.color == b.color) || a.opacity != b.opacity;
        const bool letter = letters.test(i / SIZE, i % SIZE);
        typePlace[i] = changed && letter ? ++typed : 0;
        if (changed) fallColumns |= 1 << i % SIZE;
    }
    switch (style) {
        case Transition::None: transitionMs = 0; break;
        case Transition::Fade: transitionMs = FADE_MS; break;
        case Transition::Fall: transitionMs = FALL_DELAY_MS + (SIZE + TRAIL_ROWS) * FALL_ROW_MS; break;
        case Transition::Dissolve: transitionMs = DISSOLVE_MS + FADE_MS; break;
        case Transition::Pacman: transitionMs = PACMAN_MS; break;
        case Transition::Type: transitionMs = OLD_LETTERS_MS + (typed + 1) * TYPE_MS; break;
    }
}

static int ramp(uint32_t passed, uint32_t start, uint32_t length) {
    if (passed <= start) return 0;
    return passed >= start + length ? 255 : (passed - start) * 255 / length;
}

int Renderer::transitionAt(int i, uint32_t passed) const {
    const int row = i / SIZE, column = i % SIZE;
    switch (transition) {
        case Transition::Dissolve: return ramp(passed, scatter(i, transitionSeed) % DISSOLVE_MS, FADE_MS);
        case Transition::Type:
            if (typePlace[i]) return ramp(passed, OLD_LETTERS_MS + typePlace[i] * TYPE_MS, TYPE_MS / 2);
            return ramp(passed, 0, OLD_LETTERS_MS);
        case Transition::Fall:
            return passed >= scatter(column, transitionSeed) % FALL_DELAY_MS + row * FALL_ROW_MS ? 255 : 0;
        case Transition::Pacman: return pacmanWasAt(row, column, passed) ? 255 : 0;
        default: return ramp(passed, 0, FADE_MS);
    }
}

int Renderer::trailAt(int i, uint32_t passed) const {
    const int row = i / SIZE, column = i % SIZE;
    if (transition != Transition::Fall || !(fallColumns >> column & 1)) return 0;
    const uint32_t start = scatter(column, transitionSeed) % FALL_DELAY_MS + row * FALL_ROW_MS;
    const uint32_t length = TRAIL_ROWS * FALL_ROW_MS;
    if (passed < start || passed >= start + length) return 0;
    const int left = 255 - (passed - start) * 255 / length;
    return left * left / 255;
}

void Renderer::paint(const Mask &mask, uint32_t color, int brightness) {
    const Cell cell{ledColor(color, limited(brightness)), 255};
    for (int i = 0; i < PIXELS; i++)
        if (mask.test(i / SIZE, i % SIZE)) scene[i] = cell;
}

static Mask surroundings(const Mask &mask) {
    Mask wide, out;
    for (int i = 0; i < SIZE; i++) wide.rows[i] = mask.rows[i] | mask.rows[i] << 1 | mask.rows[i] >> 1;
    for (int i = 0; i < SIZE; i++)
        out.rows[i] = (wide.rows[i] | (i ? wide.rows[i - 1] : 0) | (i < SIZE - 1 ? wide.rows[i + 1] : 0)) & ~mask.rows[i];
    return out;
}

// The word of the plate, if it has one, and the number where there is more room
void Renderer::buildTemperature(uint32_t wordColor, int brightness) {
    constexpr int ROWS = 7;
    const Plate &plate = plates[settings.plate];
    Mask word;
    for (int i = 0; i < extraWordCount(plate); i++)
        if (!strncmp(plate.extra[i].name, "TEMPERATUR", 10)) findWords(plate, plate.extra[i].words, word);
    int first = 0, last = SIZE - 1, top = (SIZE - ROWS) / 2;
    while (first < SIZE && !word.rows[first]) first++;
    while (last >= 0 && !word.rows[last]) last--;
    if (first < SIZE) {
        const int below = SIZE - 1 - last;
        top = below >= first ? last + 1 + (below - ROWS + 1) / 2 : (first - ROWS) / 2;
    }
    paint(word, wordColor, brightness);
    paint(temperatureDigits(degrees, top), settings.weatherColor ? temperatureColor(degrees) : wordColor, brightness);
}

void Renderer::buildScene(const Moment &moment) {
    const Plate &plate = plates[settings.plate];
    const int wordBrightness = night ? settings.wordNightBri : settings.wordDayBri;
    const uint32_t wordColor = night ? settings.wordNight : settings.random ? randomColor : settings.wordDay;
    std::fill(scene, scene + PIXELS, Cell{{0, 0, 0}, uint8_t(animated ? 0 : 255)});
    spoken.clear();
    letters = Mask();
    letterColor = ledColor(wordColor, limited(wordBrightness));

    switch (mode) {
        case Mode::Off:
        case Mode::Game:
        case Mode::Act:
        case Mode::Show: break;
        case Mode::Progress:
            for (int i = 0; i < PIXELS * progress / 100; i++) scene[i].color = ledColor(progressColor, 12);
            break;
        case Mode::Text: {
            Mask mask;
            for (int x = 0; x < SIZE; x++) {
                const int column = textStep - SIZE + x;
                if (column < 0 || column >= int(text.size())) continue;
                for (int row = 0; row < SIZE; row++) mask.rows[row] |= (text[column] >> row & 1) << x;
            }
            paint(mask, textColor, textBrightness);
            break;
        }
        case Mode::Digital: paint(digitalTime(moment.hour, moment.minute), wordColor, wordBrightness); break;
        case Mode::Temperature: buildTemperature(wordColor, wordBrightness); break;
        case Mode::Timer: paint(digitalTime(secondsLeft / 60, secondsLeft % 60), wordColor, wordBrightness); break;
        case Mode::Alarm:
            if (blink) {
                const Mask zeros = digitalTime(0, 0), edge = surroundings(zeros);
                for (int i = 0; i < PIXELS; i++)
                    if (edge.test(i / SIZE, i % SIZE)) scene[i].opacity = EDGE_OPACITY;
                paint(zeros, wordColor, wordBrightness);
            }
            break;
        case Mode::Waiting: {
            Mask mask;
            findWords(plate, plate.wifi, mask);
            paint(mask, 0x4d9dff, wordBrightness);
            break;
        }
        case Mode::Time: {
            if (!animated) {
                const Cell back{ledColor(night ? settings.backNight : settings.backDay, limited(night ? settings.backNightBri : settings.backDayBri)), 255};
                std::fill(scene, scene + PIXELS, back);
            }
            const Mask time = timeMask(plate, moment.hour, moment.minute, settings.minutes);
            collectReminders(moment);
            const uint16_t lit = settings.words | remindedWords();
            Mask extra[16], all = time;
            for (int i = 0; i < extraWordCount(plate); i++) {
                if (!(lit >> i & 1)) continue;
                findWords(plate, plate.extra[i].words, extra[i]);
                all |= extra[i];
            }
            if (animated && settings.fxEdge) {
                const Mask edge = surroundings(all);
                for (int i = 0; i < PIXELS; i++)
                    if (edge.test(i / SIZE, i % SIZE)) scene[i].opacity = EDGE_OPACITY;
            }
            letters = all;
            for (int i = 0; i < 16; i++) {
                if (!(remindedWords() >> i & 1)) {
                    paint(extra[i], settings.wordColor[i], wordBrightness);
                    continue;
                }
                // Two bins on the same day: the letters take turns.
                const int count = reminderColors[i].size();
                for (int part = 0; part < count; part++) {
                    Mask share;
                    for (int column = 0; column < SIZE; column++)
                        if (column % count == part)
                            for (int row = 0; row < SIZE; row++) share.rows[row] |= extra[i].rows[row] & 1 << column;
                    paint(share, reminderColors[i][part], wordBrightness);
                }
            }
            paint(time, wordColor, wordBrightness);
            spoken = readWords(plate, timeWords(plate, moment.hour, moment.minute, settings.minutes));
            break;
        }
    }
}

bool Renderer::drawOverlay() {
    const int ms = now - actStart;
    const bool time = mode == Mode::Time;
    std::fill(overlay.cover, overlay.cover + PIXELS, 0);
    if (mode == Mode::Game) game.draw(overlay, now);
    else if (mode == Mode::Act && act == Act::NewYear) drawNewYear(overlay, ms, year);
    else if (mode == Mode::Act && act == Act::Spell) drawSpelling(overlay, spelling, ms, settings.textColor);
    else if (mode == Mode::Act && act == Act::Pet)
        drawPet(overlay, ms, night ? Mood::Asleep : bored ? Mood::Bored : !temperatureKnown ? Mood::Happy : degrees <= 0 ? Mood::Cold : degrees >= 28 ? Mood::Hot : Mood::Happy);
    else if (time && act == Act::Ghost) drawGhost(overlay, ms);
    else if (time && act == Act::Pacman && transition == Transition::Pacman && fading) drawPacman(overlay, now - fadeStart);
    else return false;
    return true;
}

bool Renderer::compose(const uint32_t *animation) {
    const uint32_t passed = now - fadeStart;
    if (passed >= transitionMs) fading = false;
    const int brightness = limited(settings.fxBri);
    if (skyShown != Sky::None) animation = skyFrame;
    const bool front = drawOverlay(), drunk = act == Act::Tipsy && mode == Mode::Time;
    const int frontBrightness = limited(act == Act::Spell ? settings.textBri : night && act != Act::NewYear && mode != Mode::Game ? settings.wordNightBri : settings.wordDayBri);
    const Tipsy tipsy(drunk ? now - actStart : TIPSY_MS);
    bool changed = false;
    for (int i = 0; i < PIXELS; i++) {
        const int from = drunk ? tipsy.source(i / SIZE, i % SIZE) : i;
        const int share = fading ? transitionAt(from, passed) : 255, trail = fading ? trailAt(from, passed) : 0;
        auto mix = [share](uint8_t from, uint8_t to) -> uint8_t { return (from * (255 - share) + to * share + 127) / 255; };
        const Cell &a = before[from], &b = scene[from];
        Cell cell{{mix(a.color.r, b.color.r), mix(a.color.g, b.color.g), mix(a.color.b, b.color.b)}, mix(a.opacity, b.opacity)};
        if (trail) {
            auto brighter = [trail](uint8_t value, uint8_t letter) -> uint8_t { return std::max<int>(value, letter * trail / 255); };
            cell.color = {brighter(cell.color.r, letterColor.r), brighter(cell.color.g, letterColor.g), brighter(cell.color.b, letterColor.b)};
            cell.opacity = std::max<int>(cell.opacity, trail);
        }
        visible[i] = cell;
        if (const int cover = front ? overlay.cover[i] : 0) {
            const Rgb color = ledColor(overlay.color[i], frontBrightness);
            auto over = [cover](uint8_t behind, uint8_t value) -> uint8_t { return (behind * (255 - cover) + value * cover + 127) / 255; };
            cell.color = {over(cell.color.r, color.r), over(cell.color.g, color.g), over(cell.color.b, color.b)};
            cell.opacity = over(cell.opacity, 255);
        }
        const uint32_t behind = animation ? animation[i] : 0;
        const int light = brightness * (255 - cell.opacity);
        auto add = [light](uint8_t front, uint8_t back) -> uint8_t {
            return std::min<int>(front + (back * light + 32512) / 65025, MAX_BRIGHTNESS);
        };
        const Rgb pixel{add(cell.color.r, behind >> 16), add(cell.color.g, behind >> 8), add(cell.color.b, behind)};
        if (!(pixel == pixels[i])) changed = true;
        pixels[i] = pixel;
    }
    return changed;
}
