// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_T8_POW (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// z2m-source: efekta.ts #EFEKTA_T8_POW.
#include "definitions/efekta/_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_ep1_f751e9,
    &kFz_TemperatureMeasurement_ep2_8598b5,
    &kFz_TemperatureMeasurement_ep3_0fe505,
    &kFz_TemperatureMeasurement_ep4_9270ee,
    &kFz_TemperatureMeasurement_ep5_43f65b,
    &kFz_TemperatureMeasurement_ep6_41020d,
    &kFz_TemperatureMeasurement_ep7_943f00,
    &kFz_TemperatureMeasurement_ep8_0f48f8,
    &kFz_TemperatureMeasurement_b5ec68,
    &kFz_Time_bb5612,
    &kFz_PowerCfg_50fa35,
};
const TzConverter* const kTz[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_tx_radio_power_17b888,
    &kTz_resolution_796a43,
    &kTz_smart_sleep_785e0c,
};
constexpr Expose kExp[] = {
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Measured value of the 1 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Measured value of the 2 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_3", ExposeType::Numeric, Access::State, "°C", "Measured value of the 3 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_4", ExposeType::Numeric, Access::State, "°C", "Measured value of the 4 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_5", ExposeType::Numeric, Access::State, "°C", "Measured value of the 5 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_6", ExposeType::Numeric, Access::State, "°C", "Measured value of the 6 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_7", ExposeType::Numeric, Access::State, "°C", "Measured value of the 7 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_8", ExposeType::Numeric, Access::State, "°C", "Measured value of the 8 temperature sensor", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"number_of_sensors", ExposeType::Numeric, Access::State, nullptr, "Number of ds18b20 sensors per data bus", nullptr, 0, ExposeCategory::State},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"mains_voltage", ExposeType::Numeric, Access::State, "V", "Mains voltage", nullptr, 0, ExposeCategory::State},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 15 seconds", nullptr, 0, ExposeCategory::Config, 3, 360, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"resolution", ExposeType::Enum, Access::StateSet, nullptr, "Set Bit resolution DS18B20", kLb_9_bit_45c79f, sizeof(kLb_9_bit_45c79f) / sizeof(kLb_9_bit_45c79f[0]), ExposeCategory::Config},
    {"smart_sleep", ExposeType::Binary, Access::StateSet, nullptr, "Enable Smart Sleep, short wakeup every 2-7 seconds", nullptr, 0, ExposeCategory::Config},
};
constexpr BindingSpec kBind[] = { {1, 0x0402}, {2, 0x0402}, {3, 0x0402}, {4, 0x0402}, {5, 0x0402}, {6, 0x0402}, {7, 0x0402}, {8, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {3, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {4, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {5, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {6, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {7, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {8, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00, 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_aaa37d0c3174;
constexpr const char* kSkip[] = {
    "battery", "battery_low", "mains_voltage", "number_of_sensors", "reading_interval", "resolution",
    "smart_sleep", "tx_radio_power", "uptime", "voltage",
};
constexpr const char* kModels[] = { "EFEKTA_T8_POW" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_T8_POW{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_T8_POW", .vendor="Efekta",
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
