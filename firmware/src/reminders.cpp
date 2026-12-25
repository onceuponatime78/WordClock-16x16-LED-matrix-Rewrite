// SPDX-License-Identifier: GPL-3.0-only
#include "reminders.h"

#include "text_tools.h"

constexpr int MINUTES_PER_DAY = 1440;

// Howard Hinnant, http://howardhinnant.github.io/date_algorithms.html (public domain)
int dayNumber(int year, int month, int day) {
    year -= month <= 2;
    const int era = year / 400, yearOfEra = year - era * 400;
    const int dayOfYear = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    return era * 146097 + yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear - 719468;
}

static void dateOf(int number, int &year, int &month, int &day) {
    number += 719468;
    const int era = number / 146097, dayOfEra = number - era * 146097;
    const int yearOfEra = (dayOfEra - dayOfEra / 1460 + dayOfEra / 36524 - dayOfEra / 146096) / 365;
    const int dayOfYear = dayOfEra - (365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100);
    const int shifted = (5 * dayOfYear + 2) / 153;
    day = dayOfYear - (153 * shifted + 2) / 5 + 1;
    month = shifted + (shifted < 10 ? 3 : -9);
    year = yearOfEra + era * 400 + (month <= 2);
}

static bool isOn(const Reminder &reminder, int day) {
    if (reminder.every == Reminder::ONCE) return day == reminder.day;
    if (reminder.every != Reminder::YEARLY) return day >= reminder.day && (day - reminder.day) % (7 * reminder.every) == 0;
    int year, month, date, thisYear, ignored;
    dateOf(reminder.day, year, month, date);
    dateOf(day, thisYear, ignored, ignored);
    if (month == 2 && date == 29 && dayNumber(thisYear, 3, 1) - dayNumber(thisYear, 2, 28) == 1) date = 28;
    return day == dayNumber(thisYear, month, date);
}

bool Reminder::activeAt(int today, int minuteOfDay) const {
    return (minuteOfDay >= from && minuteOfDay < to && isOn(*this, today)) ||
           (minuteOfDay - MINUTES_PER_DAY >= from && minuteOfDay - MINUTES_PER_DAY < to && isOn(*this, today + 1));
}

static std::vector<std::string> split(const std::string &text, char separator) {
    std::vector<std::string> parts;
    for (size_t start = 0;;) {
        const size_t end = text.find(separator, start);
        parts.push_back(text.substr(start, end == std::string::npos ? end : end - start));
        if (end == std::string::npos) return parts;
        start = end + 1;
    }
}

bool parseReminders(const std::string &text, std::vector<Reminder> &list) {
    list.clear();
    if (text.empty()) return true;
    for (const std::string &entry : split(text, ';')) {
        const std::vector<std::string> parts = split(entry, ',');
        Reminder r;
        int date;
        if (parts.size() != 6 || parts[0].empty() || list.size() >= MAX_REMINDERS) return false;
        r.word = parts[0];
        for (const char c : r.word)
            if (uint8_t(c) < 0x20) return false;
        if (!parseNumber(parts[1], 0, 12, r.every) || (r.every > 4 && r.every != Reminder::YEARLY)) return false;
        if (!parseNumber(parts[2], 19000101, 20991231, date)) return false;
        const int year = date / 10000, month = date / 100 % 100, day = date % 100;
        r.day = dayNumber(year, month, day);
        int y = 0, m = 0, d = 0;
        if (month >= 1 && month <= 12) dateOf(r.day, y, m, d);
        if (y != year || m != month || d != day) return false;  // 31 February
        if (!parseNumber(parts[3], -MINUTES_PER_DAY, MINUTES_PER_DAY - 1, r.from) || !parseNumber(parts[4], -MINUTES_PER_DAY, MINUTES_PER_DAY, r.to) || r.from >= r.to) return false;
        if (!parseColor(parts[5], r.color)) return false;
        list.push_back(r);
    }
    return true;
}

bool validReminders(const std::string &text) {
    std::vector<Reminder> list;
    return parseReminders(text, list);
}
