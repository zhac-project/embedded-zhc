// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TH_Combo (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_TH_Combo.
// Tier 3: EFEKTA EFEKTA_TH_Combo_lr (z2m v26.139.0, modernExtend only).
// z2m-source: efekta.ts #EFEKTA_TH_Combo_lr.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz_EFEKTA_TH_Combo[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_e08fc0,
    &kFz_RelativeHumidity_ep1_a185f0,
    &kFz_TemperatureMeasurement_c297da,
    &kFz_TemperatureMeasurement_ep2_45c504,
    &kFz_PowerCfg_a065d7,
    &kFz_Time_5304a2,
    &kFz_RelativeHumidity_72088a,
};
const TzConverter* const kTz_EFEKTA_TH_Combo[] = {
    &kTz_resolution_796a43,
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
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
constexpr Expose kExp_EFEKTA_TH_Combo[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"resolution_2", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic for built-in sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes for built-in sensor)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic for external sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes) for external sensor", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions for external sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions for external sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic for built-in sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes for built-in sensor)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_Combo[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_Combo[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_Combo[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_Combo[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_Combo, sizeof(kRead0_EFEKTA_TH_Combo), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_TH_Combo[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_TH_Combo[] = {
    "air_enthalpy", "battery", "battery_low", "comparison_previous_data", "config_report_enable", "dew_point",
    "enable_humidity", "high_humidity", "invert_logic_humidity", "low_humidity", "reading_interval", "smart_sleep",
    "uptime", "voltage", "vpd",
};
constexpr const char* kModels_EFEKTA_TH_Combo[] = { "EFEKTA_TH_Combo" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_Combo{
    .zigbee_models=kModels_EFEKTA_TH_Combo, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_Combo)/sizeof(kModels_EFEKTA_TH_Combo[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_Combo", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_Combo, .exposes_count=sizeof(kExp_EFEKTA_TH_Combo)/sizeof(kExp_EFEKTA_TH_Combo[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_Combo, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_Combo)/sizeof(kFz_EFEKTA_TH_Combo[0]),
    .to_zigbee=kTz_EFEKTA_TH_Combo, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_Combo)/sizeof(kTz_EFEKTA_TH_Combo[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_Combo, .bindings_count=sizeof(kBind_EFEKTA_TH_Combo)/sizeof(kBind_EFEKTA_TH_Combo[0]),
    .reports=kRep_EFEKTA_TH_Combo, .reports_count=sizeof(kRep_EFEKTA_TH_Combo)/sizeof(kRep_EFEKTA_TH_Combo[0]),
    .config_steps=kSteps_EFEKTA_TH_Combo, .config_steps_count=sizeof(kSteps_EFEKTA_TH_Combo)/sizeof(kSteps_EFEKTA_TH_Combo[0]),
    .endpoint_map=kEndpoints_EFEKTA_TH_Combo, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_TH_Combo)/sizeof(kEndpoints_EFEKTA_TH_Combo[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_TH_Combo, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_TH_Combo)/sizeof(kSkip_EFEKTA_TH_Combo[0]),
};

namespace {

const FzConverter* const kFz_EFEKTA_TH_Combo_lr[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_e08fc0,
    &kFz_RelativeHumidity_ep1_a185f0,
    &kFz_TemperatureMeasurement_c297da,
    &kFz_TemperatureMeasurement_ep2_45c504,
    &kFz_PowerCfg_4f497b,
    &kFz_Time_5304a2,
    &kFz_RelativeHumidity_72088a,
};
const TzConverter* const kTz_EFEKTA_TH_Combo_lr[] = {
    &kTz_resolution_796a43,
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_smart_sleep_785e0c,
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
constexpr Expose kExp_EFEKTA_TH_Combo_lr[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"resolution_2", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Transmit radio power level (4 dBm or 19 dBm)", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic for built-in sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes for built-in sensor)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic for external sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes) for external sensor", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions for external sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions for external sensor", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic for built-in sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes for built-in sensor)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions for built-in sensor", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_Combo_lr[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_Combo_lr[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_Combo_lr[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_Combo_lr[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_Combo_lr, sizeof(kRead0_EFEKTA_TH_Combo_lr), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_TH_Combo_lr[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_TH_Combo_lr[] = {
    "air_enthalpy", "battery", "battery_low", "comparison_previous_data", "config_report_enable", "dew_point",
    "enable_humidity", "high_humidity", "invert_logic_humidity", "low_humidity", "reading_interval", "smart_sleep",
    "tx_radio_power", "uptime", "voltage", "vpd",
};
constexpr const char* kModels_EFEKTA_TH_Combo_lr[] = { "EFEKTA_TH_Combo_lr" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_Combo_lr{
    .zigbee_models=kModels_EFEKTA_TH_Combo_lr, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_Combo_lr)/sizeof(kModels_EFEKTA_TH_Combo_lr[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_Combo_lr", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_Combo_lr, .exposes_count=sizeof(kExp_EFEKTA_TH_Combo_lr)/sizeof(kExp_EFEKTA_TH_Combo_lr[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_Combo_lr, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_Combo_lr)/sizeof(kFz_EFEKTA_TH_Combo_lr[0]),
    .to_zigbee=kTz_EFEKTA_TH_Combo_lr, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_Combo_lr)/sizeof(kTz_EFEKTA_TH_Combo_lr[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_Combo_lr, .bindings_count=sizeof(kBind_EFEKTA_TH_Combo_lr)/sizeof(kBind_EFEKTA_TH_Combo_lr[0]),
    .reports=kRep_EFEKTA_TH_Combo_lr, .reports_count=sizeof(kRep_EFEKTA_TH_Combo_lr)/sizeof(kRep_EFEKTA_TH_Combo_lr[0]),
    .config_steps=kSteps_EFEKTA_TH_Combo_lr, .config_steps_count=sizeof(kSteps_EFEKTA_TH_Combo_lr)/sizeof(kSteps_EFEKTA_TH_Combo_lr[0]),
    .endpoint_map=kEndpoints_EFEKTA_TH_Combo_lr, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_TH_Combo_lr)/sizeof(kEndpoints_EFEKTA_TH_Combo_lr[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_TH_Combo_lr, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_TH_Combo_lr)/sizeof(kSkip_EFEKTA_TH_Combo_lr[0]),
};

}  // namespace zhc::devices::efekta
