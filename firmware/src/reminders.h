// SPDX-License-Identifier: GPL-3.0-only
// The calendar: extra words that light up by themselves, for example on the evening before the trash is collected.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

// Stored as text: "word,every,date,from,to,color", several separated by ';'.
// "GARBAGE,2,20261229,-360,540,ffd400": every 2 weeks from 29 December 2026 on, from 18:00 on the evening before until 9:00.
struct Reminder {
    static constexpr int ONCE = 0, YEARLY = 12;  // 1..4 = weeks

    std::string word;  // name of the extra word; stays stored if the plate does not have it
    int every;
    int day;       // first date, days since 1970
    int from, to;  // minutes, 0 = midnight at the beginning of the day, negative = the day before
    uint32_t color;

    bool activeAt(int today, int minuteOfDay) const { return forToday(today, minuteOfDay) || forTomorrow(today, minuteOfDay); }
    bool forToday(int today, int minuteOfDay) const;
    bool forTomorrow(int today, int minuteOfDay) const;  // on the day before
};

constexpr int MAX_REMINDERS = 12;

int dayNumber(int year, int month, int day);  // days since 1970
void dateOf(int number, int &year, int &month, int &day);
inline int weekday(int day) { return (day + 3) % 7; }  // 0 = Monday
bool parseReminders(const std::string &text, std::vector<Reminder> &list);
bool validReminders(const std::string &text);
