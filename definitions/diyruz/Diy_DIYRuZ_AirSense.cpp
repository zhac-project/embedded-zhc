// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Diyruz DIYRuZ_AirSense — Air quality sensor.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// enable_abc: z2m decodes it from read responses only; reports decode too.
// humidity_offset: z2m decodes it from read responses only; reports decode too.
// led_feedback: z2m decodes it from read responses only; reports decode too.
// pressure_offset: z2m decodes it from read responses only; reports decode too.
// temperature_offset: z2m decodes it from read responses only; reports decode too.
// threshold1: z2m decodes it from read responses only; reports decode too.
// threshold2: z2m decodes it from read responses only; reports decode too.
// z2m-source: diyruz.ts #DIYRuZ_AirSense.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::diyruz {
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

constexpr ZclWriteLookup kLk_0[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclAttrRow kRows0[] = { {0x0203, "led_feedback", 1, nullptr, 0, kZclAttrFlagBool}, {0x0202, "enable_abc", 1, nullptr, 0, kZclAttrFlagBool}, {0x0204, "threshold1"}, {0x0205, "threshold2"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("msCO2", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0210, "temperature_offset"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("msTemperatureMeasurement", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0210, "humidity_offset"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("msRelativeHumidity", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0210, "pressure_offset"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("msPressureMeasurement", &kMap3);
constexpr ZclWriteSpec kSpec0{"led_feedback", 0x0203, 0x10, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteGetKey};
constexpr TzConverter kTzA0 = zcl_write_tz("msCO2", 0x040D, &kSpec0);
constexpr ZclWriteSpec kSpec1{"enable_abc", 0x0202, 0x10, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteGetKey};
constexpr TzConverter kTzA1 = zcl_write_tz("msCO2", 0x040D, &kSpec1);
constexpr ZclWriteSpec kSpec2{"threshold1", 0x0204, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA2 = ::zhc::generic::type_range_write_tz("msCO2", 0x040D, &kSpec2);
constexpr ZclWriteSpec kSpec3{"threshold2", 0x0205, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA3 = ::zhc::generic::type_range_write_tz("msCO2", 0x040D, &kSpec3);
constexpr ZclWriteSpec kSpec4{"temperature_offset", 0x0210, 0x29, 0x0000, nullptr, 0};
constexpr TzConverter kTzA4 = ::zhc::generic::type_range_write_tz("msTemperatureMeasurement", 0x0402, &kSpec4);
constexpr ZclWriteSpec kSpec5{"humidity_offset", 0x0210, 0x29, 0x0000, nullptr, 0};
constexpr TzConverter kTzA5 = ::zhc::generic::type_range_write_tz("msRelativeHumidity", 0x0405, &kSpec5);
constexpr ZclWriteSpec kSpec6{"pressure_offset", 0x0210, 0x2B, 0x0000, nullptr, 0};
constexpr TzConverter kTzA6 = ::zhc::generic::type_range_write_tz("msPressureMeasurement", 0x0403, &kSpec6);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPressure,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "The measured CO2 (carbon dioxide) value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "hPa", "The measured atmospheric pressure", nullptr, 0, ExposeCategory::State},
    {"led_feedback", ExposeType::Binary, Access::StateSet, nullptr, "Enable LEDs feedback", nullptr, 0, ExposeCategory::State},
    {"enable_abc", ExposeType::Binary, Access::StateSet, nullptr, "Enable ABC (Automatic Baseline Correction)", nullptr, 0, ExposeCategory::State},
    {"threshold1", ExposeType::Numeric, Access::StateSet, "ppm", "Warning (LED2) CO2 level", nullptr, 0, ExposeCategory::State, 0, 50000, 0},
    {"threshold2", ExposeType::Numeric, Access::StateSet, "ppm", "Critical (LED3) CO2 level", nullptr, 0, ExposeCategory::State, 0, 50000, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::State, -20, 20, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::State, -50, 50, 0},
    {"pressure_offset", ExposeType::Numeric, Access::StateSet, "hPa", "Adjust pressure", nullptr, 0, ExposeCategory::State, -1000, 1000, 0},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_1469cf47b3f7;
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0403, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x040D, 0x0000, 0x39, 0, 3600, 0x00000000u, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x14, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0403, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
};
constexpr const char* kModels[] = { "DIYRuZ_AirSense" };

}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_AirSense{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_AirSense", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::diyruz
