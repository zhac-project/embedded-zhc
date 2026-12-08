// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_Air_Quality_Station_2c (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_Air_Quality_Station_2c.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzIlluminance,
    &kFz_pm25Measurement_e18be0,
    &kFz_AnalogInput_3f2276,
    &kFz_Formaldehyde_d54c5f,
    &kFz_TemperatureMeasurement_9d590b,
    &kFz_RelativeHumidity_5aa773,
    &kFz_IlluminanceMeasurement_3b0a4c,
    &kFz_CO2_36efe1,
};
const TzConverter* const kTz[] = {
    &kTz_report_delay_73305a,
    &kTz_auto_brightness_2031f9,
    &kTz_night_onoff_backlight_f05ee6,
    &kTz_night_on_backlight_5e8b42,
    &kTz_night_off_backlight_48c92d,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_formaldehyde_offset_95afb4,
    &kTz_auto_clean_interval_08ab60,
    &kTz_manual_clean_561ab5,
    &kTz_set_altitude_b10886,
    &kTz_forced_recalibration_753fbb,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_automatic_self_calibration_2c8e2d,
    &kTz_factory_reset_co2_8db2ec,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"pm1", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM1.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm25", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM2.5 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm4", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM4.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm10", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM10.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm_size", ExposeType::Numeric, Access::State, "µm", "Typical Particle Size", nullptr, 0, ExposeCategory::State},
    {"pm_n05", ExposeType::Numeric, Access::State, "#/cm³", "Measured PM0.5 (particulate matter) number concentration", nullptr, 0, ExposeCategory::State},
    {"pm_n1", ExposeType::Numeric, Access::State, "#/cm³", "Measured PM1.0 (particulate matter) number concentration", nullptr, 0, ExposeCategory::State},
    {"pm_n25", ExposeType::Numeric, Access::State, "#/cm³", "Measured PM2.5 (particulate matter) number concentration", nullptr, 0, ExposeCategory::State},
    {"pm_n4", ExposeType::Numeric, Access::State, "#/cm³", "Measured PM4.0 (particulate matter) number concentration", nullptr, 0, ExposeCategory::State},
    {"pm_n10", ExposeType::Numeric, Access::State, "#/cm³", "Measured PM10.0 (particulate matter) number concentration", nullptr, 0, ExposeCategory::State},
    {"voc_index", ExposeType::Numeric, Access::State, "VOC Index points", "VOC index", nullptr, 0, ExposeCategory::State},
    {"nox_index", ExposeType::Numeric, Access::State, "NOx Index points", "NOx index", nullptr, 0, ExposeCategory::State},
    {"formaldehyde", ExposeType::Numeric, Access::State, "ppb", "Formaldehyde concentration", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured value of the built-in temperature sensor", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured value of the built-in humidity sensor", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"report_delay", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor report delay. Setting the time in seconds (6-600), by default 15 seconds", nullptr, 0, ExposeCategory::Config, 6, 600, 0},
    {"auto_brightness", ExposeType::Binary, Access::StateSet, nullptr, "Enable or Disable Auto Brightness of the Display", nullptr, 0, ExposeCategory::Config},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Complete shutdown of the backlight at night mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"formaldehyde_offset", ExposeType::Numeric, Access::StateSet, "adc", "Adjust formaldehyde ADC range", nullptr, 0, ExposeCategory::Config, -100, 100, 1},
    {"auto_clean_interval", ExposeType::Numeric, Access::StateSet, "day", "Auto clean interval PM2.5 sensor", nullptr, 0, ExposeCategory::Config, 0, 10, 1},
    {"manual_clean", ExposeType::Binary, Access::StateSet, nullptr, "Manual clean PM2.5 sensor", nullptr, 0, ExposeCategory::Config},
    {"set_altitude", ExposeType::Numeric, Access::StateSet, "meters", "Setting the altitude above sea level (for high accuracy of the CO2 sensor)", nullptr, 0, ExposeCategory::Config, 0, 3000, 0},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"automatic_self_calibration", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
};
constexpr const char* kModels[] = { "EFEKTA_Air_Quality_Station_2c" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_Air_Quality_Station_2c{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_Air_Quality_Station_2c", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::efekta
