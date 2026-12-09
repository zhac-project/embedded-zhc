// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: CustomDevicesDiy LYWSD03MMC — Xiaomi temperature & humidity sensor with custom firmware.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: custom_devices_diy.ts #LYWSD03MMC.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"celsius", 0}, {"fahrenheit", 1} };
constexpr ZclWriteLookup kLk_2[] = { {"SHOW", 1}, {"HIDE", 0} };
constexpr ZclWriteLookup kLk_3[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclAttrRow kRows0[] = { {0x0000, "temperature_display_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0010, "show_smiley", 1, nullptr, 0, kZclAttrFlagBool}, {0x0011, "enable_display", 1, nullptr, 0, kZclAttrFlagBool}, {0x0102, "comfort_temperature_min", 100}, {0x0103, "comfort_temperature_max", 100}, {0x0104, "comfort_humidity_min", 100}, {0x0105, "comfort_humidity_max", 100} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("hvacUserInterfaceCfg", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0010, "temperature_calibration", 100} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("msTemperatureMeasurement", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0010, "humidity_calibration", 100} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("msRelativeHumidity", &kMap2);
constexpr ZclWriteSpec kSpec0{"temperature_display_mode", 0x0000, 0x30, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec0);
constexpr ZclWriteSpec kSpec1{"show_smiley", 0x0010, 0x10, 0x0000, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA1 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec1);
constexpr ZclWriteSpec kSpec2{"enable_display", 0x0011, 0x10, 0x0000, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA2 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec2);
constexpr ZclWriteSpec kSpec3{"temperature_calibration", 0x0010, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA3 = zcl_write_tz("msTemperatureMeasurement", 0x0402, &kSpec3);
constexpr ZclWriteSpec kSpec4{"humidity_calibration", 0x0010, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA4 = zcl_write_tz("msRelativeHumidity", 0x0405, &kSpec4);
constexpr ZclWriteSpec kSpec5{"comfort_temperature_min", 0x0102, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA5 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec5);
constexpr ZclWriteSpec kSpec6{"comfort_temperature_max", 0x0103, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA6 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec6);
constexpr ZclWriteSpec kSpec7{"comfort_humidity_min", 0x0104, 0x21, 0x0000, nullptr, 0, 0, 100, 0, 65535};
constexpr TzConverter kTzA7 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec7);
constexpr ZclWriteSpec kSpec8{"comfort_humidity_max", 0x0105, 0x21, 0x0000, nullptr, 0, 0, 100, 0, 65535};
constexpr TzConverter kTzA8 = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec8);
constexpr const char* kV_temperature_display_mode[] = { "celsius", "fahrenheit" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &kFzA0,
    &kFzA1,
    &kFzA2,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, "The units of the temperature displayed on the device screen.", kV_temperature_display_mode, sizeof(kV_temperature_display_mode) / sizeof(kV_temperature_display_mode[0]), ExposeCategory::State},
    {"show_smiley", ExposeType::Binary, Access::StateSet, nullptr, "Whether to show a smiley on the device screen.", nullptr, 0, ExposeCategory::State},
    {"enable_display", ExposeType::Binary, Access::StateSet, nullptr, "Whether to turn display on/off.", nullptr, 0, ExposeCategory::State},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "The temperature calibration offset is set in 0.01° steps.", nullptr, 0, ExposeCategory::State, -100, 100, 0},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "The humidity calibration offset is set in 0.01 % steps.", nullptr, 0, ExposeCategory::State, -100, 100, 0},
    {"comfort_temperature_min", ExposeType::Numeric, Access::StateSet, "°C", "Comfort parameters/Temperature minimum, in 0.01°C steps.", nullptr, 0, ExposeCategory::State, -100, 100, 0},
    {"comfort_temperature_max", ExposeType::Numeric, Access::StateSet, "°C", "Comfort parameters/Temperature maximum, in 0.01°C steps.", nullptr, 0, ExposeCategory::State, -100, 100, 0},
    {"comfort_humidity_min", ExposeType::Numeric, Access::StateSet, "%", "Comfort parameters/Humidity minimum, in 0.01% steps.", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"comfort_humidity_max", ExposeType::Numeric, Access::StateSet, "%", "Comfort parameters/Humidity maximum, in 0.01% steps.", nullptr, 0, ExposeCategory::State, 0, 100, 0},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 10, 300, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 10, 300, 50, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x10, 0x00, 0x11, 0x00, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01 };
constexpr std::uint8_t kRead2[] = { 0x10, 0x00, 0x00, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x10, 0x00, 0x00, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00, 0x10, 0x00, 0x11, 0x00, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
};
constexpr const char* kModels[] = { "LYWSD03MMC" };

}  // namespace

extern const PreparedDefinition kDef_LYWSD03MMC{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LYWSD03MMC", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::custom_devices_diy
