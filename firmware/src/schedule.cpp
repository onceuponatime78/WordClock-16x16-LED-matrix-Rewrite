// SPDX-License-Identifier: GPL-3.0-only
#include "schedule.h"

#include <algorithm>

#include "reminders.h"

constexpr uint32_t DAY = 1440, WEEK = 7 * DAY;

bool parseSchedule(const std::string &text, std::vector<Plan> &list) {
    list.clear();
    for (size_t start = 0; start < text.size();) {
        const size_t end = std::min(text.find(';', start), text.size());
        std::vector<std::string> parts(1);
        for (size_t i = start; i < end; i++) {
            if (text[i] == ',') parts.emplace_back();
            else parts.back() += text[i];
        }
        start = end + 1;
        Plan plan;
        if (parts.size() != 5 || list.size() >= MAX_PLANS) return false;
        if (!parseNumber(parts[0], 1, 127, plan.days) || !parseNumber(parts[1], 0, DAY - 1, plan.minute)) return false;
        const std::string &display = parts[2], &effect = parts[3], &color = parts[4];
        int number;
        uint32_t value;
        if (!display.empty()) {
            if (!parseNumber(display, 0, 1, number)) return false;
            plan.changes.emplace_back("on", display);
        }
        if (effect == "off") {
            plan.changes.emplace_back("fx", "0");
        } else if (!effect.empty()) {
            if (!parseNumber(effect, 0, 255, number)) return false;
            plan.changes.emplace_back("fx", "1");
            plan.changes.emplace_back("fxId", effect);
        }
        if (!color.empty()) {
            if (!parseColor(color, value)) return false;
            for (const char *name : {"wordDay", "wordNight"}) plan.changes.emplace_back(name, color);
            plan.changes.emplace_back("random", "0");
        }
        if (plan.changes.empty()) return false;
        list.push_back(plan);
    }
    return true;
}

bool validSchedule(const std::string &text) {
    std::vector<Plan> list;
    return parseSchedule(text, list);
}

Params dueChanges(const std::vector<Plan> &list, uint32_t last, uint32_t now) {
    std::vector<std::pair<uint32_t, const Plan *>> due;
    if (now > last + WEEK) last = now - WEEK;
    for (uint32_t day = last / DAY; day <= now / DAY; day++)
        for (const Plan &plan : list) {
            const uint32_t at = day * DAY + plan.minute;
            if (at > last && at <= now && plan.days >> weekday(day) & 1) due.emplace_back(at, &plan);
        }
    std::stable_sort(due.begin(), due.end(), [](const auto &a, const auto &b) { return a.first < b.first; });
    Params all;
    for (const auto &entry : due)
        for (const auto &change : entry.second->changes) {
            const auto old = std::find_if(all.begin(), all.end(), [&](const auto &known) { return known.first == change.first; });
            if (old == all.end()) all.push_back(change);
            else old->second = change.second;
        }
    return all;
}
