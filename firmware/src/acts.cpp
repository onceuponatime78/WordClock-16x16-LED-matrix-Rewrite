// SPDX-License-Identifier: GPL-3.0-only

#include "acts.h"

#include <math.h>
#include <string.h>

#include <algorithm>

#include "font.h"
#include "led_colors.h"
#include "text_tools.h"

void Overlay::fill(uint32_t value, uint8_t opacity) {
    std::fill(color, color + SIZE * SIZE, value);
    std::fill(cover, cover + SIZE * SIZE, opacity);
}

void Overlay::set(int row, int column, uint32_t value, uint8_t opacity) {
    if (row < 0 || row >= SIZE || column < 0 || column >= SIZE) return;
    color[row * SIZE + column] = value;
    cover[row * SIZE + column] = opacity;
}

void Overlay::paint(const Mask &mask, uint32_t value) {
    for (int row = 0; row < SIZE; row++)
        for (int column = 0; column < SIZE; column++)
            if (mask.test(row, column)) set(row, column, value);
}

Act actByName(const std::string &name) {
    static const struct {
        const char *name;
        Act act;
    } acts[] = {{"ghost", Act::Ghost}, {"pet", Act::Pet}, {"pacman", Act::Pacman}, {"tipsy", Act::Tipsy},
                {"newyear", Act::NewYear}, {"energy", Act::Energy}, {"sunrise", Act::Sunrise}, {"rain", Act::Rain}, {"snow", Act::Snow}, {"storm", Act::Storm}};
    for (const auto &entry : acts)
        if (name == entry.name) return entry.act;
    return Act::None;
}

namespace {

struct Paint {
    char letter;
    uint32_t color;
};

// A picture made of letters; '.' and letters without a colour stay transparent.
template <int ROWS, int COLORS>
void drawSprite(Overlay &to, const char *const (&rows)[ROWS], const Paint (&paints)[COLORS], int top, int left, bool mirrored = false) {
    for (int row = 0; row < ROWS; row++) {
        const int width = strlen(rows[row]);
        for (int x = 0; x < width; x++)
            for (const Paint &paint : paints)
                if (paint.letter == rows[row][mirrored ? width - 1 - x : x]) to.set(top + row, left + x, paint.color);
    }
}

uint32_t dimmed(uint32_t color, int share) {  // share of 255
    auto part = [&](int shift) { return ((color >> shift & 255) * share / 255) << shift; };
    return part(16) | part(8) | part(0);
}

uint32_t brighter(uint32_t a, uint32_t b) {
    auto part = [&](int shift) { return std::max(a >> shift & 255, b >> shift & 255) << shift; };
    return part(16) | part(8) | part(0);
}

}  // namespace

// ---------------------------------------------------------------- ghost

void drawGhost(Overlay &to, uint32_t ms) {
    constexpr uint32_t EYES_MS = 5000, FADE_MS = 700;
    static const char *const ghost[] = {"...###...", "..#####..", ".#######.", ".#oo#oo#.", ".#oo#oo#.",
                                        ".#######.", ".###o###.", ".#######.", "#########", "#.##.##.#"};
    static const char *const waving[] = {"...###...", "..#####..", ".#######.", ".#######.", ".#oo#oo#.",
                                         ".#######.", ".###o###.", ".#######.", "#########", ".##.#.##."};
    const uint32_t left = ms < GHOST_MS ? GHOST_MS - ms : 0;
    to.fill(0, 225 * std::min({ms, left, FADE_MS}) / FADE_MS);  // the time gets dark
    if (ms < EYES_MS) {
        const bool blink = ms < 600 || (ms > 1700 && ms < 1850) || (ms > 3300 && ms < 3450) || (ms > 3650 && ms < 3800) || ms > 4700;
        const int look = ms < 2200 ? 0 : ms < 3100 ? -1 : 1;
        for (int side = 0; side < 2; side++) {
            const int column = 3 + side * 6;
            for (int row = blink ? 2 : 0; row < (blink ? 3 : 5); row++)
                for (int x = row == 0 || row == 4 ? 1 : 0; x < (row == 0 || row == 4 ? 3 : 4); x++) to.set(5 + row, column + x, 0xfff3c4);
            if (!blink)
                for (int i = 0; i < 4; i++) to.set(7 + i / 2, column + 1 + look + i % 2, 0);
        }
        return;
    }
    const Paint paints[] = {{'#', 0xc8dcff}, {'o', 0}};
    const float way = float(ms - EYES_MS) / (GHOST_MS - EYES_MS);
    const int column = lroundf(-9 + way * 26), row = 3 + lroundf(2.4f * sinf(way * 14));
    if (ms / 300 % 2) drawSprite(to, ghost, paints, row, column);
    else drawSprite(to, waving, paints, row, column);
}

// ---------------------------------------------------------------- pet

void drawPet(Overlay &to, uint32_t ms, Mood mood) {
    constexpr uint32_t WALK_MS = 1600;
    static const char *const front[] = {".#......#...", ".##....##...", ".########...", ".#e####e#...", ".#e####e#...", ".###pp###...",
                                        "..######...t", "..######...t", ".########..t", ".########tt.", ".##.##.##..."};
    static const char *const wagging[] = {".#......#...", ".##....##...", ".########...", ".#e####e#...", ".#e####e#...", ".###pp###...",
                                          "..######....", "..######.t..", ".########.t.", ".########tt.", ".##.##.##..."};
    static const char *const back[] = {".#......#...", ".##....##...", ".########...", ".########...", ".########...", ".########...",
                                       "..######....", "..######....", ".########...", ".########...", ".###tt###ttt"};
    static const char *const lying[] = {".#....#......", ".######......", ".#--#--####..", ".###p#######.", ".############", "..tttttttttt#"};
    uint32_t fur = 0xff9a3d;
    if (mood == Mood::Cold) fur = 0x86a8ff;
    if (mood == Mood::Hot) fur = 0xff6a33;
    if (mood == Mood::Bored) fur = 0xa8866a;
    const bool blink = ms % 2700 > 2550;
    const Paint paints[] = {{'#', fur}, {'t', dimmed(fur, 190)}, {'e', blink ? dimmed(fur, 90) : 0x7dffa0}, {'p', 0xff7fa8}, {'-', dimmed(fur, 60)}};
    to.fill(0, 255);

    if (mood == Mood::Asleep) {
        const int breath = ms / 1400 % 2;
        drawSprite(to, lying, paints, 10 - breath, 1);
        for (int i = 0; i < 2; i++) {  // Z z
            const uint32_t age = (ms + i * 1500) % 3000;
            const int row = 7 - int(age / 430), column = 8 + int(age / 900) + i, size = 3;
            const uint32_t color = dimmed(0x8fb0ff, 255 - age * 200 / 3000);
            for (int x = 0; x < size; x++) to.set(row, column + x, color), to.set(row + 2, column + x, color);
            to.set(row + 1, column + 1, color);
        }
        return;
    }

    // Comes from the right and leaves to the left
    int column = 2, row = 5;
    if (ms < WALK_MS) column += (WALK_MS - ms) * 14 / WALK_MS;
    if (ms > PET_MS - WALK_MS) column -= (ms - (PET_MS - WALK_MS)) * 14 / WALK_MS;
    const bool walking = column != 2;
    if (walking) row -= ms / 160 % 2;
    if (mood == Mood::Bored) {  // turns its back on you
        if (walking) drawSprite(to, front, paints, row, column);
        else drawSprite(to, back, paints, row, column);
        if (!walking)
            for (uint32_t i = 0; i < std::min<uint32_t>((ms - WALK_MS) / 700 % 5, 3); i++) to.set(2, 5 + i * 2, 0x9a9a9a);
        return;
    }
    if (mood == Mood::Cold && !walking) column += ms / 90 % 2;
    if (mood == Mood::Happy && !walking) row -= std::max(0, int(lroundf(3 * sinf(ms * 0.0045f))));
    if (ms / 350 % 2) drawSprite(to, front, paints, row, column);
    else drawSprite(to, wagging, paints, row, column);
    if (walking) return;
    if (mood == Mood::Cold) {
        for (int i = 0; i < 5; i++) to.set((ms / 260 + i * 5) % SIZE, (i * 7 + 1) % SIZE, 0xffffff);
    } else if (mood == Mood::Hot) {
        for (int i = 0; i < 2; i++) to.set(6 + (ms / 170 + i * 4) % 8, i ? 12 : 1, 0x4fc3ff);
        to.set(row + 6, column + 4, 0xff3050), to.set(row + 6, column + 5, 0xff3050);  // tongue
        if (ms / 250 % 2) to.set(row + 7, column + 4, 0xff3050), to.set(row + 7, column + 5, 0xff3050);
    } else if (ms > 5000) {
        static const char *const heart[] = {"#.#", "###", ".#."};
        const Paint red[] = {{'#', 0xff2d55}};
        drawSprite(to, heart, red, 3 - int((ms - 5000) / 900), 12);
    }
}

// ---------------------------------------------------------------- Pac-Man

// He runs through three bands of five rows, the last one also cleans the bottom row. The ghost follows him.
constexpr int BANDS = 3, BAND_ROWS = 5, BAND_STEPS = SIZE + 6, BEHIND = 7, STEP_MS = 65;
const uint32_t PACMAN_MS = (BANDS * BAND_STEPS + BEHIND) * STEP_MS;

static void drawRunner(Overlay &to, int way, int step, bool ghost) {
    static const char *const open[] = {".###.", "###..", "##...", "###..", ".###."};
    static const char *const closed[] = {".###.", "#####", "#####", "#####", ".###."};
    static const char *const hunter[] = {".###.", "#o#o#", "#####", "#####", "#.#.#"};
    const Paint yellow[] = {{'#', 0xffd800}}, red[] = {{'#', 0xff2b2b}, {'o', 0xffffff}};
    const int band = way / BAND_STEPS;
    if (way < 0 || band >= BANDS) return;
    const bool toLeft = band % 2;
    const int middle = way % BAND_STEPS - 3, left = (toLeft ? SIZE - 1 - middle : middle) - 2;
    if (ghost) drawSprite(to, hunter, red, band * BAND_ROWS, left);
    else if (step / 2 % 2) drawSprite(to, open, yellow, band * BAND_ROWS, left, toLeft);
    else drawSprite(to, closed, yellow, band * BAND_ROWS, left, toLeft);
}

void drawPacman(Overlay &to, uint32_t ms) {
    const int step = ms / STEP_MS;
    drawRunner(to, step - BEHIND, step, true);
    drawRunner(to, step, step, false);
}

bool pacmanWasAt(int row, int column, uint32_t ms) {
    const int band = std::min(row / BAND_ROWS, BANDS - 1);
    return int(ms / STEP_MS) >= band * BAND_STEPS + 3 + (band % 2 ? SIZE - 1 - column : column);
}

// ---------------------------------------------------------------- New Year

static void drawFireworks(Overlay &to, uint32_t ms) {
    constexpr uint32_t EVERY_MS = 620, RISE_MS = 520, GLOW_MS = 1500;
    constexpr int SPARKS = 14;
    const int newest = ms / EVERY_MS;
    for (int shell = std::max(0, newest - 3); shell <= newest; shell++) {
        const uint32_t chance = scatter(shell, 2027), age = ms - shell * EVERY_MS;
        const int column = 2 + chance % 12, row = 3 + (chance >> 8) % 6;
        const uint32_t color = readableColor((chance >> 12) % 360);
        if (age < RISE_MS) {
            const int at = SIZE - 1 - int((SIZE - 1 - row) * age / RISE_MS);
            to.set(at, column, 0xffe0a0);
            to.set(at + 1, column, 0x60401c);
            continue;
        }
        const float t = float(age - RISE_MS) / GLOW_MS;
        if (t >= 1) continue;
        const float reach = 6.2f * (1 - (1 - t) * (1 - t));
        for (int spark = 0; spark < SPARKS; spark++) {
            const float angle = spark * 6.2832f / SPARKS + (chance >> 20) % 7, length = reach * (spark % 2 ? 1 : 0.62f);
            const int y = lroundf(row + sinf(angle) * length + 3 * t * t), x = lroundf(column + cosf(angle) * length);
            if (y < 0 || y >= SIZE || x < 0 || x >= SIZE) continue;
            to.set(y, x, brighter(to.color[y * SIZE + x], dimmed(t < 0.12f ? 0xffffff : color, 255 * (1 - t))));
        }
    }
}

void drawNewYear(Overlay &to, int ms, int year) {
    to.fill(0, 255);
    if (ms < 0) {
        const int seconds = (-ms + 999) / 1000;
        to.paint(bigNumber(seconds), readableColor(seconds > 10 ? 45 : seconds * 36 % 360));
        return;
    }
    drawFireworks(to, ms);
    if (ms % 15000 > 3000 && ms % 15000 < 9000) to.paint(digitalTime(year / 100, year % 100), 0xffffff);
}

// ---------------------------------------------------------------- hourglass

namespace {

// Half the inner width of the glass, from the neck to the end. Row 7 is the neck of the upper half, row 8 of the lower.
constexpr int GLASS[] = {1, 2, 3, 4, 5, 6, 6}, BULB = 7, GRAINS = 42;  // the upper half is full except for its last row

struct Sand {
    struct Place {
        int8_t row, column;
        float order;
    };
    std::vector<Place> above, below;  // in the order in which they become empty or full

    Sand() {
        for (int distance = 0; distance < BULB; distance++) {
            for (int i = 0; i < 2 * GLASS[distance]; i++) {
                const int side = i / 2, column = i % 2 ? SIZE / 2 + side : SIZE / 2 - 1 - side;
                // The middle sinks first and grows first: a funnel above, a hill below.
                if (distance < BULB - 1) above.push_back({int8_t(BULB - distance), int8_t(column), 0.45f * side - distance});
                below.push_back({int8_t(BULB + 1 + distance), int8_t(column), 0.5f * side - distance});
            }
        }
        for (auto *places : {&above, &below}) std::stable_sort(places->begin(), places->end(), [](const Place &a, const Place &b) { return a.order < b.order; });
    }
};

}  // namespace

void drawSandglass(Overlay &to, uint32_t passed, uint32_t total) {
    constexpr uint32_t WOOD = 0xa05a28, WALL = 0x4a78a0, SAND = 0xffb03c;
    static const Sand sand;
    to.fill(0, 255);
    for (int column = 1; column < SIZE - 1; column++) to.set(0, column, WOOD), to.set(SIZE - 1, column, WOOD);
    for (int distance = 0; distance < BULB; distance++)
        for (int row : {BULB - distance, BULB + 1 + distance})
            to.set(row, SIZE / 2 - 1 - GLASS[distance], WALL), to.set(row, SIZE / 2 + GLASS[distance], WALL);

    const float through = total ? GRAINS * std::min(1.0f, float(passed) / total) : GRAINS;
    // One grain after the other fades out above and appears below.
    auto put = [&](const Sand::Place &place, float share) {
        const int texture = 200 + scatter(place.row * SIZE + place.column, 5) % 56;
        if (share > 0) to.set(place.row, place.column, dimmed(SAND, texture * std::min(share, 1.0f)));
    };
    if (through < GRAINS)
        for (int row = BULB + 1; row < SIZE - 1; row++)
            for (int column : {SIZE / 2 - 1, SIZE / 2})
                if ((passed / 70 + 2 * column + 4 * SIZE - row) % 4 == 0) to.set(row, column, SAND);
    for (int i = 0; i < GRAINS; i++) {
        put(sand.above[i], i + 1 - through);
        put(sand.below[i], through - i);
    }
}

// ---------------------------------------------------------------- drunk

Tipsy::Tipsy(uint32_t ms) {
    const float swing = ms < TIPSY_MS ? 3.6f * (TIPSY_MS - ms) / TIPSY_MS : 0;
    for (int i = 0; i < SIZE; i++) {
        rows[i] = lroundf(swing * sinf(ms * 0.0045f + i * 0.55f));
        columns[i] = lroundf(swing * 0.4f * sinf(ms * 0.0033f + i * 0.45f));
    }
}

int Tipsy::source(int row, int column) const { return ((row - columns[column]) & (SIZE - 1)) * SIZE + ((column - rows[row]) & (SIZE - 1)); }

// ---------------------------------------------------------------- secret messages

constexpr uint32_t LETTER_MS = 800, PAUSE_MS = 140, WORD_MS = 3000;

std::vector<Mask> findLetters(const Plate &plate, const std::string &text, uint32_t random, bool apart) {
    std::vector<uint32_t> grid;
    for (int row = 0; row < plate.letterRows; row++)
        for (uint32_t code : decodeUtf8(plate.grid[row])) grid.push_back(code);
    const int height = SIZE / plate.letterRows;
    std::vector<Mask> found;
    std::vector<int> used;
    int last = -1;
    for (uint32_t code : decodeUtf8(text)) {
        // The letter itself or, if the plate does not have it, the one without an accent
        std::vector<int> places;
        for (int exact = 1; exact >= 0 && places.empty(); exact--)
            for (int i = 0; i < int(grid.size()); i++)
                if (grid[i] != '.' && sameLetter(grid[i], code, exact)) places.push_back(i);
        if (places.size() > 1) places.erase(std::remove(places.begin(), places.end(), last), places.end());
        if (places.empty()) continue;
        if (apart) {
            std::vector<int> free;
            for (const int place : places)
                if (std::find(used.begin(), used.end(), place) == used.end()) free.push_back(place);
            if (free.empty()) continue;
            places = free;
        }
        last = places[scatter(found.size(), random) % places.size()];
        used.push_back(last);
        Mask mask;
        for (int i = 0; i < height; i++) mask.rows[last / SIZE * height + i] = 1u << last % SIZE;
        found.push_back(mask);
    }
    return found;
}

uint32_t spellMs(size_t letters) { return letters * LETTER_MS + WORD_MS; }

void drawSpelling(Overlay &to, const std::vector<Mask> &letters, uint32_t ms, uint32_t color) {
    to.fill(0, 255);
    const size_t at = ms / LETTER_MS;
    for (size_t i = 0; i < std::min(at, letters.size()); i++) to.paint(letters[i], at < letters.size() ? dimmed(color, 70) : color);  // the trace
    if (at < letters.size()) to.paint(letters[at], ms % LETTER_MS < LETTER_MS - PAUSE_MS ? color : dimmed(color, 70));
}

void drawLetters(Overlay &to, const std::vector<Mask> &letters, uint32_t ms, uint32_t color) {
    to.fill(0, 255);
    for (const Mask &letter : letters) to.paint(letter, dimmed(color, std::min<uint32_t>(ms, 600) * 255 / 600));
}

// ---------------------------------------------------------------- oracle

std::string oracleAnswer(const Plate &plate, uint32_t random) {
    static const struct {
        char language[3];
        const char *answers[3];
    } all[] = {{"en", {"YES", "NO", "MAYBE"}}, {"de", {"JA", "NEIN", "VIELLEICHT"}}, {"es", {"SÍ", "NO", "QUIZÁS"}}, {"fr", {"OUI", "NON", "PEUT ÊTRE"}},
               {"it", {"SÌ", "NO", "FORSE"}}, {"nl", {"JA", "NEE", "MISSCHIEN"}}, {"sv", {"JA", "NEJ", "KANSKE"}}, {"pl", {"TAK", "NIE", "MOŻE"}}};
    const uint32_t chance = scatter(random, 8) % 5;  // maybe is rarer
    for (const auto &entry : all)
        if (!strncmp(plate.id, entry.language, 2)) return entry.answers[chance / 2];
    return all[0].answers[chance / 2];
}

void drawOracle(Overlay &to, const std::vector<Mask> &letters, uint32_t ms) {
    if (ms >= ORACLE_MS) return drawSpelling(to, letters, ms - ORACLE_MS, 0xb98cff);
    to.fill(0, 255);
    for (int row = 0; row < SIZE; row++) {
        for (int column = 0; column < SIZE; column++) {  // a glowing ball that turns
            const float y = row - 7.5f, x = column - 7.5f, distance = sqrtf(x * x + y * y);
            if (distance > 7.6f) continue;
            const float wave = 0.5f + 0.5f * sinf(atan2f(y, x) * 2 + distance * 0.8f - ms * 0.007f);
            const float fade = std::min(1.0f, std::min(ms, ORACLE_MS - ms) / 400.0f);
            to.set(row, column, dimmed(0x9a4dff, int(255 * wave * fade)));
        }
    }
}

// ---------------------------------------------------------------- weather

Sky skyFor(int code) {
    if (code >= 95 && code <= 99) return Sky::Storm;
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) return Sky::Snow;
    // Drizzle (51 to 57) does not count: the weather models often report it while it is dry.
    if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) return Sky::Rain;
    return Sky::None;
}

const char *skyName(Sky sky) {
    static const char *const NAMES[] = {"", "rain", "snow", "storm", "sunrise"};
    return NAMES[int(sky)];
}

void drawSky(uint32_t (&frame)[SIZE * SIZE], Sky sky, uint32_t now) {
    std::fill(frame, frame + SIZE * SIZE, 0);
    auto light = [&frame](int row, int column, uint32_t color) {
        if (row >= 0 && row < SIZE) frame[row * SIZE + (column & (SIZE - 1))] = brighter(frame[row * SIZE + (column & (SIZE - 1))], color);
    };
    if (sky == Sky::Snow) {
        for (int flake = 0; flake < 18; flake++) {
            const uint32_t chance = scatter(flake, 71), step = 190 + chance % 170;
            const int row = (now / step + (chance >> 8)) % (SIZE + 3);
            light(row, (chance >> 16) + lroundf(1.3f * sinf(now * 0.0011f + flake)), flake % 3 ? 0x707888 : 0xd8e0f0);
        }
        return;
    }
    if (sky == Sky::None || sky == Sky::Sunrise) return;
    for (int column = 0; column < SIZE; column++) {
        const uint32_t chance = scatter(column, 61), step = 48 + chance % 34;
        const int row = (now / step + (chance >> 8)) % (SIZE + 9);
        for (int tail = 0; tail < 4; tail++) light(row - tail, column, dimmed(0x2878ff, 255 >> tail));
    }
    if (sky != Sky::Storm) return;
    constexpr uint32_t ROUND_MS = 7000;
    const uint32_t chance = scatter(now / ROUND_MS, 95), start = 500 + chance % 5500, at = now % ROUND_MS;
    if (at < start || at > start + 420) return;
    const uint32_t age = at - start;
    if (age < 60 || (age > 150 && age < 200))
        for (uint32_t &pixel : frame) pixel = brighter(pixel, 0x505870);
    for (int row = 0, column = 3 + (chance >> 16) % 10; row < SIZE; row++) {  // the bolt
        light(row, column, 0xffffff);
        const int turn = scatter(row, chance) % 3;
        if (turn) light(row, column += turn == 1 ? -1 : 1, 0xffffff);
    }
}

// Red at the horizon first, then everything up to warm white
void drawSunrise(uint32_t (&frame)[SIZE * SIZE], float level) {
    static const struct {
        float at;
        uint8_t r, g, b;
    } stops[] = {{0, 0, 0, 0}, {0.2f, 40, 2, 0}, {0.45f, 150, 22, 0}, {0.7f, 235, 90, 14}, {1, 255, 190, 110}};
    for (int row = 0; row < SIZE; row++) {
        const float here = std::min(std::max(level * 1.4f - 0.4f * (SIZE - 1 - row) / (SIZE - 1), 0.0f), 1.0f);
        int i = 0;
        while (i < 3 && here > stops[i + 1].at) i++;
        const auto &a = stops[i], &b = stops[i + 1];
        const float share = (here - a.at) / (b.at - a.at);
        auto part = [share](uint8_t from, uint8_t to) { return uint32_t(lroundf(from + (to - from) * share)); };
        std::fill(frame + row * SIZE, frame + (row + 1) * SIZE, part(a.r, b.r) << 16 | part(a.g, b.g) << 8 | part(a.b, b.b));
    }
}
