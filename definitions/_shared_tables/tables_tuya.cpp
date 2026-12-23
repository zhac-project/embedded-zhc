// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: shared flash tables, first made by a script and now edited by hand.
// Tables spelled identically in two or more definition files, kept once in flash.
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/f3pro_names.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/zy_m100.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ballast.hpp"
#include "definitions/_generic/bit_flags.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/ias_wd.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/_generic/lock.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/text_attrs.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/wall_clock.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/schneider/_shared.hpp"
#include "definitions/makegood/_shared.hpp"
#include "definitions/manhot/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/tv02_frost.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "zhc/runtime/store.hpp"

namespace zhc::shared_tables {
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_00bc7cc2f461[4] = {
    { 1,  "state_l1",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2,  "state_l2",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), 0 },
    { 15, "indicate_light",    ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae[0]), 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_04ae3186ec2d[8] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "brightness_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "brightness_min_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "brightness_max_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1[0]) },
    { 21, "light_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc[0]) },
    { 26, "switch_backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_053ec5630b4d[21] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c90fc37f709, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c90fc37f709)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c90fc37f709[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 25, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 4, 7),
    ::zhc::tuya::dp::error_or_battery_low(35, "fault_alarm"),
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 49, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_06f8e2143ac8[25] = {
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d28dee8ba6f0, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d28dee8ba6f0)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d28dee8ba6f0[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 43, "sensor_choose", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3ab320c93233, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3ab320c93233)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3ab320c93233[0]) },
    { 44, "backlight", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 45, "comfort_warm_floor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323[0]) },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_52f3095a5e7f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52f3095a5e7f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52f3095a5e7f[0]) },
    { 101, "control_algorithm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d[0]) },
    { 102, "delta_t_rcwc_alg", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "device_pair_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c2bf962d66b9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c2bf962d66b9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c2bf962d66b9[0]) },
    { 105, "temperature_set_enabled_while_blocked", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "valve_protection", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb[0]) },
    { 108, "relay_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785[0]) },
    ::zhc::tuya::dp::schedule_day(109, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(110, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(111, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(112, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(113, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(114, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(115, "schedule_sunday", 4, 7),
    { 120, "sensor_error", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_0c797f4282e6[3] = {
    { 1,  "state",                          ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), 0 },
    { 15, "indicate_light",    ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae[0]), 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_0d76ccfcae67[21] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysA),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &::zhc::tuya::kTuyaPhaseKeysB),
    ::zhc::tuya::dp::phase_variant2_with_phase(8, &::zhc::tuya::kTuyaPhaseKeysC),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "over_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad[0]) },
    { 103, "under_voltage_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad[0]) },
    { 104, "over_current_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad[0]) },
    { 105, "over_power_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad[0]) },
    { 107, "temperature_setting", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3354d58bf1ad[0]) },
    { 110, "last_event", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9f9d155d87d2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f9d155d87d2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f9d155d87d2[0]) },
    { 112, "clear_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 113, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 114, "current_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "over_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "under_voltage_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "temperature_threshold", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 119, "over_power_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 131, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::ignored(3),   // z2m `[3, null, null]` (tuya.ts:23817, TOQCB2-80): Monthly, but sends data only after request
    ::zhc::tuya::dp::ignored(4),   // z2m `[4, null, null]` (tuya.ts:23818, TOQCB2-80): Dayly, but sends data only after request
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_0de239fca441[6] = {
    { 1, "gas", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "gas_value", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 10, "preheat", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "fault_alarm", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_1449e09a4a9f[8] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "state_l7", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "state_l8", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_14ac790ea353[13] = {
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163[0]) },
    { 103, "soil_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "soil_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    { 105, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    { 106, "illuminance_calibration", ::zhc::TuyaDpType::Numeric, -10, nullptr, 0, 0 },
    { 107, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    // DP110 is asymmetric (v26.125.0): the device reports the warning state, a
    // write sets the threshold. Decode-only row first, write-only row second.
    { 110, "soil_moisture_warning", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "soil_moisture_warning_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::tuya_dp_expand_ignore, nullptr },
    { 111, "water_warning", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ca8cce472f67, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ca8cce472f67)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ca8cce472f67[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_1714fc60b503[12] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 24, "test_bit", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "backlight_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_179c9504d1d5[8] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "power_on_behavior", ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), ::zhc::TuyaDpType::Numeric),
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 21, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 22, "power", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 23, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_196005c97452[1] = {
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_1c037f5f7606[15] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "countdown_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "countdown_l5", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "countdown_l6", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_213ba1459e8e[7] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysA),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &::zhc::tuya::kTuyaPhaseKeysB),
    ::zhc::tuya::dp::phase_variant2_with_phase(8, &::zhc::tuya::kTuyaPhaseKeysC),
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    ::zhc::tuya::dp::power_signed(9, "power"),   // z2m valueConverter.power (tuya.ts:18193)
};
// z2m TS0601_cover_10 (tuya.ts:11371-11393): DP2 coverPosition (position + derived state), DP3 valueConverter.raw (position only).
// Not shared with the Moes ZC-LS02 (_TZE284_koxaopnk, moes.ts:913), whose DP2 / DP3 are coverPositionInverted: it keeps the table above.
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_TS0601_cover_10[4] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_8400e3d3e17f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8400e3d3e17f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8400e3d3e17f[0]) },
    ::zhc::tuya::dp::cover_position(2, "position"),
    { 3, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // z2m TS0601_cover_10 / Moes ZC-LS02 DP5: lookup({normal: false, reversed: true}) over a boolean datapoint.
    { 5, "motor_direction", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
};
// z2m F3-Pro (tuya.ts:28274-28281): DP1-8 valueConverter.static("scene_N"); both users are F3-Pro fingerprints.
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_21daab62825d[53] = {
    ::zhc::tuya::dp::static_label(1, "action", "scene_1"),
    ::zhc::tuya::dp::static_label(2, "action", "scene_2"),
    ::zhc::tuya::dp::static_label(3, "action", "scene_3"),
    ::zhc::tuya::dp::static_label(4, "action", "scene_4"),
    ::zhc::tuya::dp::static_label(5, "action", "scene_5"),
    ::zhc::tuya::dp::static_label(6, "action", "scene_6"),
    ::zhc::tuya::dp::static_label(7, "action", "scene_7"),
    ::zhc::tuya::dp::static_label(8, "action", "scene_8"),
    { 102, "led_bright_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "led_bright_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "led_bright_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "led_bright_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "led_warm_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "led_warm_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "led_warm_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "led_warm_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "cover_position_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "cover_position_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "cover_position_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "cover_position_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "led_switch_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 118, "led_switch_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 119, "led_switch_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 120, "led_switch_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 121, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 122, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 123, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 124, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[0]),   // 125 led_switch_name_l1: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[1]),   // 126 led_switch_name_l2: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[2]),   // 127 led_switch_name_l3: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[3]),   // 128 led_switch_name_l4: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[4]),   // 129 cover_name_l1: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[5]),   // 130 cover_name_l2: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[6]),   // 131 cover_name_l3: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[7]),   // 132 cover_name_l4: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    { 133, "cover_state_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab[0]) },
    { 134, "cover_state_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab[0]) },
    { 135, "cover_state_l3", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab[0]) },
    { 136, "cover_state_l4", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab[0]) },
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[8]),   // 137 switch_name_l1: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[9]),   // 138 switch_name_l2: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[10]),   // 139 switch_name_l3: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[11]),   // 140 switch_name_l4: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[12]),   // 141 scene_name_l1: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[13]),   // 142 scene_name_l2: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[14]),   // 143 scene_name_l3: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[15]),   // 144 scene_name_l4: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[16]),   // 145 scene_name_l5: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[17]),   // 146 scene_name_l6: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[18]),   // 147 scene_name_l7: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    ::zhc::tuya::text_codec_row(&::zhc::tuya::kF3ProNames[19]),   // 148 scene_name_l8: z2m utf16BEHexString (lib/tuya.ts:2987-3002)
    { 149, "backlight_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_23a79d127b69[3] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 4, "tamper", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "battery_low", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_24103a005d91[6] = {
    { 1, "occupancy", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 101, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "usb_power", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_2596ce935571[7] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 9, "self_test", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "self_test", ::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_self_test3[0]), ::zhc::TuyaDpType::Numeric),
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]), ::zhc::TuyaDpType::Numeric),
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_2b56550ca85b[11] = {
    { 36, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4862c4d1b9c4, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4862c4d1b9c4)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4862c4d1b9c4[0]) },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_777304b7c387, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_777304b7c387)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_777304b7c387[0]) },
    { 10, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "temperature_delta", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 31, "working_day", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d40d29f84acc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d40d29f84acc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d40d29f84acc[0]) },
    { 67, "schedule_weekday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
    { 68, "schedule_holiday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_2ebb114c9115[8] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 15, "indicator_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_2fff4380edb7[3] = {
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e[0]) },
    { 2, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354[0]) },
    { 3, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ca4b53c125ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ca4b53c125ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ca4b53c125ea[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_347d18d67967[9] = {
    { 1, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "mode_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5[0]) },
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 30, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 36, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "indicator_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00[0]) },
    { 38, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 103, "induction_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "momentary_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
// BAC-002-ALZB (tuya.ts:9309-9444): DP1 power + DP2 mode {cool, heat, fan_only} are one `system_mode`; a DP2 report is the mode whatever the power
// (unlike BAC-001) and the default while none is kept is cool (dp_extra.hpp).
constexpr ::zhc::tuya::TuyaSystemModeCfg kBac002SystemMode{ 1, 2, ::zhc::tuya::kTuyaFcuSystemModes, 3, "cool", false };
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_3530b6c2e695[11] = {
    ::zhc::tuya::dp::system_mode_power(kBac002SystemMode),
    ::zhc::tuya::dp::system_mode_mode(kBac002SystemMode),
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::calibration_4096(27),
    { 28, "fan_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_bac002(101, "schedule_text"),
    ::zhc::tuya::dp::schedule_bac002_read(101, "schedule"),   // z2m publishes `schedule` too
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_385b5d9a4431[2] = {
    { 5, "motor_direction", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f[0]) },
    { 106, "motor_working_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_3c3f4ec0a437[5] = {
    { 1,  "state_l1",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2,  "state_l2",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3,  "state_l3",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), 0 },
    { 15, "indicate_light",    ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae[0]), 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_3c6abd7581c4[17] = {
    { 19, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa[0]) },
    { 2, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca[0]) },
    { 3, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8[0]) },
    { 4, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd[0]) },
    { 5, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069[0]) },
    { 6, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd[0]) },
    { 7, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d[0]) },
    { 8, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc[0]) },
    { 9, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e[0]) },
    { 10, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95[0]) },
    { 102, "record_rf", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d0ac9cf863d5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d0ac9cf863d5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d0ac9cf863d5[0]) },
    { 102, "clear_rf", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5a90ba9b4d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5a90ba9b4d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5a90ba9b4d[0]) },
    { 103, "rf_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d[0]) },
    { 104, "record_scene", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2e89bebaaf2f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2e89bebaaf2f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2e89bebaaf2f[0]) },
    { 104, "clear_scene", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a5b7ece1a10c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a5b7ece1a10c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a5b7ece1a10c[0]) },
    { 105, "rf_scene_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_42f6a0f37826[5] = {
    { 1, "state",          ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b[0]), 0 },
    { 2, "position",       ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "calibration",    ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_c5501a781525, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c5501a781525)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c5501a781525[0]), 0 },
    { 7, "backlight",      ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "motor_reversal", ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]), 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_44b3bfcb0c96[6] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_4578ae12ec08[17] = {
    { 1,   "preset",                          ::zhc::TuyaDpType::Enum,    1,
           ::zhc::shared_tables::kTbl_TuyaEnumEntry_e3e2128d1e85, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e3e2128d1e85)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e3e2128d1e85[0]), 0 },
    { 2,   "current_heating_setpoint",        ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 3,   "local_temperature",               ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4,   "boost_heating",                   ::zhc::TuyaDpType::Bool,    1,  nullptr, 0, 0 },
    { 5,   "boost_heating_countdown",         ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 7,   "running_state",                   ::zhc::TuyaDpType::Bool,    1,  ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },   // 1 = idle
    { 8,   "window_detection",                ::zhc::TuyaDpType::Bool,    1,  nullptr, 0, 0 },
    { 9,   "window",                          ::zhc::TuyaDpType::Bool,    1,  nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },   // 1 = closed
    { 13,  "child_lock",                      ::zhc::TuyaDpType::Bool,    1,  nullptr, 0, 0 },
    { 14,  "battery",                         ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 103, "boost_heating_countdown_time_set",::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 104, "position",                        ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 105, "local_temperature_calibration",   ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 106, "eco_mode",                        ::zhc::TuyaDpType::Bool,    1,  nullptr, 0, 0 },
    { 107, "eco_temperature",                 ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 108, "max_temperature",                 ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
    { 109, "min_temperature",                 ::zhc::TuyaDpType::Numeric, 1,  nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_46219467f326[4] = {
    { 18, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 19, "power", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 20, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "energy", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_4ab9a1fdfd98[7] = {
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163[0]) },
    { 101, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "report_interval", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_4dbac9d2ddaf[11] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "countdown_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_4ed04101b182[14] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "countdown_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "countdown_l5", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "countdown_l6", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 15, "indicator_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_4fbf1df2d5b2[9] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b[0]) },
    ::zhc::tuya::dp::cover_position_inv(2, "position"),
    ::zhc::tuya::dp::cover_position_inv(3, "position"),
    { 5, "reverse_direction", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778[0]) },
    { 12, "motor_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "upper_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 104, "middle_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 105, "lower_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 106, "motor_working_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_5326d21bae8b[26] = {
    { 2, "preset", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 10, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 15, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_trv602z(102, "schedule_monday", 1),
    ::zhc::tuya::dp::schedule_trv602z(103, "schedule_tuesday", 2),
    ::zhc::tuya::dp::schedule_trv602z(104, "schedule_wednesday", 3),
    ::zhc::tuya::dp::schedule_trv602z(105, "schedule_thursday", 4),
    ::zhc::tuya::dp::schedule_trv602z(106, "schedule_friday", 5),
    ::zhc::tuya::dp::schedule_trv602z(107, "schedule_saturday", 6),
    ::zhc::tuya::dp::schedule_trv602z(108, "schedule_sunday", 7),
    { 110, "motor_thrust", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0a984b01d947, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0a984b01d947)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0a984b01d947[0]) },
    { 111, "display_brightness", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3[0]) },
    { 113, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e[0]) },
    { 114, "position", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 118, "boost_timeset_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 119, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 120, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 121, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 122, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 127, "hysteresis", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_54df498a7b79[21] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "shield_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 4, "detection_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 6, "equipment_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "entry_filter_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "departure_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "cline", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "entry_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "entry_distance_indentation", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 107, "breaker_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a[0]) },
    { 108, "breaker_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 109, "status_indication", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]) },
    { 110, "illuminance_threshold", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 111, "breaker_polarity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7[0]) },
    { 112, "block_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "parameter_setting_result", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "factory_parameters", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_5840781cf4e4[15] = {
    { 1, "state_usb_a", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_usb_c", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_plug_1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_plug_2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown_usb_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "countdown_usb_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "countdown_plug_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "countdown_plug_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_af2d1771ebe5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_af2d1771ebe5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_af2d1771ebe5[0]) },
    { 16, "switch_backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 21, "current", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 22, "power", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 23, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "produced_energy", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_5c52dab59b98[14] = {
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
    { 107, "refresh", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_5e33b25a345f[26] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568[0]) },
    { 8, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "energy_consumed", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 39, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 46, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    { 101, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_boco(114, "schedule_monday", 1),
    ::zhc::tuya::dp::schedule_boco(115, "schedule_tuesday", 2),
    ::zhc::tuya::dp::schedule_boco(116, "schedule_wednesday", 3),
    ::zhc::tuya::dp::schedule_boco(117, "schedule_thursday", 4),
    ::zhc::tuya::dp::schedule_boco(118, "schedule_friday", 5),
    ::zhc::tuya::dp::schedule_boco(119, "schedule_saturday", 6),
    ::zhc::tuya::dp::schedule_boco(120, "schedule_sunday", 7),
    { 123, "boost_timeset_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 126, "auto_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03[0]) },
    { 127, "manual_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03[0]) },
    { 136, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 138, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 139, "window_opening_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e0104f4f7f03[0]) },
    { 140, "window_opening_mode_duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 141, "reset_consumption", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 142, "power_rating", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 144, "mode_switching", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2bcaaf1c8b3d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2bcaaf1c8b3d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2bcaaf1c8b3d[0]) },
    ::zhc::tuya::dp::holiday_boco(143, "holiday_start_stop"),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_607a86aad407[13] = {
    ::zhc::tuya::dp::phase_variant2(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 17, nullptr, ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::tuya_dp_expand_threshold8, nullptr },
    { 18, "meter_id", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 20, "clear_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::ignored(3),   // z2m `[3, null, null]` (tuya.ts:22966, EA4161C-BI): Monthly, but sends data only after request
    ::zhc::tuya::dp::ignored(4),   // z2m `[4, null, null]` (tuya.ts:22967, EA4161C-BI): Dayly, but sends data only after request
    ::zhc::tuya::dp::ignored(11),   // z2m `[11, null, null]` (tuya.ts:22980, EA4161C-BI): Frozen - strange function, in native app - nothing is clear
    ::zhc::tuya::dp::ignored(21),   // z2m `[21, null, null]` (tuya.ts:22985, EA4161C-BI): Forward Energy T1 - don't know what this
    ::zhc::tuya::dp::ignored(22),   // z2m `[22, null, null]` (tuya.ts:22986, EA4161C-BI): Forward Energy T2 - don't know what this
    ::zhc::tuya::dp::ignored(23),   // z2m `[23, null, null]` (tuya.ts:22987, EA4161C-BI): Forward Energy T3 - don't know what this
    ::zhc::tuya::dp::ignored(24),   // z2m `[24, null, null]` (tuya.ts:22988, EA4161C-BI): Forward Energy T4 - don't know what this
};
// SDM01 V2 readings of the twelve datapoints that mean something else on a V2 unit (z2m sdm01Variant, tuya.ts:19676-19692): the V1 reading is
// the row's own key / divisor. A V2 unit is told by its first V2-only datapoint (dp_extra.hpp tuya_dp_expand_sdm01_variant).
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_103{ "voltage_a", 10 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_104{ "current_a", 1000 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_105{ "power_a", 1 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_108{ "power_factor_a", 1 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_109{ "energy_a", 100 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_110{ "energy_produced_a", 100 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_112{ "voltage_b", 10 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_113{ "current_b", 1000 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_114{ "power_b", 1 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_117{ "power_factor_b", 1 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_118{ "energy_b", 100 };
constexpr ::zhc::tuya::TuyaSdm01V2 kSdm01V2_119{ "energy_produced_b", 100 };
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_608eca51e4e5[34] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::report_duration(18, ::zhc::tuya::kTuyaRawWriterDurationSdm01),   // z2m tuya.ts:19622, a fixed template (x 2)
    { 101, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "voltage_a", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::sdm01_variant(103, "current_a", 1000, &kSdm01V2_103),
    ::zhc::tuya::dp::sdm01_variant(104, "power_a", 1, &kSdm01V2_104),
    ::zhc::tuya::dp::sdm01_variant(105, "voltage_b", 10, &kSdm01V2_105),
    { 106, "current_b", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 107, "power_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::sdm01_variant(108, "voltage_c", 10, &kSdm01V2_108),
    ::zhc::tuya::dp::sdm01_variant(109, "current_c", 1000, &kSdm01V2_109),
    ::zhc::tuya::dp::sdm01_variant(110, "power_c", 1, &kSdm01V2_110),
    { 111, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::sdm01_variant(112, "energy_a", 100, &kSdm01V2_112),
    ::zhc::tuya::dp::sdm01_variant(114, "energy_b", 100, &kSdm01V2_114),
    { 116, "energy_c", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    ::zhc::tuya::dp::sdm01_variant(113, "energy_produced_a", 100, &kSdm01V2_113),
    { 115, "energy_produced_b", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    ::zhc::tuya::dp::sdm01_variant(117, "energy_produced_c", 100, &kSdm01V2_117),
    ::zhc::tuya::dp::sdm01_variant(118, "power_factor_a", 1, &kSdm01V2_118),
    ::zhc::tuya::dp::sdm01_variant(119, "power_factor_b", 1, &kSdm01V2_119),
    { 120, "power_factor_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // SDM01 V2-only datapoints (z2m sdm01V2Only, tuya.ts:19694-19703): the first one switches the unit to V2 (dp_extra.hpp).
    ::zhc::tuya::dp::sdm01_v2_only(23, "produced_energy", 100),
    ::zhc::tuya::dp::sdm01_v2_only(29, "power", 1),
    ::zhc::tuya::dp::sdm01_v2_only(32, "ac_frequency", 100),
    ::zhc::tuya::dp::sdm01_v2_only(50, "power_factor", 1),
    ::zhc::tuya::dp::sdm01_v2_only(121, "voltage_c", 10),
    ::zhc::tuya::dp::sdm01_v2_only(122, "current_c", 1000),
    ::zhc::tuya::dp::sdm01_v2_only(123, "power_c", 1),
    ::zhc::tuya::dp::sdm01_v2_only(126, "power_factor_c", 1),
    ::zhc::tuya::dp::sdm01_v2_only(127, "energy_c", 100),
    ::zhc::tuya::dp::sdm01_v2_only(128, "energy_produced_c", 100),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_63b66e7e831c[12] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "state_l7", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "state_l8", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "state_l9", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "state_l10", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "state_l11", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "state_l12", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6495adca03d0[14] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "voltage_a", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "current_a", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 104, "power_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "voltage_b", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "current_b", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 107, "power_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "voltage_c", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "current_c", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 110, "power_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6611689e73d3[15] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    ::zhc::tuya::dp::report_duration(18, ::zhc::tuya::kTuyaRawWriterDurationSpm02V25),   // z2m tuya.ts:19455, a fixed template
    { 23, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 29, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 50, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "voltage_a", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "current_a", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 104, "power_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "voltage_b", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "current_b", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 107, "power_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "voltage_c", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "current_c", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 110, "power_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_67e3cff990d4[13] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "move_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "detection_distance_max", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 9, "distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "presence_timeout", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "presence_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "living_room", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "bedroom", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "bathroom", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "sleep", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "radar_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6a80a3162e56[13] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_105bbff3b179, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_105bbff3b179)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_105bbff3b179[0]) },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184[0]) },
    { 107, "temperature_delta", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 110, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2f9884ab2966, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2f9884ab2966)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2f9884ab2966[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6c068d4fd8fd[13] = {
    ::zhc::tuya::dp::phase_variant1(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "total_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 103, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 109, "energy_reactive", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "power_reactive", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "power_factor", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::fault_bitmap(9, "faults", &::zhc::tuya::kTuyaCircuitBreakerFaultTable),   // z2m circuitBreakerFaults (tuya.ts:14160)
    ::zhc::tuya::dp::ignored(17),   // z2m `[17, null, null]` (tuya.ts:14162, TS0601_din_1): Alarm set1 - value seems garbage "AAAAAAAAAAAAAABkAAEOAACqAAAAAAAKAAAAAAAA"
    ::zhc::tuya::dp::ignored(18),   // z2m `[18, null, null]` (tuya.ts:14163, TS0601_din_1): 18 - Alarm set2 - value seems garbage "AAUAZAAFAB4APAAAAAAAAAA="
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6c460c2ef7ce[4] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    ::zhc::tuya::dp::lookup_twin(2, "power_on_behavior", ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::scale_0_254(3, "brightness"),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6c6c5a44c5cc[19] = {
    { 101, "entry_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "entry_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 103, "departure_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "entry_filter_time", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 105, "block_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "illuminance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "debug_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]) },
    { 109, "debug_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "debug_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "scene_preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_123766d9f2fc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_123766d9f2fc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_123766d9f2fc[0]) },
    { 112, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3fcbf69a72a1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3fcbf69a72a1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3fcbf69a72a1[0]) },
    { 113, "cline", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "status_indication", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]) },
    { 115, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "shield_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 117, "detection_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 118, "equipment_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 119, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 120, "distance_report_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_570095083668, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_570095083668)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_570095083668[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_6d91cb97d691[4] = {
    { 101, "remote_pair", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_962002cdecc3, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 103, "upper_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 104, "middle_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 105, "lower_stroke_limit", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_71b925188e31[8] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_243bf106d83f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_243bf106d83f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_243bf106d83f[0]) },
    { 3, "click_sustain_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "arm_down_percent", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "arm_up_percent", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "auto_adjustment", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "set_switch_state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_7f525f37d765[8] = {
    { 1, "type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b4f88d0d3b60, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b4f88d0d3b60)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b4f88d0d3b60[0]) },
    { 5, "volume", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_235b44592576, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_235b44592576)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_235b44592576[0]) },
    { 6, "power_type", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_YXZBSL_power_type, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_YXZBSL_power_type)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_YXZBSL_power_type[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 7, "duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "alarm", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "battery_level", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163[0]) },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 21, "ringtone", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_72f172480f3c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_72f172480f3c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_72f172480f3c[0]) },
};
// GTZ10 DP2 (tuya.ts:24764-24814, thermostatSystemModeAndPresetMap lib/tuya.ts:2960): one enum, two keys. Read: 0 manual / heat, 1 auto / auto, 2 holiday / heat,
// 3 comfort / heat, 4 eco / heat, 5 off / off. Write: preset {manual 0, auto 1, holiday 2, comfort 3, eco 4, off 5}, system_mode {heat 0, auto 1, off 5} (the
// first row of a word is the one written, so one table does both).
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_GTZ10_preset[6] = {
    { 0, "manual" }, { 1, "auto" }, { 2, "holiday" }, { 3, "comfort" }, { 4, "eco" }, { 5, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_GTZ10_system_mode[6] = {
    { 0, "heat" }, { 1, "auto" }, { 2, "heat" }, { 3, "heat" }, { 4, "heat" }, { 5, "off" },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_824ef6367cfd[45] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kTbl_GTZ10_preset, sizeof(kTbl_GTZ10_preset)/sizeof(kTbl_GTZ10_preset[0]) },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kTbl_GTZ10_system_mode, sizeof(kTbl_GTZ10_system_mode)/sizeof(kTbl_GTZ10_system_mode[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 9, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 10, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "open_window_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 4, 7),
    { 35, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 38, "boost_timeset_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 49, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_8fc77389277e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8fc77389277e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8fc77389277e[0]) },
    { 113, "switch_type", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 119, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec6927e5d2dd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec6927e5d2dd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec6927e5d2dd[0]) },
    { 1, "preheat", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "working_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "temperature_scale", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "max_temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 12, "min_temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 17, "open_window_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "backlight", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 39, "switch_scale", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "local_temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 41, "current_heating_setpoint_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 46, "open_window_temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 48, "valve_testing", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "local_temperature_calibration_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 116, "frost_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "frost_temperature_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "auto_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 120, "multi_control_link", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 121, "holiday_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_82c463185bd5[4] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "fan_speed", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1adda3852562, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1adda3852562)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1adda3852562[0]) },
    { 11, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_962002cdecc3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_962002cdecc3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_962002cdecc3[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_8671619c7017[18] = {
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa[0]) },
    { 2, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca[0]) },
    { 3, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8[0]) },
    { 4, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd[0]) },
    { 5, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069[0]) },
    { 6, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd[0]) },
    { 7, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d[0]) },
    { 8, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc[0]) },
    { 9, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e[0]) },
    { 10, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95[0]) },
    { 11, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d857b49df0ac, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d857b49df0ac)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d857b49df0ac[0]) },
    { 12, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_84fda8f2a9c9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_84fda8f2a9c9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_84fda8f2a9c9[0]) },
    { 13, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_3c3a7f64171c, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c3a7f64171c)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_3c3a7f64171c[0]) },
    { 14, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d95db5ceea7f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d95db5ceea7f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d95db5ceea7f[0]) },
    { 15, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d321b47b73a1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d321b47b73a1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d321b47b73a1[0]) },
    { 16, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6764c4b8db9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6764c4b8db9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6764c4b8db9[0]) },
    { 101, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7e42c62c32a8, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7e42c62c32a8)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7e42c62c32a8[0]) },
    { 102, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0b72bfb14c59, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0b72bfb14c59)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0b72bfb14c59[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_885d9b2ca838[5] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_8df127576bf9[4] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_90be9bb602b0[9] = {
    { 12, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "occupancy", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 104, "presence_timeout", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "move_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "breath_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "move_maximum_range", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "move_minimum_range", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "breath_maximum_range", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "breath_minimum_range", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_90c3aca8fecb[3] = {
    { 2, "state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b[0]) },
    ::zhc::tuya::dp::cover_position(7, "position"),
    ::zhc::tuya::dp::cover_position(8, "position"),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_975b74412f75[7] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 25, "valve_duration_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 26, "valve_duration_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 59, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_98eb9cd313d8[3] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_9e5009307d24[26] = {
    // z2m TRV602 (tuya.ts:12965-12971): the same DP1 / DP6 / DP7 rows as TS0601_thermostat_1 (thermostatSystemModeAndPreset, running_state, window).
    { 1, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_thermostat1_system_mode, 4 },
    { 1, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2499233f0b99, 4 },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    // z2m `[6, "running_state", lookup({heat: 1, idle: 0})]` (plain numbers: a value or an enum report) and `[7, "window", lookup({OPEN: 1, CLOSE: 0})]` (tuya.ts:12781-12782):
    // the pair of rows TRV601 carries; `window` is true = OPEN (a Binary State expose).
    ::zhc::tuya::dp::numeric_lookup(6, "running_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2),
    ::zhc::tuya::dp::lookup_twin(6, "running_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2, ::zhc::TuyaDpType::Enum),
    ::zhc::tuya::dp::value_is(7, "window", ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1),
    { 7, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 8, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 12, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 16, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(17, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(18, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(19, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(20, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(21, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(22, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(23, "schedule_sunday", 4, 7),
    { 101, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "position", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 111, "display_brightness", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3[0]) },
    { 113, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c482fdb1c8d2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c482fdb1c8d2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c482fdb1c8d2[0]) },
    { 114, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_9f6b8b3678b3[2] = {
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_bc3a765e749e[0]) },
    { 2, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dbde7a447354[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_a247a5a27c25[34] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d9b7da10b22f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d9b7da10b22f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d9b7da10b22f[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_f93106483afa, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_f93106483afa)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_f93106483afa[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 32, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 33, "holiday_days", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 34, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 43, "sensor_choose", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ea4a850bc650, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ea4a850bc650)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ea4a850bc650[0]) },
    { 44, "backlight", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_842f7a71036f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_842f7a71036f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_842f7a71036f[0]) },
    { 101, "control_algorithm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d[0]) },
    { 102, "max_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "min_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "max_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "min_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "relay_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_329d22772785[0]) },
    ::zhc::tuya::dp::schedule_day(109, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(110, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(111, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(112, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(113, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(114, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(115, "schedule_sunday", 4, 7),
    { 116, "floor_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 117, "temp_resolution", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_94f9d863d330, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_94f9d863d330)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_94f9d863d330[0]) },
    { 118, "comfort_warm_floor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323[0]) },
    { 120, "sensor_error", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e[0]) },
    { 122, "valve_protection", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ab9f630403e6[9] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "work_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2d597d15ae9f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2d597d15ae9f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2d597d15ae9f[0]) },
    { 3, "brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "color_temp", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 53, "lightpixel_number_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "light_bead_sequence", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9b7b9ee1c69a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9b7b9ee1c69a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9b7b9ee1c69a[0]) },
    { 102, "chip_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_eae2423f41cd, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_eae2423f41cd)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_eae2423f41cd[0]) },
    { 103, "do_not_disturb", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_abc643a38c71[6] = {
    // DP1 fans to two keys (both fire on decode): the string state + the bool.
    { 1, "smoke_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_102cad77870e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_102cad77870e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_102cad77870e[0]) },
    { 1, "smoke", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2ec0af4aac2d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2ec0af4aac2d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2ec0af4aac2d[0]), ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "self_test_result", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4df1022705c4, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4df1022705c4)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4df1022705c4[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 102, "sensitivity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ac3b23663cdc[8] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 7, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 24, "test_bit", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "backlight_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ac8dc8359265[5] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2d11b8c78597, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2d11b8c78597)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2d11b8c78597[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 28, "fan_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ad814ca78a38[21] = {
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
    { 107, "refresh", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "single_watering_amount", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "on_with_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "quantitative_water_linkage", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_af23f49e5e46[20] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b81e01a7409f, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b81e01a7409f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b81e01a7409f[0]) },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 10, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 15, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_39f9322c6a95, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_39f9322c6a95)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_39f9322c6a95[0]) },
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 4, 7),
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d9be0e2d2d74, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d9be0e2d2d74)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d9be0e2d2d74[0]) },
    { 105, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "eco", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_b6a60f8fca9c[23] = {
    { 1, "state_all", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "state_l7", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "state_l8", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "state_l9", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "state_l10", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 111, "state_l11", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 112, "state_l12", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 113, "state_l13", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 114, "state_l14", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "state_l15", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 116, "state_l16", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 117, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 118, "switch_type_l1_l8", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de[0]) },
    { 119, "switch_type_l9_l16", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de[0]) },
    { 120, "switch_mode_l11_l12", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
    { 121, "switch_mode_l13_l14", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
    { 122, "switch_mode_l15_l16", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
};
// TS0601_cover_3 only (the eight users of the table below): z2m coverLimit words; 109ac005fc47 ({up, down, up_delete, ...}) stays for its other users.
constexpr ::zhc::tuya::TuyaEnumEntry kCover3Limit[5] = { {0,"set_up"}, {1,"set_down"}, {2,"delete_up"}, {3,"delete_down"}, {4,"delete_both"} };
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_b9ca134ee4ce[8] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b[0]) },
    ::zhc::tuya::dp::cover_position(2, "position"),
    ::zhc::tuya::dp::cover_position(3, "position"),
    { 5, "reverse_direction", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778[0]) },
    { 12, "motor_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "cover_limit", ::zhc::TuyaDpType::Enum, 1, kCover3Limit, sizeof(kCover3Limit)/sizeof(kCover3Limit[0]) },   // z2m coverLimit (lib/tuya.ts:1772)
    { 20, "click_control", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_babfe4ba171a[14] = {
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "faultalarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184[0]) },
    { 107, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "schedule_weekday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
    { 109, "schedule_holiday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0 },
    { 110, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a[0]) },
};
// ZWT198 / ZWT100-BH (z2m tuya.ts:15992): the table above with DP109 as the two halves of ZWT198_schedule (raw_write.hpp). _TZE284_aaeaifez (AVATTO ZWT100,
// avatto.ts:674, another converter set) shares the table above and keeps its plain Raw rows.
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_ZWT198_TuyaDpMapEntry[17] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "faultalarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184[0]) },
    { 107, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_weekday", false),
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_holiday", true),
    { 110, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a[0]) },
    // z2m tuya.ts:16051-16106: DP4 preset and DP104 working_day per manufacturer. This table = every id but _TZE204_lzriup1j / _TZE204_gops3slb (their preset is manual first,
    // kTbl_ZWT198_manual_first_TuyaDpMapEntry) and _TZE200_viy9ihs7 (its own definition: working_day 6-1 = 1).
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ZWT198_preset_auto, 3 },
    { 104, "working_day", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ZWT198_working_day, 4 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_ZWT198_manual_first_TuyaDpMapEntry[17] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "faultalarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184[0]) },
    { 107, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_weekday", false),
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_holiday", true),
    { 110, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a[0]) },
    // z2m tuya.ts:16051-16106: DP4 preset and DP104 working_day per manufacturer. The two ids with manual first; _TZE204_lzriup1j / _TZE204_gops3slb (their preset is manual first,
    // the rest: kTbl_ZWT198_TuyaDpMapEntry.
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ZWT198_preset_manual, 3 },
    { 104, "working_day", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ZWT198_working_day, 4 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_bc478df42ee3[2] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_bd79150073b1[10] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 19, "dis_current", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "motion_far_detection", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "motion_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "motionless_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "work_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c3712c692cc2, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c3712c692cc2)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c3712c692cc2[0]) },
    { 104, "output_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "output_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "led_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "lux_value", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a93ae732829b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a93ae732829b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a93ae732829b[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_be4685c986ca[13] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "brightness_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "brightness_min_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "brightness_max_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "brightness_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "brightness_min_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "brightness_max_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "countdown_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1[0]) },
    { 21, "light_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc[0]) },
    { 26, "switch_backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_bee462013b9e[15] = {
    { 3, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 24, "tamper", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 27, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 28, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 29, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "admin_code", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "last_added_user_code", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "arm_delay_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "beep_sound_enabled", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "quick_home_enabled", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "quick_disarm_enabled", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "quick_arm_enabled", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 111, "arm_delay_beep_sound", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 112, "user_id", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_bf3b0118882d[3] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "garage_door_contact", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 12, nullptr, ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::tuya_dp_expand_ignore, nullptr },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_bfa3c875dcb5[17] = {
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 6, 7),
    ::zhc::tuya::dp::error_or_battery_low(35, nullptr),
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "pi_heating_demand", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c03f9ae73087[3] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "valve_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a00ee87587d3, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a00ee87587d3)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a00ee87587d3[0]) },
    { 101, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c06687ec19d1[15] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 30, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 45, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 102, "eco_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 104, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "auto_setpoint_override", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 106, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 116, "open_window_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 117, "window_detection_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "boost_heating_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 120, "online", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c15c4c2f9348[8] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "fan_speed", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "light_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 12, "indicator", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_46c3598dc35b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_46c3598dc35b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_46c3598dc35b[0]) },
    { 13, "backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "minimum_speed", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c216aa6a4131[16] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_TV02_preset, 4, ::zhc::tuya::kTuyaDpFlagLookupFallback },   // z2m tv02Preset() (lib/tuya.ts:2594-2612): 0 auto, 1 manual, 2 / 3 holiday (Task 49)
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "device_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },   // z2m valueConverter.raw (tuya.ts:23087): raw, not /100 (Task 49)
    { 36, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(110, "schedule_monday", 4, 0),
    ::zhc::tuya::dp::schedule_day(109, "schedule_tuesday", 4, 0),
    ::zhc::tuya::dp::schedule_day(108, "schedule_wednesday", 4, 0),
    ::zhc::tuya::dp::schedule_day(107, "schedule_thursday", 4, 0),
    ::zhc::tuya::dp::schedule_day(106, "schedule_friday", 4, 0),
    ::zhc::tuya::dp::schedule_day(105, "schedule_saturday", 4, 0),
    ::zhc::tuya::dp::schedule_day(101, "schedule_sunday", 4, 0),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c6addcffc260[22] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "shield_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 4, "detection_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 6, "equipment_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "entry_filter_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "departure_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "cline", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "entry_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "entry_distance_indentation", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 107, "breaker_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a[0]) },
    { 108, "breaker_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 109, "status_indication", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]) },
    { 110, "illuminance_threshold", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 111, "breaker_polarity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7[0]) },
    { 112, "block_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "parameter_setting_result", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "factory_parameters", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "sensor", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069[0]) },
    { 116, "distance_report", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c8cbe6d0cf8f[4] = {
    { 1, "gas", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "gas_value", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 18, "carbon_monoxide", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 19, "co", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_c9ca6372f60c[15] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 30, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::battery_minus_50(34, "battery"),   // z2m scale(0, 100, 50, 150): battery = raw - 50, not clamped (tuya.ts:11788)
    { 101, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 102, "eco_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 103, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 104, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "auto_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 106, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 116, "open_window_temperature", ::zhc::TuyaDpType::Numeric, 2, nullptr, 0, 0 },
    { 117, "open_window_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "boost_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_cb1a1f505cfd[3] = {
    { 2, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 7, "humidity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_cc033ca3c15a[12] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit_convert", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    { 14, "temperature_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895[0]) },
    { 10, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 11, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 15, "humidity_alarm", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_96e99318d895[0]) },
    { 12, "max_humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "min_humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 20, "humidity_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_cf09267fccb4[29] = {
    // z2m thermostatSystemModeAndPreset (lib/tuya.ts:2614-2627, tuya.ts:12774-12776): ONE enum datapoint feeds both keys; read system_mode {0 auto, 1 auto, 2 off,
    // 3 heat}, preset {0 auto, 1 manual, 2 off, 3 on}; write system_mode {auto 1, off 2, heat 3}, preset {auto 0, manual 1, off 2, on 3}; any other value publishes nothing.
    { 1, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_thermostat1_system_mode, 4 },
    { 1, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2499233f0b99, 4 },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "boost_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // z2m `[6, "running_state", lookup({heat: 1, idle: 0})]` (plain numbers: a value or an enum report) and `[7, "window", lookup({OPEN: 1, CLOSE: 0})]` (tuya.ts:12781-12782):
    // the pair of rows TRV601 carries; `window` is true = OPEN (a Binary State expose).
    ::zhc::tuya::dp::numeric_lookup(6, "running_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2),
    ::zhc::tuya::dp::lookup_twin(6, "running_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2, ::zhc::TuyaDpType::Enum),
    ::zhc::tuya::dp::value_is(7, "window", ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1),
    { 7, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 8, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 12, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 16, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(17, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(18, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(19, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(20, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(21, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(22, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(23, "schedule_sunday", 4, 7),
    { 101, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "position", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 116, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc[0]) },
    { 152, "display_brightness", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240[0]) },
    { 153, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9[0]) },
    { 154, "switch_deviation_eco", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d0e5eb599306[9] = {
    ::zhc::tuya::dp::none_presence_move(1),   // z2m ZY-M100-24GV3 DP1 -> state + presence (Task 44, tuya.ts:21251-21275)
    ::zhc::tuya::dp::numeric_drop_zero(2, "move_sensitivity"),   // z2m tuya.ts:21286 `v === 0 ? undefined : v` (Task 55)
    { 3, "detection_distance_min", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 4, "detection_distance_max", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 9, "distance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "find_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::numeric_drop_zero(102, "presence_sensitivity"),   // z2m tuya.ts:21291 (Task 55)
    { 103, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "presence_timeout", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d1f4ca9dae68[27] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a4f48ed93a23, 4 },
    { 1, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2499233f0b99, 4 },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "running_state", ::zhc::TuyaDpType::Numeric, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2, ::zhc::tuya::kTuyaDpFlagNumericLookup },
    { 6, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427, 2 },
    ::zhc::tuya::dp::value_is(7, "window", ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1),   // value report -> Bool (W6-T7c2)
    { 7, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 8, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 12, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 16, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(17, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(18, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(19, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(20, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(21, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(22, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(23, "schedule_sunday", 4, 7),
    { 101, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "position", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 111, "display_brightness", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240[0]) },
    { 113, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc[0]) },
    { 114, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9[0]) },
    { 115, "switch_deviation_eco", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d3668f52dc03[10] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5db547cd40cf, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5db547cd40cf)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5db547cd40cf[0]) },
    ::zhc::tuya::dp::cover_position_inv(2, "position"),
    ::zhc::tuya::dp::cover_position_inv(3, "position"),
    { 4, "opening_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_73d1e1826580, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_73d1e1826580)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_73d1e1826580[0]) },
    { 7, "work_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d665114fea3d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d665114fea3d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d665114fea3d[0]) },
    { 13, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "motor_direction", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ccde803e604d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ccde803e604d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ccde803e604d[0]) },
    { 102, "set_upper_limit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_be6ff5048ba6, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be6ff5048ba6)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_be6ff5048ba6[0]) },
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::text(107, "factory_reset"),   // z2m setLimit -> the string "SET" (lib/tuya.ts:1717-1723), sent as a string datapoint
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d3831ee794b4[1] = {
    ::zhc::tuya::dp::enum_lookup(101, "action", ::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48) / sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48[0])),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d5d2bb64e70e[12] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 13, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 107, "switch_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de[0]) },
    { 113, "switch_mode_l1_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
    { 114, "switch_mode_l3_l4", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
    { 115, "switch_mode_l5_l6", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d6bc2fa53c02[24] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "state_l7", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "state_l8", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "state_l9", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "state_l10", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "state_l11", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "state_l12", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "state_l13", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "state_l14", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "state_l15", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "state_l16", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 111, "state_l17", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 112, "state_l18", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 113, "state_l19", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 114, "state_l20", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "state_l21", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 116, "state_l22", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 117, "state_l23", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 118, "state_l24", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d7d7624d3bdd[8] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 2, "produced_energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "power_factor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::report_duration(18, ::zhc::tuya::kTuyaRawWriterDurationSpm01V2),   // z2m tuya.ts:19144, a fixed template
    { 101, "ac_frequency", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 104, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d81ed6db9c49[27] = {
    // z2m tv02Preset (lib/tuya.ts:2593-2608): read 0 auto, 1 manual, anything else holiday; write holiday = enum 3 (2 for _TZE200_mudxchsu: its own definition).
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_TV02_preset, 4, ::zhc::tuya::kTuyaDpFlagLookupFallback },
    { 8, "open_window", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 10, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },   // TV02FrostProtection: a bool DP (W6-T7c2 fix round 1)
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 31, "working_day", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d770e51a7df9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d770e51a7df9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d770e51a7df9[0]) },
    { 32, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 35, "battery_low", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 45, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "boost_timeset_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "open_window_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_tv02(106, "schedule"),
    // TV02SystemMode (lib/tuya.ts:2863): DP107 is a boolean, false = heat / OFF, true = off / ON.
    { 107, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_TV02_system_mode, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_TV02_system_mode)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_TV02_system_mode[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 107, "heating_stop", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "online", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_single_read(108, "schedule_monday"),
    ::zhc::tuya::dp::schedule_single_read(112, "schedule_tuesday"),
    ::zhc::tuya::dp::schedule_single_read(109, "schedule_wednesday"),
    ::zhc::tuya::dp::schedule_single_read(113, "schedule_thursday"),
    ::zhc::tuya::dp::schedule_single_read(110, "schedule_friday"),
    ::zhc::tuya::dp::schedule_single_read(114, "schedule_saturday"),
    ::zhc::tuya::dp::schedule_single_read(111, "schedule_sunday"),
    ::zhc::tuya::dp::holiday_tv02(46, "holiday_start_stop"),
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d95f0fe88682[24] = {
    { 1, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "mode_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5[0]) },
    { 19, "mode_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149[0]) },
    { 20, "mode_l3", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1[0]) },
    { 21, "mode_l4", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_968edcb2f9ff, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_968edcb2f9ff)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_968edcb2f9ff[0]) },
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 25, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 30, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 31, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 33, "countdown_l4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 36, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "indicator_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00[0]) },
    { 38, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 103, "induction_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "momentary_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "momentary_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "momentary_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "momentary_4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_d9e1844daa12[8] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(2, "brightness"),
    ::zhc::tuya::dp::scale_0_254(3, "min_brightness"),
    { 4, "light_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::scale_0_254(5, "max_brightness"),
    { 6, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 57, "switch_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_dd0ee8d4c8b8[4] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "fan_speed", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_db1441ea9305, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_db1441ea9305)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_db1441ea9305[0]) },
    { 11, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845[0]) },
    { 5, "status_indication", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_e0ee124312bd[19] = {
    { 1, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "action", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 18, "mode_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5[0]) },
    { 19, "mode_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149[0]) },
    { 20, "mode_l3", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1[0]) },
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 25, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 30, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 31, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 36, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "indicator_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00[0]) },
    { 38, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 103, "induction_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 105, "momentary_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "momentary_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "momentary_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_e4bd88eb1f6a[18] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "brightness_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "brightness_min_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "brightness_max_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "brightness_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "brightness_min_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "brightness_max_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "countdown_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "relay_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_9bdc2fd976f1[0]) },
    { 15, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "brightness_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 17, "brightness_min_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "brightness_max_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 20, "countdown_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 21, "light_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc[0]) },
    { 26, "switch_backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_e541731609da[3] = {
    { 1, "vibration", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "buzzer_mute", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_e68f8599d757[13] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "brightness_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "min_brightness_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "switch_type_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de[0]) },
    { 5, "max_brightness_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "brightness_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "min_brightness_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 10, "switch_type_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_14cb43b796de[0]) },
    { 11, "max_brightness_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_e86e45b4e2dd[5] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159[0]) },
    { 19, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
// z2m TS0601_dimmer_2 (tuya.ts:6901-6969): two dpLight channels (state, brightness / min / max scaled 0..1000 -> 0..254), a countdown
// per channel, power_on_behavior and backlight_mode as enums.
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_eb12cc58b433[12] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(2, "brightness_l1"),
    ::zhc::tuya::dp::scale_0_254(3, "min_brightness_l1"),
    ::zhc::tuya::dp::scale_0_254(5, "max_brightness_l1"),
    { 6, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(8, "brightness_l2"),
    ::zhc::tuya::dp::scale_0_254(9, "min_brightness_l2"),
    ::zhc::tuya::dp::scale_0_254(11, "max_brightness_l2"),
    { 12, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 21, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ed34f2a06406[6] = {
    { 1,  "state_l1",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2,  "state_l2",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3,  "state_l3",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4,  "state_l4",                       ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), 0 },
    { 15, "indicate_light",    ::zhc::TuyaDpType::Enum, 1,
       ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae[0]), 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_ee7dc96b20e6[6] = {
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "illuminance_raw", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance_average_20min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "illuminance_maximum_today", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "cleaning_reminder", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },   // z2m trueFalse1 (tuya.ts:6227): v === 1, not inverted (Task 54)
    { 105, "rain_intensity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_efe3b9907450[33] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771[0]) },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771[0]) },
    { 11, "power", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 16, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 17, "window", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_33a3b3036e6e, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_33a3b3036e6e)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_33a3b3036e6e[0]) },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 20, "fault", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 29, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 50, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 103, "temperature_sensibility", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "energy_today", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "energy_yesterday", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "device_mode_type", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1a9c736c0183, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1a9c736c0183)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1a9c736c0183[0]) },
    { 107, "energy", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "week_program_1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "week_program_2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "week_program_3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "week_program_4", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "week_program_5", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "week_program_6", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "week_program_7", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "set_temp_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "radiators_without_integrated_regulation", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 116, "antifrost", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 117, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 118, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 119, "antifrost_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 120, "light", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f3a7630ef74c[8] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 20, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "radar_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "work_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a8486bb2ca80, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a8486bb2ca80)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a8486bb2ca80[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f560b16d0a84[11] = {
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a[0]) },
    { 8, "open_window", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 10, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "battery_low", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "leave_home", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 108, "schedule_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 130, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f56a6da65a57[10] = {
    { 1,   "mode",                       ::zhc::TuyaDpType::Bool,    1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_40b1fdd3d24f,  sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_40b1fdd3d24f)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_40b1fdd3d24f[0]),  ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "irrigation_start_time",      ::zhc::TuyaDpType::String,  1, nullptr, 0, 0 },
    { 102, "irrigation_end_time",        ::zhc::TuyaDpType::String,  1, nullptr, 0, 0 },
    { 103, "cycle_irrigation_num_times", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "irrigation_target",          ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "cycle_irrigation_interval",  ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "battery",                    ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "water_consumed",             ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "last_irrigation_duration",   ::zhc::TuyaDpType::String,  1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f6c7ab421262[13] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(2, "brightness_l1"),
    ::zhc::tuya::dp::scale_0_254(3, "min_brightness_l1"),
    { 4, "light_type_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::scale_0_254(5, "max_brightness_l1"),
    { 6, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(8, "brightness_l2"),
    ::zhc::tuya::dp::scale_0_254(9, "min_brightness_l2"),
    { 10, "light_type_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::scale_0_254(11, "max_brightness_l2"),
    { 12, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f7ad0d1be346[2] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_f8617103f31e[4] = {
    { 3, "battery_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163[0]) },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "alarm_switch", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b87334c3b4cf, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b87334c3b4cf)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b87334c3b4cf[0]) },
    { 102, "alarm_ringtone", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_6e68d7224105, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_6e68d7224105)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_6e68d7224105[0]) },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_fcf111c87029[6] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 2, "smoke_concentration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 11, "device_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "test", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kTbl_TuyaDpMapEntry_fd60fceb5969[8] = {
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "maximum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 108, "minimum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 109, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "fading_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 111, "detection_delay", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_00a05c02c543[5] = {
 {0,"set_up"}, {1,"set_down"}, {2,"delete_up"}, {3,"delete_down"}, {4,"delete_both"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0248b42c8cad[2] = {
 {0, "start"}, {1, "end"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_03234456a683[2] = {
{0,"opening"},{1,"closing"}
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_03f15c9ac6ec[3] = {
    { 0, "click" },
    { 1, "switch" },
    { 2, "program" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_048f24605bf2[2] = {
 {0,"radar_mode"}, {1,"fusion_mode"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_07d98debab00[3] = {
 {0, "off"}, {1, "relay"}, {2, "invert"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0a984b01d947[3] = {
    { 0, "strong" },
    { 1, "middle" },
    { 2, "weak" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0ae632e644f1[3] = {
    {0, "off"}, {1, "on"}, {2, "maintain"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0ae816487a40[2] = {
 {0, "none"}, {1, "all"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0b72bfb14c59[1] = {
    { 0, "scene_18" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0c3bdea6cadc[3] = {
 {0, "off"}, {1, "on_off_status"}, {2, "switch_position"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0ca95426924a[4] = {
    { 0, "off" },
    { 1, "low" },
    { 2, "medium" },
    { 3, "high" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0ce2b4467e02[1] = {
 {0,"start"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_0ec3430de470[2] = {
    { 0, "heat" },
    { 1, "idle" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_102cad77870e[4] = {
    { 0, "alarm" },
    { 1, "normal" },
    { 2, "detecting" },
    { 3, "unknown" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_105bbff3b179[3] = {
    { 0, "manual" },
    { 1, "auto" },
    { 3, "eco" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_109ac005fc47[5] = {
    { 0, "up" },
    { 1, "down" },
    { 2, "up_delete" },
    { 3, "down_delete" },
    { 4, "remove_top_bottom" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_10b5700c696e[2] = {
 {0,"START"}, {1,"END"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_116c020c38ea[3] = {   // PN6 / PN16 only: z2m switchMode2 = {switch 0, curtain 1} (lib/tuya.ts:1659)
    { 0, "switch" },
    { 1, "curtain" },
    { 1, "curtain" },   // padding: the extern declaration says [3] (changing tables_tuya.hpp rebuilds every definition); the first match wins
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_11e8b7e43424[3] = {
    { 0, "approaching" },
    { 1, "departing" },
    { 2, "clear" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_123766d9f2fc[8] = {
    { 0, "Custom" },
    { 1, "Toilet" },
    { 2, "Kitchen" },
    { 3, "Hallway" },
    { 4, "Bedroom" },
    { 5, "Livingroom" },
    { 6, "Meetingroom" },
    { 7, "factory_default" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_14cb43b796de[3] = {
    { 0, "toggle" },
    { 1, "state" },
    { 2, "momentary" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_17efe3069714[4] = {
 {0,"low"}, {1,"medium"}, {2,"high"}, {3,"mute"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1a793c689d1e[4] = {
 {0, "Gear 0"}, {1, "Gear 1"}, {2, "Gear 2"}, {3, "Gear 3"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1a9c736c0183[3] = {
    { 0, "four" },
    { 1, "six" },
    { 2, "switch" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1adda3852562[5] = {
 {0,"1"}, {1,"2"}, {2,"3"}, {3,"4"}, {4,"5"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1b74b08f0869[4] = {
    { 0, "normal" },
    { 1, "on" },
    { 2, "off" },
    { 3, "flash" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1e532e0e7379[3] = {
    { 0, "mute" },
    { 1, "beep" },
    { 2, "music" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1e8b6f5dd7f5[2] = {
    { 0, "knob" },
    { 1, "scene" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_1f64d1d3cc43[2] = {
    { 0, "disable" },
    { 1, "enable" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_21856f487dbd[1] = {
 { 0, "scene_6" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_235b44592576[4] = {
    { 0, "low" },
    { 1, "middle" },
    { 2, "high" },
    { 3, "mute" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_243bf106d83f[2] = {
    { 0, "button" },
    { 1, "switch" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2499233f0b99[4] = {
    {0,"auto"},{1,"manual"},{2,"off"},{3,"on"}
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_25057b60a27a[3] = {
    { 0, "auto" },
    { 1, "heat" },
    { 2, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_25841f353778[2] = {
    { 0, "forward" },
    { 1, "back" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_25d16ab7d8e3[3] = {
    { 0, "high" },
    { 1, "medium" },
    { 2, "low" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_25f810d475bb[4] = {
 {0, "low"}, {1, "medium"}, {2, "high"}, {3, "auto"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_26a20d8c9069[4] = {
    { 0, "on" },
    { 1, "off" },
    { 2, "occupied" },
    { 3, "unoccupied" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_274321251be0[1] = {
 { 1, "on" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_28af6ba6e876[4] = {
 {0, "10"}, {1, "30"}, {2, "60"}, {3, "120"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2916b8b05959[3] = {
 {0,"relay"}, {1,"pos"}, {2,"none"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2a38dd167b8d[2] = {
{0,"fully_close"},{1,"fully_open"}
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2bcaaf1c8b3d[2] = {
    { 0, "four_modes" },
    { 1, "six_modes" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2cce4939179a[2] = {
    { 1, "heat" },
    { 0, "idle" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2d11b8c78597[4] = {
 {0,"cool"}, {1,"heat"}, {2,"fan_only"}, {3,"dry"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2d597d15ae9f[4] = {
    { 0, "white" },
    { 1, "colour" },
    { 2, "scene" },
    { 3, "music" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2e89bebaaf2f[10] = {
    { 0, "scene_1" },
    { 1, "scene_2" },
    { 2, "scene_3" },
    { 3, "scene_4" },
    { 4, "scene_5" },
    { 5, "scene_6" },
    { 6, "scene_7" },
    { 7, "scene_8" },
    { 8, "scene_9" },
    { 9, "scene_10" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2ec0af4aac2d[1] = {
 {0, "alarm"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_2f9884ab2966[4] = {
    { 0, "off" },
    { 1, "always_low" },
    { 2, "always_mid" },
    { 3, "always_high" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_302f4d607864[2] = {
    { 0, "brightness" },
    { 1, "color_temp" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_313e2eaa5ecc[1] = {
 { 0, "scene_8" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_320fb48cab48[3] = {
    { 0, "single" },
    { 1, "double" },
    { 2, "hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_329d22772785[3] = {
    { 0, "NO" },
    { 1, "NC" },
    { 2, "OFF" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3354d58bf1ad[3] = {
    { 0, "closed" },
    { 1, "alarm" },
    { 2, "trip" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_33a3b3036e6e[2] = {
    { 0, "close" },
    { 1, "open" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_35fb0e814111[5] = {
    { 0, "melody_1" },
    { 1, "melody_2" },
    { 2, "melody_3" },
    { 3, "melody_4" },
    { 4, "melody_5" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_36560fe6fc88[8] = {
    { 0, "1h" },
    { 1, "2h" },
    { 2, "3h" },
    { 3, "4h" },
    { 4, "6h" },
    { 5, "8h" },
    { 6, "12h" },
    { 7, "24h" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3964ca5923b8[1] = {
 { 0, "scene_3" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_39f9322c6a95[2] = {
    { 0, "CLOSED" },
    { 1, "OPENED" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3ab320c93233[3] = {
    { 0, "internal" },
    { 1, "all" },
    { 2, "external" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3c3a7f64171c[1] = {
    { 0, "scene_13" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3c78b6f48cd8[4] = {
    { 0, "24h" },
    { 1, "48h" },
    { 2, "72h" },
    { 3, "cancel" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3d815a01222c[6] = {
    {0, "RGB"}, {1, "RBG"}, {2, "GRB"}, {3, "GBR"}, {4, "BRG"}, {5, "BGR"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3d9ef1024912[1] = {
 {1, "true"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_3fcbf69a72a1[3] = {
    { 0, "on" },
    { 1, "occupied" },
    { 2, "unoccupied" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_403baa773c00[3] = {
    { 0, "lower_alarm" },
    { 1, "upper_alarm" },
    { 2, "cancel" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_40b1fdd3d24f[2] = {
    { 0, "duration" },
    { 1, "capacity" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4157f32caeaa[1] = {
 { 0, "scene_1" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_424d04ec0448[4] = {
    { 0, "high" },
    { 1, "medium" },
    { 2, "low" },
    { 3, "custom" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_42b386f73abc[3] = {
 {0, "none"}, {1, "relay"}, {2, "pos"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_43fcd5c47159[2] = {
    { 0, "celsius" },
    { 1, "fahrenheit" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_45b5bd3078be[3] = {
 {0, "0"}, {1, "1"}, {2, "2"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_46c3598dc35b[3] = {
    { 0, "off" },
    { 1, "off/on" },   // z2m tuya.ts:18413
    { 2, "on" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_478609e92254[3] = {
    { 0, "off" },
    { 1, "auto" },
    { 2, "heat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_47ccb84f546d[2] = {
    { 0, "auto" },
    { 1, "manual" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4862c4d1b9c4[3] = {
    { 2, "cool" },
    { 1, "heat" },
    { 0, "idle" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_49e05d7e300e[3] = {
    { 0, "normal" },
    { 1, "E1" },
    { 2, "E2" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4aaee4e051f2[4] = {
 {0,"checking"}, {1,"success"}, {2,"failure"}, {3,"others"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4bfa83591a9f[6] = {
    {0, "none"}, {1, "10s"}, {2, "20s"}, {3, "30s"}, {4, "45s"}, {5, "60s"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4df1022705c4[2] = {
    { 0, "failure" },
    { 1, "success" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4e447b334f2a[2] = {
    { 0, "standard" },
    { 1, "local" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_4fc0c4b04ba8[4] = {
    { 0, "OFF" },
    { 1, "3_min" },
    { 2, "5_min" },
    { 3, "15_min" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_50f6d5e329f4[3] = {
    { 1, "low" },
    { 0, "normal" },
    { 2, "high" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_51688a54167e[3] = {
    { 0, "lower_alarm" }, { 1, "upper_alarm" }, { 2, "canceled" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_52462a6b55ae[4] = {
    { 0, "off" }, { 1, "switch" }, { 2, "position" }, { 3, "freeze" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_52f3095a5e7f[3] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 3, "frost" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_53f6665cd90f[1] = {
{0,"ON"}
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_543404f75779[7] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 2, "eco" },
    { 3, "comfort" },
    { 4, "frost_protection" },
    { 5, "holiday" },
    { 6, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_56996e194e06[2] = {
    { 0, "timed" },
    { 1, "difference" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_570095083668[2] = {
    { 0, "Normal" },
    { 1, "Occupancy detection" },   // z2m tuya.ts:25424
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5714a4824163[3] = {
    { 0, "low" },
    { 1, "middle" },
    { 2, "high" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5c40a27a5c8d[11] = {
    { 0, "TPI_UFH" },
    { 1, "TPI_RAD" },
    { 2, "TPI_ELE" },
    { 3, "HIS_02" },
    { 4, "HIS_04" },
    { 5, "HIS_06" },
    { 6, "HIS_08" },
    { 7, "HIS_10" },
    { 8, "HIS_20" },
    { 9, "HIS_30" },
    { 10, "HIS_40" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5cfc600e1e25[3] = {
 {0, "led"}, {1, "incandescent"}, {2, "halogen"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5db547cd40cf[3] = {
    { 2, "CLOSE" },
    { 1, "STOP" },
    { 0, "OPEN" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5dbcf07b70fb[3] = {
    { 0, "start" },
    { 1, "ongoing" },
    { 2, "complete" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5e21c98b521e[3] = {
    { 0, "switch_1" },
    { 1, "scene_1" },
    { 2, "smart_light_1" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_5eccfabae18d[3] = {
    { 0, "auto" },
    { 1, "manual" },
    { 2, "eco" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_6053ce93abd0[7] = {
    {0, "no_motion"},
    {1, "big_motion"},
    {2, "minor_motion"},
    {3, "breathing"},
    {4, "abnormal_state"},
    {5, "initializing"},
    {6, "initialization_completed"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_616cb4def771[8] = {
    { 0, "comfort" },
    { 1, "eco" },
    { 2, "antifrost" },
    { 3, "off" },
    { 4, "comfort_1" },
    { 5, "comfort_2" },
    { 6, "program" },
    { 7, "manual" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_63eeb7786e6b[3] = {
    { 0, "OPEN" },
    { 1, "STOP" },
    { 2, "CLOSE" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_64c830a7c845[2] = {
 {0,"OFF"}, {1,"ON"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_6589c1970140[3] = {
    {0, "power_off"}, {1, "power_on"}, {2, "restart_memory"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_667b5319c164[2] = {
    { 0, "Ignore" },
    { 1, "Alarm" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_674ad6782128[3] = {
 {0,"Ignore"}, {1,"Alarm"}, {2,"Trip"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_6816a304babb[2] = {
 {0, "RESET"}, {1, "SET"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_6e68d7224105[3] = {
    { 0, "ring1" },
    { 1, "ring2" },
    { 2, "ring3" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_70dab1494aa9[3] = {
    { 0, "melody_1" },
    { 1, "melody_2" },
    { 2, "melody_3" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_72cd141ca5e3[3] = {
    { 0, "alarm_sound" },
    { 1, "alarm_light" },
    { 2, "alarm_sound_light" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_72f172480f3c[13] = {
    { 0, "melody1" },
    { 1, "melody2" },
    { 2, "melody3" },
    { 3, "melody4" },
    { 4, "melody5" },
    { 5, "melody6" },
    { 6, "melody7" },
    { 7, "melody8" },
    { 8, "door" },
    { 9, "water" },
    { 10, "temperature" },
    { 11, "entered" },
    { 12, "left" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7389069e83dc[3] = {
 {0, "off"}, {1, "relay"}, {2, "position"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_73d1e1826580[2] = {
    { 0, "tilt" },
    { 1, "lift" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7632ffaebe7f[2] = {
 {0, "normal"}, {1, "reversed"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_777304b7c387[2] = {
    { 0, "schedule" },
    { 1, "manual" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_77bf60de0003[4] = {
 {0,"low"}, {1,"middle"}, {2,"high"}, {3,"USB"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_795fd82540aa[3] = {
 {0, "OPEN"}, {1, "CLOSE"}, {2, "STOP"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7a3beb063c72[4] = {
 {0, "OPEN"}, {1, "STOP"}, {2, "CLOSE"}, {3, "CONTINUE"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7b3859f4947d[7] = {
    { 0, "custom" },
    { 1, "toilet" },
    { 2, "kitchen" },
    { 3, "corridor" },
    { 4, "bedroom" },
    { 5, "living_room" },
    { 6, "meeting_room" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7b4cd53a1427[2] = {
    { 0, "idle" },
    { 1, "heat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7c834bd6cc34[3] = {
 {0, "none"}, {1, "low"}, {2, "high"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7d08f1aaa09d[2] = {
    { 0, "ok" },
    { 1, "error" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_7e42c62c32a8[1] = {
    { 0, "scene_17" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_80bf7cb645a6[2] = {
    { 0, "switch" },
    { 1, "scene" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_820397c66188[7] = {
    { 0, "heat" }, { 1, "auto" }, { 2, "heat" }, { 3, "heat" },
    { 4, "heat" }, { 5, "heat" }, { 6, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8400e3d3e17f[3] = {
    { 2, "OPEN" },
    { 1, "STOP" },
    { 0, "CLOSE" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_842f7a71036f[4] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 2, "holiday" },
    { 5, "frost" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_84fda8f2a9c9[1] = {
    { 0, "scene_12" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_865423175885[8] = {
    { 0, "standby" },
    { 1, "comfort" },
    { 2, "comfort_1" },
    { 3, "comfort_2" },
    { 4, "eco" },
    { 5, "antifrost" },
    { 6, "program" },
    { 7, "thermostat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8808fff079b7[2] = {
    { 0, "NC" },
    { 1, "NO" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8a3ea5f77755[1] = {
    { 0, "reset_co2" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8bdc06187ae3[4] = {
    {1, "x"}, {2, "x"}, {3, "x"}, {4, "x"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8cd977b917c7[3] = {
    { 0, "large_move" },
    { 1, "small_move" },
    { 2, "custom_move" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8e2f44a86983[3] = {
 {0, "normal"}, {1, "low"}, {2, "high"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_8fc77389277e[4] = {
    { 0, "idle" },
    { 1, "heat" },
    { 2, "closing" },
    { 3, "opening" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_912a7e2ee06c[5] = {
    { 0, "off" },
    { 1, "on_auto" },
    { 2, "button_locked" },
    { 3, "on_manual_app" },
    { 4, "on_manual_button" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_929ad3c2d602[3] = {
    { 0, "excellent" },
    { 1, "moderate" },
    { 2, "poor" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_943808ea4069[1] = {
 { 0, "scene_5" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_94895e819914[3] = {
    { 0, "off" },
    { 6, "auto" },
    { 7, "heat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_94f9d863d330[2] = {
    { 0, "one" },
    { 1, "five" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_962002cdecc3[2] = {
    { 0, "off" },
    { 1, "on" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_968edcb2f9ff[2] = {
    { 0, "switch_4" },
    { 1, "scene_4" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_96c48beea5f1[1] = {
 { 0, "OPEN" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_96e99318d895[3] = {
    { 0, "canceled" },
    { 1, "lower_alarm" },
    { 2, "upper_alarm" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_974c1cb01525[2] = {
 {0, "manual"}, {1, "program"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_979ad3339db3[2] = {
 {1,"idle"}, {0,"heat"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_97fc854587bd[1] = {
 { 0, "scene_4" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9927a6d61d5e[1] = {
 { 0, "scene_9" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9b7b9ee1c69a[18] = {
    { 0, "RGB" },
    { 1, "RBG" },
    { 2, "GRB" },
    { 3, "GBR" },
    { 4, "BRG" },
    { 5, "BGR" },
    { 6, "RGBW" },
    { 7, "RBGW" },
    { 8, "GRBW" },
    { 9, "GBRW" },
    { 10, "BRGW" },
    { 11, "BGRW" },
    { 12, "WRGB" },
    { 13, "WRBG" },
    { 14, "WGRB" },
    { 15, "WGBR" },
    { 16, "WBRG" },
    { 17, "WBGR" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9bdc2fd976f1[3] = {
    { 0, "off" },
    { 1, "on" },
    { 2, "memory" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9c7a3f9bf3f9[2] = {
    { 0, "comfort" },
    { 1, "eco" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9c90fc37f709[5] = {
    { 0, "schedule" },
    { 1, "holiday" },
    { 2, "manual" },
    { 3, "comfort" },
    { 4, "eco" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9e03ba289d1b[2] = {
 {0,"ring1"},{1,"ring2"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9e89f0214ea1[2] = {
    { 0, "released" },
    { 1, "pressed" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9f0a33e6d1ca[1] = {
 { 0, "scene_2" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9f9d155d87d2[18] = {
    { 0, "normal" },
    { 1, "trip_over_current" },
    { 2, "trip_over_power" },
    { 3, "trip_over_temperature" },
    { 4, "trip_voltage_1" },
    { 5, "trip_voltage_2" },
    { 6, "alarm_over_current" },
    { 7, "alarm_over_power" },
    { 8, "alarm_over_temperature" },
    { 9, "alarm_voltage_1" },
    { 10, "alarm_voltage_2" },
    { 11, "remote_on" },
    { 12, "remote_off" },
    { 13, "manual_on" },
    { 14, "manual_off" },
    { 15, "value_15" },
    { 16, "value_16" },
    { 17, "factory_reset" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_9fac48f0fe21[3] = {
 {0, "low"}, {1, "medium"}, {2, "high"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a00ee87587d3[3] = {
    { 0, "unknown" },
    { 1, "open" },
    { 2, "closed" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a1d3ead63a19[2] = {
 {0,"c"}, {1,"f"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a2292f6757ab[3] = {
    { 0, "open" },
    { 1, "stop" },
    { 2, "close" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a358b5c0cbae[2] = {
    { 0, "silence" },
    { 1, "status" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a4f48ed93a23[4] = {
    { 0, "auto" }, { 1, "heat" }, { 2, "off" }, { 3, "heat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a5b7ece1a10c[10] = {
    { 10, "scene_1" },
    { 11, "scene_2" },
    { 12, "scene_3" },
    { 13, "scene_4" },
    { 14, "scene_5" },
    { 15, "scene_6" },
    { 16, "scene_7" },
    { 17, "scene_8" },
    { 18, "scene_9" },
    { 19, "scene_10" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a65bb361b28c[4] = {
    { 0, "none" },
    { 1, "large" },
    { 2, "small" },
    { 3, "static" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a67769acc149[2] = {
 {0,"switch_2"}, {1,"scene_2"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a7b3420395de[3] = {
 {0, "momentary"}, {1, "toggle"}, {2, "state"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a7d945e395f7[4] = {
    { 0, "off" },
    { 1, "weekend" },
    { 2, "single_break" },
    { 3, "no_day_off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a8486bb2ca80[3] = {
    { 0, "pir_mode" },
    { 1, "radar_mode" },
    { 2, "combine_mode" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a88e89a0e568[3] = {
    { 0, "auto" },
    { 1, "manual" },
    { 2, "holiday" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a93ae732829b[4] = {
    { 0, "10_lux" },
    { 1, "20_lux" },
    { 2, "50_lux" },
    { 3, "24h" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_a9cdf0d97c95[1] = {
 { 0, "scene_10" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ac324b52bb29[4] = {
    { 0, "alarm_sound" },
    { 1, "alarm_light" },
    { 2, "alarm_sound_light" },
    { 3, "no_alarm" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ad03a7416240[3] = {
    { 0, "high" },
    { 1, "middle" },
    { 2, "low" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_af2d1771ebe5[3] = {
    { 0, "memory" },
    { 1, "on" },
    { 2, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b0e39ee5e87a[3] = {
 {0,"study"},{1,"registered"},{2,"unregistered"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b1a8b1f89cd0[3] = {
 {0, "standby"}, {1, "opening"}, {2, "closing"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b1f5b37dc402[6] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 2, "eco" },
    { 3, "comfort" },
    { 4, "antifrost" },
    { 5, "holiday" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b30e39fd4ec9[6] = {
    { 0, "standby" },
    { 1, "comfort" },
    { 2, "comfort_1" },
    { 3, "comfort_2" },
    { 4, "eco" },
    { 5, "antifrost" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b34af3727d17[1] = {
    { 0, "button_1" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b35b1292fc0d[3] = {
 {0,"pir_and_radar"}, {1,"pir_or_radar"}, {2,"only_radar"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b4f88d0d3b60[4] = {
    { 0, "sound" },
    { 1, "light" },
    { 2, "sound+light" },
    { 3, "normal" },
};
// z2m TV02-Zigbee DP107 `system_mode` (TV02SystemMode): false -> heat, true -> off, over a boolean datapoint.
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_thermostat1_system_mode[4] = {
    { 1, "auto" }, { 0, "auto" }, { 2, "off" }, { 3, "heat" },   // the write takes the first row of a word: auto -> 1 (z2m lib/tuya.ts:2623)
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_TV02_preset[4] = {
    { 0, "auto" }, { 1, "manual" }, { 3, "holiday" }, { 2, "holiday" },   // z2m tv02Preset: holiday writes enum 3; 2 reads holiday too (last row = the fallback word)
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ZWT198_preset_auto[3] = { { 0, "auto" }, { 1, "manual" }, { 2, "temporary_manual" } };
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ZWT198_preset_manual[3] = { { 0, "manual" }, { 1, "auto" }, { 2, "temporary_manual" } };
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ZWT198_working_day[4] = { { 0, "disabled" }, { 2, "6-1" }, { 1, "5-2" }, { 3, "7" } };   // _TZE200_viy9ihs7: 6-1 = 1, 5-2 = 2
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_TV02_system_mode[2] = {
    { 0, "heat" },
    { 1, "off" },
};
// z2m YXZBSL DP6 `power_type`: lookup({cable: false, battery: true}) over a boolean datapoint.
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_YXZBSL_power_type[2] = {
    { 0, "cable" },
    { 1, "battery" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b694e61ab62e[1] = {
 { 1, "OPEN" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b7fcf4690f14[5] = {
 {0,"normal"}, {1,"scanning"}, {2,"scan_success"}, {3,"scan_failure"}, {4,"scan_start"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b81e01a7409f[5] = {
    { 0, "auto" },
    { 1, "manual" },
    { 2, "off" },
    { 3, "on" },
    { 4, "holiday" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b87334c3b4cf[2] = {
    { 0, "mute" },
    { 1, "alarm" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b8cb041a84ba[3] = {
    { 0, "off" },
    { 1, "on" },
    { 2, "restore" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b965c9594bf1[2] = {
    { 1, "heat" },
    { 0, "off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_b9b9bac5abd2[1] = {
    { 0, "RESET" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_bbd62e0c8c3d[1] = {
 { 0, "scene_7" } 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_bc3a765e749e[3] = {
    { 0, "1_single" },
    { 1, "1_double" },
    { 2, "1_hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_bcdc700ba189[3] = {
 {0, "Off"}, {1, "On"}, {2, "Restore"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_be61c56ce14c[2] = {
    { 0, "continuous" },
    { 1, "intermittently" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_be6ff5048ba6[2] = {
    { 1, "start" },
    { 0, "stop" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c11bd98961b9[1] = {
    { 0, "button_2" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c264d4d1ccf2[8] = {
    { 0, "off" },
    { 1, "all" },
    { 1, "ch1" },
    { 2, "ch2" },
    { 3, "ch3" },
    { 4, "ch1_and_ch2" },
    { 5, "ch2_and_ch3" },
    { 6, "ch1_and_ch3" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c2bf962d66b9[3] = {
    { 0, "none" },
    { 1, "commutation_center" },
    { 2, "trv" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c3712c692cc2[2] = {
    { 0, "manual" },
    { 1, "auto" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c482fdb1c8d2[4] = {
    { 0, "up" },
    { 1, "right" },
    { 2, "down" },
    { 3, "left" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c5501a781525[2] = {
 {0,"ON"}, {1,"OFF"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c6300a48af75[2] = {
 {0, "off"}, {1, "heat"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c6cc28c2134f[6] = {
 {0,"manual"}, {1,"schedule"}, {2,"eco"}, {3,"comfort"}, {4,"antifrost"}, {5,"off"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c729c7cf63c2[3] = {
 {0,"opening"}, {1,"closing"}, {2,"stopped"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_c78603d43323[6] = {
    { 0, "OFF" },
    { 1, "LEVEL1" },
    { 2, "LEVEL2" },
    { 3, "LEVEL3" },
    { 4, "LEVEL4" },
    { 5, "LEVEL5" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ca4b53c125ea[3] = {
    { 0, "3_single" },
    { 1, "3_double" },
    { 2, "3_hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ca8cce472f67[2] = {
 {0,"none"}, {1,"alarm"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ccde803e604d[2] = {
 {0, "left"}, {1, "right"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_cdc309f41af1[2] = {
    { 0, "switch_3" },
    { 1, "scene_3" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_cdd0502b0adc[3] = {
    { 3, "low" },
    { 2, "medium" },
    { 1, "high" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d0ac9cf863d5[1] = {
    { 0, "record" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d1363d651a0b[3] = {
    { 0, "no_action" },
    { 1, "restart" },
    { 2, "reset_param" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d16fbe94da9b[2] = {
    { 0, "people_on" },
    { 1, "people_off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d28dee8ba6f0[4] = {
    { 2, "heat" },
    { 3, "cool" },
    { 4, "idle" },
    { 0, "idle_0" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d321b47b73a1[1] = {
    { 0, "scene_15" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d3a778a608b2[1] = {
    { 0, "normal" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d40d29f84acc[3] = {
    { 0, "mon_fri" },
    { 1, "mon_sat" },
    { 2, "mon_sun" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d49e67ff1aeb[3] = {
    { 0, "off" },
    { 1, "on" },
    { 2, "anti_stop" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d665114fea3d[3] = {
    { 0, "standby" },
    { 1, "success" },
    { 2, "learning" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d770e51a7df9[3] = {
    { 0, "mon_sun" },
    { 1, "mon_fri+sat+sun" },   // z2m tuya.ts:12039; the generator dropped labels with `+` and `/`
    { 2, "separate" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d857b49df0ac[1] = {
    { 0, "scene_11" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d95db5ceea7f[1] = {
    { 0, "scene_14" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d9b7da10b22f[2] = {
    { 0, "heat" },
    { 1, "cool" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d9bcc52337ea[4] = {
 {0,"alarm_sound"}, {1,"alarm_light"}, {2,"alarm_sound_light"}, {3,"normal"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_d9be0e2d2d74[2] = {
    { 0, "0" },
    { 1, "1" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_da5a90ba9b4d[1] = {
    { 1, "clear" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_da5ccbd5fa5e[2] = {
 {0, "up"}, {1, "down"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_daea6c90712c[3] = {
    { 0, "melody_1" },
    { 1, "melody_2" },
    { 2, "OFF" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_db1441ea9305[3] = {
    { 0, "minimum" },
    { 1, "medium" },
    { 2, "maximum" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_dbde7a447354[3] = {
    { 0, "2_single" },
    { 1, "2_double" },
    { 2, "2_hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_de3f6bf10e1f[5] = {
    {0,"off"},{1,"low"},{2,"medium"},{3,"high"},{4,"max"}
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_de4828ea2ec1[4] = {
    { 0, "checking" },
    { 1, "check_success" },
    { 2, "check_failure" },
    { 3, "others" },
};
// z2m lookup({none: 0, fault: 1, serious_fault: 2, sensor_fault: 3, probe_fault: 4, power_fault: 5}), plain numbers — JKD-816COM-Z
// and ZB-DG03 DP11 fault (tuya.ts:5263, :30441).
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_fault6[6] = {
    { 0, "none" },
    { 1, "fault" },
    { 2, "serious_fault" },
    { 3, "sensor_fault" },
    { 4, "probe_fault" },
    { 5, "power_fault" },
};
// z2m lookup({checking: 0, check_success: 1, check_failure: 2}) — HS2SA-1 / ZSS-HM-SSD01 DP9 self_test (tuya.ts:13862).
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_self_test3[3] = {
    { 0, "checking" },
    { 1, "check_success" },
    { 2, "check_failure" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_df7101932ca2[1] = {
 {1, "ON"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_dffdce39dee7[2] = {
    { 0, "threshold" },
    { 1, "report" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e0104f4f7f03[6] = {
    { 5, "off" },
    { 4, "antifrost" },
    { 3, "eco" },
    { 2, "comfort_-2" },
    { 1, "comfort_-1" },
    { 0, "comfort" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e0822009490b[2] = {
    { 0, "CLOSE" },
    { 1, "OPEN" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e1d55b9bde27[9] = {
    { 0, "red" },
    { 1, "blue" },
    { 2, "green" },
    { 3, "white" },
    { 4, "yellow" },
    { 5, "magenta" },
    { 6, "cyan" },
    { 7, "warm_white" },
    { 8, "warm_yellow" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e3e2128d1e85[4] = {
    { 0, "programming" }, { 1, "manual" }, { 2, "temporary_manual" }, { 3, "holiday" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e6764c4b8db9[1] = {
    { 0, "scene_16" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e6908795ae10[3] = {
 {0,"off"}, {1,"on"}, {2,"previous"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_e9a8a92a2cd5[2] = {
 {0,"switch_1"}, {1,"scene_1"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ea4a850bc650[4] = {
    { 0, "internal" },
    { 1, "floor_temp" },
    { 2, "external" },
    { 3, "external_on_off" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_eae2423f41cd[10] = {
    { 0, "WS2801" },
    { 1, "LPD6803" },
    { 2, "LPD8803" },
    { 3, "WS2811" },
    { 4, "TM1814B" },
    { 5, "TM1934A" },
    { 6, "SK6812" },
    { 7, "SK9822" },
    { 8, "UCS8904B" },
    { 9, "WS2805" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ec6927e5d2dd[4] = {
    { 0, "up" },
    { 1, "down" },
    { 2, "left" },
    { 3, "right" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ec86f05e977d[3] = {
 {0, "off"}, {1, "normal"}, {2, "inverted"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_eefb41ae62c1[2] = {
 {0, "fully_open"}, {1, "fully_close"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_f342a18bc2fc[3] = {
 {0, "IN"}, {1, "AL"}, {2, "OU"} 
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_f3868e2441cb[4] = {
    { 0, "switch" },
    { 1, "scene" },
    { 2, "smart_light" },
    { 3, "curtain" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_f47e2769e1b3[5] = {
    { 0, "battery_full" },
    { 1, "battery_high" },
    { 2, "battery_medium" },
    { 3, "battery_low" },
    { 4, "usb" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_f93106483afa[2] = {
    { 1, "heat" },
    { 2, "idle" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_f95e655b5857[8] = {
    { 0, "off" },
    { 1, "comfort" },
    { 2, "comfort_1" },
    { 3, "comfort_2" },
    { 4, "eco" },
    { 5, "antifrost" },
    { 6, "program" },
    { 7, "thermostat" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_fae6572691fc[2] = {
    { 0, "up" },
    { 2, "down" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ff5c4fc27184[3] = {
    { 0, "internal" },
    { 1, "external" },
    { 2, "both" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kTbl_TuyaEnumEntry_ffd5bd30bb1b[2] = {
    { 0, "alarm" },
    { 1, "normal" },
};
}  // namespace zhc::shared_tables
