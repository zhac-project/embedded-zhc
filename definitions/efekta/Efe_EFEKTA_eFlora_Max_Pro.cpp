// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_eFlora_Max_Pro (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_eFlora_Max_Pro.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIlluminance,
    &kFz_SoilMoisture_9c072a,
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_RelativeHumidity_ba3217,
    &kFz_IlluminanceMeasurement_bf5ade,
    &kFz_PowerCfg_e146ee,
};
const TzConverter* const kTz[] = {
    &kTz_lux_factor_9bb460,
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_invert_b165e5,
    &kTz_fastmode_677b21,
    &kTz_lower_level_8b6693,
    &kTz_upper_level_f940f1,
    &kTz_temperature_compensation_bb0d10,
};
constexpr Expose kExp[] = {
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"lux_factor", ExposeType::Numeric, Access::StateSet, nullptr, "Lux factor", nullptr, 0, ExposeCategory::Config, 1, 50, 1},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "min", "Setting the time in minutes, by default 6 minutes", nullptr, 0, ExposeCategory::Config, 1, 360, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"invert", ExposeType::Enum, Access::StateSet, nullptr, "Invert display color", kLb_BW_8af5e6, sizeof(kLb_BW_8af5e6) / sizeof(kLb_BW_8af5e6[0]), ExposeCategory::Config},
    {"fastmode", ExposeType::Enum, Access::StateSet, nullptr, "Display refresh mode", kLb_Fast_9e3c6c, sizeof(kLb_Fast_9e3c6c) / sizeof(kLb_Fast_9e3c6c[0]), ExposeCategory::Config},
    {"lower_level", ExposeType::Numeric, Access::StateSet, "%", "Lower level of soil moisture 0% is:", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"upper_level", ExposeType::Numeric, Access::StateSet, "%", "Upper level of soil moisture 100% is:", nullptr, 0, ExposeCategory::Config, 1, 100, 0},
    {"temperature_compensation", ExposeType::Binary, Access::StateSet, nullptr, "Temperature compensation", nullptr, 0, ExposeCategory::Config},
};
constexpr BindingSpec kBind[] = { {1, 0x0408}, {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0408, 0x0000, 0x21, 600, 7200, 100, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 120, 3600, 25, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 300, 3600, 50, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 120, 3600, 25, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_eFlora_Max_Pro" };

}  // namespace

extern const PreparedDefinition kDefEfekta_eFlora_Max_Pro{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_eFlora_Max_Pro", .vendor="Efekta",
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
