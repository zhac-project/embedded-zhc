// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya temperature / humidity / motion sensors that read the Tuya custom cluster manuSpecificTuya2 (0xE002) or a tenths humidity
// (z2m parity Tasks 52-53):
//   KCTW1Z (`_TZ3000_itnrsufe`, tuya.ts:17577): fzLocal.humidity10 (measuredValue / 10, only 0..100: tuya.ts:1969-1978),
//     fzLocal.temperature_unit / tzLocal.temperature_unit (attribute 57355 = 0xE00B enum8, {celsius 0, fahrenheit 1}: tuya.ts:1979-1992, :1300-1315).
//   LCZ030 (`_TZ3000_qaaysllp`, tuya.ts:16535): fzLocal.ts0201_temperature_humidity_alarm (tuya.ts:1941-1968) and the four int16 alarm
//     limits written as raw attributes (tzLocal.ts0201_temperature_humidity_alarm, tuya.ts:1660-1685; ids from lib/tuya.ts:5762-5768).
//   TS020C (tuya.ts:3459): fzLocal.ts020cIlluminance, attribute 57345 (0xE001) -> `illuminance` (tuya.ts:2087-2096).
// z2m-source: tuya.ts #KCTW1Z / #LCZ030 / #TS020C

#include <cstdint>

#include "definitions/_generic/_shared.hpp"

namespace zhc::tuya {

// z2m humidity10: `humidity = measuredValue / 10`, published only inside 0..100 (anything else, e.g. the 0xFFFF "invalid", is dropped).
inline bool fz_humidity10(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || (v->type != ValueType::Uint && v->type != ValueType::Int)) return false;
    const double h = (v->type == ValueType::Uint ? static_cast<double>(v->u) : static_cast<double>(v->i)) / 10.0;
    if (h < 0.0 || h > 100.0) return false;
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(h);
    out.put("humidity", o);
    return true;
}
inline constexpr FzConverter kFzHumidity10{
    .family            = FrameFamily::Zcl,
    .cluster           = "msRelativeHumidity",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_humidity10 },
    .user_config       = nullptr,
};

// KCTW1Z temperature_unit
inline constexpr generic::ZclWriteLookup kTuya2TemperatureUnit[] = { {"celsius", 0}, {"fahrenheit", 1} };
inline constexpr generic::ZclAttrRow kKctw1zRows[] = { { 57355, "temperature_unit", 1, kTuya2TemperatureUnit, 2 } };
inline constexpr generic::ZclAttrMap kKctw1zMap{ kKctw1zRows, 1 };
inline constexpr FzConverter kFzKctw1zUnit = generic::zcl_attr_fz("manuSpecificTuya2", &kKctw1zMap);
inline constexpr generic::ZclWriteSpec kKctw1zUnitSpec{ "temperature_unit", 57355, 0x30, 0, kTuya2TemperatureUnit, 2 };
inline constexpr TzConverter kTzKctw1zUnit = generic::zcl_write_tz("manuSpecificTuya2", 0xE002, &kKctw1zUnitSpec);

// LCZ030 alarm limits (int16 0xD00A / 0xD00B / 0xD00D / 0xD00E) and alarm states (enum8 0xD00F humidity, 0xD006 temperature)
inline constexpr generic::ZclWriteLookup kLcz030HumidityAlarm[] = { {"below_min_humdity", 0}, {"over_humidity", 1}, {"off", 2} };   // z2m's spelling
inline constexpr generic::ZclWriteLookup kLcz030TemperatureAlarm[] = { {"below_min_temperature", 0}, {"over_temperature", 1}, {"off", 2} };
inline constexpr generic::ZclAttrRow kLcz030Rows[] = {
    { 0xD00A, "alarm_temperature_max" }, { 0xD00B, "alarm_temperature_min" },
    { 0xD00D, "alarm_humidity_max" },    { 0xD00E, "alarm_humidity_min" },
    { 0xD00F, "alarm_humidity", 1, kLcz030HumidityAlarm, 3 },
    { 0xD006, "alarm_temperature", 1, kLcz030TemperatureAlarm, 3 },
};
inline constexpr generic::ZclAttrMap kLcz030Map{ kLcz030Rows, sizeof(kLcz030Rows) / sizeof(kLcz030Rows[0]) };
inline constexpr FzConverter kFzLcz030Alarms = generic::zcl_attr_fz("manuSpecificTuya2", &kLcz030Map);
inline constexpr generic::ZclWriteSpec kLcz030TempMaxSpec{ "alarm_temperature_max", 0xD00A, 0x29, 0, nullptr, 0 };
inline constexpr generic::ZclWriteSpec kLcz030TempMinSpec{ "alarm_temperature_min", 0xD00B, 0x29, 0, nullptr, 0 };
inline constexpr generic::ZclWriteSpec kLcz030HumMaxSpec{ "alarm_humidity_max", 0xD00D, 0x29, 0, nullptr, 0 };
inline constexpr generic::ZclWriteSpec kLcz030HumMinSpec{ "alarm_humidity_min", 0xD00E, 0x29, 0, nullptr, 0 };
inline constexpr TzConverter kTzLcz030TempMax = generic::zcl_write_tz("manuSpecificTuya2", 0xE002, &kLcz030TempMaxSpec);
inline constexpr TzConverter kTzLcz030TempMin = generic::zcl_write_tz("manuSpecificTuya2", 0xE002, &kLcz030TempMinSpec);
inline constexpr TzConverter kTzLcz030HumMax = generic::zcl_write_tz("manuSpecificTuya2", 0xE002, &kLcz030HumMaxSpec);
inline constexpr TzConverter kTzLcz030HumMin = generic::zcl_write_tz("manuSpecificTuya2", 0xE002, &kLcz030HumMinSpec);

// TS020C: manuSpecificTuya2 attribute 57345 (0xE001) -> illuminance (z2m reads attributeReport only; the hub never reads it)
inline constexpr generic::ZclAttrRow kTs020cRows[] = { { 57345, "illuminance" } };
inline constexpr generic::ZclAttrMap kTs020cMap{ kTs020cRows, 1 };
inline constexpr FzConverter kFzTs020cIlluminance = generic::zcl_attr_fz("manuSpecificTuya2", &kTs020cMap);

}  // namespace zhc::tuya
