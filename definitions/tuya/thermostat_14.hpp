// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m TS0601_thermostat_14 (AVATTO radiator valve, `_TZE204_vjpaih9f` / `_TZE284_vjpaih9f`, tuya.ts:28464-28565): the datapoint rows of both
// definitions. They used to be the shared table kTbl_TuyaDpMapEntry_a2fc078c2e86 (these two defs are its only users, now unused); Task 49 adds
//   DP3  running_state {0 idle, 1 heat}  (a plain-number lookup: read from a value or an enum datapoint, Task 16 twin; read only in z2m's expose)
//   DP15 window_open   {0 CLOSE, 1 OPEN} (a Binary State expose: Bool, true = OPEN, W6-T7c2; a value or an enum datapoint)
// DP35 `battery_low` + `error` (errorOrBatteryLow), the schedule days and DP2 preset / system_mode are the rows of the old table, unchanged.
// z2m-source: tuya.ts #TS0601_thermostat_14

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

inline constexpr TuyaEnumEntry kThermostat14Running[] = { { 0, "idle" }, { 1, "heat" } };
inline constexpr TuyaEnumEntry kThermostat14WindowOpen[] = { { 1, "true" } };

inline constexpr TuyaDpMapEntry kThermostat14Rows[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779[0]) },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_820397c66188, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_820397c66188)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_820397c66188[0]) },
    dp::enum_lookup(3, "running_state", kThermostat14Running, 2),
    dp::lookup_twin(3, "running_state", kThermostat14Running, 2, ::zhc::TuyaDpType::Numeric),
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Enum, 1, kThermostat14WindowOpen, 1, kTuyaDpFlagEnumBool | kTuyaDpFlagDecodeOnly },
    dp::value_is(15, "window_open", kThermostat14WindowOpen, 1),
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    dp::schedule_day(28, "schedule_monday", 4, 1),
    dp::schedule_day(29, "schedule_tuesday", 4, 2),
    dp::schedule_day(30, "schedule_wednesday", 4, 3),
    dp::schedule_day(31, "schedule_thursday", 4, 4),
    dp::schedule_day(32, "schedule_friday", 4, 5),
    dp::schedule_day(33, "schedule_saturday", 4, 6),
    dp::schedule_day(34, "schedule_sunday", 4, 7),
    dp::error_or_battery_low(35, "battery_low"),
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "frost_protection_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};

}  // namespace zhc::tuya
