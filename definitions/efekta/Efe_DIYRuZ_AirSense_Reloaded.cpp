// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA DIYRuZ_AirSense_Reloaded (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #DIYRuZ_AirSense_Reloaded.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &kFz_Formaldehyde_bd1955,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_PressureMeasurement_4a2c7b,
    &kFz_RelativeHumidity_5aa773,
    &kFz_CO2_e374d4,
};
const TzConverter* const kTz[] = {
    &kTz_co2_accurate_measurement_5b9e17,
    &kTz_co2_automatic_calibration_f2454d,
    &kTz_led_indication_509026,
    &kTz_co2_moderate_threshold_997e33,
    &kTz_co2_hazardous_threshold_a4376f,
    &kTz_formaldehyde_moderate_threshold_735390,
    &kTz_formaldehyde_hazardous_threshold_db5c18,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_pressure_offset_abbd69,
    &kTz_formaldehyde_offset_95afb4,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"formaldehyde_concentration", ExposeType::Numeric, Access::State, "ppm", "Formaldehyde (CH2O) concentration", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "The measured atmospheric pressure", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"co2_accurate_measurement", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable accurate CO2 measurement mode", nullptr, 0, ExposeCategory::Config},
    {"co2_automatic_calibration", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable automatic calibration of CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"led_indication", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable LED indication", nullptr, 0, ExposeCategory::Config},
    {"co2_moderate_threshold", ExposeType::Numeric, Access::StateSet, "ppm", "Threshold for moderate CO2 level", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"co2_hazardous_threshold", ExposeType::Numeric, Access::StateSet, "ppm", "Threshold for hazardous CO2 level", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"formaldehyde_moderate_threshold", ExposeType::Numeric, Access::StateSet, "ppb", "Threshold for moderate formaldehyde (CH2O) level", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"formaldehyde_hazardous_threshold", ExposeType::Numeric, Access::StateSet, "ppb", "Threshold for hazardous formaldehyde (CH2O) level", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Temperature calibration offset", nullptr, 0, ExposeCategory::Config, -20, 20, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration offset", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"pressure_offset", ExposeType::Numeric, Access::StateSet, "hPa", "Pressure calibration offset", nullptr, 0, ExposeCategory::Config, -1000, 1000, 1},
    {"formaldehyde_offset", ExposeType::Numeric, Access::StateSet, "adc", "Formaldehyde ADC range calibration offset", nullptr, 0, ExposeCategory::Config, -100, 100, 1},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x042B}, {1, 0x0402}, {1, 0x0403}, {1, 0x0405} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 20, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x042B, 0x0000, 0x39, 20, 600, 0x3A83126Fu /* 0.001 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 20, 1200, 15, 0x0000},
    {1, 0x0403, 0x0000, 0x29, 60, 1800, 1, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 20, 1200, 15, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x11, 0xF1, 0x02, 0x02, 0x03, 0x02, 0x04, 0x02, 0x05, 0x02 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x04, 0x02, 0x05, 0x02 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x10, 0x02 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00, 0x10, 0x02 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00, 0x10, 0x02 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x040D, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x042B, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0403, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3, sizeof(kRead3), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0405, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead4, sizeof(kRead4), 0, 0x0000 },
};
constexpr const char* kModels[] = { "DIYRuZ_AirSense_Reloaded" };

}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_AirSense_Reloaded{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_AirSense_Reloaded", .vendor="Efekta",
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
