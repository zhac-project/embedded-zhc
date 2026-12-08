// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA SLACKY_DIY_CO2_SENSOR_R02 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: slacky_diy/_attrs.hpp.
// z2m-source: slacky_diy.ts #SLACKY_DIY_CO2_SENSOR_R02.
#include "definitions/slacky_diy/_attrs.hpp"

namespace zhc::devices::slacky_diy {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &kFzOdd_formaldehyde_dbc7c7,
    &kFzOdd_voc_787fc4,
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_RelativeHumidity_ba3217,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"formaldehyde", ExposeType::Numeric, Access::State, "ppm", "Measured Formaldehyde value", nullptr, 0, ExposeCategory::State},
    {"voc", ExposeType::Numeric, Access::State, "ppm", "Measured VOC value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x042B}, {1, 0x000C}, {1, 0x0402}, {1, 0x0405} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 300, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x042B, 0x0000, 0x39, 10, 300, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 10, 300, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x040D, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x042B, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x000C, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3, sizeof(kRead3), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0405, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead4, sizeof(kRead4), 0, 0x0000 },
};
constexpr const char* kModels[] = { "Tuya_CO2Sensor_r02" };

}  // namespace

extern const PreparedDefinition kDef_SLACKY_DIY_CO2_SENSOR_R02{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLACKY_DIY_CO2_SENSOR_R02", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::slacky_diy
