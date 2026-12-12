// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Task 51 (z2m parity, tuya.ts:19520-20150, :21749, :22452, :27317): datapoint rows of the energy meters that got a new row. They were shared
// kTbl_TuyaDpMapEntry_* tables (still in tables_tuya.cpp, copied here verbatim) and a changed row count there would rebuild every file that
// includes tables_tuya.hpp. Written by zhac-tools/parity/tuya_2026_12_11/scripts/t51_energy_tables.py.
// z2m-source: tuya.ts #SPM02V3 / #SDM01V1.5 / #SDM02V1 / #SPM01V1-GT / #SPM02V1-GT / #SDM01V1-GT / #SDM02V1-GT / #TS0601_bidirectional_energy meter / #TOWSMR1 / #TO-Q-SA1 / #PJ-1203A

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/pj1203a.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

// z2m lookup of the event datapoint (TOWSMR1 tuya.ts:22634-22662, TO-Q-SA1 :27448-27474): plain numbers, so a value report and an enum
// report both publish. z2m's lookup word is `timing_switch_on` (its expose list says `timing_switch_On`: follow the lookup).
inline constexpr TuyaEnumEntry kEnergyEvent[] = {
    {0,"normal"}, {1,"over_current_trip"}, {2,"over_power_trip"}, {3,"high_temp_trip"}, {4,"over_voltage_trip"}, {5,"under_voltage_trip"},
    {6,"over_current_alarm"}, {7,"over_power_alarm"}, {8,"high_temp_alarm"}, {9,"over_voltage_alarm"}, {10,"under_voltage_alarm"},
    {11,"remote_on"}, {12,"remote_off"}, {13,"manual_on"}, {14,"manual_off"}, {15,"leakage_trip"}, {16,"leakage_alarm"}, {17,"restore_default"},
    {18,"automatic_closing"}, {19,"electricity_shortage"}, {20,"electricity_shortage_alarm"}, {21,"timing_switch_on"}, {22,"timing_switch_off"},
};
inline constexpr std::uint8_t kEnergyEventCount = sizeof(kEnergyEvent) / sizeof(kEnergyEvent[0]);
inline constexpr TuyaEnumEntry kEnergyFlow[] = { {0,"consuming"}, {1,"producing"} };

// SPM02V3 / SDM01V1.5 (tuya.ts:19564, :19752): + DP102 update_frequency
inline constexpr TuyaDpMapEntry kEnergySpm02v3Rows[] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 29, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "voltage_a", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "current_a", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 105, "power_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "power_factor_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "energy_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "energy_produced_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 112, "voltage_b", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "current_b", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 114, "power_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "power_factor_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "energy_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 119, "energy_produced_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 121, "voltage_c", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 122, "current_c", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 123, "power_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 126, "power_factor_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 127, "energy_c", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 128, "energy_produced_c", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

// SDM02V1 (tuya.ts:19813): + DP102 update_frequency
inline constexpr TuyaDpMapEntry kEnergySdm02v1Rows[] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 29, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "voltage_l1", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "current_l1", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 105, "power_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "power_factor_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "energy_l1", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "energy_produced_l1", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 112, "voltage_l2", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "current_l2", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 114, "power_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "power_factor_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "energy_l2", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 119, "energy_produced_l2", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

// SPM01V1-GT (tuya.ts:19862): + DP102 update_frequency
inline constexpr TuyaDpMapEntry kEnergySpm01v1GtRows[] = {
    ::zhc::tuya::dp::phase_variant3(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "device_locating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

// SPM02V1-GT / SDM01V1-GT (tuya.ts:19918, :19983): + DP102 update_frequency
inline constexpr TuyaDpMapEntry kEnergyGtRows[] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysA),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &::zhc::tuya::kTuyaPhaseKeysB),
    ::zhc::tuya::dp::phase_variant2_with_phase(8, &::zhc::tuya::kTuyaPhaseKeysC),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 29, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "device_locating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "power_factor_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 53, "energy_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 57, "energy_produced_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 117, "power_factor_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 54, "energy_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 58, "energy_produced_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 126, "power_factor_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 55, "energy_c", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 59, "energy_produced_c", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

// SDM02V1-GT (tuya.ts:20045): + DP102 update_frequency
inline constexpr TuyaDpMapEntry kEnergySdm02v1GtRows[] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysL1),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &::zhc::tuya::kTuyaPhaseKeysL2),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 29, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "device_locating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "power_factor_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 53, "energy_l1", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 54, "energy_l2", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 117, "power_factor_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 57, "energy_produced_l1", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 58, "energy_produced_l2", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

// TS0601_bidirectional_energy meter (tuya.ts:20070): + DP102 energy_flow {consuming 0, producing 1}
inline constexpr TuyaDpMapEntry kEnergyBidirectionalRows[] = {
    ::zhc::tuya::dp::phase_variant3(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    dp::numeric_lookup(102, "energy_flow", kEnergyFlow, 2),
    dp::lookup_twin(102, "energy_flow", kEnergyFlow, 2, ::zhc::TuyaDpType::Enum),
};

// TOWSMR1 (tuya.ts:22634-22662): + DP110 event
inline constexpr TuyaDpMapEntry kEnergyTowsmr1Rows[] = {
    ::zhc::tuya::dp::phase_variant2(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "leakage_current", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "over_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 103, "under_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 104, "over_current_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 105, "over_power_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 107, "temperature_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 108, "leakage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128[0]) },
    { 112, "auto_reclosing", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 113, "restore_default", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 114, "over_current_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "over_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "under_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "leakage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "temperature_threshold", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 119, "over_power_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 131, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 143, "overcurrent_recloser", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 144, "leakage_recloser", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 145, "overpower_recloser", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    dp::numeric_lookup(110, "event", kEnergyEvent, kEnergyEventCount),
    dp::lookup_twin(110, "event", kEnergyEvent, kEnergyEventCount, ::zhc::TuyaDpType::Enum),
};

// TO-Q-SA1 (tuya.ts:27448-27474): + DP110 event
inline constexpr TuyaDpMapEntry kEnergyToQSa1Rows[] = {
    ::zhc::tuya::dp::phase_variant2(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 13, "test1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "over_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164[0]) },
    { 103, "under_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164[0]) },
    { 104, "over_current_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164[0]) },
    { 105, "over_power_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164[0]) },
    { 107, "temperature_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_667b5319c164[0]) },
    { 114, "over_current_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "over_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "under_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "temperature_threshold", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 119, "over_power_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 125, "forward_electricity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 131, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    dp::numeric_lookup(110, "event", kEnergyEvent, kEnergyEventCount),
    dp::lookup_twin(110, "event", kEnergyEvent, kEnergyEventCount, ::zhc::TuyaDpType::Enum),
};

// PJ-1203A (tuya.ts:21821-21833)
inline constexpr TuyaDpMapEntry kEnergyPj1203aRows[] = {
    { 111, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 112, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 129, "update_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // PJ-1203A per-channel assembler (z2m tuya.ts:21821-21833): flow 102 / 104, power 101 / 105, current 113 / 114, power factor 110 / 121
    pj1203a_row(102, ::zhc::TuyaDpType::Enum, &kPj1203aFlowA), pj1203a_row(102, ::zhc::TuyaDpType::Numeric, &kPj1203aFlowA),
    pj1203a_row(104, ::zhc::TuyaDpType::Enum, &kPj1203aFlowB), pj1203a_row(104, ::zhc::TuyaDpType::Numeric, &kPj1203aFlowB),
    pj1203a_row(101, ::zhc::TuyaDpType::Numeric, &kPj1203aPowerA), pj1203a_row(105, ::zhc::TuyaDpType::Numeric, &kPj1203aPowerB),
    pj1203a_row(113, ::zhc::TuyaDpType::Numeric, &kPj1203aCurrentA), pj1203a_row(114, ::zhc::TuyaDpType::Numeric, &kPj1203aCurrentB),
    pj1203a_row(110, ::zhc::TuyaDpType::Numeric, &kPj1203aPfA), pj1203a_row(121, ::zhc::TuyaDpType::Numeric, &kPj1203aPfB),
    dp::ignored(115),   // power_ab is recomputed by the assembler
    { 106, "energy_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 108, "energy_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 107, "energy_produced_a", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 109, "energy_produced_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};

}  // namespace zhc::tuya
