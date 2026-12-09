// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_iAQ3 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// z2m-source: efekta.ts #EFEKTA_iAQ3.
#include "definitions/efekta/_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzIlluminance,
    &kFz_TemperatureMeasurement_ep1_f751e9,
    &kFz_TemperatureMeasurement_ep2_8598b5,
    &kFz_RelativeHumidity_ep1_a185f0,
    &kFz_RelativeHumidity_ep2_8fa587,
    &kFz_AnalogInput_b33a24,
    &kFz_CO2_ec7761,
    &kFz_TemperatureMeasurement_9cdf5a,
    &kFz_RelativeHumidity_ddffe4,
};
const TzConverter* const kTz[] = {
    &kTz_auto_brightness_b79b18,
    &kTz_night_onoff_backlight_c571c6,
    &kTz_night_on_backlight_e7b9f3,
    &kTz_night_off_backlight_e8bc8b,
    &kTz_rotate_aa32b9,
    &kTz_long_chart_period_112b1b,
    &kTz_long_chart_period2_a90e26,
    &kTz_set_altitude_b10886,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_internal_or_external_29c49e,
    &kTz_automatic_scal_a0472f,
    &kTz_forced_recalibration_753fbb,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_enable_gas_b97166,
    &kTz_invert_logic_gas_8bb281,
    &kTz_high_gas_d3aafc,
    &kTz_low_gas_4905b1,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"temperature_1", ExposeType::Numeric, Access::State, "°C", "Measured value of the built-in temperature sensor", nullptr, 0, ExposeCategory::State},
    {"temperature_2", ExposeType::Numeric, Access::State, "°C", "Measured value of the external temperature sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_1", ExposeType::Numeric, Access::State, "%", "Measured value of the built-in humidity sensor", nullptr, 0, ExposeCategory::State},
    {"humidity_2", ExposeType::Numeric, Access::State, "%", "Measured value of the external humidity sensor", nullptr, 0, ExposeCategory::State},
    {"voc_index", ExposeType::Numeric, Access::State, "VOC Index points", "VOC index", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"auto_brightness", ExposeType::Binary, Access::StateSet, nullptr, "Enable or Disable Auto Brightness of the Display", nullptr, 0, ExposeCategory::Config},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Complete shutdown of the backlight at night mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"rotate", ExposeType::Enum, Access::StateSet, nullptr, "Display rotation angle", kLb_0_6ec23c, sizeof(kLb_0_6ec23c) / sizeof(kLb_0_6ec23c[0]), ExposeCategory::Config},
    {"long_chart_period", ExposeType::Enum, Access::StateSet, nullptr, "The period of plotting the CO2 level(OFF - 1H | ON - 24H)", kLb_1H_13e252, sizeof(kLb_1H_13e252) / sizeof(kLb_1H_13e252[0]), ExposeCategory::Config},
    {"long_chart_period2", ExposeType::Enum, Access::StateSet, nullptr, "The period of plotting the VOC Index points(OFF - 1H | ON - 24H)", kLb_1H_13e252, sizeof(kLb_1H_13e252) / sizeof(kLb_1H_13e252[0]), ExposeCategory::Config},
    {"set_altitude", ExposeType::Numeric, Access::StateSet, "meters", "Setting the altitude above sea level (for high accuracy of the CO2 sensor)", nullptr, 0, ExposeCategory::Config, 0, 3000, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"internal_or_external", ExposeType::Enum, Access::StateSet, nullptr, "Display data from internal or external TH sensor", kLb_INTERNAL_d64ecf, sizeof(kLb_INTERNAL_d64ecf) / sizeof(kLb_INTERNAL_d64ecf[0]), ExposeCategory::Config},
    {"automatic_scal", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"enable_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
};
constexpr BindingSpec kBind[] = { {0, 0x040D}, {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {2, 0x0405}, {0, 0x000C}, {0, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {0, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {0, 0x000C, 0x0055, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
    {0, 0x0400, 0x0000, 0x21, 0, 300, 0, 0x0000},
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip[] = {
    "auto_brightness", "automatic_scal", "co2", "enable_gas", "factory_reset_co2", "forced_recalibration",
    "high_gas", "humidity_offset", "illuminance", "internal_or_external", "invert_logic_gas", "long_chart_period",
    "long_chart_period2", "low_gas", "manual_forced_recalibration", "night_off_backlight", "night_on_backlight", "night_onoff_backlight",
    "rotate", "set_altitude", "temperature_offset", "voc_index",
};
constexpr const char* kModels[] = { "EFEKTA_iAQ3" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_iAQ3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_iAQ3", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::efekta
