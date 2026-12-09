// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Converters of the slacky_diy definitions written from z2m v26.139.0 modernExtend extends (W6-T5), shared by
// content: one ZclAttrMap + zcl_attr_fz per (cluster, endpoint, rows), one ZclWriteSpec + zcl_write_tz per
// attribute write. Names carry a content hash, so a definition lists exactly the rows z2m gives it.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::slacky_diy {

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

inline constexpr OddScaleRow kFzOdd_formaldehyde_dbc7c7_row{ 0x0000, "formaldehyde", 1e-06, 2 };
inline constexpr FzConverter kFzOdd_formaldehyde_dbc7c7 = odd_scale_fz("msFormaldehyde", &kFzOdd_formaldehyde_dbc7c7_row, WILDCARD_ENDPOINT);
inline constexpr OddScaleRow kFzOdd_voc_787fc4_row{ 0x0055, "voc", 1e-06, 3 };
inline constexpr FzConverter kFzOdd_voc_787fc4 = odd_scale_fz("genAnalogInput", &kFzOdd_voc_787fc4_row, WILDCARD_ENDPOINT);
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
inline constexpr ZclWriteLookup kLk_heat_704504[] = { {"heat", 0}, {"cool", 1} };
inline constexpr const char* kLb_heat_3189c3[] = { "heat", "cool" };
inline constexpr ZclWriteLookup kLk_wet_2523e4[] = { {"wet", 0}, {"dry", 1} };
inline constexpr const char* kLb_wet_29c174[] = { "wet", "dry" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_62be07_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
    { 0xF001, "temperature_offset", 100, nullptr, 0, 0, -1 },
    { 0xF000, "read_interval", 1, nullptr, 0, 0, -1 },
    { 0xF009, "enabling_repeat_command", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF002, "enabling_temperature_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF003, "low_temperature", 100, nullptr, 0, 0, -1 },
    { 0xF004, "high_temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_62be07_map{ kFz_TemperatureMeasurement_62be07_rows, sizeof(kFz_TemperatureMeasurement_62be07_rows) / sizeof(kFz_TemperatureMeasurement_62be07_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_62be07 = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_62be07_map);
inline constexpr ZclAttrRow kFz_RelativeHumidity_e69174_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
    { 0xF005, "humidity_offset", 100, nullptr, 0, 0, -1 },
    { 0xF006, "enabling_humidity_control", 1, nullptr, 0, kZclAttrFlagBool, -1 },
    { 0xF007, "low_humidity", 100, nullptr, 0, 0, -1 },
    { 0xF008, "high_humidity", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_e69174_map{ kFz_RelativeHumidity_e69174_rows, sizeof(kFz_RelativeHumidity_e69174_rows) / sizeof(kFz_RelativeHumidity_e69174_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_e69174 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_e69174_map);
inline constexpr ZclAttrRow kFz_OnOffSwitchCfg_ep1_d49fac_rows[] = {
    { 0x0010, "temperature_actions", 1, kLk_heat_704504, sizeof(kLk_heat_704504) / sizeof(kLk_heat_704504[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_OnOffSwitchCfg_ep1_d49fac_map{ kFz_OnOffSwitchCfg_ep1_d49fac_rows, sizeof(kFz_OnOffSwitchCfg_ep1_d49fac_rows) / sizeof(kFz_OnOffSwitchCfg_ep1_d49fac_rows[0]) };
inline constexpr FzConverter kFz_OnOffSwitchCfg_ep1_d49fac = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kFz_OnOffSwitchCfg_ep1_d49fac_map), 1);
inline constexpr ZclAttrRow kFz_OnOffSwitchCfg_ep2_dcf524_rows[] = {
    { 0x0010, "humidity_actions", 1, kLk_wet_2523e4, sizeof(kLk_wet_2523e4) / sizeof(kLk_wet_2523e4[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_OnOffSwitchCfg_ep2_dcf524_map{ kFz_OnOffSwitchCfg_ep2_dcf524_rows, sizeof(kFz_OnOffSwitchCfg_ep2_dcf524_rows) / sizeof(kFz_OnOffSwitchCfg_ep2_dcf524_rows[0]) };
inline constexpr FzConverter kFz_OnOffSwitchCfg_ep2_dcf524 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kFz_OnOffSwitchCfg_ep2_dcf524_map), 2);
inline constexpr ZclWriteSpec kTz_temperature_offset_a218dd_spec{ "temperature_offset", 0xF001, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_temperature_offset_a218dd = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_temperature_offset_a218dd_spec);
inline constexpr ZclWriteSpec kTz_humidity_offset_e4d406_spec{ "humidity_offset", 0xF005, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_humidity_offset_e4d406 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_humidity_offset_e4d406_spec);
inline constexpr ZclWriteSpec kTz_read_interval_47f1c2_spec{ "read_interval", 0xF000, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_read_interval_47f1c2 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_read_interval_47f1c2_spec);
inline constexpr ZclWriteLookup kLk_ON_5c4247[] = { {"ON", 1}, {"OFF", 0} };
inline constexpr const char* kLb_ON_d86daf[] = { "ON", "OFF" };
inline constexpr ZclWriteSpec kTz_enabling_repeat_command_8eba95_spec{"enabling_repeat_command", 0xF009, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enabling_repeat_command_8eba95 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_enabling_repeat_command_8eba95_spec);
inline constexpr ZclWriteSpec kTz_enabling_temperature_control_a4dea9_spec{"enabling_temperature_control", 0xF002, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enabling_temperature_control_a4dea9 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_enabling_temperature_control_a4dea9_spec);
inline constexpr ZclWriteSpec kTz_low_temperature_6e92f6_spec{ "low_temperature", 0xF003, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_low_temperature_6e92f6 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_low_temperature_6e92f6_spec);
inline constexpr ZclWriteSpec kTz_high_temperature_8268f0_spec{ "high_temperature", 0xF004, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_high_temperature_8268f0 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTz_high_temperature_8268f0_spec);
inline constexpr ZclWriteSpec kTz_temperature_actions_783176_spec{ "temperature_actions", 0x0010, 0x30, 0x0000, kLk_heat_704504, sizeof(kLk_heat_704504) / sizeof(kLk_heat_704504[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_temperature_actions_783176 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kTz_temperature_actions_783176_spec);
inline constexpr ZclWriteSpec kTz_enabling_humidity_control_eddb12_spec{"enabling_humidity_control", 0xF006, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_enabling_humidity_control_eddb12 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_enabling_humidity_control_eddb12_spec);
inline constexpr ZclWriteSpec kTz_low_humidity_89b765_spec{ "low_humidity", 0xF007, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_low_humidity_89b765 = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_low_humidity_89b765_spec);
inline constexpr ZclWriteSpec kTz_high_humidity_e5a3bd_spec{ "high_humidity", 0xF008, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767 };
inline constexpr TzConverter kTz_high_humidity_e5a3bd = zcl_write_tz("msRelativeHumidity", 0x0405, &kTz_high_humidity_e5a3bd_spec);
inline constexpr ZclWriteSpec kTz_humidity_actions_af6d57_spec{ "humidity_actions", 0x0010, 0x30, 0x0000, kLk_wet_2523e4, sizeof(kLk_wet_2523e4) / sizeof(kLk_wet_2523e4[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_humidity_actions_af6d57 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kTz_humidity_actions_af6d57_spec);

}  // namespace zhc::devices::slacky_diy
