// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Attributes z2m publishes as text built from the value, not from a lookup table (W6-T7b): free-form strings,
// a time of day, a ZCL UTC timestamp, a 64-bit flag word in hex. A lookup row would drop every value the table does
// not name; these rows format whatever the device sends. Every string goes through ctx.alloc_str (bounded: a value
// that does not fit the arena is not published).
//
// z2m-source: edflab.ts text() / timestamp() / zclUtcToText / extendedStatus; bacchus.ts timeHHMM; lixee.ts
// lixee_private_fz (strings).
#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

enum class TextAttr : std::uint8_t {
    Chars,        // octet / char string: NUL bytes dropped, trailing white space trimmed (edflab text())
    Words,        // octet / char string: NUL bytes dropped, white-space runs -> one space, trimmed (lixee_private_fz)
    HourMinute,   // seconds -> "HH:MM" of the day (bacchus time_to_str_min: the day wraps)
    ZclUtc,       // seconds since 2000-01-01 UTC -> `key` = the number, `text_key` = "YYYY-MM-DD HH:MM:SS" in the
                  // hub's local time ("not_set" for 0 / 0xFFFFFFFF) (edflab timestamp())
    Hex64,        // unsigned number -> "0x" + 16 hex digits (edflab extended_status)
};

struct TextAttrRow {
    std::uint16_t attr_id;
    const char*   key;
    TextAttr      kind;
    const char*   text_key = nullptr;   // ZclUtc: the readable twin's key
};

struct TextAttrMap {
    const TextAttrRow* rows;
    std::uint8_t       count;
    std::uint16_t      manufacturer_code = 0;   // 0 = any frame
};

bool fz_text_attr_map(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                      RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

constexpr FzConverter text_attr_fz(const char* cluster, const TextAttrMap* map) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_text_attr_map },
        .user_config       = map,
    };
}

// The text forms, for tests and other converters. Each writes a NUL-terminated string into `out` (cap >= 24) and
// returns its length.
std::size_t format_hour_minute(std::uint64_t seconds, char* out);
std::size_t format_zcl_utc(std::uint64_t seconds, std::int64_t offset_s, char* out);   // "not_set" for 0 / ~0u; 0 (no text) above uint32
std::size_t format_hex64(std::uint64_t value, char* out);

// z2m bacchus str_min_to_time: "HH:MM" -> HH * 3600 + MM * 60, written as `attr_type` (an unsigned type).
struct HourMinuteWrite {
    const char*   key;
    std::uint16_t attr_id;
    std::uint8_t  attr_type;
};
bool tz_hour_minute(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                    RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size);
constexpr TzConverter hour_minute_write_tz(const char* cluster, std::uint16_t cluster_id, const HourMinuteWrite* w) {
    return TzConverter{
        .key         = w->key,
        .cluster     = cluster,
        .cluster_id  = cluster_id,
        .command_id  = 0x02,   // Write Attributes
        .fn          = tz_hour_minute,
        .user_config = w,
    };
}

}  // namespace zhc::generic
