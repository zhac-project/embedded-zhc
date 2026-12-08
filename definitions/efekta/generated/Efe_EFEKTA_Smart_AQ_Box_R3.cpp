// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_Smart_AQ_Box_R3 (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_Smart_AQ_Box_R3.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &kFz_pm25Measurement_abc328,
    &kFz_AnalogInput_ee7f5e,
    &kFz_PressureMeasurement_0b4dcf,
    &kFz_TemperatureMeasurement_ba0737,
    &kFz_RelativeHumidity_5aa773,
    &kFz_CO2_da3923,
};
const TzConverter* const kTz[] = {
    &kTz_reading_delay_dd01c3,
    &kTz_alarm_416644,
    &kTz_light_indicator_7db38f,
    &kTz_light_indicator_level_aa3307,
    &kTz_temperature_offset_8eda3f,
    &kTz_humidity_offset_d8c9cb,
    &kTz_auto_clean_interval_08ab60,
    &kTz_manual_clean_561ab5,
    &kTz_forced_recalibration_753fbb,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_automatic_self_calibration_2c8e2d,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_enable_pm25_874928,
    &kTz_high_pm25_57ec9d,
    &kTz_low_pm25_a98347,
    &kTz_enable_co2_gas_a4e2d6,
    &kTz_high_co2_gas_229df5,
    &kTz_low_co2_gas_485b86,
    &kTz_enable_voc_f3ef0d,
    &kTz_high_voc_61ea16,
    &kTz_low_voc_a1ecec,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"pm1", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM1.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm25", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM2.5 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm4", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM4.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm10", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM10.0 (particulate matter) concentration", nullptr, 0, ExposeCategory::State},
    {"pm_size", ExposeType::Numeric, Access::State, "µm", "Typical Particle Size", nullptr, 0, ExposeCategory::State},
    {"aqi_25_index", ExposeType::Numeric, Access::State, "PM2.5 Index", "PM 2.5 INDEX", nullptr, 0, ExposeCategory::State},
    {"voc_index", ExposeType::Numeric, Access::State, "VOC Index points", "VOC index", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "The measured atmospheric pressure", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"reading_delay", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading delay.", nullptr, 0, ExposeCategory::Config, 6, 600, 0},
    {"alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm", nullptr, 0, ExposeCategory::Config},
    {"light_indicator", ExposeType::Binary, Access::StateSet, nullptr, "Enable or Disable light indicator", nullptr, 0, ExposeCategory::Config},
    {"light_indicator_level", ExposeType::Numeric, Access::StateSet, "%", "Light indicator level", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"auto_clean_interval", ExposeType::Numeric, Access::StateSet, "day", "Auto clean interval PM2.5 sensor", nullptr, 0, ExposeCategory::Config, 0, 10, 1},
    {"manual_clean", ExposeType::Binary, Access::StateSet, nullptr, "Manual clean PM2.5 sensor", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"automatic_self_calibration", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"enable_pm25", ExposeType::Binary, Access::StateSet, nullptr, "Enable PM2.5 Control", nullptr, 0, ExposeCategory::Config},
    {"high_pm25", ExposeType::Numeric, Access::StateSet, "µg/m³", "Setting High PM2.5 Border", nullptr, 0, ExposeCategory::Config, 0, 1000, 0},
    {"low_pm25", ExposeType::Numeric, Access::StateSet, "µg/m³", "Setting Low PM2.5 Border", nullptr, 0, ExposeCategory::Config, 0, 1000, 0},
    {"enable_co2_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"enable_voc", ExposeType::Binary, Access::StateSet, nullptr, "Enable VOC Control", nullptr, 0, ExposeCategory::Config},
    {"high_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting High VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
    {"low_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting Low VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x042A}, {1, 0x000C}, {1, 0x0403}, {1, 0x0402}, {1, 0x0405} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x042A, 0x0601, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0000, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0605, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0602, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x042A, 0x0603, 0x39, 10, 600, 0x3C23D70Au /* 0.01 */, 0x0000},
    {1, 0x042A, 0x0604, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 30, 1800, 0x3F800000u /* 1 */, 0x0000},
    {1, 0x0403, 0x0000, 0x29, 30, 1800, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
};
constexpr const char* kModels[] = { "EFEKTA_Smart_AQ_Box_R3" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_Smart_AQ_Box_R3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_Smart_AQ_Box_R3", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
