// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_water_valve (tuya.ts:3662-3815).
// The datapoint table of the two TS0601_water_valve ids (_TZE200_vuwtqx0t, _TZE284_vuwtqx0t): the old shared table kTbl_TuyaDpMapEntry_0e12aa13d9bd (only
// these two defs used it) with DP16 `meter_id` also read as text and DP26 `voltage` (x10 mV, z2m multiplyBy10). Own header: tables_tuya.hpp keeps its row counts.
#pragma once
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::tuya {
inline constexpr TuyaDpMapEntry kWaterValveDp[8] = {
    { 1, "water_consumed", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "report_period", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_36560fe6fc88, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_36560fe6fc88)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_36560fe6fc88[0]) },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "auto_clean", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "meter_id", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    dp::text(16, "meter_id"),   // z2m raw + e.text: a string / raw datapoint is read as text (the Numeric row above reads a value datapoint)
    { 22, "temperature", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    dp::numeric(26, "voltage", -10),   // z2m multiplyBy10 (tuya.ts:3797): mV, was battery_voltage / 100
};
}  // namespace zhc::tuya
