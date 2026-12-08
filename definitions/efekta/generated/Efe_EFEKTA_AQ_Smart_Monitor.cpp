// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_AQ_Smart_Monitor (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #EFEKTA_AQ_Smart_Monitor.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCO2,
    &kFz_TemperatureMeasurement_ba0737,
    &kFz_RelativeHumidity_5aa773,
    &kFz_AnalogInput_ee7f5e,
    &kFz_CO2_7dc158,
};
const TzConverter* const kTz[] = {
    &kTz_reading_interval_033072,
    &kTz_light_indicator_7db38f,
    &kTz_light_indicator_level_aa3307,
    &kTz_set_altitude_b10886,
    &kTz_temperature_offset_8eda3f,
    &kTz_humidity_offset_d8c9cb,
    &kTz_automatic_calibrations_8a066e,
    &kTz_forced_recalibration_753fbb,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_manual_forced_recalibration_08e745,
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
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "seconds", "Setting the sensor reading interval.", nullptr, 0, ExposeCategory::Config, 15, 300, 0},
    {"light_indicator", ExposeType::Binary, Access::StateSet, nullptr, "Enable or Disable light indicator", nullptr, 0, ExposeCategory::Config},
    {"light_indicator_level", ExposeType::Numeric, Access::StateSet, "%", "Light indicator level", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"set_altitude", ExposeType::Numeric, Access::StateSet, "meters", "Setting the altitude above sea level (for high accuracy of the CO2 sensor)", nullptr, 0, ExposeCategory::Config, 0, 3000, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Adjust temperature", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Adjust humidity", nullptr, 0, ExposeCategory::Config, -50, 50, 1},
    {"automatic_calibrations", ExposeType::Binary, Access::StateSet, nullptr, "Automatic calibration of the CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"enable_co2_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"enable_voc", ExposeType::Binary, Access::StateSet, nullptr, "Enable VOC Control", nullptr, 0, ExposeCategory::Config},
    {"high_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting High VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
    {"low_voc", ExposeType::Numeric, Access::StateSet, "VOC Index points", "Setting Low VOC Border", nullptr, 0, ExposeCategory::Config, 0, 500, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x0402}, {1, 0x0405}, {1, 0x000C} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x000C, 0x0055, 0x39, 0, 300, 0x00000000u /* 0 */, 0x0000},
};
constexpr const char* kModels[] = { "EFEKTA_AQ_Smart_Monitor" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_AQ_Smart_Monitor{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_AQ_Smart_Monitor", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
