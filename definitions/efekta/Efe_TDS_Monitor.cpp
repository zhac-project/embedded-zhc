// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: EFEKTA TDS Monitor (water quality).
// z2m: m.temperature (reporting {30, 1800, 10}); genBasic custom single-float readings tds 0x0555 (ppm),
//   salinity 0x055A (‰), sg 0x055B, ec 0x055D (µS/cm), each reporting {10, 600, 0.1}; msPressureMeasurement
//   measuredValue -> osmotic_pressure and attr 0x0571 (int16) -> osmotic_pressure_engineering, / 100 bar,
//   reporting {10, 600, 0.1} (0 on the integer attribute, as herdsman writes it); settings on genBasic
//   (STATE_SET): water_type 0x055C (uint8 Fresh Water 0 / Sea Water 1), tds_coefficient 0x0557 (uint16
//   500 / 550 / 640 / 700 / 1000), reading_interval 0x0201 (uint16 s, 10-360), tds_offset 0x0556 (single,
//   -100..100 ppm), tx_radio_power 0x0236 (int8 4dbm / 19dbm). m.numeric reporting binds each cluster.
// Deferred: z2m's precision rounding of the floats (1 / 2 / 4 decimals): published as the device sends them.
// z2m-source: efekta.ts #EFEKTA_TDS_Monitor
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::efekta {
namespace {
namespace g = ::zhc::generic;
#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclWriteLookup kWater[] = { {"Fresh Water", 0}, {"Sea Water", 1} };
constexpr g::ZclWriteLookup kCoef[] = { {"500", 500}, {"550", 550}, {"640", 640}, {"700", 700}, {"1000", 1000} };
constexpr g::ZclWriteLookup kTx[] = { {"4dbm", 4}, {"19dbm", 19} };
constexpr g::ZclAttrRow kBasicRows[] = {
    {0x0555, "tds"}, {0x055A, "salinity"}, {0x055B, "sg"}, {0x055D, "ec"},
    {0x055C, "water_type", 1, LK(kWater)}, {0x0557, "tds_coefficient", 1, LK(kCoef)},
    {0x0201, "reading_interval"}, {0x0556, "tds_offset"}, {0x0236, "tx_radio_power", 1, LK(kTx)},
};
constexpr g::ZclAttrMap kBasicMap{ kBasicRows, sizeof(kBasicRows) / sizeof(kBasicRows[0]) };
constexpr FzConverter kFzBasic = g::zcl_attr_fz("genBasic", &kBasicMap);
constexpr g::ZclAttrRow kPressureRows[] = {
    {0x0000, "osmotic_pressure", 100}, {0x0571, "osmotic_pressure_engineering", 100} };
constexpr g::ZclAttrMap kPressureMap{ kPressureRows, 2 };
constexpr FzConverter kFzPressure = g::zcl_attr_fz("msPressureMeasurement", &kPressureMap);
constexpr g::ZclWriteSpec kSpecs[] = {
    {"water_type", 0x055C, 0x20, 0, LK(kWater)},
    {"tds_coefficient", 0x0557, 0x21, 0, LK(kCoef)},
    {"reading_interval", 0x0201, 0x21, 0, nullptr, 0},
    {"tds_offset", 0x0556, 0x39, 0, nullptr, 0},
    {"tx_radio_power", 0x0236, 0x28, 0, LK(kTx)},
};
#undef LK
constexpr TzConverter kTzSettings[] = {
    g::zcl_write_tz("genBasic", 0x0000, &kSpecs[0]), g::zcl_write_tz("genBasic", 0x0000, &kSpecs[1]),
    g::zcl_write_tz("genBasic", 0x0000, &kSpecs[2]), g::zcl_write_tz("genBasic", 0x0000, &kSpecs[3]),
    g::zcl_write_tz("genBasic", 0x0000, &kSpecs[4]) };
const FzConverter* const kFz[] = { &g::kFzTemperature, &kFzBasic, &kFzPressure };
const TzConverter* const kTz[] = { &kTzSettings[0], &kTzSettings[1], &kTzSettings[2], &kTzSettings[3], &kTzSettings[4] };
constexpr const char* kWaterValues[] = { "Fresh Water", "Sea Water" };
constexpr const char* kCoefValues[] = { "500", "550", "640", "700", "1000" };
constexpr const char* kTxValues[] = { "4dbm", "19dbm" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define READING(k, unit) {k, ExposeType::Numeric, Access::State, unit, nullptr, nullptr, 0}
constexpr Expose kExp[] = {
    READING("temperature", "\xC2\xB0""C"), READING("tds", "ppm"), READING("salinity", "\xE2\x80\xB0"), READING("sg", "-"),
    READING("ec", "\xC2\xB5S/cm"), READING("osmotic_pressure", "bar"), READING("osmotic_pressure_engineering", "bar"),
    {"water_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kWaterValues)},
    {"tds_coefficient", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kCoefValues)},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "Seconds", nullptr, nullptr, 0, ExposeCategory::State,
     10, 360, 0},
    {"tds_offset", ExposeType::Numeric, Access::StateSet, "ppm", nullptr, nullptr, 0, ExposeCategory::State, -100, 100,
     0},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kTxValues)},
};
#undef READING
#undef N
constexpr BindingSpec kBind[] = { {0, 0x0402}, {0, 0x0000}, {0, 0x0403} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0},
    {0, 0x0000, 0x0555, 0x39, 10, 600, 0x3DCCCCCDu /* 0.1f */, 0},
    {0, 0x0000, 0x055A, 0x39, 10, 600, 0x3DCCCCCDu, 0},
    {0, 0x0000, 0x055B, 0x39, 10, 600, 0x3DCCCCCDu, 0},
    {0, 0x0000, 0x055D, 0x39, 10, 600, 0x3DCCCCCDu, 0},
    {0, 0x0403, 0x0000, 0x29, 10, 600, 0, 0},
    {0, 0x0403, 0x0571, 0x29, 10, 600, 0, 0},
};
constexpr const char* kModels[] = { "EFEKTA_TDS_Monitor" };
}  // namespace

extern const PreparedDefinition kDef_EFEKTA_TDS_Monitor{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_TDS_Monitor", .vendor="EFEKTA",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::efekta
