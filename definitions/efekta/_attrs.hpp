// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Converters of the efekta definitions written from z2m v26.139.0 modernExtend extends (W6-T5), shared by
// content: one ZclAttrMap + zcl_attr_fz per (cluster, endpoint, rows), one ZclWriteSpec + zcl_write_tz per
// attribute write. Names carry a content hash, so a definition lists exactly the rows z2m gives it.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::efekta {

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

inline constexpr ZclAttrRow kFz_Formaldehyde_bd1955_rows[] = {
    { 0x0000, "formaldehyde_concentration", 1, nullptr, 0, 0, -1 },
    { 0x0204, "formaldehyde_moderate_threshold", 1, nullptr, 0, 0, -1 },
    { 0x0205, "formaldehyde_hazardous_threshold", 1, nullptr, 0, 0, -1 },
    { 0x0210, "formaldehyde_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Formaldehyde_bd1955_map{ kFz_Formaldehyde_bd1955_rows, sizeof(kFz_Formaldehyde_bd1955_rows) / sizeof(kFz_Formaldehyde_bd1955_rows[0]) };
inline constexpr FzConverter kFz_Formaldehyde_bd1955 = zcl_attr_fz("msFormaldehyde", &kFz_Formaldehyde_bd1955_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_9d590b_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_9d590b_map{ kFz_TemperatureMeasurement_9d590b_rows, sizeof(kFz_TemperatureMeasurement_9d590b_rows) / sizeof(kFz_TemperatureMeasurement_9d590b_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_9d590b = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_9d590b_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_4a2c7b_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_4a2c7b_map{ kFz_PressureMeasurement_4a2c7b_rows, sizeof(kFz_PressureMeasurement_4a2c7b_rows) / sizeof(kFz_PressureMeasurement_4a2c7b_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_4a2c7b = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_4a2c7b_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_5aa773_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_5aa773_map{ kFz_RelativeHumidity_5aa773_rows, sizeof(kFz_RelativeHumidity_5aa773_rows) / sizeof(kFz_RelativeHumidity_5aa773_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_5aa773 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_5aa773_map);
inline constexpr ZclAttrRow kFz_CO2_e374d4_rows[] = {
    { 0xF111, "co2_accurate_measurement", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "co2_automatic_calibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0203, "led_indication", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0204, "co2_moderate_threshold", 1, nullptr, 0, 0, -1 },
    { 0x0205, "co2_hazardous_threshold", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_e374d4_map{ kFz_CO2_e374d4_rows, sizeof(kFz_CO2_e374d4_rows) / sizeof(kFz_CO2_e374d4_rows[0]) };
inline constexpr FzConverter kFz_CO2_e374d4 = zcl_attr_fz("msCO2", &kFz_CO2_e374d4_map);
inline constexpr ZclWriteLookup kLk_ON_5c4247[] = { {"ON", 1}, {"OFF", 0} };
inline constexpr const char* kLb_ON_d86daf[] = { "ON", "OFF" };
inline constexpr ZclWriteSpec kTz_co2_accurate_measurement_5b9e17_spec{"co2_accurate_measurement", 0xF111, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_co2_accurate_measurement_5b9e17 = zcl_write_tz("msCO2", 0x040D, &kTz_co2_accurate_measurement_5b9e17_spec);
inline constexpr ZclWriteSpec kTz_co2_automatic_calibration_f2454d_spec{"co2_automatic_calibration", 0x0202, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_co2_automatic_calibration_f2454d = zcl_write_tz("msCO2", 0x040D, &kTz_co2_automatic_calibration_f2454d_spec);
inline constexpr ZclWriteSpec kTz_led_indication_509026_spec{"led_indication", 0x0203, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_led_indication_509026 = zcl_write_tz("msCO2", 0x040D, &kTz_led_indication_509026_spec);
inline constexpr ZclWriteSpec kTz_co2_moderate_threshold_997e33_spec{ "co2_moderate_threshold", 0x0204, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_co2_moderate_threshold_997e33 = zcl_write_tz("msCO2", 0x040D, &kTz_co2_moderate_threshold_997e33_spec);
inline constexpr ZclWriteSpec kTz_co2_hazardous_threshold_a4376f_spec{ "co2_hazardous_threshold", 0x0205, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_co2_hazardous_threshold_a4376f = zcl_write_tz("msCO2", 0x040D, &kTz_co2_hazardous_threshold_a4376f_spec);
inline constexpr ZclWriteSpec kTz_formaldehyde_moderate_threshold_735390_spec{ "formaldehyde_moderate_threshold", 0x0204, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_formaldehyde_moderate_threshold_735390 = zcl_write_tz("msFormaldehyde", 0x042B, &kTz_formaldehyde_moderate_threshold_735390_spec);
inline constexpr ZclWriteSpec kTz_formaldehyde_hazardous_threshold_db5c18_spec{ "formaldehyde_hazardous_threshold", 0x0205, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_formaldehyde_hazardous_threshold_db5c18 = zcl_write_tz("msFormaldehyde", 0x042B, &kTz_formaldehyde_hazardous_threshold_db5c18_spec);
inline constexpr ZclWriteSpec kTz_temperature_offset_cbddd7_spec{ "temperature_offset", 0x0210, 0x29, 0x0000, nullptr, 0, 0, 10, -32768, 32767 };
inline constexpr TzConverter kTz_temperature_offset_cbddd7 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_offset_cbddd7_spec);
inline constexpr ZclWriteSpec kTz_humidity_offset_d8c9cb_spec{ "humidity_offset", 0x0210, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_humidity_offset_d8c9cb = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_humidity_offset_d8c9cb_spec);
inline constexpr ZclWriteSpec kTz_pressure_offset_abbd69_spec{ "pressure_offset", 0x0210, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_pressure_offset_abbd69 = zcl_write_tz("msPressureMeasurement", 0x0403, &kTz_pressure_offset_abbd69_spec);
inline constexpr ZclWriteSpec kTz_formaldehyde_offset_95afb4_spec{ "formaldehyde_offset", 0x0210, 0x28, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_formaldehyde_offset_95afb4 = zcl_write_tz("msFormaldehyde", 0x042B, &kTz_formaldehyde_offset_95afb4_spec);
inline constexpr ZclWriteLookup kLk_Fast_955cb6[] = { {"Fast", 1}, {"Medium", 5}, {"Slow", 10} };
inline constexpr const char* kLb_Fast_479b8b[] = { "Fast", "Medium", "Slow" };
inline constexpr ZclAttrRow kFz_Time_bb5612_rows[] = {
    { 0x0007, "uptime", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Time_bb5612_map{ kFz_Time_bb5612_rows, sizeof(kFz_Time_bb5612_rows) / sizeof(kFz_Time_bb5612_rows[0]) };
inline constexpr FzConverter kFz_Time_bb5612 = zcl_attr_fz("genTime", &kFz_Time_bb5612_map);
inline constexpr ZclAttrRow kFz_PowerCfg_a01005_rows[] = {
    { 0x0201, "report_delay", 1, nullptr, 0, 0, -1 },
    { 0x0201, "power_mode", 1, kLk_Fast_955cb6, sizeof(kLk_Fast_955cb6) / sizeof(kLk_Fast_955cb6[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_a01005_map{ kFz_PowerCfg_a01005_rows, sizeof(kFz_PowerCfg_a01005_rows) / sizeof(kFz_PowerCfg_a01005_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_a01005 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_a01005_map);
inline constexpr ZclAttrRow kFz_CO2_f962a3_rows[] = {
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_scal", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_f962a3_map{ kFz_CO2_f962a3_rows, sizeof(kFz_CO2_f962a3_rows) / sizeof(kFz_CO2_f962a3_rows[0]) };
inline constexpr FzConverter kFz_CO2_f962a3 = zcl_attr_fz("msCO2", &kFz_CO2_f962a3_map);
inline constexpr ZclWriteSpec kTz_report_delay_3efd37_spec{ "report_delay", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_report_delay_3efd37 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_report_delay_3efd37_spec);
inline constexpr ZclWriteSpec kTz_power_mode_9d7949_spec{ "power_mode", 0x0201, 0x21, 0x0000, kLk_Fast_955cb6, sizeof(kLk_Fast_955cb6) / sizeof(kLk_Fast_955cb6[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_power_mode_9d7949 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_power_mode_9d7949_spec);
inline constexpr ZclWriteSpec kTz_forced_recalibration_753fbb_spec{"forced_recalibration", 0x0202, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_forced_recalibration_753fbb = zcl_write_tz("msCO2", 0x040D, &kTz_forced_recalibration_753fbb_spec);
inline constexpr ZclWriteSpec kTz_manual_forced_recalibration_08e745_spec{ "manual_forced_recalibration", 0x0207, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_manual_forced_recalibration_08e745 = zcl_write_tz("msCO2", 0x040D, &kTz_manual_forced_recalibration_08e745_spec);
inline constexpr ZclWriteSpec kTz_automatic_scal_a0472f_spec{"automatic_scal", 0x0402, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_automatic_scal_a0472f = zcl_write_tz("msCO2", 0x040D, &kTz_automatic_scal_a0472f_spec);
inline constexpr ZclWriteSpec kTz_factory_reset_co2_8db2ec_spec{"factory_reset_co2", 0x0206, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_factory_reset_co2_8db2ec = zcl_write_tz("msCO2", 0x040D, &kTz_factory_reset_co2_8db2ec_spec);
inline constexpr ZclAttrRow kFz_pm25Measurement_e83edc_rows[] = {
    { 0x0601, "pm1", 1, nullptr, 0, 0, 1 },
    { 0x0000, "pm25", 1, nullptr, 0, 0, 1 },
    { 0x0605, "pm4", 1, nullptr, 0, 0, 1 },
    { 0x0602, "pm10", 1, nullptr, 0, 0, 1 },
    { 0x0603, "pm_size", 1, nullptr, 0, 0, 2 },
    { 0x0604, "aqi_25_index", 1, nullptr, 0, 0, -1 },
    { 0x0201, "report_delay", 1, nullptr, 0, 0, -1 },
    { 0x0330, "auto_clean_interval", 1, nullptr, 0, 0, -1 },
    { 0x0331, "manual_clean", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_pm25Measurement_e83edc_map{ kFz_pm25Measurement_e83edc_rows, sizeof(kFz_pm25Measurement_e83edc_rows) / sizeof(kFz_pm25Measurement_e83edc_rows[0]) };
inline constexpr FzConverter kFz_pm25Measurement_e83edc = zcl_attr_fz("pm25Measurement", &kFz_pm25Measurement_e83edc_map);
inline constexpr ZclAttrRow kFz_AnalogInput_b33a24_rows[] = {
    { 0x0055, "voc_index", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_b33a24_map{ kFz_AnalogInput_b33a24_rows, sizeof(kFz_AnalogInput_b33a24_rows) / sizeof(kFz_AnalogInput_b33a24_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_b33a24 = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_b33a24_map);
inline constexpr ZclAttrRow kFz_IlluminanceMeasurement_3b0a4c_rows[] = {
    { 0x0203, "auto_brightness", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_IlluminanceMeasurement_3b0a4c_map{ kFz_IlluminanceMeasurement_3b0a4c_rows, sizeof(kFz_IlluminanceMeasurement_3b0a4c_rows) / sizeof(kFz_IlluminanceMeasurement_3b0a4c_rows[0]) };
inline constexpr FzConverter kFz_IlluminanceMeasurement_3b0a4c = zcl_attr_fz("msIlluminanceMeasurement", &kFz_IlluminanceMeasurement_3b0a4c_map);
inline constexpr ZclAttrRow kFz_CO2_36efe1_rows[] = {
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_self_calibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_36efe1_map{ kFz_CO2_36efe1_rows, sizeof(kFz_CO2_36efe1_rows) / sizeof(kFz_CO2_36efe1_rows[0]) };
inline constexpr FzConverter kFz_CO2_36efe1 = zcl_attr_fz("msCO2", &kFz_CO2_36efe1_map);
inline constexpr ZclWriteSpec kTz_report_delay_73305a_spec{ "report_delay", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_report_delay_73305a = zcl_write_tz("pm25Measurement", 0x042A, &kTz_report_delay_73305a_spec);
inline constexpr ZclWriteSpec kTz_auto_brightness_2031f9_spec{"auto_brightness", 0x0203, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_auto_brightness_2031f9 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_auto_brightness_2031f9_spec);
inline constexpr ZclWriteSpec kTz_night_onoff_backlight_f05ee6_spec{"night_onoff_backlight", 0x0401, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_night_onoff_backlight_f05ee6 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_night_onoff_backlight_f05ee6_spec);
inline constexpr ZclWriteSpec kTz_night_on_backlight_5e8b42_spec{ "night_on_backlight", 0x0405, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_on_backlight_5e8b42 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_night_on_backlight_5e8b42_spec);
inline constexpr ZclWriteSpec kTz_night_off_backlight_48c92d_spec{ "night_off_backlight", 0x0406, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_off_backlight_48c92d = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_night_off_backlight_48c92d_spec);
inline constexpr ZclWriteSpec kTz_auto_clean_interval_08ab60_spec{ "auto_clean_interval", 0x0330, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_auto_clean_interval_08ab60 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_auto_clean_interval_08ab60_spec);
inline constexpr ZclWriteSpec kTz_manual_clean_561ab5_spec{"manual_clean", 0x0331, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_manual_clean_561ab5 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_manual_clean_561ab5_spec);
inline constexpr ZclWriteSpec kTz_set_altitude_b10886_spec{ "set_altitude", 0x0205, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_set_altitude_b10886 = zcl_write_tz("msCO2", 0x040D, &kTz_set_altitude_b10886_spec);
inline constexpr ZclWriteSpec kTz_automatic_self_calibration_2c8e2d_spec{"automatic_self_calibration", 0x0402, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_automatic_self_calibration_2c8e2d = zcl_write_tz("msCO2", 0x040D, &kTz_automatic_self_calibration_2c8e2d_spec);
inline constexpr ZclAttrRow kFz_pm25Measurement_e18be0_rows[] = {
    { 0x0601, "pm1", 1, nullptr, 0, 0, 0 },
    { 0x0000, "pm25", 1, nullptr, 0, 0, 0 },
    { 0x0605, "pm4", 1, nullptr, 0, 0, 0 },
    { 0x0602, "pm10", 1, nullptr, 0, 0, 0 },
    { 0x0603, "pm_size", 1, nullptr, 0, 0, 2 },
    { 0x0640, "pm_n05", 1, nullptr, 0, 0, 0 },
    { 0x0641, "pm_n1", 1, nullptr, 0, 0, 0 },
    { 0x0642, "pm_n25", 1, nullptr, 0, 0, 0 },
    { 0x0643, "pm_n4", 1, nullptr, 0, 0, 0 },
    { 0x0644, "pm_n10", 1, nullptr, 0, 0, 0 },
    { 0x0201, "report_delay", 1, nullptr, 0, 0, -1 },
    { 0x0330, "auto_clean_interval", 1, nullptr, 0, 0, -1 },
    { 0x0331, "manual_clean", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_pm25Measurement_e18be0_map{ kFz_pm25Measurement_e18be0_rows, sizeof(kFz_pm25Measurement_e18be0_rows) / sizeof(kFz_pm25Measurement_e18be0_rows[0]) };
inline constexpr FzConverter kFz_pm25Measurement_e18be0 = zcl_attr_fz("pm25Measurement", &kFz_pm25Measurement_e18be0_map);
inline constexpr ZclAttrRow kFz_AnalogInput_3f2276_rows[] = {
    { 0x0055, "voc_index", 1, nullptr, 0, 0, -1 },
    { 0x0155, "nox_index", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_3f2276_map{ kFz_AnalogInput_3f2276_rows, sizeof(kFz_AnalogInput_3f2276_rows) / sizeof(kFz_AnalogInput_3f2276_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_3f2276 = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_3f2276_map);
inline constexpr ZclAttrRow kFz_Formaldehyde_d54c5f_rows[] = {
    { 0x0000, "formaldehyde", 1, nullptr, 0, 0, -1 },
    { 0x0210, "formaldehyde_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Formaldehyde_d54c5f_map{ kFz_Formaldehyde_d54c5f_rows, sizeof(kFz_Formaldehyde_d54c5f_rows) / sizeof(kFz_Formaldehyde_d54c5f_rows[0]) };
inline constexpr FzConverter kFz_Formaldehyde_d54c5f = zcl_attr_fz("msFormaldehyde", &kFz_Formaldehyde_d54c5f_map);
inline constexpr ZclAttrRow kFz_Ozone_5fb0d4_rows[] = {
    { 0x0000, "ozone", 1, nullptr, 0, 0, -1 },
    { 0x0210, "ozone_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Ozone_5fb0d4_map{ kFz_Ozone_5fb0d4_rows, sizeof(kFz_Ozone_5fb0d4_rows) / sizeof(kFz_Ozone_5fb0d4_rows[0]) };
inline constexpr FzConverter kFz_Ozone_5fb0d4 = zcl_attr_fz("msOzone", &kFz_Ozone_5fb0d4_map);
inline constexpr ZclWriteSpec kTz_ozone_offset_97c401_spec{ "ozone_offset", 0x0210, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_ozone_offset_97c401 = zcl_write_tz("msOzone", 0x0415, &kTz_ozone_offset_97c401_spec);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ba0737_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0410, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ba0737_map{ kFz_TemperatureMeasurement_ba0737_rows, sizeof(kFz_TemperatureMeasurement_ba0737_rows) / sizeof(kFz_TemperatureMeasurement_ba0737_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ba0737 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ba0737_map);
inline constexpr ZclAttrRow kFz_AnalogInput_ee7f5e_rows[] = {
    { 0x0055, "voc_index", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_voc", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_voc", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_voc", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_ee7f5e_map{ kFz_AnalogInput_ee7f5e_rows, sizeof(kFz_AnalogInput_ee7f5e_rows) / sizeof(kFz_AnalogInput_ee7f5e_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_ee7f5e = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_ee7f5e_map);
inline constexpr ZclAttrRow kFz_CO2_7dc158_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0211, "light_indicator", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0209, "light_indicator_level", 1, nullptr, 0, 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_7dc158_map{ kFz_CO2_7dc158_rows, sizeof(kFz_CO2_7dc158_rows) / sizeof(kFz_CO2_7dc158_rows[0]) };
inline constexpr FzConverter kFz_CO2_7dc158 = zcl_attr_fz("msCO2", &kFz_CO2_7dc158_map);
inline constexpr ZclWriteSpec kTz_reading_interval_033072_spec{ "reading_interval", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reading_interval_033072 = zcl_write_tz("msCO2", 0x040D, &kTz_reading_interval_033072_spec);
inline constexpr ZclWriteSpec kTz_light_indicator_7db38f_spec{"light_indicator", 0x0211, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_light_indicator_7db38f = zcl_write_tz("msCO2", 0x040D, &kTz_light_indicator_7db38f_spec);
inline constexpr ZclWriteSpec kTz_light_indicator_level_aa3307_spec{ "light_indicator_level", 0x0209, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_light_indicator_level_aa3307 = zcl_write_tz("msCO2", 0x040D, &kTz_light_indicator_level_aa3307_spec);
inline constexpr ZclWriteSpec kTz_temperature_offset_8eda3f_spec{ "temperature_offset", 0x0410, 0x29, 0x0000, nullptr, 0, 0, 10, -32768, 32767 };
inline constexpr TzConverter kTz_temperature_offset_8eda3f = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_offset_8eda3f_spec);
inline constexpr ZclWriteSpec kTz_automatic_calibrations_8a066e_spec{"automatic_calibrations", 0x0402, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_automatic_calibrations_8a066e = zcl_write_tz("msCO2", 0x040D, &kTz_automatic_calibrations_8a066e_spec);
inline constexpr ZclWriteSpec kTz_enable_co2_gas_a4e2d6_spec{"enable_co2_gas", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_co2_gas_a4e2d6 = zcl_write_tz("msCO2", 0x040D, &kTz_enable_co2_gas_a4e2d6_spec);
inline constexpr ZclWriteSpec kTz_high_co2_gas_229df5_spec{ "high_co2_gas", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_co2_gas_229df5 = zcl_write_tz("msCO2", 0x040D, &kTz_high_co2_gas_229df5_spec);
inline constexpr ZclWriteSpec kTz_low_co2_gas_485b86_spec{ "low_co2_gas", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_co2_gas_485b86 = zcl_write_tz("msCO2", 0x040D, &kTz_low_co2_gas_485b86_spec);
inline constexpr ZclWriteSpec kTz_enable_voc_f3ef0d_spec{"enable_voc", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_voc_f3ef0d = zcl_write_tz("genAnalogInput", 0x000C, &kTz_enable_voc_f3ef0d_spec);
inline constexpr ZclWriteSpec kTz_high_voc_61ea16_spec{ "high_voc", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_voc_61ea16 = zcl_write_tz("genAnalogInput", 0x000C, &kTz_high_voc_61ea16_spec);
inline constexpr ZclWriteSpec kTz_low_voc_a1ecec_spec{ "low_voc", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_voc_a1ecec = zcl_write_tz("genAnalogInput", 0x000C, &kTz_low_voc_a1ecec_spec);
inline constexpr ZclAttrRow kFz_AnalogInput_21174c_rows[] = {
    { 0x0055, "voc_index", 1, nullptr, 0, 0, -1 },
    { 0x0225, "invert_logic_onoff", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_voc", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_voc", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_voc", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_21174c_map{ kFz_AnalogInput_21174c_rows, sizeof(kFz_AnalogInput_21174c_rows) / sizeof(kFz_AnalogInput_21174c_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_21174c = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_21174c_map);
inline constexpr ZclAttrRow kFz_Time_d9d494_rows[] = {
    { 0x0199, "lifetime", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Time_d9d494_map{ kFz_Time_d9d494_rows, sizeof(kFz_Time_d9d494_rows) / sizeof(kFz_Time_d9d494_rows[0]) };
inline constexpr FzConverter kFz_Time_d9d494 = zcl_attr_fz("genTime", &kFz_Time_d9d494_map);
inline constexpr ZclAttrRow kFz_IlluminanceMeasurement_e65e80_rows[] = {
    { 0x0310, "lux_factor", 1, nullptr, 0, 0, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_IlluminanceMeasurement_e65e80_map{ kFz_IlluminanceMeasurement_e65e80_rows, sizeof(kFz_IlluminanceMeasurement_e65e80_rows) / sizeof(kFz_IlluminanceMeasurement_e65e80_rows[0]) };
inline constexpr FzConverter kFz_IlluminanceMeasurement_e65e80 = zcl_attr_fz("msIlluminanceMeasurement", &kFz_IlluminanceMeasurement_e65e80_map);
inline constexpr ZclAttrRow kFz_CO2_672cda_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_672cda_map{ kFz_CO2_672cda_rows, sizeof(kFz_CO2_672cda_rows) / sizeof(kFz_CO2_672cda_rows[0]) };
inline constexpr FzConverter kFz_CO2_672cda = zcl_attr_fz("msCO2", &kFz_CO2_672cda_map);
inline constexpr ZclWriteSpec kTz_lux_factor_9bb460_spec{ "lux_factor", 0x0310, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_lux_factor_9bb460 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_lux_factor_9bb460_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_onoff_e7c86a_spec{"invert_logic_onoff", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_onoff_e7c86a = zcl_write_tz("genAnalogInput", 0x000C, &kTz_invert_logic_onoff_e7c86a_spec);
inline constexpr ZclAttrRow kFz_CO2_1ea2d0_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0211, "light_indicator", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0209, "light_indicator_level", 1, nullptr, 0, 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_1ea2d0_map{ kFz_CO2_1ea2d0_rows, sizeof(kFz_CO2_1ea2d0_rows) / sizeof(kFz_CO2_1ea2d0_rows[0]) };
inline constexpr FzConverter kFz_CO2_1ea2d0 = zcl_attr_fz("msCO2", &kFz_CO2_1ea2d0_map);
inline constexpr ZclWriteSpec kTz_enable_gas_b97166_spec{"enable_gas", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_gas_b97166 = zcl_write_tz("msCO2", 0x040D, &kTz_enable_gas_b97166_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_gas_8bb281_spec{"invert_logic_gas", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_gas_8bb281 = zcl_write_tz("msCO2", 0x040D, &kTz_invert_logic_gas_8bb281_spec);
inline constexpr ZclWriteSpec kTz_high_gas_d3aafc_spec{ "high_gas", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_gas_d3aafc = zcl_write_tz("msCO2", 0x040D, &kTz_high_gas_d3aafc_spec);
inline constexpr ZclWriteSpec kTz_low_gas_4905b1_spec{ "low_gas", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_gas_4905b1 = zcl_write_tz("msCO2", 0x040D, &kTz_low_gas_4905b1_spec);
inline constexpr ZclAttrRow kFz_CO2_fffb1e_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0225, "invert_logic_onoff", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_fffb1e_map{ kFz_CO2_fffb1e_rows, sizeof(kFz_CO2_fffb1e_rows) / sizeof(kFz_CO2_fffb1e_rows[0]) };
inline constexpr FzConverter kFz_CO2_fffb1e = zcl_attr_fz("msCO2", &kFz_CO2_fffb1e_map);
inline constexpr ZclWriteSpec kTz_invert_logic_onoff_d76072_spec{"invert_logic_onoff", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_onoff_d76072 = zcl_write_tz("msCO2", 0x040D, &kTz_invert_logic_onoff_d76072_spec);
inline constexpr ZclWriteLookup kLk_Barometer_a3a926[] = { {"Barometer", 0}, {"T&H", 1} };
inline constexpr const char* kLb_Barometer_98e414[] = { "Barometer", "T&H" };
inline constexpr ZclWriteLookup kLk_BW_168f0d[] = { {"BW", 0}, {"WB", 1} };
inline constexpr const char* kLb_BW_8af5e6[] = { "BW", "WB" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_081a9b_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 1, nullptr, 0, 0, 1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_081a9b_map{ kFz_TemperatureMeasurement_081a9b_rows, sizeof(kFz_TemperatureMeasurement_081a9b_rows) / sizeof(kFz_TemperatureMeasurement_081a9b_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_081a9b = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_081a9b_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_e527ca_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, 1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_e527ca_map{ kFz_RelativeHumidity_e527ca_rows, sizeof(kFz_RelativeHumidity_e527ca_rows) / sizeof(kFz_RelativeHumidity_e527ca_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_e527ca = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_e527ca_map);
inline constexpr ZclAttrRow kFz_PowerCfg_669dad_rows[] = {
    { 0xF005, "basic_data", 1, kLk_Barometer_a3a926, sizeof(kLk_Barometer_a3a926) / sizeof(kLk_Barometer_a3a926[0]), 0, -1 },
    { 0xF004, "invert_color", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_669dad_map{ kFz_PowerCfg_669dad_rows, sizeof(kFz_PowerCfg_669dad_rows) / sizeof(kFz_PowerCfg_669dad_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_669dad = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_669dad_map);
inline constexpr ZclWriteSpec kTz_basic_data_033be6_spec{ "basic_data", 0xF005, 0x20, 0x0000, kLk_Barometer_a3a926, sizeof(kLk_Barometer_a3a926) / sizeof(kLk_Barometer_a3a926[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_basic_data_033be6 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_basic_data_033be6_spec);
inline constexpr ZclWriteSpec kTz_invert_color_fabdf3_spec{ "invert_color", 0xF004, 0x29, 0x0000, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_invert_color_fabdf3 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_invert_color_fabdf3_spec);
inline constexpr ZclWriteSpec kTz_pressure_offset_b70b2d_spec{ "pressure_offset", 0x0210, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_pressure_offset_b70b2d = zcl_write_tz("msPressureMeasurement", 0x0403, &kTz_pressure_offset_b70b2d_spec);
inline constexpr PrecisionWrite kTz_temperature_offset_cc66d3_spec{ { "temperature_offset", 0x0210, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 }, 1 };
inline constexpr TzConverter kTz_temperature_offset_cc66d3 = precision_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_offset_cc66d3_spec);
inline constexpr PrecisionWrite kTz_humidity_offset_ed0739_spec{ { "humidity_offset", 0x0210, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 }, 1 };
inline constexpr TzConverter kTz_humidity_offset_ed0739 = precision_write_tz("msRelativeHumidity", 0x0405, &kTz_humidity_offset_ed0739_spec);
inline constexpr ZclWriteLookup kLk_Normal_53e99e[] = { {"Normal", 5}, {"Slow", 10} };
inline constexpr const char* kLb_Normal_135e37[] = { "Normal", "Slow" };
inline constexpr ZclAttrRow kFz_Time_2da76e_rows[] = {
    { 0x0006, "lifetime", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Time_2da76e_map{ kFz_Time_2da76e_rows, sizeof(kFz_Time_2da76e_rows) / sizeof(kFz_Time_2da76e_rows[0]) };
inline constexpr FzConverter kFz_Time_2da76e = zcl_attr_fz("genTime", &kFz_Time_2da76e_map);
inline constexpr ZclAttrRow kFz_PowerCfg_f9799c_rows[] = {
    { 0x0201, "power_mode", 1, kLk_Normal_53e99e, sizeof(kLk_Normal_53e99e) / sizeof(kLk_Normal_53e99e[0]), 0, -1 },
    { 0xF004, "invert_color", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_f9799c_map{ kFz_PowerCfg_f9799c_rows, sizeof(kFz_PowerCfg_f9799c_rows) / sizeof(kFz_PowerCfg_f9799c_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_f9799c = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_f9799c_map);
inline constexpr ZclAttrRow kFz_CO2_f93fb9_rows[] = {
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_self_calibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_f93fb9_map{ kFz_CO2_f93fb9_rows, sizeof(kFz_CO2_f93fb9_rows) / sizeof(kFz_CO2_f93fb9_rows[0]) };
inline constexpr FzConverter kFz_CO2_f93fb9 = zcl_attr_fz("msCO2", &kFz_CO2_f93fb9_map);
inline constexpr ZclWriteSpec kTz_power_mode_220593_spec{ "power_mode", 0x0201, 0x21, 0x0000, kLk_Normal_53e99e, sizeof(kLk_Normal_53e99e) / sizeof(kLk_Normal_53e99e[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_power_mode_220593 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_power_mode_220593_spec);
inline constexpr ZclAttrRow kFz_SoilMoisture_9c072a_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0502, "lower_level", 1, nullptr, 0, 0, -1 },
    { 0x0503, "upper_level", 1, nullptr, 0, 0, -1 },
    { 0x0505, "temperature_compensation", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_9c072a_map{ kFz_SoilMoisture_9c072a_rows, sizeof(kFz_SoilMoisture_9c072a_rows) / sizeof(kFz_SoilMoisture_9c072a_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_9c072a = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_9c072a_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_babd5e_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_babd5e_map{ kFz_TemperatureMeasurement_babd5e_rows, sizeof(kFz_TemperatureMeasurement_babd5e_rows) / sizeof(kFz_TemperatureMeasurement_babd5e_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_babd5e = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_babd5e_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ba3217_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ba3217_map{ kFz_RelativeHumidity_ba3217_rows, sizeof(kFz_RelativeHumidity_ba3217_rows) / sizeof(kFz_RelativeHumidity_ba3217_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ba3217 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ba3217_map);
inline constexpr ZclAttrRow kFz_IlluminanceMeasurement_bf5ade_rows[] = {
    { 0x0310, "lux_factor", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_IlluminanceMeasurement_bf5ade_map{ kFz_IlluminanceMeasurement_bf5ade_rows, sizeof(kFz_IlluminanceMeasurement_bf5ade_rows) / sizeof(kFz_IlluminanceMeasurement_bf5ade_rows[0]) };
inline constexpr FzConverter kFz_IlluminanceMeasurement_bf5ade = zcl_attr_fz("msIlluminanceMeasurement", &kFz_IlluminanceMeasurement_bf5ade_map);
inline constexpr ZclAttrRow kFz_PowerCfg_e90928_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0210, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_e90928_map{ kFz_PowerCfg_e90928_rows, sizeof(kFz_PowerCfg_e90928_rows) / sizeof(kFz_PowerCfg_e90928_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_e90928 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_e90928_map);
inline constexpr ZclWriteSpec kTz_reading_interval_0cafb1_spec{ "reading_interval", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reading_interval_0cafb1 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_reading_interval_0cafb1_spec);
inline constexpr ZclWriteSpec kTz_lower_level_8b6693_spec{ "lower_level", 0x0502, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_lower_level_8b6693 = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_lower_level_8b6693_spec);
inline constexpr ZclWriteSpec kTz_upper_level_f940f1_spec{ "upper_level", 0x0503, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_upper_level_f940f1 = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_upper_level_f940f1_spec);
inline constexpr ZclWriteSpec kTz_invert_4b6b40_spec{ "invert", 0x0210, 0x10, 0x0000, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_invert_4b6b40 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_invert_4b6b40_spec);
inline constexpr ZclWriteSpec kTz_temperature_compensation_bb0d10_spec{"temperature_compensation", 0x0505, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_temperature_compensation_bb0d10 = zcl_write_tz("msSoilMoisture", 0x0408, &kTz_temperature_compensation_bb0d10_spec);
inline constexpr ZclWriteLookup kLk_4dbm_84abdd[] = { {"4dbm", 4}, {"19dbm", 19} };
inline constexpr const char* kLb_4dbm_4aa754[] = { "4dbm", "19dbm" };
inline constexpr ZclWriteLookup kLk_Fast_180c06[] = { {"Fast", 0}, {"Ultra Fast", 1} };
inline constexpr const char* kLb_Fast_9e3c6c[] = { "Fast", "Ultra Fast" };
inline constexpr ZclAttrRow kFz_PowerCfg_e146ee_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0xF004, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
    { 0xF005, "fastmode", 1, kLk_Fast_180c06, sizeof(kLk_Fast_180c06) / sizeof(kLk_Fast_180c06[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_e146ee_map{ kFz_PowerCfg_e146ee_rows, sizeof(kFz_PowerCfg_e146ee_rows) / sizeof(kFz_PowerCfg_e146ee_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_e146ee = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_e146ee_map);
inline constexpr ZclWriteSpec kTz_tx_radio_power_17b888_spec{ "tx_radio_power", 0x0236, 0x28, 0x0000, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_17b888 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_tx_radio_power_17b888_spec);
inline constexpr ZclWriteSpec kTz_invert_b165e5_spec{ "invert", 0xF004, 0x20, 0x0000, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_invert_b165e5 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_invert_b165e5_spec);
inline constexpr ZclWriteSpec kTz_fastmode_677b21_spec{ "fastmode", 0xF005, 0x20, 0x0000, kLk_Fast_180c06, sizeof(kLk_Fast_180c06) / sizeof(kLk_Fast_180c06[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_fastmode_677b21 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_fastmode_677b21_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_2437e9_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0xF004, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
    { 0xF005, "fastmode", 1, kLk_Fast_180c06, sizeof(kLk_Fast_180c06) / sizeof(kLk_Fast_180c06[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_2437e9_map{ kFz_PowerCfg_2437e9_rows, sizeof(kFz_PowerCfg_2437e9_rows) / sizeof(kFz_PowerCfg_2437e9_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_2437e9 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_2437e9_map);
inline constexpr ZclAttrRow kFz_SoilMoisture_001863_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_001863_map{ kFz_SoilMoisture_001863_rows, sizeof(kFz_SoilMoisture_001863_rows) / sizeof(kFz_SoilMoisture_001863_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_001863 = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_001863_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_0b4dcf_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_0b4dcf_map{ kFz_PressureMeasurement_0b4dcf_rows, sizeof(kFz_PressureMeasurement_0b4dcf_rows) / sizeof(kFz_PressureMeasurement_0b4dcf_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_0b4dcf = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_0b4dcf_map);
inline constexpr OddScaleRow kFzOdd_psi_ee6f67_row{ 0x0000, "psi", 68.94757, 2 };
inline constexpr FzConverter kFzOdd_psi_ee6f67 = odd_scale_fz("msPressureMeasurement", &kFzOdd_psi_ee6f67_row, WILDCARD_ENDPOINT);
inline constexpr ZclAttrRow kFz_PressureMeasurement_07f44c_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_07f44c_map{ kFz_PressureMeasurement_07f44c_rows, sizeof(kFz_PressureMeasurement_07f44c_rows) / sizeof(kFz_PressureMeasurement_07f44c_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_07f44c = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_07f44c_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_e1d526_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_calibration", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_e1d526_map{ kFz_TemperatureMeasurement_e1d526_rows, sizeof(kFz_TemperatureMeasurement_e1d526_rows) / sizeof(kFz_TemperatureMeasurement_e1d526_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_e1d526 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_e1d526_map);
inline constexpr ZclAttrRow kFz_PowerCfg_31e0f2_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF004, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
    { 0xF005, "fastmode", 1, kLk_Fast_180c06, sizeof(kLk_Fast_180c06) / sizeof(kLk_Fast_180c06[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_31e0f2_map{ kFz_PowerCfg_31e0f2_rows, sizeof(kFz_PowerCfg_31e0f2_rows) / sizeof(kFz_PowerCfg_31e0f2_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_31e0f2 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_31e0f2_map);
inline constexpr ZclWriteSpec kTz_raw_temperature_calibration_9cad52_spec{ "raw_temperature_calibration", 0x0008, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_raw_temperature_calibration_9cad52 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_raw_temperature_calibration_9cad52_spec);
inline constexpr ZclWriteSpec kTz_comparison_previous_data_d692fe_spec{"comparison_previous_data", 0x0205, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_comparison_previous_data_d692fe = zcl_write_tz("genPowerCfg", 0x0001, &kTz_comparison_previous_data_d692fe_spec);
inline constexpr ZclWriteLookup kLk_4_6427a9[] = { {"4", 4}, {"19", 19} };
inline constexpr const char* kLb_4_446b6c[] = { "4", "19" };
inline constexpr ZclWriteLookup kLk_0_1bar_337a60[] = { {"0-1bar", 1}, {"0-5bar", 5}, {"0-6bar", 6}, {"0-8bar", 8}, {"0-10bar", 10}, {"0-12bar", 12} };
inline constexpr const char* kLb_0_1bar_87d64c[] = { "0-1bar", "0-5bar", "0-6bar", "0-8bar", "0-10bar", "0-12bar" };
inline constexpr ZclAttrRow kFz_PressureMeasurement_20bb23_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
    { 0x0280, "sensor_type", 1, kLk_0_1bar_337a60, sizeof(kLk_0_1bar_337a60) / sizeof(kLk_0_1bar_337a60[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_20bb23_map{ kFz_PressureMeasurement_20bb23_rows, sizeof(kFz_PressureMeasurement_20bb23_rows) / sizeof(kFz_PressureMeasurement_20bb23_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_20bb23 = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_20bb23_map);
inline constexpr ZclAttrRow kFz_PowerCfg_2b68b8_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4_6427a9, sizeof(kLk_4_6427a9) / sizeof(kLk_4_6427a9[0]), 0, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF004, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
    { 0xF005, "fastmode", 1, kLk_Fast_180c06, sizeof(kLk_Fast_180c06) / sizeof(kLk_Fast_180c06[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_2b68b8_map{ kFz_PowerCfg_2b68b8_rows, sizeof(kFz_PowerCfg_2b68b8_rows) / sizeof(kFz_PowerCfg_2b68b8_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_2b68b8 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_2b68b8_map);
inline constexpr ZclWriteSpec kTz_tx_radio_power_ef425b_spec{ "tx_radio_power", 0x0236, 0x28, 0x0000, kLk_4_6427a9, sizeof(kLk_4_6427a9) / sizeof(kLk_4_6427a9[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_ef425b = zcl_write_tz("genPowerCfg", 0x0001, &kTz_tx_radio_power_ef425b_spec);
inline constexpr ZclWriteSpec kTz_sensor_type_fad9be_spec{ "sensor_type", 0x0280, 0x20, 0x0000, kLk_0_1bar_337a60, sizeof(kLk_0_1bar_337a60) / sizeof(kLk_0_1bar_337a60[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_sensor_type_fad9be = zcl_write_tz("msPressureMeasurement", 0x0403, &kTz_sensor_type_fad9be_spec);
inline constexpr ZclWriteLookup kLk_HEAT_90a0d4[] = { {"HEAT", 0}, {"COOL", 1} };
inline constexpr const char* kLb_HEAT_697270[] = { "HEAT", "COOL" };
inline constexpr ZclWriteLookup kLk_WET_0c573f[] = { {"WET", 0}, {"DRY", 1} };
inline constexpr const char* kLb_WET_cb4112[] = { "WET", "DRY" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_646544_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0220, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "temperature_actions", 1, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_646544_map{ kFz_TemperatureMeasurement_646544_rows, sizeof(kFz_TemperatureMeasurement_646544_rows) / sizeof(kFz_TemperatureMeasurement_646544_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_646544 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_646544_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_46abb0_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0220, "enabling_humidity_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "humidity_actions", 1, kLk_WET_0c573f, sizeof(kLk_WET_0c573f) / sizeof(kLk_WET_0c573f[0]), 0, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_46abb0_map{ kFz_RelativeHumidity_46abb0_rows, sizeof(kFz_RelativeHumidity_46abb0_rows) / sizeof(kFz_RelativeHumidity_46abb0_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_46abb0 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_46abb0_map);
inline constexpr ZclAttrRow kFz_PowerCfg_90e788_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF004, "invert_color", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_90e788_map{ kFz_PowerCfg_90e788_rows, sizeof(kFz_PowerCfg_90e788_rows) / sizeof(kFz_PowerCfg_90e788_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_90e788 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_90e788_map);
inline constexpr ZclWriteSpec kTz_config_report_enable_f7f2a4_spec{"config_report_enable", 0x0275, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_config_report_enable_f7f2a4 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_config_report_enable_f7f2a4_spec);
inline constexpr ZclWriteSpec kTz_invert_color_4bb69a_spec{ "invert_color", 0xF004, 0x10, 0x0000, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_invert_color_4bb69a = zcl_write_tz("genPowerCfg", 0x0001, &kTz_invert_color_4bb69a_spec);
inline constexpr ZclWriteSpec kTz_enabling_temperature_control_d1dafa_spec{"enabling_temperature_control", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enabling_temperature_control_d1dafa = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_enabling_temperature_control_d1dafa_spec);
inline constexpr ZclWriteSpec kTz_temperature_actions_3146eb_spec{ "temperature_actions", 0x0225, 0x10, 0x0000, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_temperature_actions_3146eb = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_actions_3146eb_spec);
inline constexpr ZclWriteSpec kTz_high_temperature_03f07d_spec{ "high_temperature", 0x0221, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_temperature_03f07d = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_high_temperature_03f07d_spec);
inline constexpr ZclWriteSpec kTz_low_temperature_ae7e21_spec{ "low_temperature", 0x0222, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_temperature_ae7e21 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_low_temperature_ae7e21_spec);
inline constexpr ZclWriteSpec kTz_enabling_humidity_control_9c408a_spec{"enabling_humidity_control", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enabling_humidity_control_9c408a = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_enabling_humidity_control_9c408a_spec);
inline constexpr ZclWriteSpec kTz_humidity_actions_e65e6d_spec{ "humidity_actions", 0x0225, 0x10, 0x0000, kLk_WET_0c573f, sizeof(kLk_WET_0c573f) / sizeof(kLk_WET_0c573f[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_humidity_actions_e65e6d = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_humidity_actions_e65e6d_spec);
inline constexpr ZclWriteSpec kTz_high_humidity_719cc7_spec{ "high_humidity", 0x0221, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_humidity_719cc7 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_high_humidity_719cc7_spec);
inline constexpr ZclWriteSpec kTz_low_humidity_1e9f13_spec{ "low_humidity", 0x0222, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_humidity_1e9f13 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_low_humidity_1e9f13_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_38b2b3_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF004, "invert", 1, kLk_BW_168f0d, sizeof(kLk_BW_168f0d) / sizeof(kLk_BW_168f0d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_38b2b3_map{ kFz_PowerCfg_38b2b3_rows, sizeof(kFz_PowerCfg_38b2b3_rows) / sizeof(kFz_PowerCfg_38b2b3_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_38b2b3 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_38b2b3_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_a068dd_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0525, "heater", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_a068dd_map{ kFz_TemperatureMeasurement_a068dd_rows, sizeof(kFz_TemperatureMeasurement_a068dd_rows) / sizeof(kFz_TemperatureMeasurement_a068dd_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_a068dd = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_a068dd_map);
inline constexpr ZclWriteSpec kTz_heater_309516_spec{"heater", 0x0525, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_heater_309516 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_heater_309516_spec);
inline constexpr ZclWriteLookup kLk_0_9d89aa[] = { {"0", 0}, {"90", 90}, {"180", 180}, {"270", 270} };
inline constexpr const char* kLb_0_6ec23c[] = { "0", "90", "180", "270" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_f751e9_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_f751e9_map{ kFz_TemperatureMeasurement_ep1_f751e9_rows, sizeof(kFz_TemperatureMeasurement_ep1_f751e9_rows) / sizeof(kFz_TemperatureMeasurement_ep1_f751e9_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_f751e9 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_f751e9_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_8598b5_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_8598b5_map{ kFz_TemperatureMeasurement_ep2_8598b5_rows, sizeof(kFz_TemperatureMeasurement_ep2_8598b5_rows) / sizeof(kFz_TemperatureMeasurement_ep2_8598b5_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_8598b5 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_8598b5_map), 2);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ep1_a185f0_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ep1_a185f0_map{ kFz_RelativeHumidity_ep1_a185f0_rows, sizeof(kFz_RelativeHumidity_ep1_a185f0_rows) / sizeof(kFz_RelativeHumidity_ep1_a185f0_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ep1_a185f0 = on_endpoint(zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ep1_a185f0_map), 1);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ep2_8fa587_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ep2_8fa587_map{ kFz_RelativeHumidity_ep2_8fa587_rows, sizeof(kFz_RelativeHumidity_ep2_8fa587_rows) / sizeof(kFz_RelativeHumidity_ep2_8fa587_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ep2_8fa587 = on_endpoint(zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ep2_8fa587_map), 2);
inline constexpr ZclAttrRow kFz_CO2_17601c_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0203, "auto_brightness", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0285, "rotate", 1, kLk_0_9d89aa, sizeof(kLk_0_9d89aa) / sizeof(kLk_0_9d89aa[0]), 0, -1 },
    { 0x0204, "long_chart_period", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_17601c_map{ kFz_CO2_17601c_rows, sizeof(kFz_CO2_17601c_rows) / sizeof(kFz_CO2_17601c_rows[0]) };
inline constexpr FzConverter kFz_CO2_17601c = zcl_attr_fz("msCO2", &kFz_CO2_17601c_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_9cdf5a_rows[] = {
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_9cdf5a_map{ kFz_TemperatureMeasurement_9cdf5a_rows, sizeof(kFz_TemperatureMeasurement_9cdf5a_rows) / sizeof(kFz_TemperatureMeasurement_9cdf5a_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_9cdf5a = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_9cdf5a_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ddffe4_rows[] = {
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ddffe4_map{ kFz_RelativeHumidity_ddffe4_rows, sizeof(kFz_RelativeHumidity_ddffe4_rows) / sizeof(kFz_RelativeHumidity_ddffe4_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ddffe4 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ddffe4_map);
inline constexpr ZclWriteSpec kTz_auto_brightness_b79b18_spec{"auto_brightness", 0x0203, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_auto_brightness_b79b18 = zcl_write_tz("msCO2", 0x040D, &kTz_auto_brightness_b79b18_spec);
inline constexpr ZclWriteSpec kTz_night_onoff_backlight_c571c6_spec{"night_onoff_backlight", 0x0401, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_night_onoff_backlight_c571c6 = zcl_write_tz("msCO2", 0x040D, &kTz_night_onoff_backlight_c571c6_spec);
inline constexpr ZclWriteSpec kTz_night_on_backlight_e7b9f3_spec{ "night_on_backlight", 0x0405, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_on_backlight_e7b9f3 = zcl_write_tz("msCO2", 0x040D, &kTz_night_on_backlight_e7b9f3_spec);
inline constexpr ZclWriteSpec kTz_night_off_backlight_e8bc8b_spec{ "night_off_backlight", 0x0406, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_off_backlight_e8bc8b = zcl_write_tz("msCO2", 0x040D, &kTz_night_off_backlight_e8bc8b_spec);
inline constexpr ZclWriteSpec kTz_rotate_aa32b9_spec{ "rotate", 0x0285, 0x21, 0x0000, kLk_0_9d89aa, sizeof(kLk_0_9d89aa) / sizeof(kLk_0_9d89aa[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_rotate_aa32b9 = zcl_write_tz("msCO2", 0x040D, &kTz_rotate_aa32b9_spec);
inline constexpr ZclWriteSpec kTz_long_chart_period_2b4d1f_spec{"long_chart_period", 0x0204, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_long_chart_period_2b4d1f = zcl_write_tz("msCO2", 0x040D, &kTz_long_chart_period_2b4d1f_spec);
inline constexpr ZclWriteLookup kLk_1H_99033c[] = { {"1H", 0}, {"24H", 1} };
inline constexpr const char* kLb_1H_13e252[] = { "1H", "24H" };
inline constexpr ZclAttrRow kFz_CO2_2854f8_rows[] = {
    { 0x0203, "auto_brightness", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0204, "long_chart_period", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0285, "rotate", 1, kLk_0_9d89aa, sizeof(kLk_0_9d89aa) / sizeof(kLk_0_9d89aa[0]), 0, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_2854f8_map{ kFz_CO2_2854f8_rows, sizeof(kFz_CO2_2854f8_rows) / sizeof(kFz_CO2_2854f8_rows[0]) };
inline constexpr FzConverter kFz_CO2_2854f8 = zcl_attr_fz("msCO2", &kFz_CO2_2854f8_map);
inline constexpr ZclWriteSpec kTz_long_chart_period_112b1b_spec{ "long_chart_period", 0x0204, 0x10, 0x0000, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_long_chart_period_112b1b = zcl_write_tz("msCO2", 0x040D, &kTz_long_chart_period_112b1b_spec);
inline constexpr ZclWriteLookup kLk_INTERNAL_a06cf9[] = { {"INTERNAL", 1}, {"EXTERNAL", 0} };
inline constexpr const char* kLb_INTERNAL_d64ecf[] = { "INTERNAL", "EXTERNAL" };
inline constexpr ZclAttrRow kFz_CO2_ec7761_rows[] = {
    { 0x0203, "auto_brightness", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0285, "rotate", 1, kLk_0_9d89aa, sizeof(kLk_0_9d89aa) / sizeof(kLk_0_9d89aa[0]), 0, -1 },
    { 0x0204, "long_chart_period", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0404, "long_chart_period2", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0288, "internal_or_external", 1, kLk_INTERNAL_a06cf9, sizeof(kLk_INTERNAL_a06cf9) / sizeof(kLk_INTERNAL_a06cf9[0]), 0, -1 },
    { 0x0402, "automatic_scal", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_ec7761_map{ kFz_CO2_ec7761_rows, sizeof(kFz_CO2_ec7761_rows) / sizeof(kFz_CO2_ec7761_rows[0]) };
inline constexpr FzConverter kFz_CO2_ec7761 = zcl_attr_fz("msCO2", &kFz_CO2_ec7761_map);
inline constexpr ZclWriteSpec kTz_long_chart_period2_a90e26_spec{ "long_chart_period2", 0x0404, 0x10, 0x0000, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_long_chart_period2_a90e26 = zcl_write_tz("msCO2", 0x040D, &kTz_long_chart_period2_a90e26_spec);
inline constexpr ZclWriteSpec kTz_internal_or_external_29c49e_spec{ "internal_or_external", 0x0288, 0x10, 0x0000, kLk_INTERNAL_a06cf9, sizeof(kLk_INTERNAL_a06cf9) / sizeof(kLk_INTERNAL_a06cf9[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_internal_or_external_29c49e = zcl_write_tz("msCO2", 0x040D, &kTz_internal_or_external_29c49e_spec);
inline constexpr ZclWriteLookup kLk_INTERNAL_5b1187[] = { {"INTERNAL", 0}, {"EXTERNAL", 1} };
inline constexpr ZclAttrRow kFz_CO2_b648e3_rows[] = {
    { 0x0204, "long_chart_period", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0288, "th_sensor", 1, kLk_INTERNAL_5b1187, sizeof(kLk_INTERNAL_5b1187) / sizeof(kLk_INTERNAL_5b1187[0]), 0, -1 },
    { 0x0402, "automatic_scal", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_b648e3_map{ kFz_CO2_b648e3_rows, sizeof(kFz_CO2_b648e3_rows) / sizeof(kFz_CO2_b648e3_rows[0]) };
inline constexpr FzConverter kFz_CO2_b648e3 = zcl_attr_fz("msCO2", &kFz_CO2_b648e3_map);
inline constexpr ZclWriteSpec kTz_th_sensor_64959f_spec{ "th_sensor", 0x0288, 0x10, 0x0000, kLk_INTERNAL_5b1187, sizeof(kLk_INTERNAL_5b1187) / sizeof(kLk_INTERNAL_5b1187[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_th_sensor_64959f = zcl_write_tz("msCO2", 0x040D, &kTz_th_sensor_64959f_spec);
inline constexpr ZclAttrRow kFz_CO2_f36f13_rows[] = {
    { 0x0203, "auto_brightness", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0402, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0403, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0204, "long_chart_period", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0244, "long_chart_period2", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_f36f13_map{ kFz_CO2_f36f13_rows, sizeof(kFz_CO2_f36f13_rows) / sizeof(kFz_CO2_f36f13_rows[0]) };
inline constexpr FzConverter kFz_CO2_f36f13 = zcl_attr_fz("msCO2", &kFz_CO2_f36f13_map);
inline constexpr ZclWriteSpec kTz_night_on_backlight_5f1b9d_spec{ "night_on_backlight", 0x0402, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_on_backlight_5f1b9d = zcl_write_tz("msCO2", 0x040D, &kTz_night_on_backlight_5f1b9d_spec);
inline constexpr ZclWriteSpec kTz_night_off_backlight_4dc7f8_spec{ "night_off_backlight", 0x0403, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_off_backlight_4dc7f8 = zcl_write_tz("msCO2", 0x040D, &kTz_night_off_backlight_4dc7f8_spec);
inline constexpr ZclWriteSpec kTz_long_chart_period2_81c4a1_spec{ "long_chart_period2", 0x0244, 0x10, 0x0000, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_long_chart_period2_81c4a1 = zcl_write_tz("msCO2", 0x040D, &kTz_long_chart_period2_81c4a1_spec);
inline constexpr ZclAttrRow kFz_AnalogInput_54d87f_rows[] = {
    { 0x0055, "voc_index", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_voc", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_voc", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_voc", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_voc", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_54d87f_map{ kFz_AnalogInput_54d87f_rows, sizeof(kFz_AnalogInput_54d87f_rows) / sizeof(kFz_AnalogInput_54d87f_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_54d87f = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_54d87f_map);
inline constexpr ZclAttrRow kFz_CO2_0b7bc8_rows[] = {
    { 0x0204, "long_chart_period", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0244, "long_chart_period2", 1, kLk_1H_99033c, sizeof(kLk_1H_99033c) / sizeof(kLk_1H_99033c[0]), 0, -1 },
    { 0x0288, "internal_or_external", 1, kLk_INTERNAL_5b1187, sizeof(kLk_INTERNAL_5b1187) / sizeof(kLk_INTERNAL_5b1187[0]), 0, -1 },
    { 0x0205, "set_altitude", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_scal", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_0b7bc8_map{ kFz_CO2_0b7bc8_rows, sizeof(kFz_CO2_0b7bc8_rows) / sizeof(kFz_CO2_0b7bc8_rows[0]) };
inline constexpr FzConverter kFz_CO2_0b7bc8 = zcl_attr_fz("msCO2", &kFz_CO2_0b7bc8_map);
inline constexpr ZclWriteSpec kTz_internal_or_external_40b200_spec{ "internal_or_external", 0x0288, 0x10, 0x0000, kLk_INTERNAL_5b1187, sizeof(kLk_INTERNAL_5b1187) / sizeof(kLk_INTERNAL_5b1187[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_internal_or_external_40b200 = zcl_write_tz("msCO2", 0x040D, &kTz_internal_or_external_40b200_spec);
inline constexpr ZclWriteSpec kTz_enable_co2_cb139b_spec{"enable_co2", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_co2_cb139b = zcl_write_tz("msCO2", 0x040D, &kTz_enable_co2_cb139b_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_co2_446c39_spec{"invert_logic_co2", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_co2_446c39 = zcl_write_tz("msCO2", 0x040D, &kTz_invert_logic_co2_446c39_spec);
inline constexpr ZclWriteSpec kTz_high_co2_521c65_spec{ "high_co2", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_co2_521c65 = zcl_write_tz("msCO2", 0x040D, &kTz_high_co2_521c65_spec);
inline constexpr ZclWriteSpec kTz_low_co2_7459bf_spec{ "low_co2", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_co2_7459bf = zcl_write_tz("msCO2", 0x040D, &kTz_low_co2_7459bf_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_voc_9e8c4d_spec{"invert_logic_voc", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_voc_9e8c4d = zcl_write_tz("genAnalogInput", 0x000C, &kTz_invert_logic_voc_9e8c4d_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_8c34fe_rows[] = {
    { 0x0201, "report_delay", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_8c34fe_map{ kFz_PowerCfg_8c34fe_rows, sizeof(kFz_PowerCfg_8c34fe_rows) / sizeof(kFz_PowerCfg_8c34fe_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_8c34fe = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_8c34fe_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_a5f429_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0450, "dew_point", 1, nullptr, 0, 0, 2 },
    { 0x0451, "air_enthalpy", 1, nullptr, 0, 0, 2 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
    { 0x0225, "invert_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 10, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_a5f429_map{ kFz_TemperatureMeasurement_a5f429_rows, sizeof(kFz_TemperatureMeasurement_a5f429_rows) / sizeof(kFz_TemperatureMeasurement_a5f429_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_a5f429 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_a5f429_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_e68a72_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0460, "absolute_humidity", 1, nullptr, 0, 0, 2 },
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, -1 },
    { 0x0225, "invert_humidity_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_humidity_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_e68a72_map{ kFz_RelativeHumidity_e68a72_rows, sizeof(kFz_RelativeHumidity_e68a72_rows) / sizeof(kFz_RelativeHumidity_e68a72_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_e68a72 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_e68a72_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_d238f7_rows[] = {
    { 0x0461, "vpd", 1, nullptr, 0, 0, 2 },
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_d238f7_map{ kFz_PressureMeasurement_d238f7_rows, sizeof(kFz_PressureMeasurement_d238f7_rows) / sizeof(kFz_PressureMeasurement_d238f7_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_d238f7 = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_d238f7_map);
inline constexpr ZclAttrRow kFz_Basic_345439_rows[] = {
    { 0x0201, "reporting_interval", 1, nullptr, 0, 0, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_Basic_345439_map{ kFz_Basic_345439_rows, sizeof(kFz_Basic_345439_rows) / sizeof(kFz_Basic_345439_rows[0]) };
inline constexpr FzConverter kFz_Basic_345439 = zcl_attr_fz("genBasic", &kFz_Basic_345439_map);
inline constexpr ZclAttrRow kFz_IlluminanceMeasurement_29c588_rows[] = {
    { 0x0310, "lux_factor", 1, nullptr, 0, 0, -1 },
    { 0x0225, "invert_illuminance_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_illuminance_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_illuminance", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_illuminance", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_IlluminanceMeasurement_29c588_map{ kFz_IlluminanceMeasurement_29c588_rows, sizeof(kFz_IlluminanceMeasurement_29c588_rows) / sizeof(kFz_IlluminanceMeasurement_29c588_rows[0]) };
inline constexpr FzConverter kFz_IlluminanceMeasurement_29c588 = zcl_attr_fz("msIlluminanceMeasurement", &kFz_IlluminanceMeasurement_29c588_map);
inline constexpr ZclAttrRow kFz_CO2_b8e530_rows[] = {
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_self_calibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_b8e530_map{ kFz_CO2_b8e530_rows, sizeof(kFz_CO2_b8e530_rows) / sizeof(kFz_CO2_b8e530_rows[0]) };
inline constexpr FzConverter kFz_CO2_b8e530 = zcl_attr_fz("msCO2", &kFz_CO2_b8e530_map);
inline constexpr ZclWriteSpec kTz_reporting_interval_97697a_spec{ "reporting_interval", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reporting_interval_97697a = zcl_write_tz("genBasic", 0x0000, &kTz_reporting_interval_97697a_spec);
inline constexpr ZclWriteSpec kTz_comparison_previous_data_8a21eb_spec{"comparison_previous_data", 0x0205, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_comparison_previous_data_8a21eb = zcl_write_tz("genBasic", 0x0000, &kTz_comparison_previous_data_8a21eb_spec);
inline constexpr ZclWriteSpec kTz_invert_gas_240f2d_spec{"invert_gas", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_gas_240f2d = zcl_write_tz("msCO2", 0x040D, &kTz_invert_gas_240f2d_spec);
inline constexpr ZclWriteSpec kTz_invert_illuminance_control_101b94_spec{"invert_illuminance_control", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_illuminance_control_101b94 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_invert_illuminance_control_101b94_spec);
inline constexpr ZclWriteSpec kTz_enable_illuminance_control_1a1f6f_spec{"enable_illuminance_control", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_illuminance_control_1a1f6f = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_enable_illuminance_control_1a1f6f_spec);
inline constexpr ZclWriteSpec kTz_high_illuminance_46d022_spec{ "high_illuminance", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_illuminance_46d022 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_high_illuminance_46d022_spec);
inline constexpr ZclWriteSpec kTz_low_illuminance_475f20_spec{ "low_illuminance", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_illuminance_475f20 = zcl_write_tz("msIlluminanceMeasurement", 0x0400, &kTz_low_illuminance_475f20_spec);
inline constexpr ZclWriteSpec kTz_invert_temperature_control_d0f0a3_spec{"invert_temperature_control", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_temperature_control_d0f0a3 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_invert_temperature_control_d0f0a3_spec);
inline constexpr ZclWriteSpec kTz_enable_temperature_control_770bf4_spec{"enable_temperature_control", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_temperature_control_770bf4 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_enable_temperature_control_770bf4_spec);
inline constexpr ZclWriteSpec kTz_high_temperature_b2efdd_spec{ "high_temperature", 0x0221, 0x29, 0x0000, nullptr, 0, 0, 10, -32768, 32767 };
inline constexpr TzConverter kTz_high_temperature_b2efdd = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_high_temperature_b2efdd_spec);
inline constexpr ZclWriteSpec kTz_low_temperature_1d7371_spec{ "low_temperature", 0x0222, 0x29, 0x0000, nullptr, 0, 0, 10, -32768, 32767 };
inline constexpr TzConverter kTz_low_temperature_1d7371 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_low_temperature_1d7371_spec);
inline constexpr ZclWriteSpec kTz_invert_humidity_control_928925_spec{"invert_humidity_control", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_humidity_control_928925 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_invert_humidity_control_928925_spec);
inline constexpr ZclWriteSpec kTz_enable_humidity_control_6c2ff9_spec{"enable_humidity_control", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_humidity_control_6c2ff9 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_enable_humidity_control_6c2ff9_spec);
inline constexpr ZclWriteSpec kTz_high_humidity_2a33cb_spec{ "high_humidity", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_humidity_2a33cb = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_high_humidity_2a33cb_spec);
inline constexpr ZclWriteSpec kTz_low_humidity_79815c_spec{ "low_humidity", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_humidity_79815c = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_low_humidity_79815c_spec);
inline constexpr ZclAttrRow kFz_CO2_0ce82c_rows[] = {
    { 0x0211, "backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0445, "contrast", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration_on_air", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0444, "co2_error_read", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_0ce82c_map{ kFz_CO2_0ce82c_rows, sizeof(kFz_CO2_0ce82c_rows) / sizeof(kFz_CO2_0ce82c_rows[0]) };
inline constexpr FzConverter kFz_CO2_0ce82c = zcl_attr_fz("msCO2", &kFz_CO2_0ce82c_map);
inline constexpr ZclWriteSpec kTz_backlight_1d8ff4_spec{"backlight", 0x0211, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_backlight_1d8ff4 = zcl_write_tz("msCO2", 0x040D, &kTz_backlight_1d8ff4_spec);
inline constexpr ZclWriteSpec kTz_contrast_806184_spec{ "contrast", 0x0445, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_contrast_806184 = zcl_write_tz("msCO2", 0x040D, &kTz_contrast_806184_spec);
inline constexpr ZclWriteSpec kTz_forced_recalibration_on_air_1a7bc1_spec{"forced_recalibration_on_air", 0x0202, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_forced_recalibration_on_air_1a7bc1 = zcl_write_tz("msCO2", 0x040D, &kTz_forced_recalibration_on_air_1a7bc1_spec);
inline constexpr ZclAttrRow kFz_CO2_f9f175_rows[] = {
    { 0x0211, "backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0445, "contrast", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_calibrations", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0444, "co2_error_read", 1, nullptr, 0, 0, -1 },
    { 0x0220, "enable_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_f9f175_map{ kFz_CO2_f9f175_rows, sizeof(kFz_CO2_f9f175_rows) / sizeof(kFz_CO2_f9f175_rows[0]) };
inline constexpr FzConverter kFz_CO2_f9f175 = zcl_attr_fz("msCO2", &kFz_CO2_f9f175_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_c457f5_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, 2 },
    { 0x0395, "Bar", 1, nullptr, 0, 0, 5 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_c457f5_map{ kFz_PressureMeasurement_c457f5_rows, sizeof(kFz_PressureMeasurement_c457f5_rows) / sizeof(kFz_PressureMeasurement_c457f5_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_c457f5 = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_c457f5_map);
inline constexpr ZclAttrRow kFz_PowerCfg_48c8ab_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_48c8ab_map{ kFz_PowerCfg_48c8ab_rows, sizeof(kFz_PowerCfg_48c8ab_rows) / sizeof(kFz_PowerCfg_48c8ab_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_48c8ab = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_48c8ab_map);
inline constexpr ZclWriteSpec kTz_smart_sleep_785e0c_spec{"smart_sleep", 0x0216, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_smart_sleep_785e0c = zcl_write_tz("genPowerCfg", 0x0001, &kTz_smart_sleep_785e0c_spec);
inline constexpr OddScaleRow kFzOdd_psi_eb8361_row{ 0x0000, "psi", 68.94757, 2 };
inline constexpr FzConverter kFzOdd_psi_eb8361 = odd_scale_fz("msPressureMeasurement", &kFzOdd_psi_eb8361_row, 1);
inline constexpr ZclWriteLookup kLk_0_10_Bar_e056ed[] = { {"0-10 Bar", 10}, {"0-16 Bar", 16} };
inline constexpr const char* kLb_0_10_Bar_b10008[] = { "0-10 Bar", "0-16 Bar" };
inline constexpr OddScaleRow kFzOdd_psi_b9e6a0_row{ 0x0000, "psi", 68.94757, 2 };
inline constexpr FzConverter kFzOdd_psi_b9e6a0 = odd_scale_fz("msPressureMeasurement", &kFzOdd_psi_b9e6a0_row, 2);
inline constexpr ZclWriteLookup kLk_FALSE_b9819d[] = { {"FALSE", 0}, {"TRUE", 1} };
inline constexpr const char* kLb_FALSE_f12338[] = { "FALSE", "TRUE" };
inline constexpr ZclAttrRow kFz_PressureMeasurement_ep1_5555c1_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
    { 0x0280, "range", 1, kLk_0_10_Bar_e056ed, sizeof(kLk_0_10_Bar_e056ed) / sizeof(kLk_0_10_Bar_e056ed[0]), 0, -1 },
    { 0x0020, "overheating", 1, kLk_FALSE_b9819d, sizeof(kLk_FALSE_b9819d) / sizeof(kLk_FALSE_b9819d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_ep1_5555c1_map{ kFz_PressureMeasurement_ep1_5555c1_rows, sizeof(kFz_PressureMeasurement_ep1_5555c1_rows) / sizeof(kFz_PressureMeasurement_ep1_5555c1_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_ep1_5555c1 = on_endpoint(zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_ep1_5555c1_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_b07685_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_calibration", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_b07685_map{ kFz_TemperatureMeasurement_ep1_b07685_rows, sizeof(kFz_TemperatureMeasurement_ep1_b07685_rows) / sizeof(kFz_TemperatureMeasurement_ep1_b07685_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_b07685 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_b07685_map), 1);
inline constexpr ZclAttrRow kFz_PressureMeasurement_ep2_610fe3_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
    { 0x0280, "range", 1, kLk_0_10_Bar_e056ed, sizeof(kLk_0_10_Bar_e056ed) / sizeof(kLk_0_10_Bar_e056ed[0]), 0, -1 },
    { 0x0020, "overheating", 1, kLk_FALSE_b9819d, sizeof(kLk_FALSE_b9819d) / sizeof(kLk_FALSE_b9819d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_ep2_610fe3_map{ kFz_PressureMeasurement_ep2_610fe3_rows, sizeof(kFz_PressureMeasurement_ep2_610fe3_rows) / sizeof(kFz_PressureMeasurement_ep2_610fe3_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_ep2_610fe3 = on_endpoint(zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_ep2_610fe3_map), 2);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_319ffa_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_cal", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_319ffa_map{ kFz_TemperatureMeasurement_ep2_319ffa_rows, sizeof(kFz_TemperatureMeasurement_ep2_319ffa_rows) / sizeof(kFz_TemperatureMeasurement_ep2_319ffa_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_319ffa = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_319ffa_map), 2);
inline constexpr ZclAttrRow kFz_PowerCfg_a065d7_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_a065d7_map{ kFz_PowerCfg_a065d7_rows, sizeof(kFz_PowerCfg_a065d7_rows) / sizeof(kFz_PowerCfg_a065d7_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_a065d7 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_a065d7_map);
inline constexpr ZclWriteSpec kTz_range_fd45ad_spec{ "range", 0x0280, 0x20, 0x0000, kLk_0_10_Bar_e056ed, sizeof(kLk_0_10_Bar_e056ed) / sizeof(kLk_0_10_Bar_e056ed[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_range_fd45ad = zcl_write_tz("msPressureMeasurement", 0x0403, &kTz_range_fd45ad_spec);
inline constexpr ZclWriteSpec kTz_raw_temperature_cal_f5c269_spec{ "raw_temperature_cal", 0x0008, 0x29, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_raw_temperature_cal_f5c269 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_raw_temperature_cal_f5c269_spec);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_2ff3e2_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_cal", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_2ff3e2_map{ kFz_TemperatureMeasurement_ep1_2ff3e2_rows, sizeof(kFz_TemperatureMeasurement_ep1_2ff3e2_rows) / sizeof(kFz_TemperatureMeasurement_ep1_2ff3e2_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_2ff3e2 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_2ff3e2_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_edc99f_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_calibration", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_edc99f_map{ kFz_TemperatureMeasurement_ep2_edc99f_rows, sizeof(kFz_TemperatureMeasurement_ep2_edc99f_rows) / sizeof(kFz_TemperatureMeasurement_ep2_edc99f_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_edc99f = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_edc99f_map), 2);
inline constexpr ZclAttrRow kFz_PowerCfg_4f497b_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_4f497b_map{ kFz_PowerCfg_4f497b_rows, sizeof(kFz_PowerCfg_4f497b_rows) / sizeof(kFz_PowerCfg_4f497b_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_4f497b = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_4f497b_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_ep1_f00ac4_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_ep1_f00ac4_map{ kFz_PressureMeasurement_ep1_f00ac4_rows, sizeof(kFz_PressureMeasurement_ep1_f00ac4_rows) / sizeof(kFz_PressureMeasurement_ep1_f00ac4_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_ep1_f00ac4 = on_endpoint(zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_ep1_f00ac4_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_1e7d2f_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_1e7d2f_map{ kFz_TemperatureMeasurement_ep1_1e7d2f_rows, sizeof(kFz_TemperatureMeasurement_ep1_1e7d2f_rows) / sizeof(kFz_TemperatureMeasurement_ep1_1e7d2f_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_1e7d2f = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_1e7d2f_map), 1);
inline constexpr ZclAttrRow kFz_PressureMeasurement_ep2_9abdc4_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_ep2_9abdc4_map{ kFz_PressureMeasurement_ep2_9abdc4_rows, sizeof(kFz_PressureMeasurement_ep2_9abdc4_rows) / sizeof(kFz_PressureMeasurement_ep2_9abdc4_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_ep2_9abdc4 = on_endpoint(zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_ep2_9abdc4_map), 2);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_2531b5_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_2531b5_map{ kFz_TemperatureMeasurement_ep2_2531b5_rows, sizeof(kFz_TemperatureMeasurement_ep2_2531b5_rows) / sizeof(kFz_TemperatureMeasurement_ep2_2531b5_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_2531b5 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_2531b5_map), 2);
inline constexpr ZclAttrRow kFz_PowerCfg_04fba9_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0280, "sensor_type", 1, kLk_0_1bar_337a60, sizeof(kLk_0_1bar_337a60) / sizeof(kLk_0_1bar_337a60[0]), 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_04fba9_map{ kFz_PowerCfg_04fba9_rows, sizeof(kFz_PowerCfg_04fba9_rows) / sizeof(kFz_PowerCfg_04fba9_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_04fba9 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_04fba9_map);
inline constexpr ZclWriteSpec kTz_sensor_type_dd2d56_spec{ "sensor_type", 0x0280, 0x20, 0x0000, kLk_0_1bar_337a60, sizeof(kLk_0_1bar_337a60) / sizeof(kLk_0_1bar_337a60[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_sensor_type_dd2d56 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_sensor_type_dd2d56_spec);
inline constexpr ZclAttrRow kFz_PressureMeasurement_faff9a_rows[] = {
    { 0x0000, "pressure", 10, nullptr, 0, 0, -1 },
    { 0x0000, "bar", 1000, nullptr, 0, 0, 2 },
    { 0x0210, "pressure_offset", 1, nullptr, 0, 0, -1 },
    { 0x0280, "range", 1, kLk_0_10_Bar_e056ed, sizeof(kLk_0_10_Bar_e056ed) / sizeof(kLk_0_10_Bar_e056ed[0]), 0, -1 },
    { 0x0020, "overheating", 1, kLk_FALSE_b9819d, sizeof(kLk_FALSE_b9819d) / sizeof(kLk_FALSE_b9819d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_faff9a_map{ kFz_PressureMeasurement_faff9a_rows, sizeof(kFz_PressureMeasurement_faff9a_rows) / sizeof(kFz_PressureMeasurement_faff9a_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_faff9a = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_faff9a_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_1726f2_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0008, "raw_temperature_calibration", 1, nullptr, 0, 0, -1 },
    { 0x0007, "raw_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0009, "raw_temperature_recalibrated", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_1726f2_map{ kFz_TemperatureMeasurement_1726f2_rows, sizeof(kFz_TemperatureMeasurement_1726f2_rows) / sizeof(kFz_TemperatureMeasurement_1726f2_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_1726f2 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_1726f2_map);
inline constexpr ZclWriteSpec kTz_reading_interval_d56460_spec{ "reading_interval", 0x0201, 0x28, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reading_interval_d56460 = type_range_write_tz("genPowerCfg", 0x0001, &kTz_reading_interval_d56460_spec);   // INT8 under a 10..300 expose: refused outside -128..127 as herdsman
inline constexpr ZclAttrRow kFz_pm25Measurement_abc328_rows[] = {
    { 0x0601, "pm1", 1, nullptr, 0, 0, 1 },
    { 0x0000, "pm25", 1, nullptr, 0, 0, 1 },
    { 0x0605, "pm4", 1, nullptr, 0, 0, 1 },
    { 0x0602, "pm10", 1, nullptr, 0, 0, 1 },
    { 0x0603, "pm_size", 1, nullptr, 0, 0, 2 },
    { 0x0604, "aqi_25_index", 1, nullptr, 0, 0, -1 },
    { 0x0330, "auto_clean_interval", 1, nullptr, 0, 0, -1 },
    { 0x0331, "manual_clean", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_pm25", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_pm25", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_pm25", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_pm25Measurement_abc328_map{ kFz_pm25Measurement_abc328_rows, sizeof(kFz_pm25Measurement_abc328_rows) / sizeof(kFz_pm25Measurement_abc328_rows[0]) };
inline constexpr FzConverter kFz_pm25Measurement_abc328 = zcl_attr_fz("pm25Measurement", &kFz_pm25Measurement_abc328_map);
inline constexpr ZclAttrRow kFz_CO2_da3923_rows[] = {
    { 0x0201, "reading_delay", 1, nullptr, 0, 0, -1 },
    { 0x0240, "alarm", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0211, "light_indicator", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0209, "light_indicator_level", 1, nullptr, 0, 0, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0402, "automatic_self_calibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_da3923_map{ kFz_CO2_da3923_rows, sizeof(kFz_CO2_da3923_rows) / sizeof(kFz_CO2_da3923_rows[0]) };
inline constexpr FzConverter kFz_CO2_da3923 = zcl_attr_fz("msCO2", &kFz_CO2_da3923_map);
inline constexpr ZclWriteSpec kTz_reading_delay_dd01c3_spec{ "reading_delay", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reading_delay_dd01c3 = zcl_write_tz("msCO2", 0x040D, &kTz_reading_delay_dd01c3_spec);
inline constexpr ZclWriteSpec kTz_alarm_416644_spec{"alarm", 0x0240, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_alarm_416644 = zcl_write_tz("msCO2", 0x040D, &kTz_alarm_416644_spec);
inline constexpr ZclWriteSpec kTz_enable_pm25_874928_spec{"enable_pm25", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_pm25_874928 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_enable_pm25_874928_spec);
inline constexpr ZclWriteSpec kTz_high_pm25_57ec9d_spec{ "high_pm25", 0x0221, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_high_pm25_57ec9d = zcl_write_tz("pm25Measurement", 0x042A, &kTz_high_pm25_57ec9d_spec);
inline constexpr ZclWriteSpec kTz_low_pm25_a98347_spec{ "low_pm25", 0x0222, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_low_pm25_a98347 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_low_pm25_a98347_spec);
inline constexpr ZclWriteLookup kLk_9_bit_6b2e5d[] = { {"9 bit", 9}, {"10 bit", 10}, {"11 bit", 11}, {"12 bit", 12} };
inline constexpr const char* kLb_9_bit_45c79f[] = { "9 bit", "10 bit", "11 bit", "12 bit" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_c4ecbd_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0520, "resolution", 1, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, -1 },
    { 0x0220, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "temperature_actions", 1, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_c4ecbd_map{ kFz_TemperatureMeasurement_c4ecbd_rows, sizeof(kFz_TemperatureMeasurement_c4ecbd_rows) / sizeof(kFz_TemperatureMeasurement_c4ecbd_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_c4ecbd = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_c4ecbd_map);
inline constexpr ZclAttrRow kFz_PowerCfg_1ffd06_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_1ffd06_map{ kFz_PowerCfg_1ffd06_rows, sizeof(kFz_PowerCfg_1ffd06_rows) / sizeof(kFz_PowerCfg_1ffd06_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_1ffd06 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_1ffd06_map);
inline constexpr ZclAttrRow kFz_Time_43f095_rows[] = {
    { 0x0007, "lifetime", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Time_43f095_map{ kFz_Time_43f095_rows, sizeof(kFz_Time_43f095_rows) / sizeof(kFz_Time_43f095_rows[0]) };
inline constexpr FzConverter kFz_Time_43f095 = zcl_attr_fz("genTime", &kFz_Time_43f095_map);
inline constexpr ZclWriteSpec kTz_resolution_796a43_spec{ "resolution", 0x0520, 0x20, 0x0000, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_resolution_796a43 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_resolution_796a43_spec);
inline constexpr ZclWriteLookup kLk_NTC_OK_aec674[] = { {"NTC_OK", 0}, {"OPEN_CIRCUIT", 1}, {"SHORT_CIRCUIT", 2} };
inline constexpr const char* kLb_NTC_OK_c60adc[] = { "NTC_OK", "OPEN_CIRCUIT", "SHORT_CIRCUIT" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_f4ffee_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0192, "ntc status", 1, kLk_NTC_OK_aec674, sizeof(kLk_NTC_OK_aec674) / sizeof(kLk_NTC_OK_aec674[0]), 0, -1 },
    { 0x0194, "b_coefficient", 1, nullptr, 0, 0, 0 },
    { 0x0220, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "temperature_actions", 1, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_f4ffee_map{ kFz_TemperatureMeasurement_f4ffee_rows, sizeof(kFz_TemperatureMeasurement_f4ffee_rows) / sizeof(kFz_TemperatureMeasurement_f4ffee_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_f4ffee = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_f4ffee_map);
inline constexpr PrecisionWrite kTz_b_coefficient_02ac51_spec{ { "b_coefficient", 0x0194, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 }, 0 };
inline constexpr TzConverter kTz_b_coefficient_02ac51 = precision_write_tz("msTemperatureMeasurement", 0x0402, &kTz_b_coefficient_02ac51_spec);
inline constexpr ZclAttrRow kFz_Time_c25241_rows[] = {
    { 0x0006, "uptime", 3600, nullptr, 0, 0, 1 },
};
inline constexpr ZclAttrMap kFz_Time_c25241_map{ kFz_Time_c25241_rows, sizeof(kFz_Time_c25241_rows) / sizeof(kFz_Time_c25241_rows[0]) };
inline constexpr FzConverter kFz_Time_c25241 = zcl_attr_fz("genTime", &kFz_Time_c25241_map);
inline constexpr ZclWriteLookup kLk_0dbm_47c976[] = { {"0dbm", 0}, {"4dbm", 4} };
inline constexpr const char* kLb_0dbm_9a460e[] = { "0dbm", "4dbm" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_a2e0d4_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0520, "resolution", 1, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, -1 },
    { 0x0220, "enable_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_a2e0d4_map{ kFz_TemperatureMeasurement_ep1_a2e0d4_rows, sizeof(kFz_TemperatureMeasurement_ep1_a2e0d4_rows) / sizeof(kFz_TemperatureMeasurement_ep1_a2e0d4_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_a2e0d4 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_a2e0d4_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_45c504_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0520, "resolution", 1, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, -1 },
    { 0x0220, "enable_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_45c504_map{ kFz_TemperatureMeasurement_ep2_45c504_rows, sizeof(kFz_TemperatureMeasurement_ep2_45c504_rows) / sizeof(kFz_TemperatureMeasurement_ep2_45c504_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_45c504 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_45c504_map), 2);
inline constexpr ZclAttrRow kFz_Time_5f25ee_rows[] = {
    { 0x0006, "lifetime", 3600, nullptr, 0, 0, 0 },
};
inline constexpr ZclAttrMap kFz_Time_5f25ee_map{ kFz_Time_5f25ee_rows, sizeof(kFz_Time_5f25ee_rows) / sizeof(kFz_Time_5f25ee_rows[0]) };
inline constexpr FzConverter kFz_Time_5f25ee = zcl_attr_fz("genTime", &kFz_Time_5f25ee_map);
inline constexpr ZclAttrRow kFz_PowerCfg_0fda8f_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_0dbm_47c976, sizeof(kLk_0dbm_47c976) / sizeof(kLk_0dbm_47c976[0]), 0, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_0fda8f_map{ kFz_PowerCfg_0fda8f_rows, sizeof(kFz_PowerCfg_0fda8f_rows) / sizeof(kFz_PowerCfg_0fda8f_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_0fda8f = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_0fda8f_map);
inline constexpr ZclWriteSpec kTz_tx_radio_power_d05621_spec{ "tx_radio_power", 0x0236, 0x28, 0x0000, kLk_0dbm_47c976, sizeof(kLk_0dbm_47c976) / sizeof(kLk_0dbm_47c976[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_d05621 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_tx_radio_power_d05621_spec);
inline constexpr ZclWriteSpec kTz_enable_temperature_199cb2_spec{"enable_temperature", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_temperature_199cb2 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_enable_temperature_199cb2_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_temperature_fdd30f_spec{"invert_logic_temperature", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_temperature_fdd30f = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_invert_logic_temperature_fdd30f_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_0af98b_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0275, "config_report_enable", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0205, "comparison_previous_data", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_0af98b_map{ kFz_PowerCfg_0af98b_rows, sizeof(kFz_PowerCfg_0af98b_rows) / sizeof(kFz_PowerCfg_0af98b_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_0af98b = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_0af98b_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep3_0fe505_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep3_0fe505_map{ kFz_TemperatureMeasurement_ep3_0fe505_rows, sizeof(kFz_TemperatureMeasurement_ep3_0fe505_rows) / sizeof(kFz_TemperatureMeasurement_ep3_0fe505_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep3_0fe505 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep3_0fe505_map), 3);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep4_9270ee_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep4_9270ee_map{ kFz_TemperatureMeasurement_ep4_9270ee_rows, sizeof(kFz_TemperatureMeasurement_ep4_9270ee_rows) / sizeof(kFz_TemperatureMeasurement_ep4_9270ee_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep4_9270ee = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep4_9270ee_map), 4);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep5_43f65b_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep5_43f65b_map{ kFz_TemperatureMeasurement_ep5_43f65b_rows, sizeof(kFz_TemperatureMeasurement_ep5_43f65b_rows) / sizeof(kFz_TemperatureMeasurement_ep5_43f65b_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep5_43f65b = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep5_43f65b_map), 5);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep6_41020d_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep6_41020d_map{ kFz_TemperatureMeasurement_ep6_41020d_rows, sizeof(kFz_TemperatureMeasurement_ep6_41020d_rows) / sizeof(kFz_TemperatureMeasurement_ep6_41020d_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep6_41020d = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep6_41020d_map), 6);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep7_943f00_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep7_943f00_map{ kFz_TemperatureMeasurement_ep7_943f00_rows, sizeof(kFz_TemperatureMeasurement_ep7_943f00_rows) / sizeof(kFz_TemperatureMeasurement_ep7_943f00_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep7_943f00 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep7_943f00_map), 7);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep8_0f48f8_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep8_0f48f8_map{ kFz_TemperatureMeasurement_ep8_0f48f8_rows, sizeof(kFz_TemperatureMeasurement_ep8_0f48f8_rows) / sizeof(kFz_TemperatureMeasurement_ep8_0f48f8_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep8_0f48f8 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep8_0f48f8_map), 8);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_b5ec68_rows[] = {
    { 0xA199, "number_of_sensors", 1, nullptr, 0, 0, -1 },
    { 0x0520, "resolution", 1, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_b5ec68_map{ kFz_TemperatureMeasurement_b5ec68_rows, sizeof(kFz_TemperatureMeasurement_b5ec68_rows) / sizeof(kFz_TemperatureMeasurement_b5ec68_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_b5ec68 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_b5ec68_map);
inline constexpr ZclAttrRow kFz_PowerCfg_50fa35_rows[] = {
    { 0x0000, "mains_voltage", 10, nullptr, 0, 0, 1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_50fa35_map{ kFz_PowerCfg_50fa35_rows, sizeof(kFz_PowerCfg_50fa35_rows) / sizeof(kFz_PowerCfg_50fa35_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_50fa35 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_50fa35_map);
inline constexpr ZclWriteLookup kLk_Fresh_Water_59dad9[] = { {"Fresh Water", 0}, {"Sea Water", 1} };
inline constexpr const char* kLb_Fresh_Water_c6fae0[] = { "Fresh Water", "Sea Water" };
inline constexpr ZclWriteLookup kLk_500_a3b040[] = { {"500", 500}, {"550", 550}, {"640", 640}, {"700", 700}, {"1000", 1000} };
inline constexpr const char* kLb_500_071d5e[] = { "500", "550", "640", "700", "1000" };
inline constexpr ZclAttrRow kFz_Basic_5d592f_rows[] = {
    { 0x0555, "tds", 1, nullptr, 0, 0, 1 },
    { 0x055A, "salinity", 1, nullptr, 0, 0, 2 },
    { 0x055B, "sg", 1, nullptr, 0, 0, 4 },
    { 0x055D, "ec", 1, nullptr, 0, 0, 1 },
    { 0x055C, "water_type", 1, kLk_Fresh_Water_59dad9, sizeof(kLk_Fresh_Water_59dad9) / sizeof(kLk_Fresh_Water_59dad9[0]), 0, -1 },
    { 0x0557, "tds_coefficient", 1, kLk_500_a3b040, sizeof(kLk_500_a3b040) / sizeof(kLk_500_a3b040[0]), 0, -1 },
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0556, "tds_offset", 1, nullptr, 0, 0, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_Basic_5d592f_map{ kFz_Basic_5d592f_rows, sizeof(kFz_Basic_5d592f_rows) / sizeof(kFz_Basic_5d592f_rows[0]) };
inline constexpr FzConverter kFz_Basic_5d592f = zcl_attr_fz("genBasic", &kFz_Basic_5d592f_map);
inline constexpr ZclAttrRow kFz_PressureMeasurement_4e334d_rows[] = {
    { 0x0000, "osmotic_pressure", 100, nullptr, 0, 0, 2 },
    { 0x0571, "osmotic_pressure_engineering", 100, nullptr, 0, 0, 2 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_4e334d_map{ kFz_PressureMeasurement_4e334d_rows, sizeof(kFz_PressureMeasurement_4e334d_rows) / sizeof(kFz_PressureMeasurement_4e334d_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_4e334d = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_4e334d_map);
inline constexpr ZclWriteSpec kTz_water_type_b92019_spec{ "water_type", 0x055C, 0x20, 0x0000, kLk_Fresh_Water_59dad9, sizeof(kLk_Fresh_Water_59dad9) / sizeof(kLk_Fresh_Water_59dad9[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_water_type_b92019 = zcl_write_tz("genBasic", 0x0000, &kTz_water_type_b92019_spec);
inline constexpr ZclWriteSpec kTz_tds_coefficient_377984_spec{ "tds_coefficient", 0x0557, 0x21, 0x0000, kLk_500_a3b040, sizeof(kLk_500_a3b040) / sizeof(kLk_500_a3b040[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tds_coefficient_377984 = zcl_write_tz("genBasic", 0x0000, &kTz_tds_coefficient_377984_spec);
inline constexpr ZclWriteSpec kTz_reading_interval_ca3415_spec{ "reading_interval", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reading_interval_ca3415 = zcl_write_tz("genBasic", 0x0000, &kTz_reading_interval_ca3415_spec);
inline constexpr ZclWriteSpec kTz_tds_offset_82e7e8_spec{ "tds_offset", 0x0556, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tds_offset_82e7e8 = zcl_write_tz("genBasic", 0x0000, &kTz_tds_offset_82e7e8_spec);
inline constexpr ZclWriteSpec kTz_tx_radio_power_c52fab_spec{ "tx_radio_power", 0x0236, 0x28, 0x0000, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_c52fab = zcl_write_tz("genBasic", 0x0000, &kTz_tx_radio_power_c52fab_spec);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_e08fc0_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0220, "enable_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_e08fc0_map{ kFz_TemperatureMeasurement_ep1_e08fc0_rows, sizeof(kFz_TemperatureMeasurement_ep1_e08fc0_rows) / sizeof(kFz_TemperatureMeasurement_ep1_e08fc0_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_e08fc0 = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_e08fc0_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_c297da_rows[] = {
    { 0x0341, "dew_point", 100, nullptr, 0, 0, -1 },
    { 0x0343, "air_enthalpy", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_c297da_map{ kFz_TemperatureMeasurement_c297da_rows, sizeof(kFz_TemperatureMeasurement_c297da_rows) / sizeof(kFz_TemperatureMeasurement_c297da_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_c297da = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_c297da_map);
inline constexpr ZclAttrRow kFz_Time_5304a2_rows[] = {
    { 0x0006, "uptime", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_Time_5304a2_map{ kFz_Time_5304a2_rows, sizeof(kFz_Time_5304a2_rows) / sizeof(kFz_Time_5304a2_rows[0]) };
inline constexpr FzConverter kFz_Time_5304a2 = zcl_attr_fz("genTime", &kFz_Time_5304a2_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_72088a_rows[] = {
    { 0x0220, "enable_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_72088a_map{ kFz_RelativeHumidity_72088a_rows, sizeof(kFz_RelativeHumidity_72088a_rows) / sizeof(kFz_RelativeHumidity_72088a_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_72088a = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_72088a_map);
inline constexpr ZclWriteSpec kTz_enable_humidity_b0f764_spec{"enable_humidity", 0x0220, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enable_humidity_b0f764 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_enable_humidity_b0f764_spec);
inline constexpr ZclWriteSpec kTz_invert_logic_humidity_a423d3_spec{"invert_logic_humidity", 0x0225, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_invert_logic_humidity_a423d3 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_invert_logic_humidity_a423d3_spec);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_a07944_rows[] = {
    { 0x0220, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0229, "switching_temperature_sensor", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "temperature_actions", 1, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_a07944_map{ kFz_TemperatureMeasurement_a07944_rows, sizeof(kFz_TemperatureMeasurement_a07944_rows) / sizeof(kFz_TemperatureMeasurement_a07944_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_a07944 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_a07944_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_65cac9_rows[] = {
    { 0x0220, "enabling_humidity_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0229, "switching_humidity_sensor", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "humidity_actions", 1, kLk_WET_0c573f, sizeof(kLk_WET_0c573f) / sizeof(kLk_WET_0c573f[0]), 0, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_65cac9_map{ kFz_RelativeHumidity_65cac9_rows, sizeof(kFz_RelativeHumidity_65cac9_rows) / sizeof(kFz_RelativeHumidity_65cac9_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_65cac9 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_65cac9_map);
inline constexpr ZclWriteSpec kTz_switching_temperature_sensor_2c802f_spec{"switching_temperature_sensor", 0x0229, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_switching_temperature_sensor_2c802f = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_switching_temperature_sensor_2c802f_spec);
inline constexpr ZclWriteSpec kTz_switching_humidity_sensor_8ca760_spec{"switching_humidity_sensor", 0x0229, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_switching_humidity_sensor_8ca760 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_switching_humidity_sensor_8ca760_spec);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep1_34a2dc_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0341, "dew_point", 100, nullptr, 0, 0, -1 },
    { 0x0343, "air_enthalpy", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep1_34a2dc_map{ kFz_TemperatureMeasurement_ep1_34a2dc_rows, sizeof(kFz_TemperatureMeasurement_ep1_34a2dc_rows) / sizeof(kFz_TemperatureMeasurement_ep1_34a2dc_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep1_34a2dc = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep1_34a2dc_map), 1);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ep1_36d761_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ep1_36d761_map{ kFz_RelativeHumidity_ep1_36d761_rows, sizeof(kFz_RelativeHumidity_ep1_36d761_rows) / sizeof(kFz_RelativeHumidity_ep1_36d761_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ep1_36d761 = on_endpoint(zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ep1_36d761_map), 1);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_ep2_34652e_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0341, "dew_point", 100, nullptr, 0, 0, -1 },
    { 0x0343, "air_enthalpy", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0210, "temperature_offset", 10, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_ep2_34652e_map{ kFz_TemperatureMeasurement_ep2_34652e_rows, sizeof(kFz_TemperatureMeasurement_ep2_34652e_rows) / sizeof(kFz_TemperatureMeasurement_ep2_34652e_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_ep2_34652e = on_endpoint(zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_ep2_34652e_map), 2);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ep2_8833f0_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0210, "humidity_offset", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ep2_8833f0_map{ kFz_RelativeHumidity_ep2_8833f0_rows, sizeof(kFz_RelativeHumidity_ep2_8833f0_rows) / sizeof(kFz_RelativeHumidity_ep2_8833f0_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ep2_8833f0 = on_endpoint(zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ep2_8833f0_map), 2);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_d8b6a8_rows[] = {
    { 0x0220, "enable_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0229, "switching_temperature_sensor", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_d8b6a8_map{ kFz_TemperatureMeasurement_d8b6a8_rows, sizeof(kFz_TemperatureMeasurement_d8b6a8_rows) / sizeof(kFz_TemperatureMeasurement_d8b6a8_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_d8b6a8 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_d8b6a8_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_ab6903_rows[] = {
    { 0x0220, "enable_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0229, "switching_humidity_sensor", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ab6903_map{ kFz_RelativeHumidity_ab6903_rows, sizeof(kFz_RelativeHumidity_ab6903_rows) / sizeof(kFz_RelativeHumidity_ab6903_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ab6903 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ab6903_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_449a53_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0342, "absolute_humidity", 100, nullptr, 0, 0, -1 },
    { 0x0341, "dew_point", 100, nullptr, 0, 0, -1 },
    { 0x0343, "air_enthalpy", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0220, "enable_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_temperature", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_449a53_map{ kFz_TemperatureMeasurement_449a53_rows, sizeof(kFz_TemperatureMeasurement_449a53_rows) / sizeof(kFz_TemperatureMeasurement_449a53_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_449a53 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_449a53_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_297acb_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0x0220, "enable_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "invert_logic_humidity", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_humidity", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_humidity", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_297acb_map{ kFz_RelativeHumidity_297acb_rows, sizeof(kFz_RelativeHumidity_297acb_rows) / sizeof(kFz_RelativeHumidity_297acb_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_297acb = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_297acb_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_58ce87_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0341, "dew_point", 100, nullptr, 0, 0, -1 },
    { 0x0343, "air_enthalpy", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0525, "heater", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0225, "temperature_actions", 1, kLk_HEAT_90a0d4, sizeof(kLk_HEAT_90a0d4) / sizeof(kLk_HEAT_90a0d4[0]), 0, -1 },
    { 0x0221, "high_temperature", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_temperature", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_58ce87_map{ kFz_TemperatureMeasurement_58ce87_rows, sizeof(kFz_TemperatureMeasurement_58ce87_rows) / sizeof(kFz_TemperatureMeasurement_58ce87_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_58ce87 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_58ce87_map);
inline constexpr ZclAttrRow kFz_SoilMoisture_228321_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
    { 0x0340, "vpd", 100, nullptr, 0, 0, -1 },
    { 0x0502, "lower_level", 1, nullptr, 0, 0, -1 },
    { 0x0503, "upper_level", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_228321_map{ kFz_SoilMoisture_228321_rows, sizeof(kFz_SoilMoisture_228321_rows) / sizeof(kFz_SoilMoisture_228321_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_228321 = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_228321_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_2ba839_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0504, "temperature_compensation", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_2ba839_map{ kFz_TemperatureMeasurement_2ba839_rows, sizeof(kFz_TemperatureMeasurement_2ba839_rows) / sizeof(kFz_TemperatureMeasurement_2ba839_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_2ba839 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_2ba839_map);
inline constexpr ZclAttrRow kFz_PowerCfg_8bf74b_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_0dbm_47c976, sizeof(kLk_0dbm_47c976) / sizeof(kLk_0dbm_47c976[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_8bf74b_map{ kFz_PowerCfg_8bf74b_rows, sizeof(kFz_PowerCfg_8bf74b_rows) / sizeof(kFz_PowerCfg_8bf74b_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_8bf74b = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_8bf74b_map);
inline constexpr ZclWriteSpec kTz_temperature_compensation_4e69a1_spec{"temperature_compensation", 0x0504, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_temperature_compensation_4e69a1 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_compensation_4e69a1_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_2f77f2_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_84abdd, sizeof(kLk_4dbm_84abdd) / sizeof(kLk_4dbm_84abdd[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_2f77f2_map{ kFz_PowerCfg_2f77f2_rows, sizeof(kFz_PowerCfg_2f77f2_rows) / sizeof(kFz_PowerCfg_2f77f2_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_2f77f2 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_2f77f2_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_444a61_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0x0520, "resolution", 1, kLk_9_bit_6b2e5d, sizeof(kLk_9_bit_6b2e5d) / sizeof(kLk_9_bit_6b2e5d[0]), 0, -1 },
    { 0x0410, "temperature_offset", 10, nullptr, 0, 0, -1 },
    { 0x0504, "temperature_compensation", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_444a61_map{ kFz_TemperatureMeasurement_444a61_rows, sizeof(kFz_TemperatureMeasurement_444a61_rows) / sizeof(kFz_TemperatureMeasurement_444a61_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_444a61 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_444a61_map);
inline constexpr ZclWriteLookup kLk_4dbm_89abdb[] = { {"-4dbm", 4294967292}, {"0dbm", 0}, {"4dbm", 4} };
inline constexpr const char* kLb_4dbm_da8060[] = { "-4dbm", "0dbm", "4dbm" };
inline constexpr ZclAttrRow kFz_PowerCfg_fdf851_rows[] = {
    { 0x0201, "reading_interval", 1, nullptr, 0, 0, -1 },
    { 0x0216, "smart_sleep", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0236, "tx_radio_power", 1, kLk_4dbm_89abdb, sizeof(kLk_4dbm_89abdb) / sizeof(kLk_4dbm_89abdb[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_fdf851_map{ kFz_PowerCfg_fdf851_rows, sizeof(kFz_PowerCfg_fdf851_rows) / sizeof(kFz_PowerCfg_fdf851_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_fdf851 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_fdf851_map);
inline constexpr ZclWriteSpec kTz_tx_radio_power_bc5a53_spec{ "tx_radio_power", 0x0236, 0x28, 0x0000, kLk_4dbm_89abdb, sizeof(kLk_4dbm_89abdb) / sizeof(kLk_4dbm_89abdb[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_tx_radio_power_bc5a53 = zcl_write_tz("genPowerCfg", 0x0001, &kTz_tx_radio_power_bc5a53_spec);
inline constexpr ZclAttrRow kFz_LevelCtrl_e91db9_rows[] = {
    { 0x0401, "night_onoff_backlight", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0405, "night_on_backlight", 1, nullptr, 0, 0, -1 },
    { 0x0406, "night_off_backlight", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_LevelCtrl_e91db9_map{ kFz_LevelCtrl_e91db9_rows, sizeof(kFz_LevelCtrl_e91db9_rows) / sizeof(kFz_LevelCtrl_e91db9_rows[0]) };
inline constexpr FzConverter kFz_LevelCtrl_e91db9 = zcl_attr_fz("genLevelCtrl", &kFz_LevelCtrl_e91db9_map);
inline constexpr ZclAttrRow kFz_CO2_b2856e_rows[] = {
    { 0x0240, "alarm", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0242, "alarm_volume", 1, nullptr, 0, 0, -1 },
    { 0x0241, "alarm_level", 1, nullptr, 0, 0, -1 },
    { 0x0402, "calibration_mode", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0202, "forced_recalibration", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0206, "factory_reset_co2", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0207, "manual_forced_recalibration", 1, nullptr, 0, 0, -1 },
    { 0x0225, "invert_logic_onoff", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0220, "enable_co2_gas", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0x0221, "high_co2_gas", 1, nullptr, 0, 0, -1 },
    { 0x0222, "low_co2_gas", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_CO2_b2856e_map{ kFz_CO2_b2856e_rows, sizeof(kFz_CO2_b2856e_rows) / sizeof(kFz_CO2_b2856e_rows[0]) };
inline constexpr FzConverter kFz_CO2_b2856e = zcl_attr_fz("msCO2", &kFz_CO2_b2856e_map);
inline constexpr ZclWriteSpec kTz_night_onoff_backlight_ecbb53_spec{"night_onoff_backlight", 0x0401, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_night_onoff_backlight_ecbb53 = zcl_write_tz("genLevelCtrl", 0x0008, &kTz_night_onoff_backlight_ecbb53_spec);
inline constexpr ZclWriteSpec kTz_night_on_backlight_9a386c_spec{ "night_on_backlight", 0x0405, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_on_backlight_9a386c = zcl_write_tz("genLevelCtrl", 0x0008, &kTz_night_on_backlight_9a386c_spec);
inline constexpr ZclWriteSpec kTz_night_off_backlight_8a35ef_spec{ "night_off_backlight", 0x0406, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_night_off_backlight_8a35ef = zcl_write_tz("genLevelCtrl", 0x0008, &kTz_night_off_backlight_8a35ef_spec);
inline constexpr ZclWriteSpec kTz_alarm_volume_464d5f_spec{ "alarm_volume", 0x0242, 0x20, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_alarm_volume_464d5f = zcl_write_tz("msCO2", 0x040D, &kTz_alarm_volume_464d5f_spec);
inline constexpr ZclWriteSpec kTz_alarm_level_39a4d1_spec{ "alarm_level", 0x0241, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_alarm_level_39a4d1 = zcl_write_tz("msCO2", 0x040D, &kTz_alarm_level_39a4d1_spec);
inline constexpr ZclWriteLookup kLk_Auto_723438[] = { {"Auto", 1}, {"Manual", 0} };
inline constexpr const char* kLb_Auto_9c6f41[] = { "Auto", "Manual" };
inline constexpr ZclWriteSpec kTz_calibration_mode_a54ceb_spec{"calibration_mode", 0x0402, 0x10, 0x0000, kLk_Auto_723438, sizeof(kLk_Auto_723438) / sizeof(kLk_Auto_723438[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_calibration_mode_a54ceb = zcl_write_tz("msCO2", 0x040D, &kTz_calibration_mode_a54ceb_spec);
inline constexpr ZclWriteLookup kLk_WB_d129ba[] = { {"WB", 0}, {"BW", 1} };
inline constexpr const char* kLb_WB_9f1aaf[] = { "WB", "BW" };
inline constexpr ZclAttrRow kFz_pm25Measurement_a74d23_rows[] = {
    { 0x0601, "pm1", 1, nullptr, 0, 0, 1 },
    { 0x0000, "pm25", 1, nullptr, 0, 0, 1 },
    { 0x0602, "pm10", 1, nullptr, 0, 0, 1 },
    { 0x0604, "aqi25", 1, nullptr, 0, 0, -1 },
    { 0x0333, "indicator_corection", 1, nullptr, 0, 0, -1 },
    { 0xF004, "invert_color", 1, kLk_WB_d129ba, sizeof(kLk_WB_d129ba) / sizeof(kLk_WB_d129ba[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_pm25Measurement_a74d23_map{ kFz_pm25Measurement_a74d23_rows, sizeof(kFz_pm25Measurement_a74d23_rows) / sizeof(kFz_pm25Measurement_a74d23_rows[0]) };
inline constexpr FzConverter kFz_pm25Measurement_a74d23 = zcl_attr_fz("pm25Measurement", &kFz_pm25Measurement_a74d23_map);
inline constexpr ZclAttrRow kFz_AnalogInput_d1d713_rows[] = {
    { 0x0055, "tvoc", 1, nullptr, 0, 0, -1 },
    { 0x0175, "eco2", 1, nullptr, 0, 0, -1 },
    { 0x0185, "aqi", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_AnalogInput_d1d713_map{ kFz_AnalogInput_d1d713_rows, sizeof(kFz_AnalogInput_d1d713_rows) / sizeof(kFz_AnalogInput_d1d713_rows[0]) };
inline constexpr FzConverter kFz_AnalogInput_d1d713 = zcl_attr_fz("genAnalogInput", &kFz_AnalogInput_d1d713_map);
inline constexpr ZclWriteSpec kTz_indicator_corection_42adb9_spec{ "indicator_corection", 0x0333, 0x28, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_indicator_corection_42adb9 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_indicator_corection_42adb9_spec);
inline constexpr ZclWriteSpec kTz_invert_color_74e069_spec{ "invert_color", 0xF004, 0x10, 0x0000, kLk_WB_d129ba, sizeof(kLk_WB_d129ba) / sizeof(kLk_WB_d129ba[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_invert_color_74e069 = zcl_write_tz("pm25Measurement", 0x042A, &kTz_invert_color_74e069_spec);
inline constexpr ZclAttrRow kFz_PowerCfg_55ef98_rows[] = {
    { 0x0201, "sensor_reading_interval", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PowerCfg_55ef98_map{ kFz_PowerCfg_55ef98_rows, sizeof(kFz_PowerCfg_55ef98_rows) / sizeof(kFz_PowerCfg_55ef98_rows[0]) };
inline constexpr FzConverter kFz_PowerCfg_55ef98 = zcl_attr_fz("genPowerCfg", &kFz_PowerCfg_55ef98_map);
inline constexpr ZclWriteSpec kTz_sensor_reading_interval_d253fc_spec{ "sensor_reading_interval", 0x0201, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_sensor_reading_interval_d253fc = zcl_write_tz("genPowerCfg", 0x0001, &kTz_sensor_reading_interval_d253fc_spec);
inline constexpr ZclAttrRow kFz_SoilMoisture_894cb9_rows[] = {
    { 0x0000, "soil_moisture", 100, nullptr, 0, 0, -1 },
    { 0x0502, "lower_level", 1, nullptr, 0, 0, -1 },
    { 0x0503, "upper_level", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_SoilMoisture_894cb9_map{ kFz_SoilMoisture_894cb9_rows, sizeof(kFz_SoilMoisture_894cb9_rows) / sizeof(kFz_SoilMoisture_894cb9_rows[0]) };
inline constexpr FzConverter kFz_SoilMoisture_894cb9 = zcl_attr_fz("msSoilMoisture", &kFz_SoilMoisture_894cb9_map);

}  // namespace zhc::devices::efekta
