// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Two more datapoint shapes, in a small header of their own so their users do not rebuild every includer
// of tuya/_shared.hpp / dp.hpp:
//   dp::scale_0_254(dp, key) — z2m valueConverter.scale0_254to0_1000: the device counts 0..1000, z2m
//     publishes Math.round(v * 254 / 1000) and writes Math.round(v * 1000 / 254) (the write is the
//     float-divisor encode every scaled datapoint uses; the decode rounds, as z2m does). dp::scale_0_254_n(dp, key,
//     device_max) is the same for a device that counts 0..device_max (z2m scale(0, 254, 0, device_max)).
//   dp::state_skip_on_brightness(dp, key) — a Bool `state` row whose write is dropped when the message also carries `brightness` and the kept state
//     already equals the written one (z2m tuya.skip.stateOnAndBrightnessPresent, lib/tuya.ts:1338-1343: no 100 % -> X % jump on a dimmer that is on).
//   dp::brightness_steps(dp, key) — the five-step brightness of the fan-and-light module (see below).
//   dp::text(dp, key) — a string datapoint published and written as text (z2m valueConverter.raw on a
//     dataTypes.string datapoint: getDataValue joins the bytes into a string; a string value is sent with
//     sendDataPointStringBuffer, one byte per character). Decoded from a string or raw datapoint; written
//     as a string datapoint (type 0x03) of up to kTuyaTextMax bytes.
//   dp::numeric_lookup(dp, key, tbl, n) / dp::value_is(dp, key, tbl, n) — see below (W6-T7c2, from EPJ-ZB).
//   dp::lookup_twin(dp, key, tbl, n, other) — the decode-only row of the OTHER wire type beside a lookup row (z2m reads a
//     plain-number lookup from a value or an enum datapoint; see below). An Enum row with a Numeric twin writes a VALUE
//     datapoint, as z2m does for a plain-number lookup (F3, owner 2026-12-15); dp::lookup_twin_enum_wire for a tuya.enum lookup.
//   dp::static_label(dp, key, label) — z2m valueConverter.static(label): the datapoint only signals; any report of it
//     publishes `label` under `key`, whatever the value or type. Decode only: a write of the key is refused (z2m's
//     static has no `to`; tz_tuya_datapoints) (scene keys of 07P4 / Moes SFL02-Z-2, the
//     sos button's `action`).
//   dp::error_or_battery_low(dp, key) — z2m valueConverter.errorOrBatteryLow (lib/tuya.ts:2899-2907): every report publishes `error`
//     = the value as reported (the converter's own publish({error: v})) and, when `key` is not null, `key` = (value === 1)
//     (a row whose z2m key is null — thermostat_3 / _5, THAH202001 — publishes `error` only). A boolean-typed report is
//     read as true = 1 (z2m's strict === 1 would call a boolean true "not low"; the old Bool row read it as set).
//   dp::none_presence_move(dp) — z2m ZY-M100-24GV3 DP1: one enum / value datapoint feeding `state` {none, presence, move} and `presence` (see below). Read only.
//   dp::power_signed(dp, key, divisor) — z2m valueConverter.power (lib/tuya.ts:1901-1907): `v > 0x0fffffff ? (0x1999999c - v) * -1 : v`,
//     a meter that exports counts the negative power from 0x1999999c upwards (z2m#18603). Decode only (z2m's power has no `to`).
//   dp::sdm01_variant(dp, v1_key, v1_divisor, &v2) / dp::sdm01_v2_only(dp, key, divisor) — the SDM01 unit generations (devices/tuya.ts:
//     1750-1762): the datapoints only a V2 unit sends set a per-device flag, and twelve datapoints mean one key on a V1 unit and another
//     on a V2 unit. See tuya_dp_expand_sdm01_variant below.
//   dp::temperature_legacy_sign(dp, key) — the temperature of z2m's legacy converters tuya_temperature_humidity_sensor and tuya_air_quality
//     (lib/legacy.ts:3119, :2061): `(value > 0x2000 ? value - 0xffff : value) / 10`, so a 16-bit negative sent as 0x0000FFF6 reads -0.9. Decode only.
//   kTuyaCircuitBreakerFaultTable — z2m circuitBreakerFaultList (lib/tuya.ts:315-333) for dp::fault_bitmap.
//   dp::system_mode_power(cfg) + dp::system_mode_mode(cfg) — a thermostat whose power is a bool datapoint and whose mode is an enum datapoint,
//     both one `system_mode` (z2m BAC-001 tuya.ts:9508-9560 + bac001SystemMode :618, BAC-002-ALZB :9309-9444, L2-T-F-MF :30624-30735).
//     See tuya_dp_expand_system_mode_power below.
//   dp::cover_position(dp, key) — z2m valueConverter.coverPosition: the position as reported and, as
//     z2m's converter publishes alongside, `state` CLOSE at 0 else OPEN (z2m's invert_cover option is not
//     offered by the hub: its default, off). Written as the plain number.
//   dp::cover_position_inv(dp, key) — z2m valueConverter.coverPositionInverted: the position published as 100 - raw
//     (clamped to 0..100 first, as the hub always has) and `state` CLOSE when that is 0 else OPEN; written as 100 - v.
//     The inversion is done here and by the write flag, once: a row is this or a plain kTuyaDpFlagInvertPosition row
//     (dp::position_inv), never both.
//
// z2m-source: lib/tuya.ts valueConverter.scale0_254to0_1000 / valueConverter.raw / valueConverter.coverPosition /
// valueConverter.coverPositionInverted / valueConverter.static / valueConverter.errorOrBatteryLow,
// getDataValue,
// dpValueFromString.

#include <cstddef>
#include <cstdint>
#include <span>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

// TuyaDpMapEntry::flags bit for dp::text (encode side in tz_tuya_datapoints). 0x800: it was 0x400, the same bit as
// kTuyaDpFlagLookupFallback (_shared.hpp), so each flag read as the other on a row of the other type.
inline constexpr std::uint16_t kTuyaDpFlagText = 0x800;
// A row that only decodes: tz_tuya_datapoints never picks it for a write of its key (the row before it, of the other wire
// type, does). The twin of a plain-number lookup (dp::lookup_twin) carries it.
inline constexpr std::uint16_t kTuyaDpFlagDecodeOnly = 0x1000;
// A Bool `state` row with z2m `skip: tuya.skip.stateOnAndBrightnessPresent` (lib/tuya.ts:1338-1343): a write of `state` is dropped (no frame,
// the write counts as kept) when the same message carries `brightness` and the kept `state` already equals the written one (dp::state_skip_on_brightness).
inline constexpr std::uint16_t kTuyaDpFlagSkipOnBrightness = 0x2000;
// On the value twin of a lookup (dp::lookup_twin_enum_wire): z2m's lookup holds tuya.enum(n) values, so the Enum row before the twin writes an
// enum datapoint (type 4), not the value datapoint a plain-number lookup writes (tz_tuya_datapoints, has_value_twin). The twin still decodes a value report.
inline constexpr std::uint16_t kTuyaDpFlagTwinEnumWire = 0x4000;
// Every TuyaDpMapEntry::flags bit is one distinct bit: a new flag that reuses a value fails to compile.
static_assert(kTuyaDpFlagInvertBool + kTuyaDpFlagInvertPosition + kTuyaDpFlagScheduleDay + kTuyaDpFlagBoolEnum +
                      kTuyaDpFlagEnumBool + kTuyaDpFlagNumericLookup + kTuyaDpFlagSaswellSchedule + kTuyaDpFlagSigned8 +
                      kTuyaDpFlagSigned16 + kTuyaDpFlagLookupFallback + kTuyaDpFlagText + kTuyaDpFlagDecodeOnly + kTuyaDpFlagSkipOnBrightness + kTuyaDpFlagTwinEnumWire ==
                  (kTuyaDpFlagInvertBool | kTuyaDpFlagInvertPosition | kTuyaDpFlagScheduleDay | kTuyaDpFlagBoolEnum |
                   kTuyaDpFlagEnumBool | kTuyaDpFlagNumericLookup | kTuyaDpFlagSaswellSchedule | kTuyaDpFlagSigned8 |
                   kTuyaDpFlagSigned16 | kTuyaDpFlagLookupFallback | kTuyaDpFlagText | kTuyaDpFlagDecodeOnly | kTuyaDpFlagSkipOnBrightness | kTuyaDpFlagTwinEnumWire),
              "TuyaDpMapEntry::flags: two flags share a bit");
static_assert(kTuyaDpFlagSkipOnBrightness <= 0xFFFF && (kTuyaDpFlagSkipOnBrightness & (kTuyaDpFlagSkipOnBrightness - 1)) == 0 &&
                  kTuyaDpFlagDecodeOnly <= 0xFFFF && (kTuyaDpFlagDecodeOnly & (kTuyaDpFlagDecodeOnly - 1)) == 0 &&
                  (kTuyaDpFlagText & (kTuyaDpFlagText - 1)) == 0,
              "flags is 16 bits, one bit per flag");
// Longest text a write sends: the hub builds a write in a 64-byte frame, 9 bytes of it the setData header.
inline constexpr std::uint8_t kTuyaTextMax = 55;

bool tuya_dp_expand_round_scaled(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_brightness_steps(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// The write side of dp::brightness_steps: the datapoint value z2m sends for a brightness (0..254, a float is compared as is).
std::int64_t tuya_brightness_steps_to_device(double brightness);
bool tuya_dp_expand_cover_position(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_cover_position_inv(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_text(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_value_is(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_static_label(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_error_or_battery_low(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_none_presence_move(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// HY607W-3A DP128 `mode_state` (z2m tuya.ts:26906): a raw datapoint whose FIRST byte is the mode {0 manual, 1 auto, 3 temp_override}; a plain number is read as that byte, any other
// byte publishes nothing. Written as the one raw byte [n] (a word that is no mode sends nothing: raw_write.cpp, kTuyaRawWriterFirstByteLookup). `expand_cfg` is the table.
struct TuyaFirstByteCfg { const TuyaEnumEntry* tbl; std::uint8_t n; };
bool tuya_dp_expand_first_byte_lookup(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// ── system_mode from a power datapoint and a mode datapoint ──────────
//
// z2m keeps DP1 (power, a bool) and DP2 (mode, an enum {cool 0, heat 1, fan_only 2}) as two datapoints of ONE `system_mode`: the value
// published is "off" while the power is off, else the mode, and the mode is kept (meta.state.system_mode_device) for the next power-on.
// Two rows build it, the power row (decode only) and the mode row (the one a write of `system_mode` takes):
//   power report   -> "off" when false, else the kept mode, else `fallback` (z2m `system_mode_device ?? "cool"`; L2-T-F-MF "fan_only");
//   mode report    -> `system_mode_device` = the mode word, `system_mode` = the word, or "off" while the power is KNOWN to be off when
//                     `follows_power` (BAC-001: bac001SystemMode reads power_state_device; BAC-002-ALZB and L2-T-F-MF return the word
//                     whatever the power);
//   follows_power also keeps `power_state_device` (the power report publishes it).
// What is kept is the hub's shadow, read through RuntimeContext::state_text (nothing kept, or no hook: the power report publishes `fallback`);
// the datapoints of ONE report see each other first (z2m runs them in order on one meta.state). One order differs from z2m on purpose:
// [mode, power false] publishes "off" here (the unit is off); z2m's merge of one report keeps the earlier mode value (lib/tuya.ts:4035) and
// publishes it. A mode no row names publishes nothing (z2m BAC-001 publishes its default and forgets the kept mode; the device sends no such value).
// A write of `system_mode`: "off" is DP power false; a mode is DP power true, then DP mode enum. The enum goes as the frame AFTER the
// power frame: the sender sends the frames before the main one whether or not they went, and the frames after it only when the main frame
// was handed to the radio (the hub knows only that local send result: a power frame lost over the air still lets the mode frame go; z2m awaits
// the send itself and throws, so it never sends the mode when the power frame fails). A word that is no mode is refused before any frame.
struct TuyaSystemModeCfg {
    std::uint8_t         power_dp;
    std::uint8_t         mode_dp;
    const TuyaEnumEntry* modes;
    std::uint8_t         n;
    const char*          fallback;
    bool                 follows_power;
};
// DP2 of the fan-coil thermostats (BAC-001, BAC-002-ALZB, L2-T-F-MF): z2m `["cool", "heat", "fan_only"][v]`.
inline constexpr TuyaEnumEntry kTuyaFcuSystemModes[] = { { 0, "cool" }, { 1, "heat" }, { 2, "fan_only" } };
bool tuya_dp_expand_system_mode_power(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tuya_dp_expand_system_mode_mode(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// The write of `system_mode` for a row of tuya_dp_expand_system_mode_mode (tz_tuya_datapoints calls it).
bool tz_tuya_system_mode(const TuyaDpMapEntry& e, const Value& input, RuntimeContext& ctx, std::span<std::uint8_t> out,
                         std::size_t& out_size);

// z2m valueConverter.power: the key is published as `v > 0x0fffffff ? (0x1999999c - v) * -1 : v` (an Int; a Float when the row has a
// divisor). A value datapoint only; any other wire type abstains like a Numeric row.
bool tuya_dp_expand_power_signed(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// AR331Pro DP102 / DP105 / DP108 (z2m tuya.ts:6641-6649 `{from: v => Math.round(v / 60), to: v => Math.round(v) * 60}`): seconds on the wire, minutes on the hub.
// The read rounds a half up (Math.round: 30 s is 1 min, 29 s 0); the write rounds the minutes FIRST and then multiplies (1.5 min is 120 s, not 90 s).
bool tuya_dp_expand_minutes(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// PO-THCO-EAU DP34 battery (tuya.ts:11788 `scale(0, 100, 50, 150)`): the device counts 50..150, z2m publishes raw - 50 and does not clamp. Read only.
bool tuya_dp_expand_battery_minus_50(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// z2m divideByWithLimits(value, min, max) (lib/tuya.ts:1553; TRV603-WZ DP4 `divideByWithLimits(10, 0, 35)`, tuya.ts:13344): the datapoint over the row's divisor, clamped to
// [min, max] on the way in (the device reports -5000 while it is off); the write is the row's own x divisor (the expose bounds hold the range).
struct TuyaClampCfg { double min; double max; };
bool tuya_dp_expand_clamped(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// `v > limit ? v / 10 : v` (AE-720K DP24 local_temperature, tuya.ts:25996-26003: the unit reports tenths or whole degrees); the limit is the row's `divisor`.
bool tuya_dp_expand_div10_above(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// The seconds of a write of `in` minutes (false: not a number).
bool tuya_minutes_to_seconds(const Value& in, std::int64_t& seconds);
// AR331Pro DP114 `override_temperature` (tuya.ts:6657-6678): a value datapoint (uint32) or a raw one of two bytes little-endian; `raw > 32767 ? raw - 65536 : raw`,
// / 10, clamped to 5..40 (a knob turned below 5 degrees underflows to a huge number). A raw shorter than two bytes publishes nothing (z2m: null). The write is the
// row's own x10. z2m's fzLocal.ar331ProDp114Corrector (tuya.ts:2393-2425) also WRITES the clamped number back after a 2 s debounce: a decode has no send path
// here, so it is not ported (the published value is the clamped one either way).
bool tuya_dp_expand_override_temperature(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// z2m legacy temperature: `(v > 0x2000 ? v - 0xffff : v) / 10` (lib/legacy.ts:2061, :3119), a Float. A value datapoint only; any other wire type abstains.
bool tuya_dp_expand_legacy_sign(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// SDM01 (z2m devices/tuya.ts:1750-1762, rows :19676-19703). The V1 and the V2 unit share one fingerprint and one application version; z2m
// takes a unit for a V2 as soon as it reports a datapoint only a V2 sends (sdm01V2Only: 23, 29, 32, 50, 121, 122, 123, 126, 127, 128), keeps
// that in the device's meta (persisted) and from then on reads twelve datapoints (103, 104, 105, 108, 109, 110, 112, 113, 114, 117, 118, 119)
// under the V2 key and divisor (sdm01Variant). Until the first V2-only datapoint arrives (and for a V1 unit, which never sends one) the V1 key
// applies. The flag lives in DeviceRuntimeState::scratch (a host with no store never leaves V1): it is not persisted, so after a hub restart a
// V2 unit reads as V1 until its next V2-only datapoint, which it sends with every report cycle. The datapoints of one report are decoded in
// the order they arrive, as in z2m: a V2-only datapoint switches the datapoints after it in the same report.
inline constexpr std::size_t kSdm01V2Slot = 0;    // DeviceRuntimeState::scratch[0] = 1 once a V2-only datapoint was seen
struct TuyaSdm01V2 { const char* key; std::int32_t divisor; };
// `expand_cfg` is the `const TuyaSdm01V2*` of the V2 reading; the row's own key / divisor are the V1 reading.
bool tuya_dp_expand_sdm01_variant(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// A V2-only datapoint: sets the flag, then publishes the row's key / divisor like a Numeric row.
bool tuya_dp_expand_sdm01_v2_only(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// z2m circuitBreakerFaultList (lib/tuya.ts:315-333), the word of bit N: bit 14 is `magnetism` (circuitBreakerFaults;
// circuitBreakerFaults1, which SPM01 / SPM02 / SPM01V2.5 / Nous D4Z use, names it `negative_power`: those keep their own tables). For
// dp::fault_bitmap(dp, "faults", &kTuyaCircuitBreakerFaultTable): the active words in bit order joined by ",", "" when none, and a bit
// beyond the list is ignored.
extern const char* const kTuyaCircuitBreakerFaults[];
extern const TuyaFaultTable kTuyaCircuitBreakerFaultTable;

// One setting on two value datapoints (z2m me201wzSetting(newDp), tuya.ts:2736: ME201WZ `installation_height` DP19 / DP115, `liquid_depth_max` DP21 / DP116; "firmware ME201Z.x uses DP115 / DP116
// instead of DP19 / DP21, write both"): the `to` sends Math.round(v * scale) on `twin_dp` first, then tz.datapoints sends the same number on the row's datapoint. The row's frame is the main one
// and the twin's goes BEFORE it (the sender sends the frames before the main one first), so the wire order is z2m's: twin, then row. A value that is no number (a Bool, a word, NaN) or no
// s32 is refused, nothing is sent. The decode of both datapoints stays two plain rows of the definition's map.
struct TuyaValueTwinCfg {
    const char*   key;
    std::uint8_t  dp;        // the row's datapoint (main frame)
    std::uint8_t  twin_dp;   // the datapoint z2m's `to` sends first
    std::int32_t  scale;
};
bool tz_tuya_value_twin(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                        std::span<std::uint8_t> out, std::size_t& out_size);
namespace dp {

// z2m valueConverterBasic.scale(0, 254, 0, device_max): the device counts 0..device_max (1000 for most dimmers, 100 for
// the MS032Z stair-light controller).
constexpr TuyaDpMapEntry scale_0_254_n(std::uint8_t dp_id, const char* key, std::uint16_t device_max) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, static_cast<float>(device_max) / 254.0f,
             &tuya_dp_expand_round_scaled, nullptr };
}

constexpr TuyaDpMapEntry scale_0_254(std::uint8_t dp_id, const char* key) {
    return scale_0_254_n(dp_id, key, 1000);
}

// dpBinary with z2m `skip: tuya.skip.stateOnAndBrightnessPresent` (kTuyaDpFlagSkipOnBrightness): the `state` of a datapoint dimmer.
constexpr TuyaDpMapEntry state_skip_on_brightness(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Bool, 1, nullptr, 0, kTuyaDpFlagSkipOnBrightness };
}

// z2m's TS0601_fan_5_levels_and_light_5_levels DP105 `brightness` (tuya.ts:18489-18509): not a scale but five steps on
// a value datapoint. Read: <= 300 -> 51, <= 410 -> 102, <= 520 -> 153, <= 650 -> 203, else 254. Write: <= 25 -> 300,
// <= 76 -> 410, <= 127 -> 520, <= 178 -> 650, else 1000 (the encode side is in tz_tuya_datapoints).
constexpr TuyaDpMapEntry brightness_steps(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_brightness_steps, nullptr };
}

constexpr TuyaDpMapEntry text(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::String, 1, nullptr, 0, kTuyaDpFlagText, 0.0f, &tuya_dp_expand_text, nullptr };
}

constexpr TuyaDpMapEntry cover_position(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_cover_position, nullptr };
}

// kTuyaDpFlagInvertPosition is the write side (100 - v); the decode is the expander, which replaces the flag's own.
constexpr TuyaDpMapEntry cover_position_inv(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, kTuyaDpFlagInvertPosition, 0.0f,
             &tuya_dp_expand_cover_position_inv, nullptr };
}

// z2m valueConverterBasic.lookup with plain numbers (no tuya.enum()): a value datapoint (type 2) both ways.
constexpr TuyaDpMapEntry numeric_lookup(std::uint8_t dp_id, const char* key, const TuyaEnumEntry* tbl,
                                        std::uint8_t n) {
    return { dp_id, key, TuyaDpType::Numeric, 1, tbl, n, kTuyaDpFlagNumericLookup };
}

// z2m valueConverterBasic.lookup with plain numbers decodes a datapoint of ANY wire type (getHandlersForDP / tuyaDatapoints `from`
// read the value whatever the type) and writes a value datapoint (type 2); a lookup of tuya.enum(n) writes an enum (type 4). A
// ZHAC lookup row decodes ONE wire type, so the other wire type was dropped. Q4 (PROGRESS.md "Synthesis"): beside the existing row
// (Enum row = dp::enum_lookup, or Numeric row = dp::numeric_lookup) put its twin: the same table on the OTHER wire type,
// decode-only. An Enum row beside a Numeric twin WRITES a value datapoint (z2m: a plain number is sent as type 2; owner 2026-12-15, the Q4 house rule
// "write type unchanged" is gone); a report of either type publishes `key` once (an enum report only matches
// the Enum row, a value report the Numeric one). The twin goes AFTER the row it twins (a derived expose list takes the first
// row of a key).
constexpr TuyaDpMapEntry lookup_twin(std::uint8_t dp_id, const char* key, const TuyaEnumEntry* tbl, std::uint8_t n,
                                     TuyaDpType other) {
    return { dp_id, key, other, 1, tbl, n,
             static_cast<std::uint16_t>(kTuyaDpFlagDecodeOnly | (other == TuyaDpType::Numeric ? kTuyaDpFlagNumericLookup : 0)) };
}

// The twin of a lookup z2m builds from tuya.enum(n) values: it decodes a value report, the Enum row before it keeps writing an enum datapoint.
constexpr TuyaDpMapEntry lookup_twin_enum_wire(std::uint8_t dp_id, const char* key, const TuyaEnumEntry* tbl, std::uint8_t n) {
    return { dp_id, key, TuyaDpType::Numeric, 1, tbl, n,
             static_cast<std::uint16_t>(kTuyaDpFlagDecodeOnly | kTuyaDpFlagNumericLookup | kTuyaDpFlagTwinEnumWire) };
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

// The converter of one TuyaValueTwinCfg (a static constexpr), listed BEFORE the definition's wildcard datapoint converter: that one leaves a key to the converter that names it.
constexpr TzConverter value_twin_tz(const TuyaValueTwinCfg* cfg) {
    return TzConverter{ .key = cfg->key, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_tuya_value_twin, .user_config = cfg };
}

// The power datapoint of a TuyaSystemModeCfg (decode only) and its mode datapoint (the row that writes). `cfg` is a static constexpr.
constexpr TuyaDpMapEntry system_mode_power(const TuyaSystemModeCfg& cfg) {
    return { cfg.power_dp, "system_mode", TuyaDpType::Bool, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f,
             &tuya_dp_expand_system_mode_power, &cfg };
}
constexpr TuyaDpMapEntry system_mode_mode(const TuyaSystemModeCfg& cfg) {
    return { cfg.mode_dp, "system_mode", TuyaDpType::Enum, 1, cfg.modes, cfg.n, 0, 0.0f,
             &tuya_dp_expand_system_mode_mode, &cfg };
}

// z2m `[dp, key, valueConverter.errorOrBatteryLow]` (key may be null: `[dp, null, ...]`). The entry type (Bool) is what
// a hub-derived expose list and a write of `key` see: the old `fault_alarm` / `battery_low` Bool row.
constexpr TuyaDpMapEntry error_or_battery_low(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Bool, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_error_or_battery_low, nullptr };
}

// z2m ZY-M100-24GV3 DP1 (tuya.ts:21251-21275): `[1, null, {from: (v) => ...}]`, one datapoint, two keys: 0 -> state "none" + presence false, 1 -> "presence" + true,
// 2 -> "move" + true, any other number -> "none" + false. An enum or a value datapoint is read; a boolean datapoint is read as 0 / 1 (z2m gives none / false for it;
// the stub this definition replaced read it as presence, so it is kept). Read only: the row has no key, a write of `state` / `presence` finds no datapoint.
constexpr TuyaDpMapEntry none_presence_move(std::uint8_t dp_id) {
    return { dp_id, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_none_presence_move, nullptr };
}

// z2m `[dp, key, valueConverter.power]` (tuya.ts:18154, :18193, :26084-26085): signed power. Read only.
constexpr TuyaDpMapEntry power_signed(std::uint8_t dp_id, const char* key, std::int32_t divisor = 1) {
    return { dp_id, key, TuyaDpType::Numeric, divisor, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_power_signed, nullptr };
}

// z2m AR331Pro `{from: v => Math.round(v / 60), to: v => Math.round(v) * 60}` (tuya.ts:6641-6649): a duration in minutes over seconds.
constexpr TuyaDpMapEntry minutes(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_minutes, nullptr };
}

// z2m `scale(0, 100, 50, 150)` battery (PO-THCO-EAU DP34). Read only.
constexpr TuyaDpMapEntry battery_minus_50(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_battery_minus_50, nullptr };
}

// z2m divideByWithLimits (see tuya_dp_expand_clamped): `cfg` is a static constexpr.
constexpr TuyaDpMapEntry clamped(std::uint8_t dp_id, const char* key, std::int32_t divisor, const TuyaClampCfg& cfg) {
    return { dp_id, key, TuyaDpType::Numeric, divisor, nullptr, 0, 0, 0.0f, &tuya_dp_expand_clamped, &cfg };
}

// z2m `v > limit ? v / 10 : v` (see tuya_dp_expand_div10_above): the limit rides in the row's `divisor`. Read only.
constexpr TuyaDpMapEntry div10_above(std::uint8_t dp_id, const char* key, std::int32_t limit) {
    return { dp_id, key, TuyaDpType::Numeric, limit, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_div10_above, nullptr };
}

// z2m AR331Pro DP114 (see tuya_dp_expand_override_temperature): divisor 10 is the write side.
constexpr TuyaDpMapEntry override_temperature(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 10, nullptr, 0, 0, 0.0f, &tuya_dp_expand_override_temperature, nullptr };
}

// z2m legacy tuya_temperature_humidity_sensor / tuya_air_quality `temperature` (lib/legacy.ts:3119, :2061). Read only.
constexpr TuyaDpMapEntry temperature_legacy_sign(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 10, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_legacy_sign, nullptr };
}

// z2m `[dp, null, sdm01Variant(v1Key, v1Conv, v2Key, v2Conv)]`: V1 reading in the row, V2 reading in `v2`. Read only.
constexpr TuyaDpMapEntry sdm01_variant(std::uint8_t dp_id, const char* v1_key, std::int32_t v1_divisor, const TuyaSdm01V2* v2) {
    return { dp_id, v1_key, TuyaDpType::Numeric, v1_divisor, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_sdm01_variant, v2 };
}

// z2m `[dp, key, sdm01V2Only(conv)]`. Read only.
constexpr TuyaDpMapEntry sdm01_v2_only(std::uint8_t dp_id, const char* key, std::int32_t divisor = 1) {
    return { dp_id, key, TuyaDpType::Numeric, divisor, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_sdm01_v2_only, nullptr };
}

}  // namespace dp
}  // namespace zhc::tuya
