// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts convLocal.name (:547-560) and lib/tuya.ts valueConverter.utf16BEHexString (:2987-3002).
// Text datapoints that carry a HEX string:
//   Hex4Utf8   convLocal.name: every UTF-8 byte of the text as 4 hex digits ("A" -> "0041"); read: groups of 4 digits -> bytes -> UTF-8 text
//              (M8Pro name_lN / scene_name_lN).
//   Utf16BeHex utf16BEHexString: the UTF-16BE code units of the TRIMMED text as 4 hex digits each; read: hex -> units -> text, trimmed; an odd digit
//              count reads "" (F3-Pro switch_name / scene_name / cover_name / led_switch_name).
// Both are bounded: the hex text of a write is at most kTuyaTextMax (55) characters (one frame), so a longer name is refused, never cut or sent past
// the frame; a read that is no valid hex / UTF-8 / UTF-16 publishes nothing. Rows are key-less String rows whose expander reads a TextRow
// (expand_cfg); the write is tz_text_codec (a wildcard converter that only takes the keys of its TextRow table).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "zhc/runtime/dispatch.hpp"
namespace zhc::tuya {
enum class TextCodec : std::uint8_t { Hex4Utf8, Utf16BeHex };
struct TextRow { std::uint8_t dp; const char* key; TextCodec codec; };
struct TextTable { const TextRow* rows; std::size_t count; };
namespace text_detail {
inline int hexval(int c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }
inline bool is_space(int c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }
// one UTF-8 sequence -> code point; false on an invalid or truncated sequence
inline bool next_cp(const unsigned char*& p, const unsigned char* end, std::uint32_t& cp) {
    const unsigned c = *p++;
    int extra = 0;
    if (c < 0x80) { cp = c; return true; }
    if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; extra = 1; }
    else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
    else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
    else return false;
    for (int i = 0; i < extra; ++i) {
        if (p >= end || (*p & 0xC0) != 0x80) return false;
        cp = (cp << 6) | (*p++ & 0x3F);
    }
    return !(cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF) || (extra == 1 && cp < 0x80) || (extra == 2 && cp < 0x800) || (extra == 3 && cp < 0x10000));
}
inline bool put_cp(std::uint32_t cp, char*& o, char* end) {
    const std::size_t need = cp < 0x80 ? 1 : cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4;
    if (static_cast<std::size_t>(end - o) < need) return false;
    if (need == 1) *o++ = static_cast<char>(cp);
    else if (need == 2) { *o++ = static_cast<char>(0xC0 | (cp >> 6)); *o++ = static_cast<char>(0x80 | (cp & 0x3F)); }
    else if (need == 3) { *o++ = static_cast<char>(0xE0 | (cp >> 12)); *o++ = static_cast<char>(0x80 | ((cp >> 6) & 0x3F)); *o++ = static_cast<char>(0x80 | (cp & 0x3F)); }
    else { *o++ = static_cast<char>(0xF0 | (cp >> 18)); *o++ = static_cast<char>(0x80 | ((cp >> 12) & 0x3F)); *o++ = static_cast<char>(0x80 | ((cp >> 6) & 0x3F)); *o++ = static_cast<char>(0x80 | (cp & 0x3F)); }
    return true;
}
inline bool put_hex4(unsigned v, char*& o, char* end) {
    if (end - o < 4) return false;
    static constexpr char kHex[] = "0123456789abcdef";
    *o++ = kHex[(v >> 12) & 0xF]; *o++ = kHex[(v >> 8) & 0xF]; *o++ = kHex[(v >> 4) & 0xF]; *o++ = kHex[v & 0xF];
    return true;
}
}  // namespace text_detail
// text (NUL-terminated UTF-8) -> the hex text of the datapoint, at most `cap` characters (no NUL counted); false when invalid UTF-8 or it does not fit
inline bool text_codec_encode(TextCodec c, const char* utf8, char* out, std::size_t cap, std::size_t& n) {
    using namespace text_detail;
    const auto* p = reinterpret_cast<const unsigned char*>(utf8);
    const auto* end = p + std::strlen(utf8);
    char* o = out; char* oend = out + cap;
    if (c == TextCodec::Utf16BeHex) {   // `v.trim()`
        while (p < end && is_space(*p)) ++p;
        while (end > p && is_space(end[-1])) --end;
    }
    if (c == TextCodec::Hex4Utf8) {
        for (const auto* q = p; q < end; ++q) if (!put_hex4(*q, o, oend)) return false;
        // validity of the bytes: z2m encodes whatever TextEncoder gives (always valid UTF-8); refuse invalid input here
        const auto* v = p; std::uint32_t cp;
        while (v < end) if (!next_cp(v, end, cp)) return false;
    } else {
        while (p < end) {
            std::uint32_t cp;
            if (!next_cp(p, end, cp)) return false;
            if (cp >= 0x10000) {
                cp -= 0x10000;
                if (!put_hex4(0xD800 + (cp >> 10), o, oend) || !put_hex4(0xDC00 + (cp & 0x3FF), o, oend)) return false;
            } else if (!put_hex4(cp, o, oend)) return false;
        }
    }
    n = static_cast<std::size_t>(o - out);
    return true;
}
// the hex text of a report -> UTF-8 text (NUL-terminated in out[0..cap)); false = publish nothing
inline bool text_codec_decode(TextCodec c, const std::uint8_t* hex, std::size_t len, char* out, std::size_t cap, std::size_t& n) {
    using namespace text_detail;
    if (cap == 0) return false;
    char* o = out; char* oend = out + cap - 1;
    std::size_t b = 0, e = len;
    if (c == TextCodec::Utf16BeHex) {
        while (b < e && is_space(hex[b])) ++b;
        while (e > b && is_space(hex[e - 1])) --e;
        if (((e - b) & 1) != 0) { out[0] = '\0'; n = 0; return true; }   // z2m: an odd digit count reads ""
    } else if (((e - b) & 3) != 0) {
        return false;
    }
    if (c == TextCodec::Hex4Utf8) {
        unsigned char tmp[64];
        std::size_t k = 0;
        for (std::size_t i = b; i + 4 <= e; i += 4) {
            unsigned v = 0;
            for (int d = 0; d < 4; ++d) { const int h = hexval(hex[i + d]); if (h < 0) return false; v = (v << 4) | static_cast<unsigned>(h); }
            if (k >= sizeof tmp) return false;
            tmp[k++] = static_cast<unsigned char>(v & 0xFF);   // Uint8Array.from wraps
        }
        const unsigned char* q = tmp;
        while (q < tmp + k) {
            const unsigned char* start = q; std::uint32_t cp;
            if (!next_cp(q, tmp + k, cp)) return false;
            for (const unsigned char* r = start; r < q; ++r) { if (o >= oend) return false; *o++ = static_cast<char>(*r); }
        }
    } else {
        unsigned units[64];
        std::size_t k = 0;
        for (std::size_t i = b; i + 4 <= e; i += 4) {
            unsigned v = 0;
            for (int d = 0; d < 4; ++d) { const int h = hexval(hex[i + d]); if (h < 0) return false; v = (v << 4) | static_cast<unsigned>(h); }
            if (k >= 64) return false;
            units[k++] = v;
        }
        for (std::size_t i = 0; i < k; ++i) {
            std::uint32_t cp = units[i];
            if (cp >= 0xD800 && cp <= 0xDBFF) {
                if (i + 1 >= k || units[i + 1] < 0xDC00 || units[i + 1] > 0xDFFF) return false;
                cp = 0x10000 + ((cp - 0xD800) << 10) + (units[++i] - 0xDC00);
            } else if (cp >= 0xDC00 && cp <= 0xDFFF) return false;
            if (!put_cp(cp, o, oend)) return false;
        }
        // trim
        while (o > out && is_space(static_cast<unsigned char>(o[-1]))) --o;
        char* s = out; while (s < o && is_space(static_cast<unsigned char>(*s))) ++s;
        if (s != out) { std::memmove(out, s, static_cast<std::size_t>(o - s)); o -= (s - out); }
    }
    *o = '\0';
    n = static_cast<std::size_t>(o - out);
    return true;
}
inline bool expand_text_codec(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || !e.expand_cfg) return false;
    const auto* row = static_cast<const TextRow*>(e.expand_cfg);
    char text[64];
    std::size_t n = 0;
    if (!text_codec_decode(row->codec, raw.bytes.data(), raw.bytes.size(), text, sizeof text, n)) return false;
    const char* s = ctx.alloc_str(text, n);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put(row->key, v);
}
constexpr TuyaDpMapEntry text_codec_row(const TextRow* row) {
    return { row->dp, nullptr, TuyaDpType::String, 1, nullptr, 0, 0, 0.0f, &expand_text_codec, row };
}
// The write of the keys of `self.user_config` (a TextTable): text -> hex -> a string datapoint (type 3). Takes no other key.
inline bool tz_text_codec(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                          std::span<std::uint8_t> out, std::size_t& out_size) {
    const auto* t = static_cast<const TextTable*>(self.user_config);
    if (!t) return false;
    const TextRow* row = nullptr;
    for (std::size_t i = 0; i < t->count; ++i) if (key == t->rows[i].key) row = &t->rows[i];
    if (!row || in.type != ValueType::StringRef || !in.str) return false;
    char hex[kTuyaTextMax + 1];
    std::size_t n = 0;
    if (!text_codec_encode(row->codec, in.str, hex, kTuyaTextMax, n)) return false;
    hex[n] = '\0';
    const TuyaDpMapEntry one = dp::text(row->dp, "t");
    const TuyaDatapointMap map{ &one, 1 };
    TzConverter as = self;
    as.user_config = &map;
    Value w{}; w.type = ValueType::StringRef; w.str = hex;
    return tz_tuya_datapoints("t", w, as, def, ctx, out, out_size);
}
}  // namespace zhc::tuya
