// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sonoff SNZB-02B temperature and humidity sensor (zigbeeModel SNZB-02B / SNZT-02B, white label SONOFF SNZT-02B),
// hand-kept (was auto-generated); SONOFF/MiBoxer parity round (2026-12-10). z2m: m.battery() (percentage only),
// m.temperature({5 s, 1 h, 0.2 C}), m.humidity({0..100, 5 s, 1 h, 1 %}), the calculated dew_point / vpd, m.bindCluster
// genPollCtrl and the 0xFC11 temperature / humidity calibration (shared table in ewelink.hpp). Every GET attribute is read
// at configure.
// z2m-source: sonoff.ts #SNZB-02B.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr const char* kModels_SNZB_02B[] = { "SNZB-02B", "SNZT-02B" };
constexpr WhiteLabel kWhiteLabels_SNZB_02B[] = { {"SONOFF", "SNZT-02B"} };

constexpr ::zhc::generic::ZclAttrRow kEweRows[] = { s::kEwRowTempCal, s::kEwRowHumCal };
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11
const FzConverter* const kFz_SNZB_02B[] = {
    &s::kFzEwBatteryPct, &::zhc::generic::kFzTemperature, &::zhc::generic::kFzHumidity,
    &s::kFzEwDewTemperature, &s::kFzEwDewHumidity, &kFzEwe,
};
const TzConverter* const kTz_SNZB_02B[] = { &s::kTzEwTempCal, &s::kTzEwHumCal };
constexpr Expose kExposes[] = {
    s::kEwBatteryExpose, s::kEwTemperatureExpose, s::kEwHumidity100Expose, s::kEwDewPointExpose, s::kEwVpdExpose,
    s::ew_setting("temperature_calibration", "°C",
                  "Offset to add/subtract to the reported temperature. Note: wake up the device by pressing the button on the top "
                  "before changing this value.", -50, 50),
    s::ew_setting("humidity_calibration", "%",
                  "Offset to add/subtract to the reported relative humidity. Note: wake up the device by pressing the button on "
                  "the top before changing this value.", -50, 50),
};
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0020} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0402, 0x0000, 0x29, 5, 3600, 20, 0},
    {1, 0x0405, 0x0000, 0x21, 5, 3600, 100, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
constexpr ConfigStep kSteps[] = {
    s::kEwReadPctStep, s::kEwReadTempStep, s::kEwReadHumStep, s::ew_read<0x2003, 0x2004>(),
};
}  // namespace

extern const PreparedDefinition kDef_SNZB_02B{
    .zigbee_models=kModels_SNZB_02B, .zigbee_models_count=sizeof(kModels_SNZB_02B)/sizeof(kModels_SNZB_02B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02B", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_SNZB_02B, .white_labels_count=sizeof(kWhiteLabels_SNZB_02B)/sizeof(kWhiteLabels_SNZB_02B[0]),
    .from_zigbee=kFz_SNZB_02B, .from_zigbee_count=sizeof(kFz_SNZB_02B)/sizeof(kFz_SNZB_02B[0]),
    .to_zigbee=kTz_SNZB_02B, .to_zigbee_count=sizeof(kTz_SNZB_02B)/sizeof(kTz_SNZB_02B[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};

}  // namespace zhc::devices::sonoff
