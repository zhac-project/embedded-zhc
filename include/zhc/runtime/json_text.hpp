// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Long text and object values (round 2026-12-07 C10).
//
// From the device: a from-zigbee converter may emit a StringRef of up to kTextMax bytes. It must point at a
// converter-owned buffer that lives until the dispatch returns (the hub copies it in the same call; only the radio
// task decodes). Declare it `static char buf[kTextMax + 1];` WITHOUT an initialiser: it then lands in .bss, which the
// hub places in PSRAM; an initialised buffer lands in internal RAM. A text that is JSON (a z2m list or composite
// expose) starts with kJsonTextMark; the JSON after the mark must be an object or an array. The hub strips the mark
// and publishes the value as JSON (WS, REST, MQTT), or as its text when it does not parse.
//
// To the device: an object or array value of a set arrives as a StringRef holding its compact JSON text (over MQTT
// any text arrives the same way). The hub refuses texts of 1,024 bytes or more before a converter sees them, but a
// converter still bounds what it reads (json_parse takes a cap) and refuses (returns false) what it cannot use.
//
// The reader below works in place on that text: no allocation, nesting bounded by kJsonMaxDepth.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace zhc {

inline constexpr char        kJsonTextMark = '\x1D';   // zap_common kZclJsonMark
inline constexpr std::size_t kTextMax      = 1023;     // bytes of text, without the terminating NUL
inline constexpr int         kJsonMaxDepth = 8;

// One JSON value inside a text: [p, p + n).
struct JsonSpan {
    const char* p = nullptr;
    std::size_t n = 0;
    char kind() const { return n ? p[0] : '\0'; }   // '{' '[' '"' 't' 'f' 'n', or a number's first character
};

namespace json_detail {
inline const char* ws(const char* p, const char* e) {
    while (p < e && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) ++p;
    return p;
}
inline bool hex4(const char* p, const char* e, unsigned& v) {
    if (e - p < 4) return false;
    v = 0;
    for (int i = 0; i < 4; ++i) {
        const char c = p[i];
        v <<= 4;
        if (c >= '0' && c <= '9') v |= unsigned(c - '0');
        else if (c >= 'a' && c <= 'f') v |= unsigned(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') v |= unsigned(c - 'A' + 10);
        else return false;
    }
    return true;
}
inline const char* skip_string(const char* p, const char* e) {   // p at the opening quote
    for (++p; p < e; ++p) {
        const unsigned char c = static_cast<unsigned char>(*p);
        if (c == '"') return p + 1;
        if (c < 0x20) return nullptr;
        if (c == '\\') {
            if (++p >= e) return nullptr;
            unsigned u = 0;
            if (*p == 'u') { if (!hex4(p + 1, e, u)) return nullptr; p += 4; }
            else if (!std::strchr("\"\\/bfnrt", *p)) return nullptr;
        }
    }
    return nullptr;
}
inline const char* skip_number(const char* p, const char* e) {
    const char* q = p;
    if (q < e && *q == '-') ++q;
    if (q >= e || *q < '0' || *q > '9') return nullptr;
    if (*q == '0') ++q; else while (q < e && *q >= '0' && *q <= '9') ++q;
    if (q < e && *q == '.') {
        if (++q >= e || *q < '0' || *q > '9') return nullptr;
        while (q < e && *q >= '0' && *q <= '9') ++q;
    }
    if (q < e && (*q == 'e' || *q == 'E')) {
        ++q;
        if (q < e && (*q == '+' || *q == '-')) ++q;
        if (q >= e || *q < '0' || *q > '9') return nullptr;
        while (q < e && *q >= '0' && *q <= '9') ++q;
    }
    return q;
}
// The end of the value at p (no leading whitespace), nullptr when it is not one whole JSON value.
inline const char* skip(const char* p, const char* e, int depth) {
    if (p >= e) return nullptr;
    switch (*p) {
        case '"': return skip_string(p, e);
        case 't': return e - p >= 4 && !std::strncmp(p, "true", 4) ? p + 4 : nullptr;
        case 'f': return e - p >= 5 && !std::strncmp(p, "false", 5) ? p + 5 : nullptr;
        case 'n': return e - p >= 4 && !std::strncmp(p, "null", 4) ? p + 4 : nullptr;
        case '{': case '[': {
            if (depth >= kJsonMaxDepth) return nullptr;
            const bool obj = *p == '{';
            const char close = obj ? '}' : ']';
            p = ws(p + 1, e);
            if (p < e && *p == close) return p + 1;
            for (;;) {
                if (obj) {
                    if (p >= e || *p != '"' || !(p = skip_string(p, e))) return nullptr;
                    p = ws(p, e);
                    if (p >= e || *p != ':') return nullptr;
                    p = ws(p + 1, e);
                }
                if (!(p = skip(p, e, depth + 1))) return nullptr;
                p = ws(p, e);
                if (p >= e) return nullptr;
                if (*p == close) return p + 1;
                if (*p != ',') return nullptr;
                p = ws(p + 1, e);
            }
        }
        default: return skip_number(p, e);
    }
}
}  // namespace json_detail

// The text (at most cap - 1 bytes before its NUL) as one JSON value, surrounding whitespace allowed.
// json_member / json_at expect spans json_parse (or they) returned; a hand-made span over malformed text gives false.
inline bool json_parse(const char* text, std::size_t cap, JsonSpan& out) {
    if (!text) return false;
    const std::size_t len = ::strnlen(text, cap);
    if (len >= cap) return false;
    const char* e = text + len;
    const char* p = json_detail::ws(text, e);
    const char* end = json_detail::skip(p, e, 0);
    if (!end || json_detail::ws(end, e) != e) return false;
    out = JsonSpan{p, static_cast<std::size_t>(end - p)};
    return true;
}

// A JSON string's content, unescaped into buf (NUL-terminated); false when not a string or it does not fit.
inline bool json_string(JsonSpan v, char* buf, std::size_t cap) {
    if (v.kind() != '"' || cap == 0) return false;
    const char* p = v.p + 1;
    const char* e = v.p + v.n - 1;   // the closing quote
    std::size_t o = 0;
    const auto put = [&](char c) { if (o + 1 >= cap) return false; buf[o++] = c; return true; };
    while (p < e) {
        char c = *p++;
        if (c == '\\') {
            c = *p++;
            if (c == 'u') {
                unsigned u = 0;
                if (!json_detail::hex4(p, e, u) || (u >= 0xD800 && u <= 0xDFFF) || u == 0) return false;
                p += 4;
                if (u < 0x80) { if (!put(char(u))) return false; }
                else if (u < 0x800) { if (!put(char(0xC0 | (u >> 6))) || !put(char(0x80 | (u & 0x3F)))) return false; }
                else if (!put(char(0xE0 | (u >> 12))) || !put(char(0x80 | ((u >> 6) & 0x3F))) ||
                         !put(char(0x80 | (u & 0x3F)))) return false;
                continue;
            }
            c = c == 'b' ? '\b' : c == 'f' ? '\f' : c == 'n' ? '\n' : c == 'r' ? '\r' : c == 't' ? '\t' : c;
        }
        if (!put(c)) return false;
    }
    buf[o] = '\0';
    return true;
}

// The member `key` of an object (the last one when repeated, as JSON.parse); false when absent or not an object.
inline bool json_member(JsonSpan obj, const char* key, JsonSpan& out) {
    if (obj.kind() != '{') return false;
    const char* e = obj.p + obj.n;
    const char* p = json_detail::ws(obj.p + 1, e);
    bool found = false;
    while (p < e && *p == '"') {
        const char* k_end = json_detail::skip_string(p, e);
        if (!k_end) return false;   // a hand-made span over malformed text
        const char* colon = json_detail::ws(k_end, e);
        if (colon >= e || *colon != ':') return false;
        char k[48];
        const bool match = json_string(JsonSpan{p, static_cast<std::size_t>(k_end - p)}, k, sizeof k) &&
                           !std::strcmp(k, key);
        p = json_detail::ws(colon + 1, e);
        const char* v_end = json_detail::skip(p, e, 1);
        if (!v_end) return false;
        if (match) { out = JsonSpan{p, static_cast<std::size_t>(v_end - p)}; found = true; }
        p = json_detail::ws(v_end, e);
        if (p < e && *p == ',') p = json_detail::ws(p + 1, e);
    }
    return found;
}

// Element i of an array; false when absent or not an array.
inline bool json_at(JsonSpan arr, std::size_t i, JsonSpan& out) {
    if (arr.kind() != '[') return false;
    const char* e = arr.p + arr.n;
    const char* p = json_detail::ws(arr.p + 1, e);
    for (std::size_t k = 0; p < e && *p != ']'; ++k) {
        const char* v_end = json_detail::skip(p, e, 1);
        if (!v_end) return false;   // a hand-made span over malformed text
        if (k == i) { out = JsonSpan{p, static_cast<std::size_t>(v_end - p)}; return true; }
        p = json_detail::ws(v_end, e);
        if (p < e && *p == ',') p = json_detail::ws(p + 1, e);
    }
    return false;
}
inline std::size_t json_count(JsonSpan arr) {
    std::size_t n = 0;
    JsonSpan v;
    while (json_at(arr, n, v)) ++n;
    return n;
}

inline bool json_number(JsonSpan v, double& out) {
    const char k = v.kind();
    if (k != '-' && (k < '0' || k > '9')) return false;
    char b[40];
    if (v.n >= sizeof b) return false;
    std::memcpy(b, v.p, v.n);
    b[v.n] = '\0';
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end == b + v.n;
}
inline bool json_bool(JsonSpan v, bool& out) {
    if (v.kind() == 't') { out = true; return true; }
    if (v.kind() == 'f') { out = false; return true; }
    return false;
}
inline bool json_is_null(JsonSpan v) { return v.kind() == 'n'; }

}  // namespace zhc
