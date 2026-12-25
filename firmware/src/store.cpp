// SPDX-License-Identifier: GPL-3.0-only
#include "store.h"

#include <Preferences.h>

constexpr char NAMESPACE[] = "wordclock-gpl";
constexpr uint32_t QUIET_MS = 3000, LONGEST_MS = 15000;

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
    saved = latest = s;
    return s;
}

void Store::update(const Settings &current, uint32_t now) {
    if (!sameSettings(current, latest)) {
        latest = current;
        changedAt = now;
        if (!waiting) firstChangeAt = now;
        waiting = true;
    }
    if (waiting && (now - changedAt >= QUIET_MS || now - firstChangeAt >= LONGEST_MS)) save(current);
}

void Store::save(const Settings &current) {
    waiting = false;
    latest = current;
    if (sameSettings(current, saved)) return;
    Preferences flash;
    if (!flash.begin(NAMESPACE, false)) return;
    for (int i = 0; i < fieldCount; i++) {
        const Field &f = fields[i];
        if (sameField(current, saved, f)) continue;
        if (f.type == Field::Text) flash.putString(f.name, fieldText(current, f));
        else flash.putUInt(f.name, fieldNumber(current, f));
    }
    flash.end();
    saved = current;
}

void Store::erase() {
    Preferences flash;
    if (flash.begin(NAMESPACE, false)) {
        flash.clear();
        flash.end();
    }
    saved = latest = defaultSettings();
    waiting = false;
}
