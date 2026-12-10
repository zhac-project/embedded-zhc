// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-02WD waterproof temperature and humidity sensor with screen, graduated from the generated copy,
// which decoded the battery only. z2m: m.battery({voltage: true}), m.temperature({5 s, 1 h, 0.2 C}), m.humidity({5 s, 1 h,
// 1 %}), m.bindCluster genPollCtrl, 0xFC11 temperature_units and both calibrations (shared table in ewelink.hpp, steps of
// 0.1). Every GET attribute is read at configure (SONOFF/MiBoxer parity round, 2026-12-10).
// z2m-source: sonoff.ts #SNZB-02WD.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr ::zhc::generic::ZclAttrRow kEweRows[] = { s::kEwRowUnits, s::kEwRowTempCal, s::kEwRowHumCal };
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &kFzEwe,
};
const TzConverter* const kTz[] = { &s::kTzEwUnits, &s::kTzEwTempCal, &s::kTzEwHumCal };
constexpr Expose kExp[] = {
    s::kEwBatteryExpose,
    s::kEwVoltageExpose,
    s::kEwTemperatureExpose,
    s::kEwHumidityExpose,
    s::kEwUnitsExpose,
    s::ew_setting("temperature_calibration", "°C", s::kEwDescTempCal, -50, 50),
    s::ew_setting("humidity_calibration", "%", s::kEwDescHumCal, -50, 50),
};
constexpr const char* kM[] = { "SNZB-02WD" };
constexpr BindingSpec kBind[] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x0020},
};
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0402, 0x0000, 0x29, 5, 3600, 20, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 10, 0},
    {1, 0x0405, 0x0000, 0x21, 5, 3600, 100, 0},
};
constexpr ConfigStep kSteps[] = {
    s::kEwReadPctStep, s::kEwReadVoltStep, s::kEwReadTempStep, s::kEwReadHumStep, s::ew_read<0x0007, 0x2003, 0x2004>(),
};
}  // namespace

extern const PreparedDefinition kDefSonoff_SNZB_02WD{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02WD", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};

}  // namespace zhc::devices::sonoff
