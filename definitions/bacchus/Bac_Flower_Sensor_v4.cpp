// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA Flower_Sensor_v4 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: bacchus/_attrs.hpp.
// z2m-source: bacchus.ts #Flower_Sensor_v4.
#include "definitions/bacchus/_attrs.hpp"

namespace zhc::devices::bacchus {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIlluminance,
    &kFz_SoilMoisture_3b18f8,
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_PowerCfg_e270b9,
};
const TzConverter* const kTz[] = {
    &kTz_report_delay_7312f5,
    &kTz_threshold_97a3ee,
    &kTz_tx_radio_power_2082f6,
    &kTz_smart_sleep_99964c,
    &kTz_thermal_compensation_60384f,
};
constexpr Expose kExp[] = {
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"report_delay", ExposeType::Numeric, Access::StateSet, "min", "Reporting interval", nullptr, 0, ExposeCategory::Config, 1, 600, 0},
    {"threshold", ExposeType::Numeric, Access::StateSet, "%", "Reporting interval", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_10dbm_6231de, sizeof(kLb_10dbm_6231de) / sizeof(kLb_10dbm_6231de[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 6 seconds", nullptr, 0, ExposeCategory::Config},
    {"thermal_compensation", ExposeType::Binary, Access::StateSet, nullptr, "Thermal compensation", nullptr, 0, ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0408}, {1, 0x0402}, {1, 0x0400}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0408, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x02, 0x02, 0x03, 0x02, 0x06, 0x02 };
constexpr std::uint8_t kRead1[] = { 0x04, 0x02, 0x05, 0x02, 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0408, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
};
constexpr const char* kModels[] = { "Flower_Sensor_v4" };

}  // namespace

extern const PreparedDefinition kDef_Flower_Sensor_v4{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Flower_Sensor_v4", .vendor="Bacchus",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::bacchus
