// SPDX-License-Identifier: GPL-3.0-only
// Text helpers for the web interface.
#pragma once
#include <stdint.h>

#include <string>
#include <utility>
#include <vector>

using Params = std::vector<std::pair<std::string, std::string>>;

Params parseForm(const std::string &body);  // a=b&c=d, URL encoded
const std::string *findParam(const Params &params, const char *name);
std::string value(const Params &params, const char *name);  // empty if it is missing

std::string jsonString(const std::string &text);  // with quotes

// Writes one JSON object.
class Json {
public:
    Json &add(const char *name, const std::string &value) { return raw(name, jsonString(value)); }
    Json &add(const char *name, const char *value) { return raw(name, jsonString(value)); }
    Json &add(const char *name, bool value) { return raw(name, value ? "true" : "false"); }
    Json &add(const char *name, int value) { return raw(name, std::to_string(value)); }
    Json &raw(const char *name, const std::string &json);
    Json &open(const char *name) { return raw(name, "{"); }  // everything up to close() belongs to this object
    Json &close() { text += '}'; return *this; }
    std::string str() const { return text + '}'; }
    std::string take() { return std::move(text += '}'); }  // without a copy, the object cannot be used any more
    void reserve(size_t size) { text.reserve(size); }
    size_t size() const { return text.size(); }

private:
    std::string text = "{";
};

bool parseNumber(const std::string &text, int min, int max, int &value);
bool parseColor(const std::string &text, uint32_t &color);  // RRGGBB, with or without '#'
bool parseBool(const std::string &text, bool &value);       // 0/1, off/on, false/true
std::string colorText(uint32_t color);                      // #rrggbb

// Protection against DNS rebinding: only addresses and names that cannot belong to a foreign domain.
bool hostAllowed(const std::string &host, const std::string &hostname);

std::string decodeBase64(const std::string &text);
bool sameSecret(const std::string &a, const std::string &b);  // time does not depend on the content

// The browsers that are signed in: up to six hashes of 32 characters each, the newest first.
std::string addSession(const std::string &list, const std::string &hash);  // the oldest one makes room
std::string removeSession(const std::string &list, const std::string &hash);
bool hasSession(const std::string &list, const std::string &hash);
std::vector<uint32_t> decodeUtf8(const std::string &text);    // invalid bytes become U+FFFD
