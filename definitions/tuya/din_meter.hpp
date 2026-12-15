// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m TS0601_din_2 (`_TZE200_lsanae15`, `_TZE204_lsanae15`; tuya.ts:14517-14582) and TS0601_din_3 (`_TZE200_rhblgy0z`, `_TZE204_rhblgy0z`; :14583-14649):
// the datapoint rows of the four definitions. They shared kTbl_TuyaDpMapEntry_607a86aad407 / kTbl_TuyaDpMapEntry_2ec3714321f3 with the EA4161C-BI
// (`_TZE204_l6llgoxq`); that definition keeps 607a86aad407 (its DP18 needs a hardware capture), 2ec3714321f3 was removed. Task 50 adds, for din_2 / din_3 only,
//   DP10 fault      lookup {clear 0, over_current_threshold 1, over_power_threshold 2, over_voltage_threshold 4, wrong_frequency_threshold 8}
//                   (plain numbers: read from an enum or a value datapoint, Task 16 twin; written as an enum datapoint if ever, the expose is State)
//   DP18 meter_id   z2m `raw` into e.text("meter_id", STATE): a string datapoint (dp::text).
// TS0601_din_4 (`_TZE200_abatw3kj`, `_TZE204_4bjixefp`, `_TZE204_fhvdgeuh`; tuya.ts:24220-24278) had kTbl_TuyaDpMapEntry_3e9368cca323 (these three were its only users,
// removed); Task 50 adds DP102 reclosing_allowed_times, DP104 reclosing_enable, DP105 timer, DP127 status {standby 0, active 1} (a plain-number lookup,
// Task 16 twin) and DP134 power_on_behavior {off 0, on 1, previous 2} (z2m powerOnBehaviorEnum). DP12 clear_energy stays out (z2m `raw`, its wire type
// needs a bench trace).
// z2m-source: tuya.ts #TS0601_din_2 / #TS0601_din_3 / #TS0601_din_4

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

inline constexpr TuyaEnumEntry kDinMeterFault[] = {
    { 0, "clear" }, { 1, "over_current_threshold" }, { 2, "over_power_threshold" }, { 4, "over_voltage_threshold" }, { 8, "wrong_frequency_threshold" },
};
inline constexpr std::uint8_t kDinMeterFaultCount = sizeof(kDinMeterFault) / sizeof(kDinMeterFault[0]);

#define ZHC_DIN_METER_COMMON_ROWS                                                                                                   \
    dp::phase_variant2(6, &kTuyaPhaseKeysPlain),                                                                                    \
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },                                                                \
    dp::enum_lookup(10, "fault", kDinMeterFault, kDinMeterFaultCount),                                                              \
    dp::lookup_twin(10, "fault", kDinMeterFault, kDinMeterFaultCount, ::zhc::TuyaDpType::Numeric),                                  \
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },                                                                     \
    { 17, nullptr, ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_threshold8, nullptr },                           \
    dp::text(18, "meter_id"),                                                                                                       \
    { 20, "clear_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },                                                               \
    dp::ignored(3), dp::ignored(4), dp::ignored(11), dp::ignored(21), dp::ignored(22), dp::ignored(23), dp::ignored(24)

inline constexpr TuyaDpMapEntry kDin2Rows[] = { ZHC_DIN_METER_COMMON_ROWS };
inline constexpr TuyaDpMapEntry kDin3Rows[] = {
    ZHC_DIN_METER_COMMON_ROWS,
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};
#undef ZHC_DIN_METER_COMMON_ROWS

inline constexpr TuyaEnumEntry kDin4Status[] = { { 0, "standby" }, { 1, "active" } };
inline constexpr auto& kDin4PowerOn = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
inline constexpr TuyaDpMapEntry kDin4Rows[] = {
    dp::phase_variant2(6, &kTuyaPhaseKeysPlain),
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "leakage", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    dp::fault_bitmap(9, "faults", &kTuyaCircuitBreakerFaultTable),   // z2m circuitBreakerFaults (tuya.ts:24249)
    { 102, "reclosing_allowed_times", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "reclosing_enable", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "timer", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    dp::enum_lookup(127, "status", kDin4Status, 2),
    dp::lookup_twin(127, "status", kDin4Status, 2, ::zhc::TuyaDpType::Numeric),
    dp::enum_lookup(134, "power_on_behavior", kDin4PowerOn, 3),
    dp::lookup_twin_enum_wire(134, "power_on_behavior", kDin4PowerOn, 3),   // z2m: lookup of tuya.enum(n): an enum write, a value report still decodes
};

}  // namespace zhc::tuya
