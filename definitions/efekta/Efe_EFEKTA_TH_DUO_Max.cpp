// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TH_DUO_Max (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_TH_DUO_Max.
// Tier 3: EFEKTA EFEKTA_TH_DUO_Max_LR (z2m v26.139.0, modernExtend only).
// z2m-source: efekta.ts #EFEKTA_TH_DUO_Max_LR.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz_EFEKTA_TH_DUO_Max[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_34a2dc,
    &kFz_RelativeHumidity_ep1_36d761,
    &kFz_TemperatureMeasurement_ep2_34652e,
    &kFz_RelativeHumidity_ep2_8833f0,
    &kFz_PowerCfg_a065d7,
    &kFz_Time_c25241,
    &kFz_TemperatureMeasurement_d8b6a8,
    &kFz_RelativeHumidity_ab6903,
};
const TzConverter* const kTz_EFEKTA_TH_DUO_Max[] = {
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_switching_temperature_sensor_2c802f,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enable_humidity_b0f764,
    &kTz_switching_humidity_sensor_8ca760,
    &kTz_invert_logic_humidity_a423d3,
    &kTz_high_humidity_719cc7,
    &kTz_low_humidity_1e9f13,
};
constexpr Expose kExp_EFEKTA_TH_DUO_Max[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point_1", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy_1", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd_1", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_offset_1", ExposeType::Numeric, Access::StateSet, "°C", "Offset calibration for the built-in temperature sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset_1", ExposeType::Numeric, Access::StateSet, "%", "Offset calibration for the built-in humidity sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_2", ExposeType::Numeric, Access::State, "%", "Humidity measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point_2", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from external sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy_2", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from external sensor", nullptr, 0, ExposeCategory::State},
    {"vpd_2", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from external sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_offset_2", ExposeType::Numeric, Access::StateSet, "°C", "Offset calibration for the external temperature sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset_2", ExposeType::Numeric, Access::StateSet, "%", "Offset calibration for the external humidity sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"switching_temperature_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Switch between internal and external temperature sensor for control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"switching_humidity_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Switch between internal and external humidity sensor for control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_DUO_Max[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {2, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_DUO_Max[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_DUO_Max[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_DUO_Max[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_DUO_Max, sizeof(kRead0_EFEKTA_TH_DUO_Max), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_TH_DUO_Max[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_TH_DUO_Max[] = {
    "battery", "battery_low", "comparison_previous_data", "config_report_enable", "enable_humidity", "enable_temperature",
    "high_humidity", "high_temperature", "invert_logic_humidity", "invert_logic_temperature", "low_humidity", "low_temperature",
    "reading_interval", "smart_sleep", "switching_humidity_sensor", "switching_temperature_sensor", "uptime", "voltage",
};
constexpr const char* kModels_EFEKTA_TH_DUO_Max[] = { "EFEKTA_TH_DUO_Max" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_DUO_Max{
    .zigbee_models=kModels_EFEKTA_TH_DUO_Max, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_DUO_Max)/sizeof(kModels_EFEKTA_TH_DUO_Max[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_DUO_Max", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_DUO_Max, .exposes_count=sizeof(kExp_EFEKTA_TH_DUO_Max)/sizeof(kExp_EFEKTA_TH_DUO_Max[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_DUO_Max, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_DUO_Max)/sizeof(kFz_EFEKTA_TH_DUO_Max[0]),
    .to_zigbee=kTz_EFEKTA_TH_DUO_Max, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_DUO_Max)/sizeof(kTz_EFEKTA_TH_DUO_Max[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_DUO_Max, .bindings_count=sizeof(kBind_EFEKTA_TH_DUO_Max)/sizeof(kBind_EFEKTA_TH_DUO_Max[0]),
    .reports=kRep_EFEKTA_TH_DUO_Max, .reports_count=sizeof(kRep_EFEKTA_TH_DUO_Max)/sizeof(kRep_EFEKTA_TH_DUO_Max[0]),
    .config_steps=kSteps_EFEKTA_TH_DUO_Max, .config_steps_count=sizeof(kSteps_EFEKTA_TH_DUO_Max)/sizeof(kSteps_EFEKTA_TH_DUO_Max[0]),
    .endpoint_map=kEndpoints_EFEKTA_TH_DUO_Max, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_TH_DUO_Max)/sizeof(kEndpoints_EFEKTA_TH_DUO_Max[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_TH_DUO_Max, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_TH_DUO_Max)/sizeof(kSkip_EFEKTA_TH_DUO_Max[0]),
};

namespace {

const FzConverter* const kFz_EFEKTA_TH_DUO_Max_LR[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_34a2dc,
    &kFz_RelativeHumidity_ep1_36d761,
    &kFz_TemperatureMeasurement_ep2_34652e,
    &kFz_RelativeHumidity_ep2_8833f0,
    &kFz_PowerCfg_4f497b,
    &kFz_Time_c25241,
    &kFz_TemperatureMeasurement_d8b6a8,
    &kFz_RelativeHumidity_ab6903,
};
const TzConverter* const kTz_EFEKTA_TH_DUO_Max_LR[] = {
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_smart_sleep_785e0c,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_switching_temperature_sensor_2c802f,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enable_humidity_b0f764,
    &kTz_switching_humidity_sensor_8ca760,
    &kTz_invert_logic_humidity_a423d3,
    &kTz_high_humidity_719cc7,
    &kTz_low_humidity_1e9f13,
};
constexpr Expose kExp_EFEKTA_TH_DUO_Max_LR[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Humidity measured by the built-in sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point_1", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy_1", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd_1", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_offset_1", ExposeType::Numeric, Access::StateSet, "°C", "Offset calibration for the built-in temperature sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset_1", ExposeType::Numeric, Access::StateSet, "%", "Offset calibration for the built-in humidity sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Temperature measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_2", ExposeType::Numeric, Access::State, "%", "Humidity measured by the external sensor", nullptr, 0, ExposeCategory::State},
    {"dew_point_2", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from external sensor data", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy_2", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from external sensor", nullptr, 0, ExposeCategory::State},
    {"vpd_2", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from external sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_offset_2", ExposeType::Numeric, Access::StateSet, "°C", "Offset calibration for the external temperature sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset_2", ExposeType::Numeric, Access::StateSet, "%", "Offset calibration for the external humidity sensor", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Sensor reading interval in seconds (default: 30s)", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Transmit radio power level (4 dBm or 19 dBm)", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep mode (wake up every 7 seconds)", nullptr, 0, ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Device uptime in hours", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable reporting according to the configured intervals", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable comparison with previous sensor readings before reporting", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Enable temperature monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"switching_temperature_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Switch between internal and external temperature sensor for control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for temperature control (e.g., for heating/cooling modes)", nullptr, 0, ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Low temperature threshold for control actions", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Enable humidity monitoring and control logic", nullptr, 0, ExposeCategory::Config},
    {"switching_humidity_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Switch between internal and external humidity sensor for control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_humidity", ExposeType::Binary, Access::StateSet, nullptr, "Invert the logic for humidity control (e.g., for humidifier/dehumidifier modes)", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "High humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Low humidity threshold for control actions", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind_EFEKTA_TH_DUO_Max_LR[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {2, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_TH_DUO_Max_LR[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_TH_DUO_Max_LR[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_TH_DUO_Max_LR[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_TH_DUO_Max_LR, sizeof(kRead0_EFEKTA_TH_DUO_Max_LR), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_TH_DUO_Max_LR[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_TH_DUO_Max_LR[] = {
    "battery", "battery_low", "comparison_previous_data", "config_report_enable", "enable_humidity", "enable_temperature",
    "high_humidity", "high_temperature", "invert_logic_humidity", "invert_logic_temperature", "low_humidity", "low_temperature",
    "reading_interval", "smart_sleep", "switching_humidity_sensor", "switching_temperature_sensor", "tx_radio_power", "uptime",
    "voltage",
};
constexpr const char* kModels_EFEKTA_TH_DUO_Max_LR[] = { "EFEKTA_TH_DUO_Max_LR" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_DUO_Max_LR{
    .zigbee_models=kModels_EFEKTA_TH_DUO_Max_LR, .zigbee_models_count=sizeof(kModels_EFEKTA_TH_DUO_Max_LR)/sizeof(kModels_EFEKTA_TH_DUO_Max_LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_DUO_Max_LR", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_TH_DUO_Max_LR, .exposes_count=sizeof(kExp_EFEKTA_TH_DUO_Max_LR)/sizeof(kExp_EFEKTA_TH_DUO_Max_LR[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_TH_DUO_Max_LR, .from_zigbee_count=sizeof(kFz_EFEKTA_TH_DUO_Max_LR)/sizeof(kFz_EFEKTA_TH_DUO_Max_LR[0]),
    .to_zigbee=kTz_EFEKTA_TH_DUO_Max_LR, .to_zigbee_count=sizeof(kTz_EFEKTA_TH_DUO_Max_LR)/sizeof(kTz_EFEKTA_TH_DUO_Max_LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_TH_DUO_Max_LR, .bindings_count=sizeof(kBind_EFEKTA_TH_DUO_Max_LR)/sizeof(kBind_EFEKTA_TH_DUO_Max_LR[0]),
    .reports=kRep_EFEKTA_TH_DUO_Max_LR, .reports_count=sizeof(kRep_EFEKTA_TH_DUO_Max_LR)/sizeof(kRep_EFEKTA_TH_DUO_Max_LR[0]),
    .config_steps=kSteps_EFEKTA_TH_DUO_Max_LR, .config_steps_count=sizeof(kSteps_EFEKTA_TH_DUO_Max_LR)/sizeof(kSteps_EFEKTA_TH_DUO_Max_LR[0]),
    .endpoint_map=kEndpoints_EFEKTA_TH_DUO_Max_LR, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_TH_DUO_Max_LR)/sizeof(kEndpoints_EFEKTA_TH_DUO_Max_LR[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_TH_DUO_Max_LR, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_TH_DUO_Max_LR)/sizeof(kSkip_EFEKTA_TH_DUO_Max_LR[0]),
};

}  // namespace zhc::devices::efekta
