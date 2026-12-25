// SPDX-License-Identifier: GPL-3.0-only
#include "auth.h"

#include <Arduino.h>
#include <PBKDF2_HMACBuilder.h>
#include <SHA2Builder.h>
#include <esp_random.h>

#include "text_tools.h"

constexpr int ITERATIONS = 8000;

std::string randomHex(int bytes) {
    std::string out;
    char digits[3];
    for (int i = 0; i < bytes; i++) {
        snprintf(digits, sizeof(digits), "%02x", (unsigned)(esp_random() & 0xff));
        out += digits;
    }
    return out;
}

static std::string derive(const std::string &password, const std::string &salt, int iterations) {
    SHA256Builder sha;
    PBKDF2_HMACBuilder key(&sha, password.c_str(), salt.c_str(), iterations);
    key.calculate();
    return key.toString().c_str();
}

// "iterations$salt$key"
std::string hashPassword(const std::string &password) {
    const std::string salt = randomHex(16);
    return std::to_string(ITERATIONS) + '$' + salt + '$' + derive(password, salt, ITERATIONS);
}

static std::string sha256(const std::string &text) {
    SHA256Builder sha;
    sha.begin();
    sha.add(reinterpret_cast<const uint8_t *>(text.data()), text.size());
    sha.calculate();
    return sha.toString().c_str();
}

static std::string quickHash(const std::string &text) {
    static const std::string salt = randomHex(16);  // new after every start
    return sha256(salt + text);
}

// The id is long and random, so a fast hash is enough.
std::string hashSession(const std::string &id) { return sha256(id).substr(0, 32); }

Auth::Result Auth::checkPassword(const std::string &password, const std::string &stored) {
    const std::string quick = quickHash(password);
    if (stored == knownHash && sameSecret(quick, knownPassword)) return Result::Ok;

    const uint32_t wait = failures ? min(1000u << min(failures - 1, 5), 30000u) : 0;
    if (millis() - blockedSince < wait) return Result::TooEarly;

    const size_t first = stored.find('$'), second = stored.find('$', first + 1);
    if (first == std::string::npos || second == std::string::npos) return Result::Wrong;
    const std::string salt = stored.substr(first + 1, second - first - 1);
    const std::string key = password.empty() ? "" : derive(password, salt, atoi(stored.c_str()));
    if (key.empty() || !sameSecret(key, stored.substr(second + 1))) {
        failures++;
        blockedSince = millis();
        return Result::Wrong;
    }
    failures = 0;
    knownHash = stored;
    knownPassword = quick;
    return Result::Ok;
}
