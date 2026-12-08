// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TH_DUO_LR (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// z2m-source: efekta.ts #EFEKTA_TH_DUO_LR.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_f751e9,
    &kFz_TemperatureMeasurement_ep2_8598b5,
    &kFz_RelativeHumidity_ep1_a185f0,
    &kFz_RelativeHumidity_ep2_8fa587,
    &kFz_PowerCfg_4f497b,
    &kFz_Time_c25241,
    &kFz_TemperatureMeasurement_a07944,
    &kFz_RelativeHumidity_65cac9,
};
const TzConverter* const kTz[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_smart_sleep_785e0c,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
    &kTz_enabling_temperature_control_d1dafa,
    &kTz_switching_temperature_sensor_2c802f,
    &kTz_temperature_actions_3146eb,
    &kTz_high_temperature_03f07d,
    &kTz_low_temperature_ae7e21,
    &kTz_enabling_humidity_control_9c408a,
    &kTz_switching_humidity_sensor_8ca760,
    &kTz_humidity_actions_e65e6d,
    &kTz_high_humidity_2a33cb,
    &kTz_low_humidity_79815c,
};
constexpr Expose kExp[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Measured value of the built-in temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Measured value of the external temperature sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Measured value of the built-in humidity sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_2", ExposeType::Numeric, Access::State, "%", "Measured value of the external humidity sensor", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 30 seconds", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 7 seconds", nullptr, 0, ExposeCategory::Config},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable reporting based on reporting configuration", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"enabling_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Tempearure control", nullptr, 0, ExposeCategory::Config},
    {"switching_temperature_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Enable internal or external sensor control", nullptr, 0, ExposeCategory::Config},
    {"temperature_actions", ExposeType::Enum, Access::StateSet, nullptr, "Heat or cool", kLb_HEAT_697270, sizeof(kLb_HEAT_697270) / sizeof(kLb_HEAT_697270[0]), ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -40, 90, 0},
    {"enabling_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Humidity control", nullptr, 0, ExposeCategory::Config},
    {"switching_humidity_sensor", ExposeType::Binary, Access::StateSet, nullptr, "Enable internal or external sensor control", nullptr, 0, ExposeCategory::Config},
    {"humidity_actions", ExposeType::Enum, Access::StateSet, nullptr, "Wet or dry", kLb_WET_cb4112, sizeof(kLb_WET_cb4112) / sizeof(kLb_WET_cb4112[0]), ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting High Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting Low Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 99, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {2, 0x0405}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip[] = {
    "battery", "battery_low", "comparison_previous_data", "config_report_enable", "enabling_humidity_control", "enabling_temperature_control",
    "high_humidity", "high_temperature", "humidity_actions", "low_humidity", "low_temperature", "reading_interval",
    "smart_sleep", "switching_humidity_sensor", "switching_temperature_sensor", "temperature_actions", "tx_radio_power", "uptime",
    "voltage",
};
constexpr const char* kModels[] = { "EFEKTA_TH_DUO_LR" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TH_DUO_LR{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TH_DUO_LR", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::efekta
