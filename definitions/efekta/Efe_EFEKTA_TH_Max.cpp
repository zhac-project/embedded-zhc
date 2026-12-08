// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TH_Max (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_TH_Max.
// Tier 3: EFEKTA EFEKTA_TH_Max_LR (z2m v26.139.0, modernExtend only).
// z2m-source: efekta.ts #EFEKTA_TH_Max_LR.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz_EFEKTA_TH_Max[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_449a53,
    &kFz_RelativeHumidity_297acb,
    &kFz_PowerCfg_0fda8f,
    &kFz_Time_c25241,
};
const TzConverter* const kTz_EFEKTA_TH_Max[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
    &kTz_tx_radio_power_d05621,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enable_humidity_b0f764,
    &kTz_invert_logic_humidity_a423d3,
    &kTz_high_humidity_719cc7,
    &kTz_low_humidity_1e9f13,
};
constexpr Expose kExp_EFEKTA_TH_Max[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"absolute_humidity", ExposeType::Numeric, Access::State, "%", "Absolute humidity calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_0dbm_9a460e, sizeof(kLb_0dbm_9a460e) / sizeof(kLb_0dbm_9a460e[0]), ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_Max[] = { {1, 0x0402}, {1, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_Max[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_Max[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_Max[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_Max, sizeof(kRead0_EFEKTA_TH_Max), 0, 0x0000 },
};
constexpr const char* kModels_EFEKTA_TH_Max[] = { "EFEKTA_TH_Max" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_Max{
    .zigbee_models=kModels_EFEKTA_TH_Max, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_Max)/sizeof(kModels_EFEKTA_TH_Max[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_Max", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_Max, .exposes_count=sizeof(kExp_EFEKTA_TH_Max)/sizeof(kExp_EFEKTA_TH_Max[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_Max, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_Max)/sizeof(kFz_EFEKTA_TH_Max[0]),
    .to_zigbee=kTz_EFEKTA_TH_Max, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_Max)/sizeof(kTz_EFEKTA_TH_Max[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_Max, .bindings_count=sizeof(kBind_EFEKTA_TH_Max)/sizeof(kBind_EFEKTA_TH_Max[0]),
    .reports=kRep_EFEKTA_TH_Max, .reports_count=sizeof(kRep_EFEKTA_TH_Max)/sizeof(kRep_EFEKTA_TH_Max[0]),
    .config_steps=kSteps_EFEKTA_TH_Max, .config_steps_count=sizeof(kSteps_EFEKTA_TH_Max)/sizeof(kSteps_EFEKTA_TH_Max[0]),
};

namespace {

const FzConverter* const kFz_EFEKTA_TH_Max_LR[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_449a53,
    &kFz_RelativeHumidity_297acb,
    &kFz_PowerCfg_0af98b,
    &kFz_Time_c25241,
};
const TzConverter* const kTz_EFEKTA_TH_Max_LR[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
    &kTz_tx_radio_power_17b888,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enable_humidity_b0f764,
    &kTz_invert_logic_humidity_a423d3,
    &kTz_high_humidity_719cc7,
    &kTz_low_humidity_1e9f13,
};
constexpr Expose kExp_EFEKTA_TH_Max_LR[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"absolute_humidity", ExposeType::Numeric, Access::State, "%", "Absolute humidity calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_Max_LR[] = { {1, 0x0402}, {1, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_Max_LR[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_Max_LR[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_Max_LR[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_Max_LR, sizeof(kRead0_EFEKTA_TH_Max_LR), 0, 0x0000 },
};
constexpr const char* kModels_EFEKTA_TH_Max_LR[] = { "EFEKTA_TH_Max_LR" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_Max_LR{
    .zigbee_models=kModels_EFEKTA_TH_Max_LR, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_Max_LR)/sizeof(kModels_EFEKTA_TH_Max_LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_Max_LR", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_Max_LR, .exposes_count=sizeof(kExp_EFEKTA_TH_Max_LR)/sizeof(kExp_EFEKTA_TH_Max_LR[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_Max_LR, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_Max_LR)/sizeof(kFz_EFEKTA_TH_Max_LR[0]),
    .to_zigbee=kTz_EFEKTA_TH_Max_LR, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_Max_LR)/sizeof(kTz_EFEKTA_TH_Max_LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_Max_LR, .bindings_count=sizeof(kBind_EFEKTA_TH_Max_LR)/sizeof(kBind_EFEKTA_TH_Max_LR[0]),
    .reports=kRep_EFEKTA_TH_Max_LR, .reports_count=sizeof(kRep_EFEKTA_TH_Max_LR)/sizeof(kRep_EFEKTA_TH_Max_LR[0]),
    .config_steps=kSteps_EFEKTA_TH_Max_LR, .config_steps_count=sizeof(kSteps_EFEKTA_TH_Max_LR)/sizeof(kSteps_EFEKTA_TH_Max_LR[0]),
};

}  // namespace zhc::devices::efekta
