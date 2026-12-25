// SPDX-License-Identifier: GPL-3.0-only
// Password, sessions and the brake against guessing. Used by the web server task only.
#pragma once
#include <stdint.h>

#include <string>

std::string randomHex(int bytes);
std::string hashPassword(const std::string &password);  // slow on purpose, about half a second

class Auth {
public:
    enum class Result { Ok, Wrong, TooEarly };

    // `stored` is the result of hashPassword()
    Result checkPassword(const std::string &password, const std::string &stored);

    std::string newSession();
    bool validSession(const std::string &id);
    void endSession(const std::string &id);
    void endAll();

private:
    struct Session {
        std::string id;
        uint32_t used = 0;
    } sessions[6];
    int failures = 0;
    uint32_t blockedSince = 0;
    std::string knownPassword, knownHash;  // the last correct one, so that Smart-Home calls are fast
};
