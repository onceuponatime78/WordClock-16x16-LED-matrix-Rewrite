// SPDX-License-Identifier: GPL-3.0-only
// Snake, Tetris and Pong on 16 x 16 LEDs. The keys come from the web page, one player per phone.
#pragma once
#include <stdint.h>

#include <deque>
#include <string>

#include "acts.h"

class Game {
public:
    enum class Kind : uint8_t { None, Snake, Tetris, Pong };
    enum class Key : uint8_t { Stop, Left, Right, Up, Down, Drop };

    static bool kindByName(const std::string &name, Kind &kind);  // "off" = None
    static bool keyByName(const std::string &name, Key &key);

    void start(Kind kind, uint32_t now, uint32_t random);
    void press(Key key, int player, uint32_t now);  // player: 0 = left, 1 = right, only for Pong
    void step(uint32_t now);                        // ends the game by itself some time after the last key
    void draw(Overlay &to, uint32_t now) const;

    bool running() const { return kind != Kind::None; }
    const char *name() const;
    std::string score() const;
    std::string takeResult();  // once after the end, otherwise empty

private:
    uint32_t chance();
    void finish(uint32_t now);

    void placeFood();
    void stepSnake(uint32_t now);

    bool fits(int piece, int turn, int row, int column) const;
    void nextPiece(uint32_t now);
    void settle(uint32_t now);
    void stepTetris(uint32_t now);

    void serve(uint32_t now, int towards);
    void stepPong(uint32_t now);

    Kind kind = Kind::None;
    uint32_t seed = 1, keyAt = 0, stepAt = 0, overAt = 0;
    bool over = false;
    int points = 0;
    std::string result;

    std::deque<uint8_t> snake;  // places row * 16 + column, the head is the first
    std::deque<Key> turns;
    Key direction = Key::Right;
    uint8_t food = 0;

    static constexpr int WELL = 10;  // columns
    uint8_t well[SIZE][WELL] = {};   // 0 = empty, otherwise piece + 1
    int piece = 0, turn = 0, row = 0, column = 0, next = 0, lines = 0;

    float ballRow = 0, ballColumn = 0, speedRow = 0, speedColumn = 0;
    float paddle[2] = {};
    int move[2] = {}, wins[2] = {};
    bool human[2] = {};
};
