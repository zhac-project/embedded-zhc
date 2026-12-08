// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_T2_v3 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_T2_v3.
// Tier 3: EFEKTA EFEKTA_T2_v3_LR (z2m v26.139.0, modernExtend only).
// z2m-source: efekta.ts #EFEKTA_T2_v3_LR.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz_EFEKTA_T2_v3[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_a2e0d4,
    &kFz_TemperatureMeasurement_ep2_45c504,
    &kFz_Time_5f25ee,
    &kFz_PowerCfg_0fda8f,
};
const TzConverter* const kTz_EFEKTA_T2_v3[] = {
    &kTz_resolution_796a43,
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
    &kTz_tx_radio_power_d05621,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
};
constexpr Expose kExp_EFEKTA_T2_v3[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"resolution_1", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"resolution_2", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 15 seconds", nullptr, 0, ExposeCategory::Config, 3, 300, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 7 seconds", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_0dbm_9a460e, sizeof(kLb_0dbm_9a460e) / sizeof(kLb_0dbm_9a460e[0]), ExposeCategory::Config},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable reporting based on reporting configuration", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Invert Logic Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Enable Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Invert Logic Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
};
constexpr BindingSpec kBind_EFEKTA_T2_v3[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_T2_v3[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 10, 600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_T2_v3[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_T2_v3[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_T2_v3, sizeof(kRead0_EFEKTA_T2_v3), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_T2_v3[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_T2_v3[] = {
    "battery", "battery_low", "comparison_previous_data", "config_report_enable", "lifetime", "reading_interval",
    "smart_sleep", "tx_radio_power", "voltage",
};
constexpr const char* kModels_EFEKTA_T2_v3[] = { "EFEKTA_T2_v3" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_T2_v3{
    .zigbee_models=kModels_EFEKTA_T2_v3, .zigbee_models_count=sizeof(kModels_EFEKTA_T2_v3)/sizeof(kModels_EFEKTA_T2_v3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_T2_v3", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_T2_v3, .exposes_count=sizeof(kExp_EFEKTA_T2_v3)/sizeof(kExp_EFEKTA_T2_v3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_T2_v3, .from_zigbee_count=sizeof(kFz_EFEKTA_T2_v3)/sizeof(kFz_EFEKTA_T2_v3[0]),
    .to_zigbee=kTz_EFEKTA_T2_v3, .to_zigbee_count=sizeof(kTz_EFEKTA_T2_v3)/sizeof(kTz_EFEKTA_T2_v3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_T2_v3, .bindings_count=sizeof(kBind_EFEKTA_T2_v3)/sizeof(kBind_EFEKTA_T2_v3[0]),
    .reports=kRep_EFEKTA_T2_v3, .reports_count=sizeof(kRep_EFEKTA_T2_v3)/sizeof(kRep_EFEKTA_T2_v3[0]),
    .config_steps=kSteps_EFEKTA_T2_v3, .config_steps_count=sizeof(kSteps_EFEKTA_T2_v3)/sizeof(kSteps_EFEKTA_T2_v3[0]),
    .endpoint_map=kEndpoints_EFEKTA_T2_v3, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_T2_v3)/sizeof(kEndpoints_EFEKTA_T2_v3[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_T2_v3, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_T2_v3)/sizeof(kSkip_EFEKTA_T2_v3[0]),
};

namespace {

const FzConverter* const kFz_EFEKTA_T2_v3_LR[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_a2e0d4,
    &kFz_TemperatureMeasurement_ep2_45c504,
    &kFz_Time_5f25ee,
    &kFz_PowerCfg_0af98b,
};
const TzConverter* const kTz_EFEKTA_T2_v3_LR[] = {
    &kTz_resolution_796a43,
    &kTz_reading_interval_0cafb1,
    &kTz_smart_sleep_785e0c,
    &kTz_tx_radio_power_17b888,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enable_temperature_199cb2,
    &kTz_invert_logic_temperature_fdd30f,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
};
constexpr Expose kExp_EFEKTA_T2_v3_LR[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"resolution_1", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"resolution_2", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 15 seconds", nullptr, 0, ExposeCategory::Config, 3, 300, 0},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 7 seconds", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable reporting based on reporting configuration", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_1", ExposeType::Binary, Access::StateSet, nullptr, "Invert Logic Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_1", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enable_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Enable Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_temperature_2", ExposeType::Binary, Access::StateSet, nullptr, "Invert Logic Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"high_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature_2", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
};
constexpr BindingSpec kBind_EFEKTA_T2_v3_LR[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep_EFEKTA_T2_v3_LR[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 10, 600, 1, 0x0000},
};
constexpr std::uint8_t kRead0_EFEKTA_T2_v3_LR[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps_EFEKTA_T2_v3_LR[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_EFEKTA_T2_v3_LR, sizeof(kRead0_EFEKTA_T2_v3_LR), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints_EFEKTA_T2_v3_LR[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_EFEKTA_T2_v3_LR[] = {
    "battery", "battery_low", "comparison_previous_data", "config_report_enable", "lifetime", "reading_interval",
    "smart_sleep", "tx_radio_power", "voltage",
};
constexpr const char* kModels_EFEKTA_T2_v3_LR[] = { "EFEKTA_T2_v3_LR" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_T2_v3_LR{
    .zigbee_models=kModels_EFEKTA_T2_v3_LR, .zigbee_models_count=sizeof(kModels_EFEKTA_T2_v3_LR)/sizeof(kModels_EFEKTA_T2_v3_LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_T2_v3_LR", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp_EFEKTA_T2_v3_LR, .exposes_count=sizeof(kExp_EFEKTA_T2_v3_LR)/sizeof(kExp_EFEKTA_T2_v3_LR[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EFEKTA_T2_v3_LR, .from_zigbee_count=sizeof(kFz_EFEKTA_T2_v3_LR)/sizeof(kFz_EFEKTA_T2_v3_LR[0]),
    .to_zigbee=kTz_EFEKTA_T2_v3_LR, .to_zigbee_count=sizeof(kTz_EFEKTA_T2_v3_LR)/sizeof(kTz_EFEKTA_T2_v3_LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EFEKTA_T2_v3_LR, .bindings_count=sizeof(kBind_EFEKTA_T2_v3_LR)/sizeof(kBind_EFEKTA_T2_v3_LR[0]),
    .reports=kRep_EFEKTA_T2_v3_LR, .reports_count=sizeof(kRep_EFEKTA_T2_v3_LR)/sizeof(kRep_EFEKTA_T2_v3_LR[0]),
    .config_steps=kSteps_EFEKTA_T2_v3_LR, .config_steps_count=sizeof(kSteps_EFEKTA_T2_v3_LR)/sizeof(kSteps_EFEKTA_T2_v3_LR[0]),
    .endpoint_map=kEndpoints_EFEKTA_T2_v3_LR, .endpoint_map_count=sizeof(kEndpoints_EFEKTA_T2_v3_LR)/sizeof(kEndpoints_EFEKTA_T2_v3_LR[0]),
    .endpoint_skip_keys=kSkip_EFEKTA_T2_v3_LR, .endpoint_skip_keys_count=sizeof(kSkip_EFEKTA_T2_v3_LR)/sizeof(kSkip_EFEKTA_T2_v3_LR[0]),
};

}  // namespace zhc::devices::efekta
