// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_PST_V1_LR (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_PST_V1_LR.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzOdd_psi_ee6f67,
    &kFz_PressureMeasurement_faff9a,
    &kFz_TemperatureMeasurement_1726f2,
    &kFz_Time_bb5612,
    &kFz_PowerCfg_4f497b,
};
const TzConverter* const kTz[] = {
    &kTz_pressure_offset_abbd69,
    &kTz_raw_temperature_calibration_9cad52,
    &kTz_range_fd45ad,
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_smart_sleep_785e0c,
    &kTz_config_report_enable_f7f2a4,
    &kTz_comparison_previous_data_d692fe,
};
constexpr Expose kExp[] = {
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "Measured pressure value in kPa", nullptr, 0, ExposeCategory::State},
    {"bar", ExposeType::Numeric, Access::State, "bar", "Measured pressure value in bar", nullptr, 0, ExposeCategory::State},
    {"psi", ExposeType::Numeric, Access::State, "psi", "Measured pressure value in psi", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"pressure_offset", ExposeType::Numeric, Access::StateSet, "hPa", "Adjust first pressure sensor", nullptr, 0, ExposeCategory::Config, -100, 100, 0},
    {"raw_temperature_calibration", ExposeType::Numeric, Access::StateSet, "raw unit", "Adjust first temperature sensor", nullptr, 0, ExposeCategory::Config, -8192, 8192, 0},
    {"raw_temperature", ExposeType::Numeric, Access::State, "raw unit", "Sensor raw temperature", nullptr, 0, ExposeCategory::State},
    {"raw_temperature_recalibrated", ExposeType::Numeric, Access::State, "raw unit", "Recalibrated sensor raw temperature", nullptr, 0, ExposeCategory::State},
    {"range", ExposeType::Enum, Access::StateSet, nullptr, "Measuring range of the sensor", kLb_0_10_Bar_b10008, sizeof(kLb_0_10_Bar_b10008) / sizeof(kLb_0_10_Bar_b10008[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 15 seconds", nullptr, 0, ExposeCategory::Config, 10, 300, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 7 seconds", nullptr, 0, ExposeCategory::Config},
    {"config_report_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable reporting based on reporting configuration", nullptr, 0, ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"overheating", ExposeType::Enum, Access::State, nullptr, "Sensor overheating detection", kLb_FALSE_f12338, sizeof(kLb_FALSE_f12338) / sizeof(kLb_FALSE_f12338[0]), ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0403}, {1, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0403, 0x0000, 0x29, 30, 1800, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x80, 0x02 };
constexpr std::uint8_t kRead1[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0403, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_PST_V1_LR" };

}  // namespace

extern const PreparedDefinition kDefEfekta_PST_V1_LR{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_PST_V1_LR", .vendor="Efekta",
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
