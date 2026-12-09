// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TH_POW (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_TH_POW.
#include "definitions/efekta/_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_58ce87,
    &kFz_RelativeHumidity_46abb0,
    &kFz_PowerCfg_1ffd06,
    &kFz_Time_43f095,
};
const TzConverter* const kTz[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_heater_309516,
    &kTz_tx_radio_power_17b888,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enabling_temperature_control_d1dafa,
    &kTz_temperature_actions_3146eb,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enabling_humidity_control_9c408a,
    &kTz_humidity_actions_e65e6d,
    &kTz_high_humidity_2a33cb,
    &kTz_low_humidity_79815c,
};
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"mains_voltage", ExposeType::Numeric, Access::State, "V", "Mains voltage", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 5 seconds", nullptr, 0, ExposeCategory::Config, 3, 300, 0},
    {"heater", ExposeType::Binary, Access::StateSet, nullptr, "Activation of the sensor heating service mode, 15 minutes", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable reporting based on reporting configuration", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"enabling_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Tempearure control", nullptr, 0, ExposeCategory::Config},
    {"temperature_actions", ExposeType::Enum, Access::StateSet, nullptr, "Heat or cool", kLb_HEAT_697270, sizeof(kLb_HEAT_697270) / sizeof(kLb_HEAT_697270[0]), ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enabling_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Humidity control", nullptr, 0, ExposeCategory::Config},
    {"humidity_actions", ExposeType::Enum, Access::StateSet, nullptr, "Wet or dry", kLb_WET_cb4112, sizeof(kLb_WET_cb4112) / sizeof(kLb_WET_cb4112[0]), ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting High Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting Low Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 0, 300, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 300, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 10, 600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_TH_POW_E", "EFEKTA_TH_POW_R" };

}  // namespace

extern const PreparedDefinition kDefEfekta_TH_POW{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_POW", .vendor="Efekta",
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
