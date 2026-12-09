// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_MS_V1_A (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_MS_V1_A.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &::zhc::generic::kFzIlluminance,
    &kFz_TemperatureMeasurement_a5f429,
    &kFz_RelativeHumidity_e68a72,
    &kFz_PressureMeasurement_d238f7,
    &kFz_Time_2da76e,
    &kFz_Basic_345439,
    &kFz_IlluminanceMeasurement_29c588,
    &kFz_CO2_b8e530,
};
const TzConverter* const kTz[] = {
    &kTz_reporting_interval_97697a,
    &kTz_comparison_previous_data_8a21eb,
    &kTz_temperature_offset_cbddd7,
    &kTz_humidity_offset_d8c9cb,
    &kTz_lux_factor_9bb460,
    &kTz_forced_recalibration_753fbb,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_automatic_self_calibration_2c8e2d,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_invert_gas_240f2d,
    &kTz_enable_co2_gas_a4e2d6,
    &kTz_high_co2_gas_229df5,
    &kTz_low_co2_gas_485b86,
    &kTz_invert_illuminance_control_101b94,
    &kTz_enable_illuminance_control_1a1f6f,
    &kTz_high_illuminance_46d022,
    &kTz_low_illuminance_475f20,
    &kTz_invert_temperature_control_d0f0a3,
    &kTz_enable_temperature_control_770bf4,
    &kTz_high_temperature_b2efdd,
    &kTz_low_temperature_1d7371,
    &kTz_invert_humidity_control_928925,
    &kTz_enable_humidity_control_6c2ff9,
    &kTz_high_humidity_2a33cb,
    &kTz_low_humidity_79815c,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"dew_point", ExposeType::Numeric, Access::State, "°C", "Dew point calculated from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"air_enthalpy", ExposeType::Numeric, Access::State, "kJ/kg", "Air enthalpy derived from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"absolute_humidity", ExposeType::Numeric, Access::State, "g/m³", "Absolute humidity calculated from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"vpd", ExposeType::Numeric, Access::State, "kPa", "Vapor Pressure Deficit (VPD) from built-in sensor", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "Pressure in kPa", nullptr, 0, ExposeCategory::State},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"reporting_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the time in minutes, by default 10 seconds", nullptr, 0, ExposeCategory::Config, 10, 300, 0},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"lux_factor", ExposeType::Numeric, Access::StateSet, nullptr, "Lux factor", nullptr, 0, ExposeCategory::Config, 1, 300, 1, 1}   /* 0.1..30 step 0.1 */,
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"automatic_self_calibration", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"invert_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic on gasostat", nullptr, 0, ExposeCategory::Config},
    {"enable_co2_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"invert_illuminance_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic on Illuminance", nullptr, 0, ExposeCategory::Config},
    {"enable_illuminance_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable Illuminance Control", nullptr, 0, ExposeCategory::Config},
    {"high_illuminance", ExposeType::Numeric, Access::StateSet, "raw", "Setting High Illuminance Border", nullptr, 0, ExposeCategory::Config, 0, 65535, 0},
    {"low_illuminance", ExposeType::Numeric, Access::StateSet, "raw", "Setting Low Illuminance Border", nullptr, 0, ExposeCategory::Config, 0, 65535, 0},
    {"invert_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic on Temperature", nullptr, 0, ExposeCategory::Config},
    {"enable_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable Temperature Control", nullptr, 0, ExposeCategory::Config},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting High Temperature Border", nullptr, 0, ExposeCategory::Config, -10, 60, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Setting Low Temperature Border", nullptr, 0, ExposeCategory::Config, -10, 60, 0},
    {"invert_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic on Humidity", nullptr, 0, ExposeCategory::Config},
    {"enable_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable Humidity Control", nullptr, 0, ExposeCategory::Config},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting High Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Setting Low Humidity Border", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
};
constexpr const char* kModels[] = { "EFEKTA_MS_V1_A" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_MS_V1_A{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_MS_V1_A", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::efekta
