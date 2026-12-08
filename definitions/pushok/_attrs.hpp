// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Converters of the pushok definitions written from z2m v26.139.0 modernExtend extends (W6-T5), shared by
// content: one ZclAttrMap + zcl_attr_fz per (cluster, endpoint, rows), one ZclWriteSpec + zcl_write_tz per
// attribute write. Names carry a content hash, so a definition lists exactly the rows z2m gives it.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::pushok {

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

inline constexpr ZclAttrRow kFz_RelativeHumidity_ba3217_rows[] = {
    { 0x0000, "humidity", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_RelativeHumidity_ba3217_map{ kFz_RelativeHumidity_ba3217_rows, sizeof(kFz_RelativeHumidity_ba3217_rows) / sizeof(kFz_RelativeHumidity_ba3217_rows[0]) };
inline constexpr FzConverter kFz_RelativeHumidity_ba3217 = zcl_attr_fz("msRelativeHumidity", &kFz_RelativeHumidity_ba3217_map);
inline constexpr ZclAttrRow kFz_TemperatureMeasurement_babd5e_rows[] = {
    { 0x0000, "temperature", 100, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_TemperatureMeasurement_babd5e_map{ kFz_TemperatureMeasurement_babd5e_rows, sizeof(kFz_TemperatureMeasurement_babd5e_rows) / sizeof(kFz_TemperatureMeasurement_babd5e_rows[0]) };
inline constexpr FzConverter kFz_TemperatureMeasurement_babd5e = zcl_attr_fz("msTemperatureMeasurement", &kFz_TemperatureMeasurement_babd5e_map);
inline constexpr ZclAttrRow kFz_MultistateValue_8821cc_rows[] = {
    { 0x0055, "max_moisture", 1, nullptr, 0, 0, -1 },
};
inline constexpr ZclAttrMap kFz_MultistateValue_8821cc_map{ kFz_MultistateValue_8821cc_rows, sizeof(kFz_MultistateValue_8821cc_rows) / sizeof(kFz_MultistateValue_8821cc_rows[0]) };
inline constexpr FzConverter kFz_MultistateValue_8821cc = zcl_attr_fz("genMultistateValue", &kFz_MultistateValue_8821cc_map);
inline constexpr ZclWriteSpec kTz_max_moisture_4d089f_spec{ "max_moisture", 0x0055, 0x21, 0x0000, nullptr, 0, 0, 1, 0, 0 };
inline constexpr TzConverter kTz_max_moisture_4d089f = zcl_write_tz("genMultistateValue", 0x0014, &kTz_max_moisture_4d089f_spec);

}  // namespace zhc::devices::pushok
