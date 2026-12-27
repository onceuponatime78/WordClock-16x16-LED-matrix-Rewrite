// SPDX-License-Identifier: GPL-3.0-only
#include "text_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    c |= 0x20;
    return c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

static std::string decodeUrl(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == '%' && i + 2 < text.size() && hexDigit(text[i + 1]) >= 0 && hexDigit(text[i + 2]) >= 0) {
            out += char(hexDigit(text[i + 1]) << 4 | hexDigit(text[i + 2]));
            i += 2;
        } else {
            out += text[i] == '+' ? ' ' : text[i];
        }
    }
    return out;
}

Params parseForm(const std::string &body) {
    Params params;
    for (size_t start = 0; start < body.size();) {
        size_t end = body.find('&', start);
        if (end == std::string::npos) end = body.size();
        const std::string pair = body.substr(start, end - start);
        const size_t equal = pair.find('=');
        if (!pair.empty())
            params.emplace_back(decodeUrl(pair.substr(0, equal)), equal == std::string::npos ? "" : decodeUrl(pair.substr(equal + 1)));
        start = end + 1;
    }
    return params;
}

const std::string *findParam(const Params &params, const char *name) {
    for (const auto &param : params)
        if (param.first == name) return &param.second;
    return nullptr;
}

std::string jsonString(const std::string &text) {
    std::string out = "\"";
    for (char c : text) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if ((unsigned char)c < 0x20 || c == 0x7f) {
            char code[8];
            snprintf(code, sizeof(code), "\\u%04x", (unsigned char)c);
            out += code;
        } else {
            out += c;
        }
    }
    return out + '"';
}

Json &Json::raw(const char *name, const std::string &json) {
    if (text.back() != '{') text += ',';
    text += jsonString(name);
    text += ':';
    text += json;
    return *this;
}

bool parseNumber(const std::string &text, int min, int max, int &value) {
    char *end;
    const long number = strtol(text.c_str(), &end, 10);
    if (text.empty() || end != text.c_str() + text.size() || number < min || number > max) return false;
    value = number;
    return true;
}

bool parseColor(const std::string &text, uint32_t &color) {
    const size_t start = !text.empty() && text[0] == '#';
    if (text.size() != start + 6) return false;
    uint32_t value = 0;
    for (size_t i = start; i < text.size(); i++) {
        const int digit = hexDigit(text[i]);
        if (digit < 0) return false;
        value = value << 4 | digit;
    }
    color = value;
    return true;
}

bool parseBool(const std::string &text, bool &value) {
    if (text == "1" || text == "on" || text == "true") value = true;
    else if (text == "0" || text == "off" || text == "false") value = false;
    else return false;
    return true;
}

std::string colorText(uint32_t color) {
    char text[8];
    snprintf(text, sizeof(text), "#%06x", (unsigned)(color & 0xffffff));
    return text;
}

bool hostAllowed(const std::string &header, const std::string &hostname) {
    std::string host = header.substr(0, header.find(':'));
    for (char &c : host)
        if (c >= 'A' && c <= 'Z') c |= 0x20;
    if (!host.empty() && host.find_first_not_of("0123456789.") == std::string::npos) return true;  // IPv4 address
    if (host.compare(0, hostname.size(), hostname) != 0) return false;
    const std::string domain = host.substr(hostname.size());
    // Reserved for local networks, and the names common routers give.
    for (const char *local : {"", ".local", ".lan", ".home", ".home.arpa", ".internal", ".localdomain", ".fritz.box"})
        if (domain == local) return true;
    return false;
}

std::string decodeBase64(const std::string &text) {
    static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    uint32_t buffer = 0;
    int bits = 0;
    for (char c : text) {
        const char *digit = c ? strchr(digits, c) : nullptr;
        if (!digit) break;
        buffer = buffer << 6 | (digit - digits);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out += char(buffer >> bits & 0xff);
        }
    }
    return out;
}

bool sameSecret(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return false;
    uint8_t difference = 0;
    for (size_t i = 0; i < a.size(); i++) difference |= a[i] ^ b[i];
    return difference == 0;
}

std::vector<uint32_t> decodeUtf8(const std::string &text) {
    std::vector<uint32_t> out;
    for (size_t i = 0; i < text.size();) {
        const unsigned char c = text[i++];
        int more = c < 0x80 ? 0 : (c & 0xE0) == 0xC0 ? 1 : (c & 0xF0) == 0xE0 ? 2 : (c & 0xF8) == 0xF0 ? 3 : -1;
        uint32_t code = more <= 0 ? c : c & (0x3f >> more);
        bool valid = more >= 0;
        for (; valid && more > 0; more--) {
            valid = i < text.size() && ((unsigned char)text[i] & 0xC0) == 0x80;
            if (valid) code = code << 6 | (text[i++] & 0x3f);
        }
        out.push_back(valid ? code : 0xFFFD);
    }
    return out;
}

std::string value(const Params &params, const char *name) {
    const std::string *text = findParam(params, name);
    return text ? *text : "";
}

constexpr size_t SESSION_LENGTH = 32, MAX_SESSIONS = 6;

std::string addSession(const std::string &list, const std::string &hash) { return (hash + list).substr(0, SESSION_LENGTH * MAX_SESSIONS); }

std::string removeSession(const std::string &list, const std::string &hash) {
    std::string rest;
    for (size_t at = 0; at + SESSION_LENGTH <= list.size(); at += SESSION_LENGTH) {
        const std::string one = list.substr(at, SESSION_LENGTH);
        if (!sameSecret(one, hash)) rest += one;
    }
    return rest;
}

bool hasSession(const std::string &list, const std::string &hash) {
    bool found = false;
    for (size_t at = 0; at + SESSION_LENGTH <= list.size(); at += SESSION_LENGTH) found |= sameSecret(list.substr(at, SESSION_LENGTH), hash);
    return found;
}
