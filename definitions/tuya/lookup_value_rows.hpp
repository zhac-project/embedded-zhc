// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// F3 (owner 2026-12-15, answer to the Tuya round's question 5): Tuya writes follow z2m's DP type. A plain-number lookup
// (`valueConverterBasic.lookup({celsius: 0, fahrenheit: 1})`, no tuya.enum()) is a VALUE datapoint (type 2) in z2m, and an Enum row that has a
// value twin (dp::lookup_twin(..., Numeric)) writes one (tz_tuya_datapoints, has_value_twin) and decodes a report of either type.
// The definitions below shared a frozen shared table (definitions/_shared_tables/tables_tuya.cpp, never edited) whose Enum rows had no twin: each
// array is that table's rows verbatim plus the twin of the lookups z2m writes as numbers, placed after the Enum row it twins.
#pragma once
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"

namespace zhc::tuya {

inline constexpr TuyaDpMapEntry kF3Rows_cd80fb335684[13] = {
    { 106, "dry", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "temperature_unit", ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]), ::zhc::TuyaDpType::Numeric),
    // z2m hobeian.ts CS-201Z (F3b): DP104 divideBy10 (tenths of a degree), DP105 / DP102 raw (whole percent). They were x1 / x100 / x100.
    { 104, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "soil_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "temperature_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "soil_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "soil_warning", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_5ebda9600ed1[10] = {
    ::zhc::tuya::dp::state_skip_on_brightness(1, "state"),   // z2m tuya.ts:6820 skip: stateOnAndBrightnessPresent (all 27 users are TS0601_dimmer_1_gang_1)
    ::zhc::tuya::dp::scale_0_254(2, "brightness"),
    ::zhc::tuya::dp::scale_0_254(3, "min_brightness"),
    { 4, "light_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::lookup_twin(4, "light_type", ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::scale_0_254(5, "max_brightness"),
    { 6, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "power_on_behavior", ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), ::zhc::TuyaDpType::Numeric),
    { 21, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d[0]) },
};

inline constexpr TuyaDpMapEntry kF3Rows_48935a2a385f[5] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(3, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
};

inline constexpr TuyaDpMapEntry kF3Rows_b7965649817d[8] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "smoke_concentration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 11, "fault_alarm", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 17, "self_test", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_d72f32359f34[4] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_1456c9b6712b[6] = {
    { 1, "gas", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 8, "self_test", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 9, "self_test_result", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "self_test_result", ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]), ::zhc::TuyaDpType::Numeric),
    { 11, "fault_alarm", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_f63c0ecba872[6] = {
    { 1, "carbon_monoxide", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "co", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "self_test_result", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "self_test_result", ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]), ::zhc::TuyaDpType::Numeric),
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_061e202296e3[8] = {
    { 1, "air_quality", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_929ad3c2d602, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_929ad3c2d602)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_929ad3c2d602[0]) },
    { 2, "co2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "alarm_ringtone", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_daea6c90712c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_daea6c90712c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_daea6c90712c[0]) },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 17, "backlight_mode", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_89c8475a10af[16] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(3, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    { 10, "max_temperature_alarm", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 11, "min_temperature_alarm", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 12, "max_humidity_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "min_humidity_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "temperature_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00[0]) },
    { 15, "humidity_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00[0]) },
    { 17, "temperature_periodic_report", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "humidity_periodic_report", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 20, "humidity_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_a9f645746510[10] = {
    { 1, "gas", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "gas_value", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "alarm_ringtone", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_35fb0e814111, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_35fb0e814111)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_35fb0e814111[0]) },
    { 7, "alarm_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "self_test", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 9, "self_test_result", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "self_test_result", ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2[0]), ::zhc::TuyaDpType::Numeric),
    { 10, "preheat", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::ignored(13),   // z2m [13, null, null]: alarm_switch, "unclear what it does"
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_f5fc0448d449[6] = {
    { 3, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(3, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "sensitivity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163[0]) },
    { 102, "disarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d3a778a608b2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d3a778a608b2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d3a778a608b2[0]) },
    { 103, "silence_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_c956fbd6ada7[7] = {
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "temperature_unit", ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]), ::zhc::TuyaDpType::Numeric),
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};

inline constexpr TuyaDpMapEntry kF3Rows_4c1735865a22[15] = {
    { 101, "temperature_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00[0]) },
    { 102, "humidity_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00[0]) },
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 110, "temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "humidity_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "max_temperature_alarm", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "min_temperature_alarm", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "max_humidity_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "min_humidity_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "schedule_periodic", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
};

}  // namespace zhc::tuya
