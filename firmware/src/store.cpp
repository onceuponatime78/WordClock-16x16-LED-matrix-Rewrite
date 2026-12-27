// SPDX-License-Identifier: GPL-3.0-only
#include "store.h"

#include <Preferences.h>
#include <string.h>

#include <memory>

constexpr char NAMESPACE[] = "wordclock-gpl";
constexpr uint32_t QUIET_MS = 3000, LONGEST_MS = 15000, RETRY_MS = 600000;

static bool sameSettings(const Settings &a, const Settings &b) {
    for (int i = 0; i < fieldCount; i++)
        if (!sameField(a, b, fields[i])) return false;
    return true;
}

Settings Store::load() {
    Settings s = defaultSettings();
    Preferences flash;
    if (flash.begin(NAMESPACE, true)) {
        for (int i = 0; i < fieldCount; i++) {
            const Field &f = fields[i];
            if (!flash.isKey(f.name)) continue;
            // Values out of range, for example from another version, leave the default.
            if (f.type == Field::Text) setField(s, f, std::string(flash.getString(f.name).c_str()));
            else setField(s, f, flash.getUInt(f.name, f.standard));
        }
        flash.end();
    }
    return s;
}

void Store::changed(uint32_t now) {
    changedAt = now;
    if (!waiting) firstChangeAt = now;
    waiting = true;
    failed = false;
}

void Store::update(const Settings &current, uint32_t now) {
    if (!waiting) return;
    const uint32_t quiet = now - changedAt;
    if (failed ? quiet < RETRY_MS : quiet < QUIET_MS && now - firstChangeAt < LONGEST_MS) return;
    failed = !save(current);
    waiting = failed;
    changedAt = now;
}

// The flash itself tells what has changed: a copy for comparing would take 3 KB all the time.
bool Store::save(const Settings &current) {
    const auto saved = std::make_unique<Settings>(load());
    if (sameSettings(current, *saved)) return true;
    Preferences flash;
    if (!flash.begin(NAMESPACE, false)) return false;
    bool good = true;
    for (int i = 0; i < fieldCount; i++) {
        const Field &f = fields[i];
        if (sameField(current, *saved, f)) continue;
        if (f.type == Field::Text) good &= flash.putString(f.name, fieldText(current, f)) == strlen(fieldText(current, f));
        else good &= flash.putUInt(f.name, fieldNumber(current, f)) > 0;
    }
    flash.end();
    return good;
}

void Store::erase() {
    Preferences flash;
    if (flash.begin(NAMESPACE, false)) {
        flash.clear();
        flash.end();
    }
    waiting = failed = false;
}

std::string Store::old(const char *name) {
    Preferences flash;
    std::string text;
    if (flash.begin(NAMESPACE, true)) {
        if (flash.isKey(name)) text = flash.getString(name).c_str();
        flash.end();
    }
    return text;
}

void Store::forgetOld(const char *name) {
    Preferences flash;
    if (!flash.begin(NAMESPACE, false)) return;
    if (flash.isKey(name)) flash.remove(name);
    flash.end();
}
