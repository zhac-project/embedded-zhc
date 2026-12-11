// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Two more datapoint shapes, in a small header of their own so their users do not rebuild every includer
// of tuya/_shared.hpp / dp.hpp:
//   dp::scale_0_254(dp, key) — z2m valueConverter.scale0_254to0_1000: the device counts 0..1000, z2m
//     publishes Math.round(v * 254 / 1000) and writes Math.round(v * 1000 / 254) (the write is the
//     float-divisor encode every scaled datapoint uses; the decode rounds, as z2m does).
//   dp::text(dp, key) — a string datapoint published and written as text (z2m valueConverter.raw on a
//     dataTypes.string datapoint: getDataValue joins the bytes into a string; a string value is sent with
//     sendDataPointStringBuffer, one byte per character). Decoded from a string or raw datapoint; written
//     as a string datapoint (type 0x03) of up to kTuyaTextMax bytes.
//   dp::numeric_lookup(dp, key, tbl, n) / dp::value_is(dp, key, tbl, n) — see below (W6-T7c2, from EPJ-ZB).
//   dp::static_label(dp, key, label) — z2m valueConverter.static(label): the datapoint only signals; any report of it
//     publishes `label` under `key`, whatever the value or type. Decode only: a write of the key is refused (z2m's
//     static has no `to`; tz_tuya_datapoints) (scene keys of 07P4 / Moes SFL02-Z-2, the
//     sos button's `action`).
//   dp::cover_position(dp, key) — z2m valueConverter.coverPosition: the position as reported and, as
//     z2m's converter publishes alongside, `state` CLOSE at 0 else OPEN (z2m's invert_cover option is not
//     offered by the hub: its default, off). Written as the plain number.
//
// z2m-source: lib/tuya.ts valueConverter.scale0_254to0_1000 / valueConverter.raw / valueConverter.coverPosition /
// valueConverter.static,
// getDataValue,
// dpValueFromString.

#include <cstdint>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

// TuyaDpMapEntry::flags bit for dp::text (encode side in tz_tuya_datapoints). 0x800: it was 0x400, the same bit as
// kTuyaDpFlagLookupFallback (_shared.hpp), so each flag read as the other on a row of the other type.
inline constexpr std::uint16_t kTuyaDpFlagText = 0x800;
// Every TuyaDpMapEntry::flags bit is one distinct bit: a new flag that reuses a value fails to compile.
static_assert(kTuyaDpFlagInvertBool + kTuyaDpFlagInvertPosition + kTuyaDpFlagScheduleDay + kTuyaDpFlagBoolEnum +
                      kTuyaDpFlagEnumBool + kTuyaDpFlagNumericLookup + kTuyaDpFlagSaswellSchedule + kTuyaDpFlagSigned8 +
                      kTuyaDpFlagSigned16 + kTuyaDpFlagLookupFallback + kTuyaDpFlagText ==
                  (kTuyaDpFlagInvertBool | kTuyaDpFlagInvertPosition | kTuyaDpFlagScheduleDay | kTuyaDpFlagBoolEnum |
                   kTuyaDpFlagEnumBool | kTuyaDpFlagNumericLookup | kTuyaDpFlagSaswellSchedule | kTuyaDpFlagSigned8 |
                   kTuyaDpFlagSigned16 | kTuyaDpFlagLookupFallback | kTuyaDpFlagText),
              "TuyaDpMapEntry::flags: two flags share a bit");
static_assert(kTuyaDpFlagText <= 0xFFFF && (kTuyaDpFlagText & (kTuyaDpFlagText - 1)) == 0, "flags is 16 bits, one bit per flag");
// Longest text a write sends: the hub builds a write in a 64-byte frame, 9 bytes of it the setData header.
inline constexpr std::uint8_t kTuyaTextMax = 55;

bool tuya_dp_expand_round_scaled(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_cover_position(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_text(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_value_is(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_static_label(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

namespace dp {

constexpr TuyaDpMapEntry scale_0_254(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 1000.0f / 254.0f, &tuya_dp_expand_round_scaled,
             nullptr };
}

constexpr TuyaDpMapEntry text(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::String, 1, nullptr, 0, kTuyaDpFlagText, 0.0f, &tuya_dp_expand_text, nullptr };
}

constexpr TuyaDpMapEntry cover_position(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_cover_position, nullptr };
}

// z2m valueConverterBasic.lookup with plain numbers (no tuya.enum()): a value datapoint (type 2) both ways.
constexpr TuyaDpMapEntry numeric_lookup(std::uint8_t dp_id, const char* key, const TuyaEnumEntry* tbl,
                                        std::uint8_t n) {
    return { dp_id, key, TuyaDpType::Numeric, 1, tbl, n, kTuyaDpFlagNumericLookup };
}

// z2m trueFalse1 / onOffEnumOn1 read off a value datapoint (type 2): Bool, true when the raw value equals the
// table's single value (an enum-typed report takes a kTuyaDpFlagEnumBool row beside it). Read only.
constexpr TuyaDpMapEntry value_is(std::uint8_t dp_id, const char* key, const TuyaEnumEntry* tbl, std::uint8_t n) {
    return { dp_id, key, TuyaDpType::Numeric, 1, tbl, n, 0, 0.0f, &tuya_dp_expand_value_is, nullptr };
}

// z2m valueConverter.static(label) (lib/tuya.ts:1784): `label` is carried in expand_cfg and published whatever the
// datapoint carries. The entry type (Enum) only names the datapoint; the label table is not used.
constexpr TuyaDpMapEntry static_label(std::uint8_t dp_id, const char* key, const char* label) {
    return { dp_id, key, TuyaDpType::Enum, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_static_label, label };
}

}  // namespace dp
}  // namespace zhc::tuya
