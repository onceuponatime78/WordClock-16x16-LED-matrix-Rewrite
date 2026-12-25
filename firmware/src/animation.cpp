// SPDX-License-Identifier: GPL-3.0-only
#include "animation.h"

#include <Arduino.h>
#include <string.h>
#include <strings.h>

#include "plates.h"

constexpr int RAINBOW = 11;
constexpr uint32_t RETRY_MS = 5000;

static WledFx::Settings effectSettings(const Settings &s) {
    return {s.fxId, s.fxPalette, s.fxSpeed, s.fxIntensity, s.fxC1, s.fxC2, s.fxC3,
            s.fxO1, s.fxO2, s.fxO3, {s.fxColor1, s.fxColor2, s.fxColor3}};
}

static bool same(const WledFx::Settings &a, const WledFx::Settings &b) {
    return a.effect == b.effect && a.palette == b.palette && a.speed == b.speed && a.intensity == b.intensity &&
           a.custom1 == b.custom1 && a.custom2 == b.custom2 && a.custom3 == b.custom3 && a.check1 == b.check1 &&
           a.check2 == b.check2 && a.check3 == b.check3 && !memcmp(a.colors, b.colors, sizeof(a.colors));
}

// "name@sliders;colors;palette;flags;defaults": the flag 2 stands for effects made for a matrix.
static bool isMatrixEffect(const char *info) {
    for (int i = 0; i < 3 && info; i++) {
        info = strchr(info, ';');
        if (info) info++;
    }
    return info && memchr(info, '2', strcspn(info, ";"));
}

void Animation::configure(const Settings &settings, uint32_t now) {
    const WledFx::Settings wanted = effectSettings(settings);
    if (!same(wanted, chosen)) {
        chosen = active = wanted;
        effectSince = now;
    }
    const uint32_t ms = settings.fxChange * 60000u;
    if (ms != changeMs) {
        changeMs = ms;
        effectSince = now;
        if (!ms) active = chosen;
    }
    favorites.clear();
    for (int i = 0; i < 256; i++)
        if (isFavorite(settings, i) && WledFx::info(i)) favorites.push_back(i);
}

const uint32_t *Animation::render(uint32_t now, uint32_t random) {
    if (failed && int32_t(now - retryAt) < 0) return nullptr;
    if (changeMs && now - effectSince >= changeMs) {
        effectSince = now;
        const int count = favorites.empty() ? WledFx::effectCount() : favorites.size();
        for (int i = 0; i < count; i++) {
            const int place = (random + i) % count, next = favorites.empty() ? place : favorites[place];
            const char *info = WledFx::info(next);
            if (next == active.effect || !info || (favorites.empty() && !isMatrixEffect(info))) continue;
            active.effect = next;
            WledFx::loadDefaults(active);
            if (!active.palette) active.palette = RAINBOW;
            break;
        }
    }
    const uint32_t *frame = WledFx::render(active, SIZE, SIZE);
    failed = !frame;
    retryAt = now + RETRY_MS;
    running = running || frame;
    return frame;
}

void Animation::release() {
    if (running) WledFx::release();
    running = failed = false;
}

void loadEffectDefaults(Settings &s, const Params &given) {
    WledFx::Settings fx = effectSettings(s);
    WledFx::loadDefaults(fx);
    auto use = [&given](const char *name, auto &to, auto value) {
        if (!findParam(given, name)) to = value;
    };
    use("fxPalette", s.fxPalette, fx.palette ? fx.palette : RAINBOW);
    use("fxSpeed", s.fxSpeed, fx.speed);
    use("fxIntensity", s.fxIntensity, fx.intensity);
    use("fxC1", s.fxC1, fx.custom1);
    use("fxC2", s.fxC2, fx.custom2);
    use("fxC3", s.fxC3, fx.custom3);
    use("fxO1", s.fxO1, fx.check1);
    use("fxO2", s.fxO2, fx.check2);
    use("fxO3", s.fxO3, fx.check3);
}

std::string effectName(int effect) {
    const char *info = WledFx::info(effect);
    return info ? std::string(info, strcspn(info, "@")) : "";
}

int effectByName(const std::string &name) {
    for (int i = 0; i < WledFx::effectCount(); i++)
        if (WledFx::info(i) && !strcasecmp(effectName(i).c_str(), name.c_str())) return i;
    return -1;
}
