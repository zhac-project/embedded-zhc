// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA Open_PM_Monitor (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #Open_PM_Monitor.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &kFz_pm25Measurement_a74d23,
    &kFz_AnalogInput_d1d713,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &kTz_indicator_corection_42adb9,
    &kTz_invert_color_74e069,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"pm1", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM1.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm25", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM2.5 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm10", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM10.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"aqi25", ExposeType::Numeric, Access::State, "PM2.5 Index", "PM 2.5 INDEX", nullptr, 0, ExposeCategory::State},
    {"tvoc", ExposeType::Numeric, Access::State, "ppb", "TVOC", nullptr, 0, ExposeCategory::State},
    {"eco2", ExposeType::Numeric, Access::State, "ppm", "eCO2", nullptr, 0, ExposeCategory::State},
    {"aqi", ExposeType::Numeric, Access::State, "index", "aqi", nullptr, 0, ExposeCategory::State},
    {"indicator_corection", ExposeType::Numeric, Access::StateSet, nullptr, "Indicator corection", nullptr, 0, ExposeCategory::Config, -15, 15, 0},
    {"invert_color", ExposeType::Enum, Access::StateSet, nullptr, "Set color mode", kLb_WB_9f1aaf, sizeof(kLb_WB_9f1aaf) / sizeof(kLb_WB_9f1aaf[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0008}, {1, 0x042A}, {1, 0x000C} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0008, 0x0000, 0x20, 10, 600, 1, 0x0000},
    {1, 0x042A, 0x0601, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0000, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0602, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0604, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
    {1, 0x000C, 0x0175, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
    {1, 0x000C, 0x0185, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0A, 0x40, 0x0B, 0x40, 0x0C, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0300, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0008, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
};
constexpr const char* kModels[] = { "Open_PM_Monitor" };

}  // namespace

extern const PreparedDefinition kDef_Open_PM_Monitor{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Open_PM_Monitor", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::efekta
