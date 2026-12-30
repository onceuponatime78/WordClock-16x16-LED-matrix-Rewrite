// SPDX-License-Identifier: GPL-3.0-only
#include "updates.h"

#include <stdio.h>
#include <stdlib.h>

constexpr int MAX_SIZE = 0x1E0000;  // of the partition for the firmware

static bool parseVersion(const std::string &text, int (&parts)[3]) {
    int length = 0;
    return text.size() <= 11 && text.find_first_not_of("0123456789.") == std::string::npos &&
           sscanf(text.c_str(), "%3d.%3d.%3d%n", &parts[0], &parts[1], &parts[2], &length) == 3 && size_t(length) == text.size();
}

static void addUtf8(std::string &text, unsigned code) {
    if (code < 0x80) return void(text += char(code));
    if (code < 0x800) text += char(0xc0 | code >> 6);
    else text += char(0xe0 | code >> 12), text += char(0x80 | (code >> 6 & 0x3f));
    text += char(0x80 | (code & 0x3f));
}

// The text behind "name": in a simple JSON object. A quote inside a text has a backslash, so it cannot look like a name.
static bool findText(const std::string &json, const std::string &name, std::string &text) {
    size_t at = json.find('"' + name + "\":");
    if (at == std::string::npos) return false;
    at = json.find_first_not_of(' ', at + name.size() + 3);
    if (at == std::string::npos || json[at] != '"') return false;
    text.clear();
    for (at++; at < json.size() && json[at] != '"'; at++) {
        if (json[at] != '\\') {
            text += json[at];
            continue;
        }
        if (++at >= json.size()) return false;
        if (json[at] == 'u') {
            const std::string digits = json.substr(at + 1, 4);
            if (digits.size() < 4 || digits.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) return false;
            addUtf8(text, strtoul(digits.c_str(), nullptr, 16));
            at += 4;
        } else {
            text += json[at] == 'n' ? '\n' : json[at] == 't' ? ' ' : json[at];
        }
    }
    return at < json.size();
}

bool parseRelease(const std::string &json, Release &release) {
    Release found;
    int parts[3];
    const std::string size = "\"size\":";
    const size_t at = json.find(size);
    if (!findText(json, "version", found.version) || !findText(json, "notes", found.notes) || at == std::string::npos) return false;
    found.size = atoi(json.c_str() + at + size.size());
    if (!parseVersion(found.version, parts) || found.size < 100000 || found.size > MAX_SIZE) return false;
    release = found;
    return true;
}

bool isNewer(const std::string &version, const std::string &than) {
    int a[3], b[3];
    if (!parseVersion(version, a) || !parseVersion(than, b)) return false;
    for (int i = 0; i < 3; i++)
        if (a[i] != b[i]) return a[i] > b[i];
    return false;
}

bool installsItself(const std::string &latest, const std::string &current, const std::string &tried, int hour) {
    return (hour == 3 || hour == 4) && latest != tried && isNewer(latest, current);
}

std::string updateFile(const std::string &version) { return "wordclock-" + version + "-update.bin"; }
