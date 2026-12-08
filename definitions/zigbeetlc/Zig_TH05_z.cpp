// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZTH05 temperature & humidity sensor with the pvvx/ZigbeeTLc firmware (TH05-z).
// z2m: m.temperature reporting {10 s, 1 h, 10}; m.humidity (default {10 s, 1 h, 100}); m.battery({voltage: true})
//   (binds genPowerCfg, reports batteryPercentageRemaining {1 h, MAX, 10}); the ZigbeeTLc hvacUserInterfaceCfg
//   settings (enable_display 0x0106 and comfort_smiley 0x0002 enum8 with ON = 0, temperature_display_mode 0x0000,
//   comfort temperature / humidity bounds 0x0102..0x0105 and calibrations 0x0100 / 0x0101 at / 100,
//   measurement_interval 0x0107 s), read at configure, written through the shared zigbeetlc writers.
// Deferred: OTA; configure reads of reported attributes.
// z2m-source: zigbeetlc.ts #TH05-z
#include "definitions/_generic/_shared.hpp"
#include "definitions/zigbeetlc/_shared.hpp"

namespace zhc::devices::zigbeetlc {
namespace {
namespace g = ::zhc::generic;
namespace t = ::zhc::zigbeetlc;
constexpr g::ZclWriteLookup kDisplayMode[] = { {"celsius", 0}, {"fahrenheit", 1} };
constexpr g::ZclAttrRow kUiRows[] = {
    {0x0106, "enable_display", 1, nullptr, 0, g::kZclAttrFlagBool | g::kZclAttrFlagInvert},
    {0x0000, "temperature_display_mode", 1, kDisplayMode, sizeof(kDisplayMode) / sizeof(kDisplayMode[0])},
    {0x0002, "comfort_smiley", 1, nullptr, 0, g::kZclAttrFlagBool | g::kZclAttrFlagInvert},
    {0x0102, "comfort_temperature_min", 100},
    {0x0103, "comfort_temperature_max", 100},
    {0x0104, "comfort_humidity_min", 100},
    {0x0105, "comfort_humidity_max", 100},
    {0x0100, "temperature_calibration", 100},
    {0x0101, "humidity_calibration", 100},
    {0x0107, "measurement_interval"},
};
constexpr g::ZclAttrMap kUiMap{ kUiRows, sizeof(kUiRows) / sizeof(kUiRows[0]) };
constexpr FzConverter kFzUi = g::zcl_attr_fz("hvacUserInterfaceCfg", &kUiMap);
const FzConverter* const kFz[] = { &g::kFzTemperature, &g::kFzHumidity, &kFzUi, &g::kFzBattery };
const TzConverter* const kTz[] = {
    &t::kTzEnableDisplay, &t::kTzTempDisplayMode, &t::kTzComfortSmiley, &t::kTzComfortTemperatureMin,
    &t::kTzComfortTemperatureMax, &t::kTzComfortHumidityMin, &t::kTzComfortHumidityMax, &t::kTzTemperatureCalibration,
    &t::kTzHumidityCalibration, &t::kTzMeasurementInterval };
constexpr const char* kDisplayModes[] = { "celsius", "fahrenheit" };
#define DEG "\xC2\xB0""C"
#define CFG(key, unit, desc, lo, hi) {key, ExposeType::Numeric, Access::StateSet, unit, desc, nullptr, 0, \
    ExposeCategory::State, lo, hi, 0}
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, DEG, "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"enable_display", ExposeType::Binary, Access::StateSet, nullptr, "Whether to enable the device display.",
     nullptr, 0},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "The unit of the temperature displayed on the device screen.", kDisplayModes, 2},
    {"comfort_smiley", ExposeType::Binary, Access::StateSet, nullptr,
     "Whether to show a comfort indicator on the device screen.", nullptr, 0},
    CFG("comfort_temperature_min", DEG, "Minimum temperature that is considered comfortable (default 20.00\xC2\xB0""C).",
        -50, 120),
    CFG("comfort_temperature_max", DEG, "Maximum temperature that is considered comfortable (default 25.00\xC2\xB0""C).",
        -50, 120),
    CFG("comfort_humidity_min", "%", "Minimum relative humidity that is considered comfortable (default 40.00%)", 0,
        100),
    CFG("comfort_humidity_max", "%", "Maximum relative humidity that is considered comfortable (default 60.00%).", 0,
        100),
    CFG("temperature_calibration", DEG, "Offset to add/subtract to the reported temperature (default 0\xC2\xB0""C).",
        -50, 50),
    CFG("humidity_calibration", "%", "Offset to add/subtract to the reported relative humidity (default 0%).", -50,
        50),
    CFG("measurement_interval", "s", "Configure sensor measurement interval (default 10 seconds).", 3, 255),
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
#undef CFG
#undef DEG
constexpr BindingSpec kBind[] = { {0, 0x0402}, {0, 0x0405}, {0, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 10, 0},
    {0, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
    {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
// The settings, in z2m's extend order.
constexpr std::uint8_t kReadUi[] = {
    0x06, 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x00, 0x01, 0x01, 0x01,
    0x07, 0x01 };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, 0x0204, 0, 0, kReadUi, sizeof(kReadUi), 0, 0} };
constexpr const char* kModels[] = { "TH05-z" };
}  // namespace

extern const PreparedDefinition kDef_TH05_z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TH05-z", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::zigbeetlc
