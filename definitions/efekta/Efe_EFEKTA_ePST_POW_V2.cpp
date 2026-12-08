// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_ePST_POW_V2 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_ePST_POW_V2.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzOdd_psi_ee6f67,
    &kFz_PressureMeasurement_20bb23,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_PowerCfg_2b68b8,
};
const TzConverter* const kTz[] = {
    &kTz_pressure_offset_abbd69,
    &kTz_temperature_offset_cbddd7,
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_ef425b,
    &kTz_sensor_type_fad9be,
    &kTz_comparison_previous_data_d692fe,
    &kTz_invert_b165e5,
    &kTz_fastmode_677b21,
};
constexpr Expose kExp[] = {
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "Pressure in kPa", nullptr, 0, ExposeCategory::State},
    {"bar", ExposeType::Numeric, Access::State, "bar", "Pressure in bar", nullptr, 0, ExposeCategory::State},
    {"psi", ExposeType::Numeric, Access::State, "psi", "Pressure in psi", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"pressure_offset", ExposeType::Numeric, Access::StateSet, "hPa", "Adjust pressure sensor", nullptr, 0, ExposeCategory::Config, -1000, 1000, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature sensor", nullptr, 0, ExposeCategory::Config, -25, 25, 0},
    {"mains_voltage", ExposeType::Numeric, Access::State, "V", "Mains voltage", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 20 seconds", nullptr, 0, ExposeCategory::Config, 10, 300, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4_446b6c, sizeof(kLb_4_446b6c) / sizeof(kLb_4_446b6c[0]), ExposeCategory::Config},
    {"sensor_type", ExposeType::Enum, Access::StateSet, nullptr, "Set sensor type", kLb_0_1bar_87d64c, sizeof(kLb_0_1bar_87d64c) / sizeof(kLb_0_1bar_87d64c[0]), ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"invert", ExposeType::Enum, Access::StateSet, nullptr, "Invert display color", kLb_BW_8af5e6, sizeof(kLb_BW_8af5e6) / sizeof(kLb_BW_8af5e6[0]), ExposeCategory::Config},
    {"fastmode", ExposeType::Enum, Access::StateSet, nullptr, "Display refresh mode", kLb_Fast_9e3c6c, sizeof(kLb_Fast_9e3c6c) / sizeof(kLb_Fast_9e3c6c[0]), ExposeCategory::Config},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_ePST_POW_V2_E_LR", "EFEKTA_ePST_POW_V2_R_LR", "EFEKTA_ePST_POW_V2_E" };

}  // namespace

extern const PreparedDefinition kDefEfekta_ePST_POW_V2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_ePST_POW_V2", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::efekta
