// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sonoff SNZB-02M temperature, humidity and pressure sensor (z2m v26.139.0 parity).
//
// z2m-source: sonoff.ts #SNZB-02M. m.battery() (percentage only), m.temperature({5 s, 1 h, 0.2 C}), m.humidity({0..100,
// 5 s, 1 h, 1 %}), m.bindCluster genPollCtrl, the calculated dew_point / vpd, pressure from msPressureMeasurement
// attribute 0x0004 (INT32, hundredths of hPa, precisionRound 2, reported 5 s .. 1 h on 0.5 hPa) and the 0xFC11
// temperature / humidity / pressure calibration (shared table in ewelink.hpp). Every GET attribute is read at configure.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr const char* kModels_SNZB_02M[] = { "SNZB-02M" };
constexpr ::zhc::generic::ZclAttrRow kPressureRows[] = { { 0x0004, "pressure", 100, nullptr, 0, 0, 2 } };
constexpr ::zhc::generic::ZclAttrMap kPressureMap{ kPressureRows, 1 };
constexpr FzConverter kFzPressure0004 = ::zhc::generic::zcl_attr_fz("msPressureMeasurement", &kPressureMap);
constexpr ::zhc::generic::ZclAttrRow kEweRows[] = { s::kEwRowTempCal, s::kEwRowHumCal, s::kEwRowPressCal };
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11
const FzConverter* const kFz_SNZB_02M[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &s::kFzEwBatteryPct,
    &kFzPressure0004,
    &s::kFzEwDewTemperature,
    &s::kFzEwDewHumidity,
    &kFzEwe,
};
const TzConverter* const kTz_SNZB_02M[] = { &s::kTzEwTempCal, &s::kTzEwHumCal, &s::kTzEwPressCal };
constexpr Expose kExposes_SNZB_02M[] = {
    s::kEwBatteryExpose,
    s::kEwTemperatureExpose,
    s::kEwHumidity100Expose,
    { "pressure", ExposeType::Numeric, Access::State, "hPa",
      "Atmospheric pressure in hPa reported via manufacturer attribute 0x0004 (manuCode 0x1286).", nullptr, 0 },
    s::kEwDewPointExpose,
    s::kEwVpdExpose,
    s::ew_setting("temperature_calibration", "°C",
                  "Calibrated temperature target value (supports 0.1°C step)." ZHC_EW_WAKE_BACK, -50, 50),
    s::ew_setting("humidity_calibration", "%",
                  "Calibrated relative humidity target value (supports 0.1% step)." ZHC_EW_WAKE_BACK, -50, 50),
    s::ew_setting("pressure_calibration", "hPa",
                  "Pressure compensation offset applied directly to pressure reading in hPa (positive adds, negative subtracts). "
                  "Range: -400 to 400 hPa." ZHC_EW_WAKE_BACK, -200, 200),
};
constexpr BindingSpec kBindings_SNZB_02M[] = {
    { 1, 0x0001 },   // genPowerCfg
    { 1, 0x0402 },   // msTemperatureMeasurement
    { 1, 0x0405 },   // msRelativeHumidity
    { 1, 0x0020 },   // genPollCtrl
    { 1, 0x0403 },   // msPressureMeasurement
};
constexpr ReportingSpec kReports_SNZB_02M[] = {
    { 1, 0x0402, 0x0000, 0x29, 5, 3600, 20, 0 },
    { 1, 0x0405, 0x0000, 0x21, 5, 3600, 100, 0 },
    { 1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0 },
    { 1, 0x0403, 0x0004, 0x2B, 5, 3600, 50, 0 },
};
constexpr ConfigStep kSteps_SNZB_02M[] = {
    s::kEwReadPctStep, s::kEwReadTempStep, s::kEwReadHumStep, s::ew_read<0x0004>(0x0403), s::ew_read<0x2003, 0x2004, 0x2007>(),
};
}  // namespace
extern const PreparedDefinition kDef_SNZB_02M{
    .zigbee_models=kModels_SNZB_02M, .zigbee_models_count=sizeof(kModels_SNZB_02M)/sizeof(kModels_SNZB_02M[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02M", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_SNZB_02M, .exposes_count=sizeof(kExposes_SNZB_02M)/sizeof(kExposes_SNZB_02M[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_02M, .from_zigbee_count=sizeof(kFz_SNZB_02M)/sizeof(kFz_SNZB_02M[0]),
    .to_zigbee=kTz_SNZB_02M, .to_zigbee_count=sizeof(kTz_SNZB_02M)/sizeof(kTz_SNZB_02M[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SNZB_02M, .bindings_count=sizeof(kBindings_SNZB_02M)/sizeof(kBindings_SNZB_02M[0]),
    .reports=kReports_SNZB_02M, .reports_count=sizeof(kReports_SNZB_02M)/sizeof(kReports_SNZB_02M[0]),
    .config_steps=kSteps_SNZB_02M, .config_steps_count=sizeof(kSteps_SNZB_02M)/sizeof(kSteps_SNZB_02M[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};
}  // namespace zhc::devices::sonoff
