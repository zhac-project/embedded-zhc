// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_DigiBaro (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_DigiBaro.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_PressureMeasurement_4a2c7b,
    &kFz_TemperatureMeasurement_081a9b,
    &kFz_RelativeHumidity_e527ca,
    &kFz_PowerCfg_669dad,
};
const TzConverter* const kTz[] = {
    &kTz_basic_data_033be6,
    &kTz_invert_color_fabdf3,
    &kTz_pressure_offset_b70b2d,
    &kTz_temperature_offset_cc66d3,
    &kTz_humidity_offset_ed0739,
};
constexpr Expose kExp[] = {
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "Pressure in kPa", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"basic_data", ExposeType::Enum, Access::StateSet, nullptr, "Set data output on the display", kLb_Barometer_98e414, sizeof(kLb_Barometer_98e414) / sizeof(kLb_Barometer_98e414[0]), ExposeCategory::Config},
    {"invert_color", ExposeType::Enum, Access::StateSet, nullptr, "Set color mode", kLb_BW_8af5e6, sizeof(kLb_BW_8af5e6) / sizeof(kLb_BW_8af5e6[0]), ExposeCategory::Config},
    {"pressure_offset", ExposeType::Numeric, Access::StateSet, "hPa", "Adjust pressure", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_DigiBaro" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_DigiBaro{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_DigiBaro", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::efekta
