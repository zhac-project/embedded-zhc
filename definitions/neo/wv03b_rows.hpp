// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Neo NAS-WV03B / NAS-WV03B2 sprinkler timers: the datapoint rows of the shared tables kTbl_TuyaDpMapEntry_5c52dab59b98 (14 rows) and kTbl_TuyaDpMapEntry_ad814ca78a38 (21 rows)
// (frozen: many definitions use them) with one row changed: DP107 `refresh` is a bool datapoint behind the one-word enum z2m lists (te.refresh(), valueConverter.refresh:
// the word "refresh" -> bool 01). A true report reads "refresh", a false one publishes nothing (z2m publishes "idle" for every report). Access round 2026-12-14, item 0 (review b2-I1).
#pragma once
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::neo::wv03b {
inline constexpr ::zhc::tuya::TuyaEnumEntry kRefreshWord[] = { {1, "refresh"} };
// NAS-WV03B2 (_TZE204_a9ojznj8, _TZE284_a9ojznj8)
inline constexpr ::zhc::tuya::TuyaDpMapEntry kRows14[14] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c[0]) },
    { 5, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_left", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "weather_delay", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8[0]) },
    { 38, "normal_timer", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 42, "weather_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "smart_irrigation", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "on_with_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "single_watering_duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "refresh", ::zhc::TuyaDpType::Bool, 1, kRefreshWord, 1, ::zhc::tuya::kTuyaDpFlagBoolEnum },
};
// NAS-WV03B and its white labels
inline constexpr ::zhc::tuya::TuyaDpMapEntry kRows21[21] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_912a7e2ee06c[0]) },
    { 5, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_left", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "water_current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 11, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "water_total", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 19, "fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "weather_delay", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c78b6f48cd8[0]) },
    { 38, "normal_timer", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 42, "weather_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "smart_irrigation", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "quantitative_watering", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "flow_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "surplus_flow", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "single_watering_duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "refresh", ::zhc::TuyaDpType::Bool, 1, kRefreshWord, 1, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 108, "single_watering_amount", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "on_with_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "quantitative_water_linkage", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
}  // namespace zhc::devices::neo::wv03b
