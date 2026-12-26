// SPDX-License-Identifier: GPL-3.0-only
#include "games.h"

#include <math.h>
#include <string.h>

#include <algorithm>

constexpr uint32_t IDLE_MS = 60000, OVER_MS = 1800;
constexpr int CELLS = SIZE * SIZE;

bool Game::kindByName(const std::string &name, Kind &kind) {
    static const char *const names[] = {"off", "snake", "tetris", "pong"};
    for (int i = 0; i < 4; i++)
        if (name == names[i]) return kind = Kind(i), true;
    return false;
}

bool Game::keyByName(const std::string &name, Key &key) {
    static const char *const names[] = {"stop", "left", "right", "up", "down", "drop"};
    for (int i = 0; i < 6; i++)
        if (name == names[i]) return key = Key(i), true;
    return false;
}

const char *Game::name() const {
    static const char *const names[] = {"", "snake", "tetris", "pong"};
    return names[int(kind)];
}

std::string Game::score() const {
    if (kind == Kind::None) return "";
    return kind == Kind::Pong ? std::to_string(wins[0]) + ":" + std::to_string(wins[1]) : std::to_string(points);
}

std::string Game::takeResult() {
    std::string text;
    text.swap(result);
    return text;
}

uint32_t Game::chance() {
    seed = seed * 1664525u + 1013904223u;
    return seed >> 8;
}

void Game::start(Kind wanted, uint32_t now, uint32_t random) {
    kind = wanted;
    seed = random;
    keyAt = stepAt = now;
    over = false;
    points = lines = 0;
    result.clear();
    snake.clear();
    turns.clear();
    if (kind == Kind::Snake) {
        for (int i = 0; i < 4; i++) snake.push_back(8 * SIZE + 6 - i);
        direction = Key::Right;
        placeFood();
    } else if (kind == Kind::Tetris) {
        memset(well, 0, sizeof(well));
        next = chance() % 7;
        nextPiece(now);
    } else if (kind == Kind::Pong) {
        for (int i = 0; i < 2; i++) paddle[i] = 6, move[i] = wins[i] = 0, human[i] = false;
        serve(now, chance() % 2);
    }
}

void Game::finish(uint32_t now) {
    over = true;
    overAt = now;
}

void Game::step(uint32_t now) {
    if (kind == Kind::None) return;
    if (over) {
        if (now - overAt < OVER_MS) return;
        result = score();
        kind = Kind::None;
        return;
    }
    if (now - keyAt > IDLE_MS && int32_t(now - keyAt) > 0) {  // everybody has gone
        kind = Kind::None;
        return;
    }
    if (kind == Kind::Snake) stepSnake(now);
    if (kind == Kind::Tetris) stepTetris(now);
    if (kind == Kind::Pong) stepPong(now);
}

void Game::press(Key key, int player, uint32_t now) {
    if (kind == Kind::None || over) return;
    keyAt = now;
    if (kind == Kind::Snake) {
        if (key == Key::Stop || key == Key::Drop) return;
        const Key before = turns.empty() ? direction : turns.back();
        const auto upright = [](Key k) { return k == Key::Up || k == Key::Down; };
        if (upright(before) != upright(key) && turns.size() < 3) turns.push_back(key);  // it cannot turn round on the spot
    } else if (kind == Kind::Pong) {
        human[player] = true;
        move[player] = key == Key::Up ? -1 : key == Key::Down ? 1 : 0;
    } else if (key == Key::Left || key == Key::Right) {
        const int side = key == Key::Left ? -1 : 1;
        if (fits(piece, turn, row, column + side)) column += side;
    } else if (key == Key::Up) {
        for (const int side : {0, -1, 1, -2, 2}) {  // moves away from a wall if necessary
            if (!fits(piece, (turn + 1) % 4, row, column + side)) continue;
            turn = (turn + 1) % 4;
            column += side;
            break;
        }
    } else if (key == Key::Down) {
        if (fits(piece, turn, row + 1, column)) row++, stepAt = now;
    } else if (key == Key::Drop) {
        while (fits(piece, turn, row + 1, column)) row++;
        settle(now);
    }
}

// ---------------------------------------------------------------- Snake

void Game::placeFood() {
    if (snake.size() >= CELLS) return;
    do food = chance() % CELLS;
    while (std::find(snake.begin(), snake.end(), food) != snake.end());
}

void Game::stepSnake(uint32_t now) {
    const uint32_t pause = std::max(110, 260 - 4 * int(snake.size()));
    if (now - stepAt < pause) return;
    stepAt = now;
    if (!turns.empty()) {
        direction = turns.front();
        turns.pop_front();
    }
    int y = snake.front() / SIZE, x = snake.front() % SIZE;
    if (direction == Key::Left) x--;
    if (direction == Key::Right) x++;
    if (direction == Key::Up) y--;
    if (direction == Key::Down) y++;
    const uint8_t head = (y & (SIZE - 1)) * SIZE + (x & (SIZE - 1));  // leaves at one side and comes back at the other
    const bool eats = head == food;
    if (!eats) snake.pop_back();
    if (std::find(snake.begin(), snake.end(), head) != snake.end()) {
        snake.push_front(head);
        return finish(now);
    }
    snake.push_front(head);
    if (!eats) return;
    points++;
    if (snake.size() >= CELLS) return finish(now);
    placeFood();
}

// ---------------------------------------------------------------- Tetris

static const uint8_t PIECES[7][4][2] = {  // row and column of the four blocks in a square of 4 x 4 or 3 x 3
    {{1, 0}, {1, 1}, {1, 2}, {1, 3}}, {{0, 0}, {0, 1}, {1, 0}, {1, 1}}, {{0, 1}, {1, 0}, {1, 1}, {1, 2}}, {{0, 1}, {0, 2}, {1, 0}, {1, 1}},
    {{0, 0}, {0, 1}, {1, 1}, {1, 2}}, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}, {{0, 2}, {1, 0}, {1, 1}, {1, 2}}};
static const uint32_t PIECE_COLORS[7] = {0x26d9ff, 0xffd400, 0xb04dff, 0x35e05a, 0xff3b30, 0x3d6bff, 0xff8c1a};

static void blockAt(int piece, int turn, int block, int &y, int &x) {
    const int size = piece == 0 ? 4 : piece == 1 ? 2 : 3;
    y = PIECES[piece][block][0];
    x = PIECES[piece][block][1];
    for (int i = 0; i < turn; i++) {
        const int old = y;
        y = x;
        x = size - 1 - old;
    }
}

bool Game::fits(int piece, int turn, int row, int column) const {
    for (int i = 0; i < 4; i++) {
        int y, x;
        blockAt(piece, turn, i, y, x);
        y += row, x += column;
        if (x < 0 || x >= WELL || y >= SIZE || (y >= 0 && well[y][x])) return false;
    }
    return true;
}

void Game::nextPiece(uint32_t now) {
    piece = next;
    next = chance() % 7;
    turn = row = 0;
    column = piece == 1 ? 4 : 3;
    stepAt = now;
    if (!fits(piece, turn, row, column)) finish(now);
}

void Game::settle(uint32_t now) {
    for (int i = 0; i < 4; i++) {
        int y, x;
        blockAt(piece, turn, i, y, x);
        if (y + row >= 0) well[y + row][x + column] = piece + 1;
    }
    int full = 0;
    for (int y = SIZE - 1; y >= 0; y--) {
        if (std::all_of(well[y], well[y] + WELL, [](uint8_t cell) { return cell != 0; })) {
            full++;
            continue;
        }
        if (full) memcpy(well[y + full], well[y], WELL);
    }
    memset(well, 0, size_t(full) * WELL);
    static const int WORTH[] = {0, 1, 3, 5, 8};
    lines += full;
    points += WORTH[full];
    nextPiece(now);
}

void Game::stepTetris(uint32_t now) {
    const uint32_t pause = std::max(140, 750 - lines / 4 * 70);
    if (now - stepAt < pause) return;
    stepAt = now;
    if (fits(piece, turn, row + 1, column)) row++;
    else settle(now);
}

// ---------------------------------------------------------------- Pong

constexpr int PADDLE = 4, WINS = 5;
constexpr uint32_t PONG_STEP_MS = 20, SERVE_MS = 1100;

void Game::serve(uint32_t now, int towards) {
    ballRow = 5 + chance() % 6;
    ballColumn = 7.5f;
    speedColumn = towards ? 0.15f : -0.15f;  // per step
    speedRow = (int(chance() % 9) - 4) * 0.02f;
    stepAt = now + SERVE_MS;
}

void Game::stepPong(uint32_t now) {
    if (int32_t(now - stepAt) > 1000) stepAt = now;  // after a pause do not catch up
    while (int32_t(now - stepAt) >= int32_t(PONG_STEP_MS)) {
        stepAt += PONG_STEP_MS;
        for (int side = 0; side < 2; side++) {
            float way = move[side] * 0.28f;
            if (!human[side]) {  // the clock plays, a little too slowly to win every ball
                const bool coming = side ? speedColumn > 0 : speedColumn < 0;
                const float aim = (coming ? ballRow : 7.5f) - (PADDLE - 1) / 2.0f - paddle[side];
                way = std::min(std::max(aim, -0.13f), 0.13f);
            }
            paddle[side] = std::min(std::max(paddle[side] + way, 0.0f), float(SIZE - PADDLE));
        }
        ballRow += speedRow;
        ballColumn += speedColumn;
        if (ballRow < 0) ballRow = -ballRow, speedRow = -speedRow;
        if (ballRow > SIZE - 1) ballRow = 2 * (SIZE - 1) - ballRow, speedRow = -speedRow;
        const int side = speedColumn > 0;
        if (side ? ballColumn >= SIZE - 2 : ballColumn <= 1) {
            const float hit = ballRow - paddle[side];
            if (hit > -0.8f && hit < PADDLE - 0.2f) {
                speedColumn = -speedColumn * (fabsf(speedColumn) < 0.4f ? 1.06f : 1);
                speedRow += (hit - (PADDLE - 1) / 2.0f) * 0.06f;
                speedRow = std::min(std::max(speedRow, -0.3f), 0.3f);
                ballColumn = side ? SIZE - 2 : 1;
            } else if (side ? ballColumn > SIZE - 0.5f : ballColumn < -0.5f) {
                if (++wins[1 - side] >= WINS) return finish(now);
                return serve(now, side);
            }
        }
    }
}

// ---------------------------------------------------------------- picture

void Game::draw(Overlay &to, uint32_t now) const {
    to.fill(0, 255);
    if (over && (now - overAt) / 220 % 2) return;  // blinks at the end
    if (kind == Kind::Snake) {
        for (size_t i = snake.size(); i-- > 0;) to.set(snake[i] / SIZE, snake[i] % SIZE, i ? (i % 2 ? 0x1fa844 : 0x2bd45a) : 0xd8ff5e);
        to.set(food / SIZE, food % SIZE, now / 300 % 2 ? 0xff2d2d : 0xff6a4a);
    } else if (kind == Kind::Tetris) {
        for (int y = 0; y < SIZE; y++) {
            for (int x = 0; x < WELL; x++)
                if (well[y][x]) to.set(y, x, PIECE_COLORS[well[y][x] - 1]);
            to.set(y, WELL, 0x5a5a5a);
        }
        for (int i = 0; i < 4; i++) {
            int y, x;
            blockAt(piece, turn, i, y, x);
            to.set(y + row, x + column, PIECE_COLORS[piece]);
            blockAt(next, 0, i, y, x);
            to.set(y + 1, x + WELL + 2, PIECE_COLORS[next]);
        }
    } else if (kind == Kind::Pong) {
        for (int y = 1; y < SIZE; y += 3) to.set(y, 7, 0x303030), to.set(y, 8, 0x303030);
        for (int i = 0; i < wins[0]; i++) to.set(0, 1 + i, 0x7a4a10);
        for (int i = 0; i < wins[1]; i++) to.set(0, SIZE - 2 - i, 0x105a7a);
        for (int i = 0; i < PADDLE; i++) {
            to.set(lroundf(paddle[0]) + i, 0, 0xff9a3d);
            to.set(lroundf(paddle[1]) + i, SIZE - 1, 0x3dc4ff);
        }
        to.set(lroundf(ballRow), lroundf(ballColumn), 0xffffff);
    }
}
