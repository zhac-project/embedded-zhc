// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_iAQ_S_III (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_iAQ_S_III.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzIlluminance,
    &kFz_AnalogInput_54d87f,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_RelativeHumidity_5aa773,
    &kFz_IlluminanceMeasurement_3b0a4c,
    &kFz_CO2_0b7bc8,
};
const TzConverter* const kTz[] = {
    &kTz_auto_brightness_2031f9,
    &kTz_night_onoff_backlight_f05ee6,
    &kTz_night_on_backlight_5e8b42,
    &kTz_night_off_backlight_48c92d,
    &kTz_long_chart_period_112b1b,
    &kTz_long_chart_period2_81c4a1,
    &kTz_internal_or_external_40b200,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_set_altitude_b10886,
    &kTz_automatic_scal_a0472f,
    &kTz_forced_recalibration_753fbb,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_enable_co2_cb139b,
    &kTz_invert_logic_co2_446c39,
    &kTz_high_co2_521c65,
    &kTz_low_co2_7459bf,
    &kTz_enable_voc_f3ef0d,
    &kTz_invert_logic_voc_9e8c4d,
    &kTz_high_voc_61ea16,
    &kTz_low_voc_a1ecec,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"voc_index", ExposeType::Numeric, Access::State, "VOC Index points", "VOC index", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"auto_brightness", ExposeType::Binary, Access::StateSet, nullptr, "Enable or Disable Auto Brightness of the Display", nullptr, 0, ExposeCategory::Config},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Complete shutdown of the backlight at night mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"long_chart_period", ExposeType::Enum, Access::StateSet, nullptr, "The period of plotting the CO2 level(OFF - 1H | ON - 24H)", kLb_1H_13e252, sizeof(kLb_1H_13e252) / sizeof(kLb_1H_13e252[0]), ExposeCategory::Config},
    {"long_chart_period2", ExposeType::Enum, Access::StateSet, nullptr, "The period of plotting the VOC Index points(OFF - 1H | ON - 24H)", kLb_1H_13e252, sizeof(kLb_1H_13e252) / sizeof(kLb_1H_13e252[0]), ExposeCategory::Config},
    {"internal_or_external", ExposeType::Enum, Access::StateSet, nullptr, "Display data from internal or external TH sensor", kLb_INTERNAL_d64ecf, sizeof(kLb_INTERNAL_d64ecf) / sizeof(kLb_INTERNAL_d64ecf[0]), ExposeCategory::Config},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"set_altitude", ExposeType::Numeric, Access::StateSet, "meters", "Setting the altitude above sea level (for high accuracy of the CO2 sensor)", nullptr, 0, ExposeCategory::Config, 0, 3000, 0},
    {"automatic_scal", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"enable_co2", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_co2", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"enable_voc", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_voc", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_voc", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
    {"low_voc", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x000C}, {1, 0x0402}, {1, 0x0405}, {1, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 10, 600, 0x3F800000u /* 1 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 30, 1800, 10, 0x0000},
};
constexpr const char* kModels[] = { "EFEKTA_iAQ_S_III" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_iAQ_S_III{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_iAQ_S_III", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
