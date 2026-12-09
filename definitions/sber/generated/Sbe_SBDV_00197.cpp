// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sber SBDV-00197 — Smart Wall Switch (optional neutral wire, single button).
// T6b-sber: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: sber.ts #SBDV-00197.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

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

constexpr ZclWriteLookup kLk_0[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclWriteLookup kLk_3[] = { {"off", 0}, {"on", 1}, {"toggle", 2}, {"previous", 255} };
constexpr ZclWriteLookup kLk_5[] = { {"control_relay", 0}, {"decoupled", 1} };
constexpr ZclWriteLookup kLk_8[] = { {"0", 0}, {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"100", 100}, {"200", 200}, {"255", 255}, {"1234", 1234}, {"30000", 30000} };
constexpr ZclWriteLookup kLk_9[] = { {"quick", 0}, {"af_250", 1}, {"af_500", 2}, {"af_750", 3}, {"af_1000", 4}, {"af_1250", 5}, {"af_1750", 6}, {"af_2000", 7} };
constexpr ZclWriteLookup kLk_10[] = { {"quick", 0}, {"af_250", 1}, {"af_500", 2}, {"af_750", 3}, {"af_1000", 4}, {"af_1250", 5}, {"af_1750", 6}, {"af_2000", 7}, {"af_fallback", 254} };
constexpr ZclWriteLookup kLk_11[] = { {"continuous", 0}, {"flashes", 1} };
constexpr ZclWriteLookup kLk_13[] = { {"hold", 0}, {"single", 1}, {"double", 2} };
constexpr ZclAttrRow kRows0[] = { {0x1002, "allow_double_click", 1, nullptr, 0, kZclAttrFlagBool}, {0x2001, "led_indicator_on_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2002, "led_indicator_on_h"}, {0x2003, "led_indicator_on_s"}, {0x2004, "led_indicator_on_b"}, {0x2005, "led_indicator_off_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2006, "led_indicator_off_h"}, {0x2007, "led_indicator_off_s"}, {0x2008, "led_indicator_off_b"}, {0x1003, "child_lock", 1, nullptr, 0, kZclAttrFlagBool}, {0x4100, "power_profile", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x2009, "led_indication_type", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x152F};
constexpr FzConverter kFzA0 = zcl_attr_fz("manuSpecificSDevices", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x4003, "power_on_behavior", 1, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genOnOff", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x10DC, "relay_mode", 1, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x152F};
constexpr FzConverter kFzA2 = zcl_attr_fz("genOnOff", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x000D, "serial_number", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("genBasic", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x4101, "neutral_presence", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = zcl_attr_fz("manuSpecificSDevices", &kMap4);
constexpr ZclAttrRow kRows5[] = { {0x0000, "resets_count"} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x0000};
constexpr FzConverter kFzA5 = zcl_attr_fz("haDiagnostic", &kMap5);
constexpr ZclAttrRow kRows6[] = { {0x1001, "uptime"}, {0x1002, "button_clicks_count_1"}, {0x1003, "button_clicks_count_2"}, {0x1005, "relay_switches_count_1"} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x152F};
constexpr FzConverter kFzA6 = zcl_attr_fz("haDiagnostic", &kMap6);
constexpr ZclAttrRow kRows7[] = { {0x0055, "action", 1, kLk_13, sizeof(kLk_13) / sizeof(kLk_13[0])} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x0000};
constexpr FzConverter kFzA7 = zcl_attr_fz("genMultistateInput", &kMap7);
constexpr ZclWriteSpec kSpec0{"allow_double_click", 0x1002, 0x10, 0x152F, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA0 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec0);
constexpr ZclWriteSpec kSpec1{"led_indicator_on_enable", 0x2001, 0x10, 0x152F, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA1 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec1);
constexpr ZclWriteSpec kSpec2{"led_indicator_on_h", 0x2002, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec2);
constexpr ZclWriteSpec kSpec3{"led_indicator_on_s", 0x2003, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec3);
constexpr ZclWriteSpec kSpec4{"led_indicator_on_b", 0x2004, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec4);
constexpr ZclWriteSpec kSpec5{"led_indicator_off_enable", 0x2005, 0x10, 0x152F, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA5 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec5);
constexpr ZclWriteSpec kSpec6{"led_indicator_off_h", 0x2006, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec6);
constexpr ZclWriteSpec kSpec7{"led_indicator_off_s", 0x2007, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec7);
constexpr ZclWriteSpec kSpec8{"led_indicator_off_b", 0x2008, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA8 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec8);
constexpr ZclWriteSpec kSpec9{"power_on_behavior", 0x4003, 0x30, 0x0000, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])};
constexpr TzConverter kTzA9 = zcl_write_tz("genOnOff", 0x0006, &kSpec9);
constexpr ZclWriteSpec kSpec10{"relay_mode", 0x10DC, 0x10, 0x152F, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])};
constexpr TzConverter kTzA10 = zcl_write_tz("genOnOff", 0x0006, &kSpec10);
constexpr ZclWriteSpec kSpec11{"child_lock", 0x1003, 0x10, 0x152F, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA11 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec11);
constexpr ZclWriteSpec kSpec12{"power_profile", 0x4100, 0x30, 0x152F, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])};
constexpr TzConverter kTzA12 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec12);
constexpr ZclWriteSpec kSpec13{"led_indication_type", 0x2009, 0x30, 0x152F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])};
constexpr TzConverter kTzA13 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec13);
constexpr const char* kV_power_on_behavior[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_relay_mode[] = { "control_relay", "decoupled" };
constexpr const char* kV_power_profile[] = { "quick", "af_250", "af_500", "af_750", "af_1000", "af_1250", "af_1750", "af_2000", "af_fallback" };
constexpr const char* kV_led_indication_type[] = { "continuous", "flashes" };
constexpr const char* kV_action[] = { "hold", "single", "double" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
    &kFzA7,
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
};
constexpr Expose kExp[] = {
    {"allow_double_click", ExposeType::Binary, Access::StateSet, nullptr, "Allow detection of double clicks, may introduce delay in reaction when enabled", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_enable", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in ON state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_h", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_on_s", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_on_b", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in ON state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"led_indicator_off_enable", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in OFF state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_off_h", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_off_s", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_off_b", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in OFF state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior, sizeof(kV_power_on_behavior) / sizeof(kV_power_on_behavior[0]), ExposeCategory::Config},
    {"relay_mode", ExposeType::Enum, Access::StateSet, nullptr, "Decoupled mode for button", kV_relay_mode, sizeof(kV_relay_mode) / sizeof(kV_relay_mode[0]), ExposeCategory::State},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enable child lock to prevent manual button operation", nullptr, 0, ExposeCategory::State},
    {"serial_number", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"neutral_presence", ExposeType::Binary, Access::State, nullptr, "Neutral wire presence status", nullptr, 0, ExposeCategory::State},
    {"power_profile", ExposeType::Enum, Access::StateSet, nullptr, "Power Profile when neutral wire is absent: quick mode is for fastest device response; anti-flicker (af) modes have different polling intervals (in ms). Anti-flicker fallback mode is the safest one: device will fall back to it automatically if unstable behavior has been detected in more responsive mode", kV_power_profile, sizeof(kV_power_profile) / sizeof(kV_power_profile[0]), ExposeCategory::State},
    {"led_indication_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of LED indication (ignored in cover controller mode). Either continuous light, or short flashes", kV_led_indication_type, sizeof(kV_led_indication_type) / sizeof(kV_led_indication_type[0]), ExposeCategory::State},
    {"resets_count", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Number of resets", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "s", "(telemetry) Device uptime, in seconds", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_2", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 2", nullptr, 0, ExposeCategory::Diagnostic},
    {"relay_switches_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total toggle count of relay 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0]), ExposeCategory::Diagnostic},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_6a0ab88d11d7;
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x0D, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x01, 0x20, 0x02, 0x20, 0x03, 0x20, 0x04, 0x20, 0x05, 0x20, 0x06, 0x20, 0x07, 0x20, 0x08, 0x20, 0x02, 0x10, 0x03, 0x10 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFCCF, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x152F},
};
constexpr const char* kModels[] = { "SBDV-00197" };

}  // namespace

extern const PreparedDefinition kDef_SBDV_00197{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBDV-00197", .vendor="Sber",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sber
