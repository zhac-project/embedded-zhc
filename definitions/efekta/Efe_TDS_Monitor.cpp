// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_TDS_Monitor (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_TDS_Monitor.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_Basic_5d592f,
    &kFz_PressureMeasurement_4e334d,
};
const TzConverter* const kTz[] = {
    &kTz_water_type_b92019,
    &kTz_tds_coefficient_377984,
    &kTz_reading_interval_ca3415,
    &kTz_tds_offset_82e7e8,
    &kTz_tx_radio_power_c52fab,
};
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"tds", ExposeType::Numeric, Access::State, "ppm", "Measured TDS value", nullptr, 0, ExposeCategory::State},
    {"salinity", ExposeType::Numeric, Access::State, "‰", "Measured Salinity value", nullptr, 0, ExposeCategory::State},
    {"sg", ExposeType::Numeric, Access::State, "-", "Measured Specific Gravity value", nullptr, 0, ExposeCategory::State},
    {"ec", ExposeType::Numeric, Access::State, "µS/cm", "Measured Electrical Conductivity value", nullptr, 0, ExposeCategory::State},
    {"osmotic_pressure", ExposeType::Numeric, Access::State, "bar", "Measured Osmotic pressure value in bar", nullptr, 0, ExposeCategory::State},
    {"osmotic_pressure_engineering", ExposeType::Numeric, Access::State, "bar", "Measured Osmotic pressure engineering value in bar", nullptr, 0, ExposeCategory::State},
    {"water_type", ExposeType::Enum, Access::StateSet, nullptr, "Water type", kLb_Fresh_Water_c6fae0, sizeof(kLb_Fresh_Water_c6fae0) / sizeof(kLb_Fresh_Water_c6fae0[0]), ExposeCategory::Config},
    {"tds_coefficient", ExposeType::Enum, Access::StateSet, nullptr, "TDS coefficient", kLb_500_071d5e, sizeof(kLb_500_071d5e) / sizeof(kLb_500_071d5e[0]), ExposeCategory::Config},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "Seconds", "Setting the sensor reading interval in seconds, by default 30 seconds", nullptr, 0, ExposeCategory::Config, 10, 360, 0},
    {"tds_offset", ExposeType::Numeric, Access::StateSet, "ppm", "Adjust TDS", nullptr, 0, ExposeCategory::Config, -100, 100, 0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBind[] = { {1, 0x0402}, {1, 0x0000}, {1, 0x0403} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0000, 0x0555, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x0000, 0x055A, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x0000, 0x055B, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x0000, 0x055D, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1 */, 0x0000},
    {1, 0x0403, 0x0000, 0x29, 10, 600, 0, 0x0000},
    {1, 0x0403, 0x0571, 0x29, 10, 600, 0, 0x0000},
};
constexpr const char* kModels[] = { "EFEKTA_TDS_Monitor" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TDS_Monitor{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TDS_Monitor", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
