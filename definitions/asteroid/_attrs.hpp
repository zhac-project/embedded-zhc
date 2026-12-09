// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Converters of the asteroid definitions written from z2m v26.139.0 modernExtend extends (W6-T5), shared by
// content: one ZclAttrMap + zcl_attr_fz per (cluster, endpoint, rows), one ZclWriteSpec + zcl_write_tz per
// attribute write. Names carry a content hash, so a definition lists exactly the rows z2m gives it.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::asteroid {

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

inline constexpr ZclWriteLookup kLk_RESET_33baf4[] = { {"RESET", 1} };
inline constexpr const char* kLb_RESET_f599b5[] = { "RESET" };
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_babd5e_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_babd5e_map{ kFz_TemperatureMeasurement_babd5e_rows, sizeof(kFz_TemperatureMeasurement_babd5e_rows) / sizeof(kFz_TemperatureMeasurement_babd5e_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_babd5e = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_babd5e_map);
inline constexpr ZclAttrRow kFz_BinaryInput_6b804f_rows[] = {
    { 0x0055, "sensor_status", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_BinaryInput_6b804f_map{ kFz_BinaryInput_6b804f_rows, sizeof(kFz_BinaryInput_6b804f_rows) / sizeof(kFz_BinaryInput_6b804f_rows[0]) };
inline constexpr FzConverter kFz_BinaryInput_6b804f = zcl_attr_fz("genBinaryInput", &kFz_BinaryInput_6b804f_map);
inline constexpr ZclAttrRow kFz_AnalogOutput_77620e_rows[] = {
    { 0x0055, "temperature_offset", 1, nullptr, 0, 0, 1 },
};
inline constexpr ZclAttrMap kFz_AnalogOutput_77620e_map{ kFz_AnalogOutput_77620e_rows, sizeof(kFz_AnalogOutput_77620e_rows) / sizeof(kFz_AnalogOutput_77620e_rows[0]) };
inline constexpr FzConverter kFz_AnalogOutput_77620e = zcl_attr_fz("genAnalogOutput", &kFz_AnalogOutput_77620e_map);
inline constexpr ZclAttrRow kFz_BinaryOutput_6fbb4e_rows[] = {
    { 0x0055, "reset_pairing", 1, kLk_RESET_33baf4, sizeof(kLk_RESET_33baf4) / sizeof(kLk_RESET_33baf4[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_BinaryOutput_6fbb4e_map{ kFz_BinaryOutput_6fbb4e_rows, sizeof(kFz_BinaryOutput_6fbb4e_rows) / sizeof(kFz_BinaryOutput_6fbb4e_rows[0]) };
inline constexpr FzConverter kFz_BinaryOutput_6fbb4e = zcl_attr_fz("genBinaryOutput", &kFz_BinaryOutput_6fbb4e_map);
inline constexpr PrecisionWrite kTz_temperature_offset_c62d0c_spec{ { "temperature_offset", 0x0055, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 }, 1 };
inline constexpr TzConverter kTz_temperature_offset_c62d0c = precision_write_tz("genAnalogOutput", 0x000D, &kTz_temperature_offset_c62d0c_spec);
inline constexpr ZclWriteSpec kTz_reset_pairing_7da7bc_spec{ "reset_pairing", 0x0055, 0x10, 0x0000, kLk_RESET_33baf4, sizeof(kLk_RESET_33baf4) / sizeof(kLk_RESET_33baf4[0]), 0, 1, 0, 0 };
inline constexpr TzConverter kTz_reset_pairing_7da7bc = zcl_write_tz("genBinaryOutput", 0x0010, &kTz_reset_pairing_7da7bc_spec);
inline constexpr ZclAttrRow kFz_PressureMeasurement_8da277_rows[] = {
    { 0x0000, "pressure", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_PressureMeasurement_8da277_map{ kFz_PressureMeasurement_8da277_rows, sizeof(kFz_PressureMeasurement_8da277_rows) / sizeof(kFz_PressureMeasurement_8da277_rows[0]) };
inline constexpr FzConverter kFz_PressureMeasurement_8da277 = zcl_attr_fz("msPressureMeasurement", &kFz_PressureMeasurement_8da277_map);
inline constexpr ZclAttrRow kFz_AnalogOutput_ep1_7bd04f_rows[] = {
    { 0x0055, "temperature_offset", 1, nullptr, 0, 0, 1 },
};
inline constexpr ZclAttrMap kFz_AnalogOutput_ep1_7bd04f_map{ kFz_AnalogOutput_ep1_7bd04f_rows, sizeof(kFz_AnalogOutput_ep1_7bd04f_rows) / sizeof(kFz_AnalogOutput_ep1_7bd04f_rows[0]) };
inline constexpr FzConverter kFz_AnalogOutput_ep1_7bd04f = on_endpoint(zcl_attr_fz("genAnalogOutput", &kFz_AnalogOutput_ep1_7bd04f_map), 1);
inline constexpr ZclAttrRow kFz_AnalogOutput_ep2_50719f_rows[] = {
    { 0x0055, "pressure_offset", 1, nullptr, 0, 0, 2 },
};
inline constexpr ZclAttrMap kFz_AnalogOutput_ep2_50719f_map{ kFz_AnalogOutput_ep2_50719f_rows, sizeof(kFz_AnalogOutput_ep2_50719f_rows) / sizeof(kFz_AnalogOutput_ep2_50719f_rows[0]) };
inline constexpr FzConverter kFz_AnalogOutput_ep2_50719f = on_endpoint(zcl_attr_fz("genAnalogOutput", &kFz_AnalogOutput_ep2_50719f_map), 2);
inline constexpr ZclAttrRow kFz_BinaryOutput_ep1_36a110_rows[] = {
    { 0x0055, "display", 1, nullptr, 0, kZclAttrFlagBool, -1 },
};
inline constexpr ZclAttrMap kFz_BinaryOutput_ep1_36a110_map{ kFz_BinaryOutput_ep1_36a110_rows, sizeof(kFz_BinaryOutput_ep1_36a110_rows) / sizeof(kFz_BinaryOutput_ep1_36a110_rows[0]) };
inline constexpr FzConverter kFz_BinaryOutput_ep1_36a110 = on_endpoint(zcl_attr_fz("genBinaryOutput", &kFz_BinaryOutput_ep1_36a110_map), 1);
inline constexpr ZclAttrRow kFz_BinaryOutput_ep2_04fc55_rows[] = {
    { 0x0055, "reset_pairing", 1, kLk_RESET_33baf4, sizeof(kLk_RESET_33baf4) / sizeof(kLk_RESET_33baf4[0]), 0, -1 },
};
inline constexpr ZclAttrMap kFz_BinaryOutput_ep2_04fc55_map{ kFz_BinaryOutput_ep2_04fc55_rows, sizeof(kFz_BinaryOutput_ep2_04fc55_rows) / sizeof(kFz_BinaryOutput_ep2_04fc55_rows[0]) };
inline constexpr FzConverter kFz_BinaryOutput_ep2_04fc55 = on_endpoint(zcl_attr_fz("genBinaryOutput", &kFz_BinaryOutput_ep2_04fc55_map), 2);
inline constexpr PrecisionWrite kTz_pressure_offset_2ed5cd_spec{ { "pressure_offset", 0x0055, 0x39, 0x0000, nullptr, 0, 0, 1, 0, 0 }, 2 };
inline constexpr TzConverter kTz_pressure_offset_2ed5cd = precision_write_tz("genAnalogOutput", 0x000D, &kTz_pressure_offset_2ed5cd_spec);
inline constexpr ZclWriteLookup kLk_ON_5c4247[] = { {"ON", 1}, {"OFF", 0} };
inline constexpr const char* kLb_ON_d86daf[] = { "ON", "OFF" };
inline constexpr ZclWriteSpec kTz_display_e2977a_spec{"display", 0x0055, 0x10, 0x0000, kLk_ON_5c4247, sizeof(kLk_ON_5c4247) / sizeof(kLk_ON_5c4247[0]), ::zhc::generic::kZclWriteBinary};
inline constexpr TzConverter kTz_display_e2977a = zcl_write_tz("genBinaryOutput", 0x0010, &kTz_display_e2977a_spec);

}  // namespace zhc::devices::asteroid
