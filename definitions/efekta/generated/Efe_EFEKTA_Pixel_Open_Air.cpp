// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_Pixel_Open_Air (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_Pixel_Open_Air.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_RelativeHumidity_5aa773,
    &kFz_CO2_0ce82c,
};
const TzConverter* const kTz[] = {
    &kTz_backlight_1d8ff4,
    &kTz_night_onoff_backlight_c571c6,
    &kTz_night_on_backlight_e7b9f3,
    &kTz_night_off_backlight_e8bc8b,
    &kTz_contrast_806184,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_automatic_calibrations_8a066e,
    &kTz_forced_recalibration_on_air_1a7bc1,
    &kTz_enable_gas_b97166,
    &kTz_invert_logic_gas_8bb281,
    &kTz_high_gas_d3aafc,
    &kTz_low_gas_4905b1,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"backlight", ExposeType::Binary, Access::StateSet, nullptr, "Backlight of the Display", nullptr, 0, ExposeCategory::Config},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Enable Night Mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night Mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"contrast", ExposeType::Numeric, Access::StateSet, nullptr, "Display Contrast", nullptr, 0, ExposeCategory::Config, 0, 40, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"automatic_calibrations", ExposeType::Binary, Access::StateSet, nullptr, "Automatic calibration of the CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration_on_air", ExposeType::Binary, Access::StateSet, nullptr, "Forced Recalibration of the CO2 Sensor on fresh air", nullptr, 0, ExposeCategory::Config},
    {"co2_error_read", ExposeType::Numeric, Access::State, nullptr, "CO2 Error Read", nullptr, 0, ExposeCategory::State},
    {"enable_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"invert_logic_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x0402}, {1, 0x0405} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
};
constexpr const char* kModels[] = { "EFEKTA_Pixel_Open_Air" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_Pixel_Open_Air{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_Pixel_Open_Air", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
