// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// BLE-YL01 pool water-quality sensor (`_TZE200_v1jqz5cy`, `_TZE200_d9mzkhoq`; z2m tuya.ts:22138-22260). The 16 rows of the shared
// kTbl_TuyaDpMapEntry_f4675065f4ef (copied verbatim: a changed row count there would rebuild every file that includes tables_tuya.hpp)
// plus DP10 `ph` (Task 54): z2m's own converter `v > 99 ? v / 100 : v / 10` (tuya.ts:22243-22252), so 720 and 72 both read 7.2.
// Written by hand; header-only so that no widely included header changes.
// z2m-source: tuya.ts #BLE-YL01

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"

namespace zhc::tuya {

inline bool tuya_dp_expand_ph_ble_yl01(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.out_key || (raw.type != ValueType::Int && raw.type != ValueType::Uint)) return false;
    const double v = raw.type == ValueType::Int ? static_cast<double>(raw.i) : static_cast<double>(raw.u);
    Value r{}; r.type = ValueType::Float;
    r.f = static_cast<float>(v > 99.0 ? v / 100.0 : v / 10.0);
    out.put(e.out_key, r);
    return true;
}

inline constexpr TuyaDpMapEntry kBleYl01Rows[] = {
    { 1, "tds", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 7, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "ph", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_ph_ble_yl01, nullptr },
    { 11, "ec", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "orp", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "free_chlorine", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "backlightvalue", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "ph_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "ph_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "ec_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "ec_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "orp_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "orp_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "free_chlorine_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "free_chlorine_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "salinity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

}  // namespace zhc::tuya
