// SPDX-License-Identifier: GPL-3.0-only
#include "comments.h"

#include <algorithm>

#include "reminders.h"
#include "text_tools.h"

bool parseComments(const std::string &text, std::vector<Comment> &list) {
    list.clear();
    for (size_t start = 0; start < text.size();) {
        const size_t end = std::min(text.find('\n', start), text.size());
        const std::string line = text.substr(start, end - start);
        start = end + 1;
        const size_t first = line.find(','), second = line.find(',', first + 1);
        Comment comment;
        if (first == std::string::npos || second == std::string::npos || list.size() >= MAX_COMMENTS) return false;
        if (!parseNumber(line.substr(0, first), 1, 127, comment.days) || !parseNumber(line.substr(first + 1, second - first - 1), 0, 1439, comment.minute)) return false;
        comment.text = line.substr(second + 1);
        if (comment.text.empty()) return false;
        for (const char c : comment.text)
            if (uint8_t(c) < 0x20) return false;
        list.push_back(comment);
    }
    return true;
}

bool validComments(const std::string &text) {
    std::vector<Comment> list;
    return parseComments(text, list);
}

std::string commentFor(const std::vector<Comment> &list, int day, int minute, uint32_t random) {
    static const std::string SEPARATOR = " / ";
    std::vector<std::string> choice;
    for (const Comment &comment : list) {
        if (comment.minute != minute || !(comment.days >> weekday(day) & 1)) continue;
        for (size_t start = 0;;) {
            const size_t end = comment.text.find(SEPARATOR, start);
            const std::string part = comment.text.substr(start, end == std::string::npos ? end : end - start);
            if (!part.empty()) choice.push_back(part);
            if (end == std::string::npos) break;
            start = end + SEPARATOR.size();
        }
    }
    return choice.empty() ? "" : choice[random % choice.size()];
}
