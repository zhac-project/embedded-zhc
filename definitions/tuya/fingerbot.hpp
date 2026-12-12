// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0001_fingerbot (tuya.ts:20431-20480). The five _TZ3210_ fingerbots' own datapoint table: the shared
// kTbl_TuyaDpMapEntry_c837f486686c (7 rows) plus DP107 `touch` (lookup {ON true, OFF false}, tuya.ts:20475; a Bool row behind the
// Binary expose). A header of its own so tables_tuya.hpp (every def includes it) keeps its row count.
#pragma once
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::tuya {
namespace fingerbot_detail {
inline constexpr const auto& kMode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_03f15c9ac6ec;
inline constexpr const auto& kReverse = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;
}
inline constexpr TuyaDpMapEntry kFingerbotDp[8] = {
    { 101, "mode", ::zhc::TuyaDpType::Enum, 1, fingerbot_detail::kMode, sizeof(fingerbot_detail::kMode) / sizeof(fingerbot_detail::kMode[0]) },
    { 102, "lower", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "reverse", ::zhc::TuyaDpType::Enum, 1, fingerbot_detail::kReverse, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 105, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "upper", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    dp::binary(107, "touch"),
    { 109, "program", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
}  // namespace zhc::tuya
