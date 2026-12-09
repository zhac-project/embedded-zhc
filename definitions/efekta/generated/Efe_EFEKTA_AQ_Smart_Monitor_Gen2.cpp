// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_AQ_Smart_Monitor_Gen2 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_AQ_Smart_Monitor_Gen2.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzIlluminance,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_RelativeHumidity_5aa773,
    &kFz_AnalogInput_21174c,
    &kFz_Time_d9d494,
    &kFz_IlluminanceMeasurement_e65e80,
    &kFz_CO2_672cda,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &kTz_lux_factor_9bb460,
    &kTz_night_onoff_backlight_f05ee6,
    &kTz_night_on_backlight_5e8b42,
    &kTz_night_off_backlight_48c92d,
    &kTz_reading_interval_033072,
    &kTz_set_altitude_b10886,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_automatic_calibrations_8a066e,
    &kTz_forced_recalibration_753fbb,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_invert_logic_onoff_e7c86a,
    &kTz_enable_co2_gas_a4e2d6,
    &kTz_high_co2_gas_229df5,
    &kTz_low_co2_gas_485b86,
    &kTz_enable_voc_f3ef0d,
    &kTz_high_voc_61ea16,
    &kTz_low_voc_a1ecec,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"voc_index", ExposeType::Numeric, Access::State, "VOC Index points", "VOC index", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"lux_factor", ExposeType::Numeric, Access::StateSet, nullptr, "Lux factor", nullptr, 0, ExposeCategory::Config, 0, 500, 1, 1},   // 0..50 step 0.1
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Complete shutdown of the backlight at night mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "seconds", "Setting the sensor reading interval.", nullptr, 0, ExposeCategory::Config, 15, 300, 0},
    {"set_altitude", ExposeType::Numeric, Access::StateSet, "meters", "Setting the altitude above sea level (for high accuracy of the CO2 sensor)", nullptr, 0, ExposeCategory::Config, 0, 3000, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -10, 10, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"automatic_calibrations", ExposeType::Binary, Access::StateSet, nullptr, "Automatic calibration of the CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"invert_logic_onoff", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic onoff", nullptr, 0, ExposeCategory::Config},
    {"enable_co2_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"enable_voc", ExposeType::Binary, Access::StateSet, nullptr, "Enable VOC Control", nullptr, 0, ExposeCategory::Config},
    {"high_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting High VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
    {"low_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting Low VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x0402}, {1, 0x0405}, {1, 0x000C}, {1, 0x0400}, {1, 0x0006}, {1, 0x0008} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0008, 0x0000, 0x20, 10, 600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0A, 0x40, 0x0B, 0x40, 0x0C, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0300, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0008, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
};
constexpr const char* kModels[] = { "EFEKTA_AQ_Smart_Monitor_Gen2" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_AQ_Smart_Monitor_Gen2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_AQ_Smart_Monitor_Gen2", .vendor="Efekta",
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
