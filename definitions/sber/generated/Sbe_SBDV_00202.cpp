// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sber SBDV-00202 — Smart Wall Socket.
// T6b-sber: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: sber.ts #SBDV-00202.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/bit_flags.hpp"

namespace zhc::devices::sber {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"on", 1}, {"toggle", 2}, {"previous", 255} };
constexpr ZclWriteLookup kLk_2[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclWriteLookup kLk_5[] = { {"disabled", 0}, {"voltage_is_good", 1} };
constexpr ZclWriteLookup kLk_7[] = { {"0", 0}, {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"100", 100}, {"200", 200}, {"255", 255}, {"1234", 1234}, {"30000", 30000} };
constexpr ZclAttrRow kRows0[] = { {0x0000, "device_temperature"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genDeviceTempCfg", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x4003, "power_on_behavior", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genOnOff", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x1003, "child_lock", 1, nullptr, 0, kZclAttrFlagBool}, {0x4001, "voltage", 1000}, {0x4002, "current", 1000}, {0x4003, "power", 1000}, {0x2001, "led_indicator_on_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2002, "led_indicator_on_h"}, {0x2003, "led_indicator_on_s"}, {0x2004, "led_indicator_on_b"}, {0x2005, "led_indicator_off_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2006, "led_indicator_off_h"}, {0x2007, "led_indicator_off_s"}, {0x2008, "led_indicator_off_b"}, {0x3002, "emergency_shutoff_recovery", 1, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])}, {0x3011, "upper_voltage_threshold"}, {0x3012, "lower_voltage_threshold"}, {0x3013, "upper_current_threshold"}, {0x3014, "temperature_threshold"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x152F};
constexpr FzConverter kFzA2 = zcl_attr_fz("manuSpecificSDevices", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x000D, "serial_number", 1, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("genBasic", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x0000, "resets_count"} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = zcl_attr_fz("haDiagnostic", &kMap4);
constexpr ZclAttrRow kRows5[] = { {0x1001, "uptime"}, {0x1002, "button_clicks_count_1"}, {0x1005, "relay_switches_count_1"} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x152F};
constexpr FzConverter kFzA5 = zcl_attr_fz("haDiagnostic", &kMap5);
constexpr ZclWriteSpec kSpec0{"power_on_behavior", 0x4003, 0x30, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOff", 0x0006, &kSpec0);
constexpr ZclWriteSpec kSpec1{"child_lock", 0x1003, 0x10, 0x152F, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA1 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec1);
constexpr ZclWriteSpec kSpec2{"led_indicator_on_enable", 0x2001, 0x10, 0x152F, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA2 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec2);
constexpr ZclWriteSpec kSpec3{"led_indicator_on_h", 0x2002, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec3);
constexpr ZclWriteSpec kSpec4{"led_indicator_on_s", 0x2003, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec4);
constexpr ZclWriteSpec kSpec5{"led_indicator_on_b", 0x2004, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec5);
constexpr ZclWriteSpec kSpec6{"led_indicator_off_enable", 0x2005, 0x10, 0x152F, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA6 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec6);
constexpr ZclWriteSpec kSpec7{"led_indicator_off_h", 0x2006, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec7);
constexpr ZclWriteSpec kSpec8{"led_indicator_off_s", 0x2007, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA8 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec8);
constexpr ZclWriteSpec kSpec9{"led_indicator_off_b", 0x2008, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA9 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec9);
constexpr ZclWriteSpec kSpec10{"emergency_shutoff_recovery", 0x3002, 0x19, 0x152F, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])};
constexpr TzConverter kTzA10 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec10);
constexpr ZclWriteSpec kSpec11{"upper_voltage_threshold", 0x3011, 0x23, 0x152F, nullptr, 0};
constexpr TzConverter kTzA11 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec11);
constexpr ZclWriteSpec kSpec12{"lower_voltage_threshold", 0x3012, 0x23, 0x152F, nullptr, 0};
constexpr TzConverter kTzA12 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec12);
constexpr ZclWriteSpec kSpec13{"upper_current_threshold", 0x3013, 0x23, 0x152F, nullptr, 0};
constexpr TzConverter kTzA13 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec13);
constexpr ZclWriteSpec kSpec14{"temperature_threshold", 0x3014, 0x29, 0x152F, nullptr, 0};
constexpr TzConverter kTzA14 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec14);
constexpr const char* kV_power_on_behavior[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_emergency_shutoff_recovery[] = { "disabled", "voltage_is_good" };
// W6-T7b2: sdevices.fz.emergency_shutoff_state — emergencyShutoffState (0x3001, bitmap16) split into Bools.
constexpr ::zhc::generic::BitFlagRow kEmergencyRows[] = {
    {0x3001, 0x01, "emergency_overvoltage"}, {0x3001, 0x02, "emergency_undervoltage"},
    {0x3001, 0x04, "emergency_overcurrent"}, {0x3001, 0x08, "emergency_overheat"} };
// emergencyShutoffState has no per-attribute manufacturerCode in sber.ts: herdsman decodes it with any code or none
// (W6-T7b2 fix round 1, m-1), so no code gate here.
constexpr ::zhc::generic::BitFlagMap kEmergencyMap{ kEmergencyRows, sizeof(kEmergencyRows) / sizeof(kEmergencyRows[0]), 0 };
constexpr FzConverter kFzEmergency = ::zhc::generic::bit_flags_fz("manuSpecificSDevices", &kEmergencyMap);
const FzConverter* const kFz[] = {
    &kFzEmergency,
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
    &kTzA9,
    &kTzA10,
    &kTzA11,
    &kTzA12,
    &kTzA13,
    &kTzA14,
};
constexpr Expose kExp[] = {
    {"emergency_overvoltage", ExposeType::Binary, Access::State, nullptr, "Overvoltage alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"emergency_undervoltage", ExposeType::Binary, Access::State, nullptr, "Undervoltage alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"emergency_overcurrent", ExposeType::Binary, Access::State, nullptr, "Overcurrent alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"emergency_overheat", ExposeType::Binary, Access::State, nullptr, "Overheat alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature of the device", nullptr, 0, ExposeCategory::Diagnostic},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior, sizeof(kV_power_on_behavior) / sizeof(kV_power_on_behavior[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enable child lock to prevent manual button operation", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_enable", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in ON state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_h", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_on_s", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_on_b", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in ON state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"led_indicator_off_enable", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in OFF state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_off_h", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_off_s", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_off_b", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in OFF state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"emergency_shutoff_recovery", ExposeType::Enum, Access::StateSet, nullptr, "Condition of automatic recovery after emergency shutoff", kV_emergency_shutoff_recovery, sizeof(kV_emergency_shutoff_recovery) / sizeof(kV_emergency_shutoff_recovery[0]), ExposeCategory::State},
    {"upper_voltage_threshold", ExposeType::Numeric, Access::StateSet, "mV", "Upper voltage threshold", nullptr, 0, ExposeCategory::State, 230000, 260000, 1000},
    {"lower_voltage_threshold", ExposeType::Numeric, Access::StateSet, "mV", "Lower voltage threshold (use with caution)", nullptr, 0, ExposeCategory::State, 100000, 230000, 1000},
    {"upper_current_threshold", ExposeType::Numeric, Access::StateSet, "mA", "Upper current threshold", nullptr, 0, ExposeCategory::State, 100, 16000, 100},
    {"temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", "Overtemperature threshold (use with caution)", nullptr, 0, ExposeCategory::State, 10, 100, 1},
    {"serial_number", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"resets_count", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Number of resets", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "s", "(telemetry) Device uptime, in seconds", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"relay_switches_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total toggle count of relay 1", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0002}, {1, 0xFCCF}, {1, 0x0B05} };
constexpr std::uint8_t kRead0[] = { 0x0D, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead2[] = { 0x03, 0x10, 0x01, 0x40, 0x02, 0x40, 0x03, 0x40, 0x01, 0x20, 0x02, 0x20, 0x03, 0x20, 0x04, 0x20, 0x05, 0x20, 0x06, 0x20, 0x07, 0x20, 0x08, 0x20, 0x11, 0x30, 0x12, 0x30, 0x13, 0x30, 0x14, 0x30 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFCCF, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x152F},
    {ConfigStepOp::Read, 1, 0x0002, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "SBDV-00202" };

}  // namespace

extern const PreparedDefinition kDef_SBDV_00202{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBDV-00202", .vendor="Sber",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sber
