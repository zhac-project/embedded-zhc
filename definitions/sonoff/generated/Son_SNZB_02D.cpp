// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sonoff SNZB-02D temperature and humidity sensor with screen, hand-kept (was auto-generated); SONOFF/MiBoxer
// parity round (2026-12-10). z2m: m.battery() (percentage only, no voltage), m.temperature(), m.humidity() (reporting
// {10 s, 1 h, 100}), m.bindCluster genPollCtrl and the seven 0xFC11 settings (comfort temperature / humidity min / max,
// temperature_units, both calibrations; shared table in ewelink.hpp). Every GET attribute is read at configure.
// z2m-source: sonoff.ts #SNZB-02D.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr const char* kModels_SNZB_02D[] = { "SNZB-02D" };

constexpr ::zhc::generic::ZclAttrRow kEweRows[] = {
    s::kEwRowComfortTMin, s::kEwRowComfortTMax, s::kEwRowComfortHMin, s::kEwRowComfortHMax, s::kEwRowUnits,
    s::kEwRowTempCal, s::kEwRowHumCal,
};
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11
const FzConverter* const kFz_SNZB_02D[] = {
    &s::kFzEwBatteryPct, &::zhc::generic::kFzTemperature, &::zhc::generic::kFzHumidity, &kFzEwe,
};
const TzConverter* const kTz_SNZB_02D[] = {
    &s::kTzEwComfortTMin, &s::kTzEwComfortTMax, &s::kTzEwComfortHMin, &s::kTzEwComfortHMax, &s::kTzEwUnits,
    &s::kTzEwTempCal, &s::kTzEwHumCal,
};
constexpr Expose kExposes[] = {
    s::kEwBatteryExpose, s::kEwTemperatureExpose, s::kEwHumidityExpose,
    s::ew_setting("comfort_temperature_min", "°C", ZHC_EW_DESC_TMIN_02D, -10, 60),
    s::ew_setting("comfort_temperature_max", "°C", ZHC_EW_DESC_TMAX_02D, -10, 60),
    s::ew_setting("comfort_humidity_min", "%", ZHC_EW_DESC_HMIN_02D, 5, 95),
    s::ew_setting("comfort_humidity_max", "%", ZHC_EW_DESC_HMAX_02D, 5, 95),
    s::kEwUnitsExpose,
    s::ew_setting("temperature_calibration", "°C", s::kEwDescTempCal, -50, 50),
    s::ew_setting("humidity_calibration", "%", s::kEwDescHumCal, -50, 50),
};
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0020} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
};
constexpr ConfigStep kSteps[] = {
    s::kEwReadPctStep, s::kEwReadTempStep, s::kEwReadHumStep,
    s::ew_read<0x0004, 0x0003, 0x0005, 0x0006>(), s::ew_read<0x0007, 0x2003, 0x2004>(),
};
}  // namespace

extern const PreparedDefinition kDef_SNZB_02D{
    .zigbee_models=kModels_SNZB_02D, .zigbee_models_count=sizeof(kModels_SNZB_02D)/sizeof(kModels_SNZB_02D[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02D", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_02D, .from_zigbee_count=sizeof(kFz_SNZB_02D)/sizeof(kFz_SNZB_02D[0]),
    .to_zigbee=kTz_SNZB_02D, .to_zigbee_count=sizeof(kTz_SNZB_02D)/sizeof(kTz_SNZB_02D[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};

}  // namespace zhc::devices::sonoff
