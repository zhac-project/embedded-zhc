// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: text-valued attribute decoders (W6-T7b), see text_attrs.hpp.
// z2m-source: edflab.ts text() / timestamp() / zclUtcToText / extendedStatus; bacchus.ts timeHHMM.
#include "definitions/_generic/text_attrs.hpp"

#include <cstdio>

#include "zhc/runtime/dispatch.hpp"

namespace zhc::generic {
namespace {

void put_text(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, RuntimeContext& ctx, const char* key, const char* s,
              std::size_t n, bool& any) {
    if (const char* kept = ctx.alloc_str(s, n)) {
        Value v{}; v.type = ValueType::StringRef; v.str = kept;
        any |= out.put(key, v);
    }
}

// snprintf's return is the would-be length: never a copy length unchecked. Bounded to what `cap` holds.
std::size_t written(int w, std::size_t cap) {
    return w < 0 ? 0 : static_cast<std::size_t>(w) < cap ? static_cast<std::size_t>(w) : cap - 1;
}

// A cut text must not end inside a UTF-8 sequence: drop a trailing lead byte whose continuation bytes were cut.
std::size_t utf8_cut(const char* s, std::size_t len) {
    std::size_t p = len;
    while (p > 0 && (static_cast<std::uint8_t>(s[p - 1]) & 0xC0) == 0x80) --p;   // back over continuation bytes
    if (p == 0) return len;
    const auto lead = static_cast<std::uint8_t>(s[p - 1]);
    const std::size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : lead >= 0xC0 ? 2 : 1;
    return need > 1 && (p - 1) + need > len ? p - 1 : len;
}

bool as_uint(const Value& v, std::uint64_t& out) {
    if (v.type == ValueType::Uint) { out = v.u; return true; }
    if (v.type == ValueType::Int && v.i >= 0) { out = static_cast<std::uint64_t>(v.i); return true; }
    return false;
}

// Days since 1970-01-01 -> civil date (H. Hinnant's days_from_civil inverse).
void civil(std::int64_t z, std::int64_t& y, unsigned& m, unsigned& d) {
    z += 719468;
    const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y = static_cast<std::int64_t>(yoe) + era * 400 + (m <= 2);
}

// The hub's offset from UTC now (time zone + DST), 0 when the host clock is not set.
// ponytail: today's offset for every timestamp (z2m's Date applies the offset of the stamp's own date); a stamp
// on the other side of a DST change reads one hour off. Upgrade: a per-date rule from TimeAttrs dst_start / dst_end.
std::int64_t local_offset(RuntimeContext& ctx) {
    TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t)) return 0;
    return static_cast<std::int64_t>(t.local_time) - static_cast<std::int64_t>(t.time);
}

}  // namespace

std::size_t format_hour_minute(std::uint64_t seconds, char* out) {
    const std::uint64_t day = seconds % 86400;
    return written(std::snprintf(out, 24, "%02u:%02u", static_cast<unsigned>(day / 3600),
                                 static_cast<unsigned>(day % 3600 / 60)), 24);
}

std::size_t format_zcl_utc(std::uint64_t seconds, std::int64_t offset_s, char* out) {
    out[0] = '\0';
    if (seconds > 0xFFFFFFFFull) return 0;   // not a ZCL UTC (uint32): no text, no signed overflow below
    if (seconds == 0 || seconds == 0xFFFFFFFFull) return written(std::snprintf(out, 24, "not_set"), 24);
    const std::int64_t t = static_cast<std::int64_t>(seconds) + 946684800 + offset_s;   // 2000-01-01 in Unix time
    std::int64_t days = t / 86400, rem = t % 86400;
    if (rem < 0) { rem += 86400; --days; }
    std::int64_t y; unsigned m, d;
    civil(days, y, m, d);
    return written(std::snprintf(out, 24, "%04lld-%02u-%02u %02u:%02u:%02u", static_cast<long long>(y), m, d,
                                 static_cast<unsigned>(rem / 3600), static_cast<unsigned>(rem % 3600 / 60),
                                 static_cast<unsigned>(rem % 60)), 24);
}

std::size_t format_hex64(std::uint64_t value, char* out) {
    return written(std::snprintf(out, 24, "0x%016llx", static_cast<unsigned long long>(value)), 24);
}

bool fz_text_attr_map(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* map = static_cast<const TextAttrMap*>(self.user_config);
    if (!map || !map->rows) return false;
    if (map->manufacturer_code != 0 && (!msg.manufacturer_specific || msg.manufacturer_code != map->manufacturer_code))
        return false;
    bool any = false;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        const TextAttrRow& r = map->rows[i];
        char id[8];
        std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(r.attr_id));
        const Value* v = msg.payload.find(id);
        if (!v) continue;
        char buf[24];
        std::uint64_t n = 0;
        switch (r.kind) {
        case TextAttr::Chars:
        case TextAttr::Words: {
            if (v->type != ValueType::BytesRef) break;
            auto blank = [](std::uint8_t c) { return c == ' ' || (c >= '\t' && c <= '\r'); };
            const bool words = r.kind == TextAttr::Words;
            char text[64];   // ponytail: a longer string is cut to 63 bytes (the Linky labels are <= 32)
            std::size_t len = 0;
            bool cut = false;
            for (std::uint8_t c : v->bytes) {
                if (c == 0) continue;
                if (words && blank(c)) {
                    if (len == 0 || text[len - 1] == ' ') continue;   // leading blanks / a run -> one space
                    c = ' ';
                }
                if (len + 1 >= sizeof(text)) { cut = true; break; }
                text[len++] = static_cast<char>(c);
            }
            if (cut) len = utf8_cut(text, len);
            while (len > 0 && blank(static_cast<std::uint8_t>(text[len - 1]))) --len;
            put_text(out, ctx, r.key, text, len, any);
            break;
        }
        case TextAttr::HourMinute:
            if (as_uint(*v, n)) put_text(out, ctx, r.key, buf, format_hour_minute(n, buf), any);
            break;
        case TextAttr::ZclUtc:
            if (!as_uint(*v, n) || n > 0xFFFFFFFFull) break;   // z2m's type is uint32: a wider value publishes nothing
            {
                Value num{}; num.type = ValueType::Uint; num.u = n;
                any |= out.put(r.key, num);
            }
            if (r.text_key) {
                const std::size_t len = format_zcl_utc(n, local_offset(ctx), buf);
                if (len) put_text(out, ctx, r.text_key, buf, len, any);
            }
            break;
        case TextAttr::Hex64:
            if (as_uint(*v, n)) put_text(out, ctx, r.key, buf, format_hex64(n, buf), any);
            break;
        }
    }
    return any;
}

bool tz_hour_minute(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                    RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const auto* w = static_cast<const HourMinuteWrite*>(self.user_config);
    if (!w || key != w->key || input.type != ValueType::StringRef || !input.str) return false;
    const char* s = input.str;
    auto digit = [](char c) { return c >= '0' && c <= '9'; };
    // z2m reads characters 0-1 and 3-4 as numbers; anything else there is NaN, which the write cannot carry.
    if (!digit(s[0]) || !digit(s[1]) || s[2] == '\0' || !digit(s[3]) || !digit(s[4])) return false;
    Value secs{};
    secs.type = ValueType::Uint;
    secs.u = static_cast<std::uint64_t>((s[0] - '0') * 10 + (s[1] - '0')) * 3600 +
             static_cast<std::uint64_t>((s[3] - '0') * 10 + (s[4] - '0')) * 60;
    const ZclWriteSpec spec{w->key, w->attr_id, w->attr_type, 0, nullptr, 0};
    TzConverter plain = self;
    plain.user_config = &spec;
    return tz_zcl_write_attr(key, secs, plain, def, ctx, out_frame, out_size);
}

}  // namespace zhc::generic
