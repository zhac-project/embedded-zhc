// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Raw datapoint writers: the hook that lets a row of TuyaDpType::Raw WRITE.
//
// A Raw row decodes through its expander (TuyaDpExpandFn) and, until now, refused every write except the Saswell
// day program (a Raw payload is a z2m-converter-specific byte layout, so the generic encoder cannot build it). A
// writer registers the encoder of ONE kind of row in kTuyaRawWriters[]:
//
//   tz_tuya_datapoints, Raw row with a writer (tuya_raw_writer(row)) -> writer.encode builds the payload, the Raw
//   case wraps it in a setData frame (type 0x00, the row's dp id). No writer -> the write is refused, as it always was.
//
//   How a row names its writer: by the writer's `id` when it has one (the row carries it in `enum_count`, which a Raw
//   row has no other use for), else by its expander (`expand`). Give a writer an id whenever its expander could be
//   byte-identical to another's (a wrapper around a shared decoder): a linker that folds identical code
//   (--icf=all, MSVC /OPT:ICF) gives such expanders one address, and a lookup by address then picks the wrong writer.
//
//   A key with no row of its own (a multi-key expander's rows carry no `out_key`) is matched to the first Raw row
//   of the definition whose writer lists the key in `keys` AND whose `row_has_key` (when the writer has one) accepts
//   it (tuya_raw_row_for_key): a key is never sent to a row only because the writer lists it, the row's own table must
//   have it. The encoder checks the key against that table again, so a definition only writes what its z2m
//   definition has a row for.
//
// An encoder reads what z2m reads from `meta`:
//   * `in`            the value written for `key` (z2m's `v` / meta.message[key]),
//   * the sibling keys of the same message: tz_take(ctx, key) (z2m meta.message), which marks them consumed,
//   * the device's kept state: ctx.state_text (z2m meta.state; the hub's shadow, a Bool as "1" / "0", a number as
//     decimal text, a string as it is).
// It writes the payload bytes to `payload[0 .. len)` (never more than `cap`) and returns true, or returns false to
// refuse the write, which is what z2m does when a value it needs is undefined (getFromLookup / toNumber throw).
//
// z2m-source: lib/tuya.ts thermostatScheduleDayMultiDP / ...WithTransitionCount / ...WithDayNumber, ZWT198_schedule; lib/legacy.ts x5h_thermostat;
// devices/tuya.ts hhst001Schedule, trv603ScheduleConverter;
// z2m-source: lib/tuya.ts threshold_2 / threshold_3 / valueConverterBasic.thresholdBlocks; devices/tuya.ts spm01v25Thresholds /
// spm02Thresholds / the data_report_duration templates (SPM01V2, SPM02V2.5, SDM01) / tzLocal.TS0601_rcbo_threshold.

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string_view>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

using TuyaRawEncodeFn = bool (*)(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                                 std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len);

// Ids of the writers that have one (TuyaDpMapEntry::enum_count of their rows). Unique, never 0.
inline constexpr std::uint8_t kTuyaRawWriterThreshold2      = 1;
inline constexpr std::uint8_t kTuyaRawWriterThreshold3      = 2;
inline constexpr std::uint8_t kTuyaRawWriterThresholdBlocks = 3;
inline constexpr std::uint8_t kTuyaRawWriterMeterV25         = 4;   // SPM01V2.5 DP18 settings block
inline constexpr std::uint8_t kTuyaRawWriterMeterSpm02       = 5;   // SPM02 DP18 settings block
inline constexpr std::uint8_t kTuyaRawWriterDurationSpm01V2  = 6;   // SPM01V2 DP18 fixed template
inline constexpr std::uint8_t kTuyaRawWriterDurationSpm02V25 = 7;   // SPM02V2.5 DP18 fixed template
inline constexpr std::uint8_t kTuyaRawWriterDurationSdm01    = 8;   // SDM01 DP18 fixed template (x2)
inline constexpr std::uint8_t kTuyaRawWriterRcbo             = 9;   // TS0601_rcbo DP109 / 110 / 111 / 112
inline constexpr std::uint8_t kTuyaRawWriterScheduleDay      = 10;  // thermostat day schedule, [day] + n x [HH][MM][tHi][tLo]
inline constexpr std::uint8_t kTuyaRawWriterScheduleZwt198   = 11;  // ZWT198 DP109: six weekday + two holiday transitions in one datapoint
inline constexpr std::uint8_t kTuyaRawWriterScheduleX5h      = 12;  // X5H-GB-B DP30: eight transitions

struct TuyaRawWriter {
    TuyaDpExpandFn      expand;    // the expander of the rows this writer serves (the lookup key of a writer with no id)
    TuyaRawEncodeFn     encode;
    const char* const*  keys;      // the keys a row of this writer can write without a row of its own
    std::uint8_t        n_keys;
    std::uint8_t        id{0};     // 0: found by `expand`; else the id the rows carry (see above)
    // Does this row's own table name `key`? Null: the `keys` list alone decides.
    bool              (*row_has_key)(const TuyaDpMapEntry& row, std::string_view key){nullptr};
};

extern const TuyaRawWriter kTuyaRawWriters[];
extern const std::size_t   kTuyaRawWritersCount;

// The writer of a Raw row (by id, else by expander); nullptr when it has none (the row refuses writes).
const TuyaRawWriter* tuya_raw_writer(const TuyaDpMapEntry& row);
// The first Raw row of `map` whose writer lists `key` and whose own table has it; nullptr when there is none.
const TuyaDpMapEntry* tuya_raw_row_for_key(const TuyaDatapointMap& map, std::string_view key);

// ── breaker protection thresholds (z2m lib/tuya.ts threshold_2 / threshold_3 / thresholdBlocks) ──
//
// The three expanders decode [id, enabled, value_be16] records through a TuyaThresholdTable as z2m does: threshold_2 /
// threshold_3 publish the breaker only for a flag byte of 0 or 1 (`{0: OFF, 1: ON}[byte]`, another byte is undefined),
// thresholdBlocks `byte === 1 ? ON : OFF`; the threshold is published either way. They write:
//   threshold_2   DP17: ONE record of the key written, at the fixed offset of its id (overload 3 @0, leakage 4 @4,
//                 high_temperature 5 @8), the bytes before it zero; the overload record is 4 bytes with the value
//                 in the low byte only.
//   threshold_3   DP18: over_current 1 @0 (4 bytes, value in the low byte), over_voltage 3 @4, under_voltage 4 @8,
//                 insufficient_balance 8 @12.
//   threshold_blocks  EAYCBM-Z-1P DP18: EVERY record of the table, in table order, 16-bit values.
// A record is [id, breaker ON 1 / OFF 0, value hi, value lo]; the other half of a pair comes from the message or the
// kept state. threshold_2 / threshold_3 take a threshold only when it is truthy in z2m (`if (meta.message.x_threshold)`):
// a value below 1 sends nothing; a one-byte record holds 1..255, a 16-bit one 1..65535 (thresholdBlocks 0..65535). A TuyaThresholdDef marked `read_only` decodes and is never written (z2m lists no row for it).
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

// ── energy meter settings (z2m devices/tuya.ts) ──
//
// DP18 of the SPM / SDM meters is ONE block the device takes whole, so a write of one setting re-sends the others:
//   meter block (SPM01V2.5 :856-906, SPM02 :949-992)  [id, on, hi, lo] records in z2m's order, each value from the message, else the kept state
//                 (z2m has defaults: over-current ON / 60 A, unbalanced OFF / 10 %, over-voltage ON / 253 V, under-voltage OFF / 180 V, phase
//                 loss ON, reverse energy ON, report duration 10 s, locate OFF; a write that needs a value neither the message nor the state has is
//                 REFUSED here, the defaults are never sent for a setting the hub has not seen). SPM01V2.5: ids 1, 3, 4, 7, 8, 9 (24 bytes);
//                 SPM02: ids 1, 2, 3, 4, 5, 7, 9 (28 bytes). A flag record is [id, on, 0, 0]; id 8 is [8, 1, duration hi, lo] with the duration
//                 max(30, clamp(round(v), 5, 3600)). A written threshold outside the expose range is refused.
//   fixed template (SPM01V2 :19144, SPM02V2.5 :19455, SDM01 :19622)  `data_report_duration` alone, the other records z2m's factory values.
// Every writer here decodes with `tuya_dp_expand_meter_block` (the report as spm01v25Thresholds / spm02Thresholds: a flag is ON only for the
// byte 1) or, for the templates, claims the datapoint and publishes nothing (z2m has no `from` for them).
bool tuya_dp_expand_meter_block(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// ── TS0601_rcbo packed settings (z2m tzLocal.TS0601_rcbo_threshold tuya.ts:1441-1495, legacy fz hoch_din lib/legacy.ts:2793-2830) ──
//
// DP110 over / under voltage (8 B), DP111 over current (5 B), DP112 over temperature (3 B), DP109 leakage + self test (8 B): each settings
// record is re-sent whole, the settings the write does not touch from the kept state. z2m falls back to defaults (80 C, 280 V, 150 V, 63 A,
// 30 mA, every trip / alarm OFF, self test 0 days / 0 h) for a setting it has not seen; here such a write is refused, a trip switch the hub has
// not seen is never sent as OFF. Byte 7 of DP109 (start a trip test) is always 0. A written threshold outside the expose range is refused.
// One expander decodes the four datapoints (by `e.dp_id`).
bool tuya_dp_expand_rcbo(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// ── thermostat day schedules (z2m lib/tuya.ts:2328-2387) ──
//
// thermostatScheduleDayMultiDP, ...WithTransitionCount(n, {scale, minTemperature, maxTemperature}) and ...WithDayNumber(day, n, options): ONE datapoint
// holds one day, [day] + n x [HH][MM][tHi][tLo], the text is "HH:MM/T.T" x n joined by one space. A row carries n in `divisor` (4, 6 or 8) and the rest
// in `expand_cfg` (TuyaScheduleDayCfg), because a Raw row's `enum_count` names its writer. Decode (z2m `from`): transition i is bytes 1+4i .. 4+4i, the
// temperature ((hi << 8) + lo) / scale with one decimal, the day byte is not read; a frame shorter than 1 + 4n publishes nothing. Write (z2m `to`):
// the text is split at " " into exactly n transitions, each at "/" into exactly two parts, the time at ":" (hour and minute as parseInt, the
// temperature as parseFloat), hour 0..24, minute 0..60 and floor(t * scale) from min * scale to max * scale; a number that is no number is refused
// (z2m lets NaN through as zero bytes). The frame is [day, h, m, floor >> 8, floor & 255, ...].
struct TuyaScheduleDayCfg {
    std::uint8_t day;       // the first byte of a write: the day number of WithDayNumber, 0 for MultiDP / WithTransitionCount
    std::uint8_t min_t;     // minTemperature (whole degrees)
    std::uint8_t max_t;     // maxTemperature
    // HHST001 (tuya.ts:2748-2767): the unit is `temperature_scale`, from the same report (decode: DP46 earlier in the frame) or the message / kept state.
    // Celsius uses min_t..max_t at scale 10, Fahrenheit 32..104 at scale 1; a write with no known unit is refused, a decode with none reads Celsius.
    bool         by_unit;
};
inline constexpr TuyaScheduleDayCfg kTuyaScheduleDays[8] = {
    {0, 5, 35, false}, {1, 5, 35, false}, {2, 5, 35, false}, {3, 5, 35, false},
    {4, 5, 35, false}, {5, 5, 35, false}, {6, 5, 35, false}, {7, 5, 35, false},
};
inline constexpr TuyaScheduleDayCfg kTuyaScheduleDaysByUnit[8] = {
    {0, 5, 45, true}, {1, 5, 45, true}, {2, 5, 45, true}, {3, 5, 45, true},
    {4, 5, 45, true}, {5, 5, 45, true}, {6, 5, 45, true}, {7, 5, 45, true},
};
bool tuya_dp_expand_schedule_day(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// ZWT198 / ZWT100-BH (z2m lib/tuya.ts:2631-2705 ZWT198_schedule, DP109): eight [HH][MM][tHi][tLo] with NO day byte, split over two keys: `schedule_weekday`
// (the first six) and `schedule_holiday` (the last two), the text "HH:MM/T.T°C" x n. A write carries ONE key and re-sends the other half, taken from the same
// message (both keys of a message make one frame) or, as z2m does, the kept state; with neither it is refused (z2m throws on undefined.trim()). Exactly 6 / 2
// items split at any run of white space, hour 0..23, minute 0..59, 5 <= t < 35, Math.round(t * 10). A row's `divisor`: 0 weekday, 1 holiday.
bool tuya_dp_expand_schedule_zwt198(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// X5H-GB-B (z2m legacy x5h_thermostat, lib/legacy.ts:1608-1626 / :4320-4345; DP30 `schedule`): eight [HH][MM][tHi][tLo] with no day byte; the text is
// "HH:MM/T" x 8 with T as a JavaScript number (15, 20.5). Exactly eight periods, hour 0..23, minute 0..59, 5 <= t <= 60, Math.round(t * 10).
bool tuya_dp_expand_schedule_x5h(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// The description z2m gives the expose of a schedule row (`Schedule for <day>, example: "HH:MM/C ..."` of scheduleAllDays, lib/tuya.ts:776-779, with
// as many transitions as the row takes; ZWT198 tuya.ts:16028-16029; X5H tuya.ts:15877-15885): what a UI shows, and the way it learns how many transitions
// a day needs. nullptr for a row that is no schedule row. A definition with its own expose list writes the same text there (z2m's example of that model).
const char* tuya_schedule_description(const TuyaDpMapEntry& row);

namespace dp {

// z2m thermostatScheduleDayMultiDP[WithTransitionCount / WithDayNumber(day, n)] on datapoint `dp_id`: `n` transitions, `day` 0 or 1..7.
constexpr TuyaDpMapEntry schedule_day(std::uint8_t dp_id, const char* key, std::uint8_t n, std::uint8_t day) {
    return { dp_id, key, TuyaDpType::Raw, n, nullptr, kTuyaRawWriterScheduleDay, 0, 0.0f, &tuya_dp_expand_schedule_day, &kTuyaScheduleDays[day] };
}
// ZWT198 DP109 half: `holiday` false = schedule_weekday (the first six transitions), true = schedule_holiday (the last two).
constexpr TuyaDpMapEntry schedule_zwt198(std::uint8_t dp_id, const char* key, bool holiday) {
    return { dp_id, key, TuyaDpType::Raw, holiday ? 1 : 0, nullptr, kTuyaRawWriterScheduleZwt198, 0, 0.0f, &tuya_dp_expand_schedule_zwt198, nullptr };
}
// X5H-GB-B DP30.
constexpr TuyaDpMapEntry schedule_x5h(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Raw, 8, nullptr, kTuyaRawWriterScheduleX5h, 0, 0.0f, &tuya_dp_expand_schedule_x5h, nullptr };
}
// HHST001 hhst001Schedule(day): WithDayNumber(day, 4, ...) in Celsius (max 45) or Fahrenheit (scale 1, 32..104) by `temperature_scale`.
constexpr TuyaDpMapEntry schedule_day_by_unit(std::uint8_t dp_id, const char* key, std::uint8_t n, std::uint8_t day) {
    return { dp_id, key, TuyaDpType::Raw, n, nullptr, kTuyaRawWriterScheduleDay, 0, 0.0f, &tuya_dp_expand_schedule_day, &kTuyaScheduleDaysByUnit[day] };
}


// The settings block of SPM01V2.5 (`kTuyaRawWriterMeterV25`) or SPM02 (`kTuyaRawWriterMeterSpm02`); `table` lists the records for decode and routing.
constexpr TuyaDpMapEntry meter_block(std::uint8_t dp_id, const TuyaThresholdTable* table, std::uint8_t writer_id) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, writer_id, 0, 0.0f, &tuya_dp_expand_meter_block, table };
}
// `data_report_duration` written as a fixed template (writer id `kTuyaRawWriterDuration...`); a report of the datapoint publishes nothing.
constexpr TuyaDpMapEntry report_duration(std::uint8_t dp_id, std::uint8_t writer_id) {
    return { dp_id, "data_report_duration", TuyaDpType::Raw, 1, nullptr, writer_id, 0, 0.0f, &tuya_dp_expand_ignore, nullptr };
}
// TS0601_rcbo DP109 / 110 / 111 / 112.
constexpr TuyaDpMapEntry rcbo_settings(std::uint8_t dp_id) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, kTuyaRawWriterRcbo, 0, 0.0f, &tuya_dp_expand_rcbo, nullptr };
}

// z2m valueConverter.threshold_2 on DP `dp_id` (decode and write, see above).
constexpr TuyaDpMapEntry threshold_2(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, kTuyaRawWriterThreshold2, 0, 0.0f, &tuya_dp_expand_threshold_2, table };
}
// z2m valueConverter.threshold_3.
constexpr TuyaDpMapEntry threshold_3(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, kTuyaRawWriterThreshold3, 0, 0.0f, &tuya_dp_expand_threshold_3, table };
}
// z2m valueConverterBasic.thresholdBlocks(alarms): `table` lists the alarms in z2m's order.
constexpr TuyaDpMapEntry threshold_blocks(std::uint8_t dp_id, const TuyaThresholdTable* table) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, kTuyaRawWriterThresholdBlocks, 0, 0.0f, &tuya_dp_expand_threshold_blocks, table };
}

}  // namespace dp

}  // namespace zhc::tuya
