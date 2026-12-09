// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Converters of the bacchus definitions written from z2m v26.139.0 modernExtend extends (W6-T5), shared by
// content: one ZclAttrMap + zcl_attr_fz per (cluster, endpoint, rows), one ZclWriteSpec + zcl_write_tz per
// attribute write. Names carry a content hash, so a definition lists exactly the rows z2m gives it.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::bacchus {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::kZclWriteFlagInvertBool;
using ::zhc::generic::odd_scale_fz;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::OddScaleRow;
using ::zhc::generic::precision_write_tz;
using ::zhc::generic::PrecisionWrite;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

inline constexpr ZclAttrRow kFz_AnalogInput_376331_rows[] = {
    { 0x0055, "water_level", 10, nullptr, 0, 0, -1 },
    { 0x0051, "out_of_service", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF006, "filling", 1, nullptr, 0, 0, -1 },
    { 0xF005, "tank_height", 10, nullptr, 0, 0, -1 },
    { 0x0045, "alarm_min_threshold", 1, nullptr, 0, 0, -1 },
    { 0x0041, "alarm_max_threshold", 1, nullptr, 0, 0, -1 },
    { 0xF007, "measurment_period", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_376331_map{ kFz_AnalogInput_376331_rows, sizeof(kFz_AnalogInput_376331_rows) / sizeof(kFz_AnalogInput_376331_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_376331 = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_376331_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_babd5e_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_babd5e_map{ kFz_TemperatureMeasurement_babd5e_rows, sizeof(kFz_TemperatureMeasurement_babd5e_rows) / sizeof(kFz_TemperatureMeasurement_babd5e_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_babd5e = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_babd5e_map);
inline constexpr ZclAttrRow kFz_OnOff_66605d_rows[] = {
    { 0xF008, "invert_threshold", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_OnOff_66605d_map{ kFz_OnOff_66605d_rows, sizeof(kFz_OnOff_66605d_rows) / sizeof(kFz_OnOff_66605d_rows[0]) };
inline constexpr FzConverter kFz_OnOff_66605d = zcl_attr_fz("genOnOff", &kFz_OnOff_66605d_map);
inline constexpr ZclWriteSpec kTz_tank_height_57b60f_spec{ "tank_height", 0xF005, 0x39, 0x0000, nullptr, 0, 0, 10, 0, 0 };
inline constexpr TzConverter kTz_tank_height_57b60f = zcl_write_tz("genAnalogInput", 0x000C, &kTz_tank_height_57b60f_spec);
inline constexpr ZclWriteSpec kTz_alarm_min_threshold_1fae91_spec{ "alarm_min_threshold", 0x0045, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_alarm_min_threshold_1fae91 = zcl_write_tz("genAnalogInput", 0x000C, &kTz_alarm_min_threshold_1fae91_spec);
inline constexpr ZclWriteSpec kTz_alarm_max_threshold_85d33e_spec{ "alarm_max_threshold", 0x0041, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_alarm_max_threshold_85d33e = zcl_write_tz("genAnalogInput", 0x000C, &kTz_alarm_max_threshold_85d33e_spec);
inline constexpr ZclWriteLookup kLk_True_e154b9[] = { {"True", 1}, {"False", 0} };
inline constexpr const char* kLb_True_1cfe35[] = { "True", "False" };
inline constexpr ZclWriteSpec kTz_invert_threshold_9ff8c6_spec{"invert_threshold", 0xF008, 0x10, 0x0000, kLk_True_e154b9, sizeof(kLk_True_e154b9) / sizeof(kLk_True_e154b9[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_threshold_9ff8c6 = zcl_write_tz("genOnOff", 0x0006, &kTz_invert_threshold_9ff8c6_spec);
inline constexpr ZclWriteSpec kTz_measurment_period_65437c_spec{ "measurment_period", 0xF007, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_measurment_period_65437c = zcl_write_tz("genAnalogInput", 0x000C, &kTz_measurment_period_65437c_spec);
inline constexpr ZclAttrRow kFz_SoilMoisture_4d8e80_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
    { 0x0203, "report_delay", 1, nullptr, 0, 0, -1 },
    { 0x0202, "threshold", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_4d8e80_map{ kFz_SoilMoisture_4d8e80_rows, sizeof(kFz_SoilMoisture_4d8e80_rows) / sizeof(kFz_SoilMoisture_4d8e80_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_4d8e80 = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_4d8e80_map);
inline constexpr ZclWriteSpec kTz_report_delay_7312f5_spec{ "report_delay", 0x0203, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_report_delay_7312f5 = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_report_delay_7312f5_spec);
inline constexpr ZclWriteSpec kTz_threshold_97a3ee_spec{ "threshold", 0x0202, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_threshold_97a3ee = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_threshold_97a3ee_spec);
inline constexpr ZclWriteLookup kLk_10dbm_480b50[] = { {"10dbm", 10}, {"19dbm", 19} };
inline constexpr const char* kLb_10dbm_6231de[] = { "10dbm", "19dbm" };
inline constexpr ZclAttrRow kFz_SoilMoisture_3b18f8_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
    { 0x0203, "report_delay", 1, nullptr, 0, 0, -1 },
    { 0x0202, "threshold", 1, nullptr, 0, 0, -1 },
    { 0x0206, "thermal_compensation", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_3b18f8_map{ kFz_SoilMoisture_3b18f8_rows, sizeof(kFz_SoilMoisture_3b18f8_rows) / sizeof(kFz_SoilMoisture_3b18f8_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_3b18f8 = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_3b18f8_map);
inline constexpr ZclAttrRow kFz_PowerCfg_e270b9_rows[] = {
    { 0x0204, "tx_radio_power", 1, kLk_10dbm_480b50, sizeof(kLk_10dbm_480b50) / sizeof(kLk_10dbm_480b50[0]), 0, -1 },
    { 0x0205, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_e270b9_map{ kFz_PowerCfg_e270b9_rows, sizeof(kFz_PowerCfg_e270b9_rows) / sizeof(kFz_PowerCfg_e270b9_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_e270b9 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_e270b9_map);
inline constexpr ZclWriteSpec kTz_tx_radio_power_2082f6_spec{ "tx_radio_power", 0x0204, 0x28, 0x0000, kLk_10dbm_480b50, sizeof(kLk_10dbm_480b50) / sizeof(kLk_10dbm_480b50[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_2082f6 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_tx_radio_power_2082f6_spec);
inline constexpr ZclWriteLookup kLk_ON_5c4247[] = { {"ON", 1}, {"OFF", 0} };
inline constexpr const char* kLb_ON_d86daf[] = { "ON", "OFF" };
inline constexpr ZclWriteSpec kTz_smart_sleep_99964c_spec{"smart_sleep", 0x0205, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_smart_sleep_99964c = zcl_write_tz("genPowerCfg", 0x0001, &kTz_smart_sleep_99964c_spec);
inline constexpr ZclWriteSpec kTz_thermal_compensation_60384f_spec{"thermal_compensation", 0x0206, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_thermal_compensation_60384f = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_thermal_compensation_60384f_spec);

}  // namespace zhc::devices::bacchus
