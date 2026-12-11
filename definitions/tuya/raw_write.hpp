// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Raw datapoint writers: the hook that lets a row of TuyaDpType::Raw WRITE.
//
// A Raw row decodes through its expander (TuyaDpExpandFn) and, until now, refused every write except the Saswell
// day program (a Raw payload is a z2m-converter-specific byte layout, so the generic encoder cannot build it). A
// writer registers the encoder of ONE expander in kTuyaRawWriters[]:
//
//   tz_tuya_datapoints, Raw row, `entry->expand` has a writer -> writer.encode builds the payload, the Raw case
//   wraps it in a setData frame (type 0x00, the row's dp id). No writer -> the write is refused, as it always was.
//
//   A key with no row of its own (a multi-key expander's rows carry no `out_key`) is matched to the first Raw row
//   of the definition whose writer lists the key in `keys` (tuya_raw_row_for_key); the encoder then checks the key
//   against that row's own table (e.expand_cfg), so a definition only writes what its z2m definition has a row for.
//
// An encoder reads what z2m reads from `meta`:
//   * `in`            the value written for `key` (z2m's `v` / meta.message[key]),
//   * the sibling keys of the same message: tz_take(ctx, key) (z2m meta.message), which marks them consumed,
//   * the device's kept state: ctx.state_text (z2m meta.state; the hub's shadow, a Bool as "1" / "0", a number as
//     decimal text, a string as it is).
// It writes the payload bytes to `payload[0 .. len)` (never more than `cap`) and returns true, or returns false to
// refuse the write, which is what z2m does when a value it needs is undefined (getFromLookup / toNumber throw).
//
// z2m-source: lib/tuya.ts threshold_2 / threshold_3 / valueConverterBasic.thresholdBlocks.

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string_view>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

using TuyaRawEncodeFn = bool (*)(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                                 std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len);

struct TuyaRawWriter {
    TuyaDpExpandFn      expand;    // the expander of the rows this writer serves (the table's lookup key)
    TuyaRawEncodeFn     encode;
    const char* const*  keys;      // the keys a row of this expander can write without a row of its own
    std::uint8_t        n_keys;
};

extern const TuyaRawWriter kTuyaRawWriters[];
extern const std::size_t   kTuyaRawWritersCount;

// The writer of `expand`, nullptr when none is registered (a Raw row with such an expander refuses writes).
const TuyaRawWriter* tuya_raw_writer(TuyaDpExpandFn expand);
// The first Raw row of `map` whose expander has a writer that lists `key`; nullptr when there is none.
const TuyaDpMapEntry* tuya_raw_row_for_key(const TuyaDatapointMap& map, std::string_view key);

// ── breaker protection thresholds (z2m lib/tuya.ts threshold_2 / threshold_3 / thresholdBlocks) ──
//
// The three expanders decode as dp::thresholds does ([id, enabled, value_be16] records through a TuyaThresholdTable)
// and write:
//   threshold_2   DP17: ONE record of the key written, at the fixed offset of its id (overload 3 @0, leakage 4 @4,
//                 high_temperature 5 @8), the bytes before it zero; the overload record is 4 bytes with the value
//                 in the low byte only.
//   threshold_3   DP18: over_current 1 @0 (4 bytes, value in the low byte), over_voltage 3 @4, under_voltage 4 @8,
//                 insufficient_balance 8 @12.
//   threshold_blocks  EAYCBM-Z-1P DP18: EVERY record of the table, in table order, 16-bit values.
// A record is [id, breaker ON 1 / OFF 0, value hi, value lo]; the other half of a pair comes from the message or the
// kept state. A TuyaThresholdDef marked `read_only` decodes and is never written (z2m lists no row for it).
bool tuya_dp_expand_threshold_2(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_threshold_3(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_threshold_blocks(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// The full alarm tables of z2m's threshold_2 / threshold_3 `from` (lib/tuya.ts:1976-1985, :2066-2075), every record
// writable: STB3L-125-ZJ / ZXB3-125, whose z2m definition has a row for every key.
inline constexpr TuyaThresholdDef kTuyaThreshold2Defs[] = {
    { 3, "overload_breaker",         "overload_threshold"         },
    { 4, "leakage_breaker",          "leakage_threshold"          },
    { 5, "high_temperature_breaker", "high_temperature_threshold" },
};
inline constexpr TuyaThresholdTable kTuyaThreshold2{ kTuyaThreshold2Defs, std::size(kTuyaThreshold2Defs) };
inline constexpr TuyaThresholdDef kTuyaThreshold3Defs[] = {
    { 1, "over_current_breaker",         "over_current_threshold"         },
    { 3, "over_voltage_breaker",         "over_voltage_threshold"         },
    { 4, "under_voltage_breaker",        "under_voltage_threshold"        },
    { 8, "insufficient_balance_breaker", "insufficient_balance_threshold" },
};
inline constexpr TuyaThresholdTable kTuyaThreshold3{ kTuyaThreshold3Defs, std::size(kTuyaThreshold3Defs) };

namespace dp {

// z2m valueConverter.threshold_2 on DP `dp_id` (decode and write, see above).
constexpr TuyaDpMapEntry threshold_2(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_threshold_2, table };
}
// z2m valueConverter.threshold_3.
constexpr TuyaDpMapEntry threshold_3(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_threshold_3, table };
}
// z2m valueConverterBasic.thresholdBlocks(alarms): `table` lists the alarms in z2m's order.
constexpr TuyaDpMapEntry threshold_blocks(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_threshold_blocks, table };
}

}  // namespace dp

}  // namespace zhc::tuya
