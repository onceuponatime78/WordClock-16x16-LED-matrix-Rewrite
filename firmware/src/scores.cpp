// SPDX-License-Identifier: GPL-3.0-only
#include "scores.h"

#include <algorithm>

#include "text_tools.h"

constexpr int PLACES = 3, MAX_POINTS = 99999;

std::vector<Score> parseScores(const std::string &text) {
    std::vector<Score> list;
    for (size_t start = 0; start < text.size();) {
        const size_t end = std::min(text.find(';', start), text.size());
        const std::string part = text.substr(start, end - start);
        start = end + 1;
        const size_t first = part.find(','), second = part.find(',', first + 1);
        Score score;
        if (first == std::string::npos || second == std::string::npos || !parseNumber(part.substr(second + 1), 1, MAX_POINTS, score.points)) continue;
        score.game = part.substr(0, first);
        score.name = part.substr(first + 1, second - first - 1);
        list.push_back(score);
    }
    return list;
}

static std::string scoreText(const std::vector<Score> &list) {
    std::string text;
    for (const Score &score : list) text += (text.empty() ? "" : ";") + score.game + ',' + score.name + ',' + std::to_string(score.points);
    return text;
}

int addScore(std::string &text, const std::string &game, int points) {
    std::vector<Score> list = parseScores(text);
    int place = 0;
    size_t at = 0, last = 0;
    int count = 0;
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i].game != game) continue;
        count++;
        last = i;
        if (list[i].points >= points) place = count, at = i + 1;
    }
    if (points < 1 || place >= PLACES) return -1;
    if (count >= PLACES) list.erase(list.begin() + last);  // behind the new place
    for (Score &score : list)
        if (score.name == NO_NAME) score.name = "---";  // nobody has claimed it
    list.insert(list.begin() + at, {game, NO_NAME, std::min(points, MAX_POINTS)});
    text = scoreText(list);
    return place;
}

bool nameScore(std::string &text, const std::string &name) {
    std::string initials;
    for (const char c : name) initials += c >= 'a' && c <= 'z' ? char(c - 'a' + 'A') : c;
    if (initials.empty() || initials.size() > 3 || initials.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != std::string::npos) return false;
    std::vector<Score> list = parseScores(text);
    const auto found = std::find_if(list.begin(), list.end(), [](const Score &score) { return score.name == NO_NAME; });
    if (found == list.end()) return false;
    found->name = initials;
    text = scoreText(list);
    return true;
}
