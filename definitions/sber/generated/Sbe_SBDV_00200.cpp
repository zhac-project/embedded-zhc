// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sber SBDV-00200 — Smart Wall Switch (optional neutral wire, two buttons).
// T6b-sber: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: sber.ts #SBDV-00200.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"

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

constexpr ZclWriteLookup kLk_0[] = { {"undefined_switch_1", 0} };
constexpr ZclWriteLookup kLk_1[] = { {"undefined_switch_2", 0} };
constexpr ZclWriteLookup kLk_2[] = { {"undefined_cover", 0} };
constexpr ZclWriteLookup kLk_9[] = { {"hold_switch_1", 0}, {"single_switch_1", 1}, {"double_switch_1", 2}, {"undefined_switch_1", 3} };
constexpr ZclWriteLookup kLk_10[] = { {"hold_switch_2", 0}, {"single_switch_2", 1}, {"double_switch_2", 2}, {"undefined_switch_2", 3} };
constexpr ZclWriteLookup kLk_11[] = { {"hold_cover", 0}, {"single_cover", 1}, {"double_cover", 2}, {"undefined_cover", 3} };
constexpr ZclWriteLookup kLk_24[] = { {"off", 0}, {"on", 1}, {"toggle", 2}, {"previous", 255} };
constexpr ZclWriteLookup kLk_26[] = { {"control_relay", 0}, {"decoupled", 1} };
constexpr ZclWriteLookup kLk_28[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclWriteLookup kLk_39[] = { {"0", 0}, {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"100", 100}, {"200", 200}, {"255", 255}, {"1234", 1234}, {"30000", 30000} };
constexpr ZclWriteLookup kLk_40[] = { {"quick", 0}, {"af_250", 1}, {"af_500", 2}, {"af_750", 3}, {"af_1000", 4}, {"af_1250", 5}, {"af_1750", 6}, {"af_2000", 7} };
constexpr ZclWriteLookup kLk_41[] = { {"quick", 0}, {"af_250", 1}, {"af_500", 2}, {"af_750", 3}, {"af_1000", 4}, {"af_1250", 5}, {"af_1750", 6}, {"af_2000", 7}, {"af_fallback", 254} };
constexpr ZclWriteLookup kLk_42[] = { {"continuous", 0}, {"flashes", 1} };
constexpr ZclAttrRow kRows0[] = { {0x001C, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x004A, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0051, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0055, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x0067, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x006F, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0100, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x000E, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0x001C, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x004A, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x0051, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x0055, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x0067, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x006F, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x0100, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x000E, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap1), 2);
constexpr ZclAttrRow kRows2[] = { {0x001C, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x004A, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x0051, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x0055, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0067, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x006F, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x0100, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x000E, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap2), 3);
constexpr ZclAttrRow kRows3[] = { {0x4003, "power_on_behavior", 1, kLk_24, sizeof(kLk_24) / sizeof(kLk_24[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genOnOff", &kMap3), 1);
constexpr ZclAttrRow kRows4[] = { {0x10DC, "relay_mode", 1, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0])} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x152F};
constexpr FzConverter kFzA4 = on_endpoint(zcl_attr_fz("genOnOff", &kMap4), 1);
constexpr ZclAttrRow kRows5[] = { {0x1002, "allow_double_click", 1, nullptr, 0, kZclAttrFlagBool}, {0x2001, "led_indicator_on_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2002, "led_indicator_on_h"}, {0x2003, "led_indicator_on_s"}, {0x2004, "led_indicator_on_b"}, {0x2005, "led_indicator_off_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2006, "led_indicator_off_h"}, {0x2007, "led_indicator_off_s"}, {0x2008, "led_indicator_off_b"} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x152F};
constexpr FzConverter kFzA5 = on_endpoint(zcl_attr_fz("manuSpecificSDevices", &kMap5), 1);
constexpr ZclAttrRow kRows6[] = { {0x4003, "power_on_behavior", 1, kLk_24, sizeof(kLk_24) / sizeof(kLk_24[0])} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = on_endpoint(zcl_attr_fz("genOnOff", &kMap6), 2);
constexpr ZclAttrRow kRows7[] = { {0x10DC, "relay_mode", 1, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0])} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x152F};
constexpr FzConverter kFzA7 = on_endpoint(zcl_attr_fz("genOnOff", &kMap7), 2);
constexpr ZclAttrRow kRows8[] = { {0x1002, "allow_double_click", 1, nullptr, 0, kZclAttrFlagBool}, {0x2001, "led_indicator_on_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2002, "led_indicator_on_h"}, {0x2003, "led_indicator_on_s"}, {0x2004, "led_indicator_on_b"}, {0x2005, "led_indicator_off_enable", 1, nullptr, 0, kZclAttrFlagBool}, {0x2006, "led_indicator_off_h"}, {0x2007, "led_indicator_off_s"}, {0x2008, "led_indicator_off_b"} };
constexpr ZclAttrMap kMap8{kRows8, sizeof(kRows8) / sizeof(kRows8[0]), 0x152F};
constexpr FzConverter kFzA8 = on_endpoint(zcl_attr_fz("manuSpecificSDevices", &kMap8), 2);
constexpr ZclAttrRow kRows9[] = { {0x1003, "child_lock", 1, nullptr, 0, kZclAttrFlagBool}, {0x4100, "power_profile", 1, kLk_40, sizeof(kLk_40) / sizeof(kLk_40[0])}, {0x2009, "led_indication_type", 1, kLk_42, sizeof(kLk_42) / sizeof(kLk_42[0])} };
constexpr ZclAttrMap kMap9{kRows9, sizeof(kRows9) / sizeof(kRows9[0]), 0x152F};
constexpr FzConverter kFzA9 = zcl_attr_fz("manuSpecificSDevices", &kMap9);
constexpr ZclAttrRow kRows10[] = { {0x000D, "serial_number", 1, kLk_39, sizeof(kLk_39) / sizeof(kLk_39[0])} };
constexpr ZclAttrMap kMap10{kRows10, sizeof(kRows10) / sizeof(kRows10[0]), 0x0000};
constexpr FzConverter kFzA10 = zcl_attr_fz("genBasic", &kMap10);
constexpr ZclAttrRow kRows11[] = { {0x4101, "neutral_presence", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap11{kRows11, sizeof(kRows11) / sizeof(kRows11[0]), 0x0000};
constexpr FzConverter kFzA11 = zcl_attr_fz("manuSpecificSDevices", &kMap11);
constexpr ZclAttrRow kRows12[] = { {0x0000, "resets_count"} };
constexpr ZclAttrMap kMap12{kRows12, sizeof(kRows12) / sizeof(kRows12[0]), 0x0000};
constexpr FzConverter kFzA12 = zcl_attr_fz("haDiagnostic", &kMap12);
constexpr ZclAttrRow kRows13[] = { {0x1001, "uptime"}, {0x1002, "button_clicks_count_1"}, {0x1003, "button_clicks_count_2"}, {0x1004, "button_clicks_count_3"}, {0x1005, "relay_switches_count_1"}, {0x1006, "relay_switches_count_2"} };
constexpr ZclAttrMap kMap13{kRows13, sizeof(kRows13) / sizeof(kRows13[0]), 0x152F};
constexpr FzConverter kFzA13 = zcl_attr_fz("haDiagnostic", &kMap13);
constexpr ZclWriteSpec kSpec0{"power_on_behavior", 0x4003, 0x30, 0x0000, kLk_24, sizeof(kLk_24) / sizeof(kLk_24[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOff", 0x0006, &kSpec0);
constexpr ZclWriteSpec kSpec1{"relay_mode", 0x10DC, 0x10, 0x152F, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOff", 0x0006, &kSpec1);
constexpr ZclWriteSpec kSpec2{"allow_double_click", 0x1002, 0x10, 0x152F, kLk_28, sizeof(kLk_28) / sizeof(kLk_28[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA2 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec2);
constexpr ZclWriteSpec kSpec3{"led_indicator_on_enable", 0x2001, 0x10, 0x152F, kLk_28, sizeof(kLk_28) / sizeof(kLk_28[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA3 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec3);
constexpr ZclWriteSpec kSpec4{"led_indicator_on_h", 0x2002, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec4);
constexpr ZclWriteSpec kSpec5{"led_indicator_on_s", 0x2003, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec5);
constexpr ZclWriteSpec kSpec6{"led_indicator_on_b", 0x2004, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec6);
constexpr ZclWriteSpec kSpec7{"led_indicator_off_enable", 0x2005, 0x10, 0x152F, kLk_28, sizeof(kLk_28) / sizeof(kLk_28[0]), ::zhc::generic::kZclWriteBinaryLower};
constexpr TzConverter kTzA7 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec7);
constexpr ZclWriteSpec kSpec8{"led_indicator_off_h", 0x2006, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA8 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec8);
constexpr ZclWriteSpec kSpec9{"led_indicator_off_s", 0x2007, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA9 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec9);
constexpr ZclWriteSpec kSpec10{"led_indicator_off_b", 0x2008, 0x20, 0x152F, nullptr, 0};
constexpr TzConverter kTzA10 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec10);
constexpr ZclWriteSpec kSpec11{"child_lock", 0x1003, 0x10, 0x152F, kLk_28, sizeof(kLk_28) / sizeof(kLk_28[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA11 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec11);
constexpr ZclWriteSpec kSpec12{"power_profile", 0x4100, 0x30, 0x152F, kLk_41, sizeof(kLk_41) / sizeof(kLk_41[0])};
constexpr TzConverter kTzA12 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec12);
constexpr ZclWriteSpec kSpec13{"led_indication_type", 0x2009, 0x30, 0x152F, kLk_42, sizeof(kLk_42) / sizeof(kLk_42[0])};
constexpr TzConverter kTzA13 = zcl_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec13);
constexpr const char* kV_action[] = { "hold_switch_1", "hold_switch_2", "single_switch_1", "single_switch_2", "double_switch_1", "double_switch_2" };
constexpr const char* kV_power_on_behavior_switch_1[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_relay_mode_switch_1[] = { "control_relay", "decoupled" };
constexpr const char* kV_power_on_behavior_switch_2[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_relay_mode_switch_2[] = { "control_relay", "decoupled" };
constexpr const char* kV_power_profile[] = { "quick", "af_250", "af_500", "af_750", "af_1000", "af_1250", "af_1750", "af_2000", "af_fallback" };
constexpr const char* kV_led_indication_type[] = { "continuous", "flashes" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,   // cover endpoint (sdevices.fz.cover_position_tilt: 100 - lift); kept from before W6-T6b
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
    &kFzA7,
    &kFzA8,
    &kFzA9,
    &kFzA10,
    &kFzA11,
    &kFzA12,
    &kFzA13,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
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
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state
constexpr Expose kExp[] = {
    // The cover is the `cover` endpoint's: state_cover / position_cover (z2m e.cover_position on endpoint cover).
    {"state_cover", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position_cover", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0]), ExposeCategory::Diagnostic},
    {"state_switch_1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_switch_1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_switch_1, sizeof(kV_power_on_behavior_switch_1) / sizeof(kV_power_on_behavior_switch_1[0]), ExposeCategory::Config},
    {"relay_mode_switch_1", ExposeType::Enum, Access::StateSet, nullptr, "Decoupled mode", kV_relay_mode_switch_1, sizeof(kV_relay_mode_switch_1) / sizeof(kV_relay_mode_switch_1[0]), ExposeCategory::State},
    {"allow_double_click_switch_1", ExposeType::Binary, Access::StateSet, nullptr, "Allow detection of double clicks, may introduce delay in reaction when enabled", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_enable_switch_1", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in ON state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_h_switch_1", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_on_s_switch_1", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_on_b_switch_1", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in ON state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"led_indicator_off_enable_switch_1", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in OFF state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_off_h_switch_1", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_off_s_switch_1", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_off_b_switch_1", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in OFF state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"state_switch_2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_switch_2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_switch_2, sizeof(kV_power_on_behavior_switch_2) / sizeof(kV_power_on_behavior_switch_2[0]), ExposeCategory::Config},
    {"relay_mode_switch_2", ExposeType::Enum, Access::StateSet, nullptr, "Decoupled mode", kV_relay_mode_switch_2, sizeof(kV_relay_mode_switch_2) / sizeof(kV_relay_mode_switch_2[0]), ExposeCategory::State},
    {"allow_double_click_switch_2", ExposeType::Binary, Access::StateSet, nullptr, "Allow detection of double clicks, may introduce delay in reaction when enabled", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_enable_switch_2", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in ON state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_on_h_switch_2", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_on_s_switch_2", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in ON state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_on_b_switch_2", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in ON state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"led_indicator_off_enable_switch_2", ExposeType::Binary, Access::StateSet, nullptr, "Is LED indicator enabled in OFF state", nullptr, 0, ExposeCategory::State},
    {"led_indicator_off_h_switch_2", ExposeType::Numeric, Access::StateSet, "°", "Hue of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 359, 0},
    {"led_indicator_off_s_switch_2", ExposeType::Numeric, Access::StateSet, nullptr, "Saturation of LED in OFF state", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"led_indicator_off_b_switch_2", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of LED in OFF state", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enable child lock to prevent manual button operation", nullptr, 0, ExposeCategory::State},
    {"serial_number", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"neutral_presence", ExposeType::Binary, Access::State, nullptr, "Neutral wire presence status", nullptr, 0, ExposeCategory::State},
    {"power_profile", ExposeType::Enum, Access::StateSet, nullptr, "Power Profile when neutral wire is absent: quick mode is for fastest device response; anti-flicker (af) modes have different polling intervals (in ms). Anti-flicker fallback mode is the safest one: device will fall back to it automatically if unstable behavior has been detected in more responsive mode", kV_power_profile, sizeof(kV_power_profile) / sizeof(kV_power_profile[0]), ExposeCategory::State},
    {"led_indication_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of LED indication (ignored in cover controller mode). Either continuous light, or short flashes", kV_led_indication_type, sizeof(kV_led_indication_type) / sizeof(kV_led_indication_type[0]), ExposeCategory::State},
    {"resets_count", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Number of resets", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "s", "(telemetry) Device uptime, in seconds", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_2", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 2", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_3", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 3", nullptr, 0, ExposeCategory::Diagnostic},
    {"relay_switches_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total toggle count of relay 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"relay_switches_count_2", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total toggle count of relay 2", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0012}, {2, 0x0006}, {2, 0x0012}, {1, 0xFCCF}, {1, 0x0B05},
    // Cover mode (endpoint 3): z2m binds these only after a genBasic deviceEnabled read shows cover mode; the
    // hub cannot branch on the read, so they are the last 2 rows and optional (W6-T7a fix 1): a device in
    // switch mode may refuse them without aborting the configure. {3, 0x0102} predates W6-T6b, {3, 0xFCCF} is new.
    {3, 0x0102}, {3, 0xFCCF} };
constexpr std::uint8_t kOptionalBinds = 2;   // the two endpoint-3 rows above
constexpr std::uint8_t kRead0[] = { 0x12, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x0D, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead4[] = { 0xDC, 0x10 };
constexpr std::uint8_t kRead5[] = { 0xDC, 0x10 };
constexpr std::uint8_t kRead6[] = { 0x02, 0x10, 0x01, 0x20, 0x02, 0x20, 0x03, 0x20, 0x04, 0x20, 0x05, 0x20, 0x06, 0x20, 0x07, 0x20, 0x08, 0x20, 0x03, 0x10 };
constexpr std::uint8_t kRead7[] = { 0x02, 0x10, 0x01, 0x20, 0x02, 0x20, 0x03, 0x20, 0x04, 0x20, 0x05, 0x20, 0x06, 0x20, 0x07, 0x20, 0x08, 0x20 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 3, 0x0000, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 2, 0x0006, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x152F},
    {ConfigStepOp::Read, 2, 0x0006, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x152F},
    {ConfigStepOp::Read, 1, 0xFCCF, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x152F},
    {ConfigStepOp::Read, 2, 0xFCCF, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x152F},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"switch_1", 1}, {"switch_2", 2}, {"cover", 3} };
constexpr const char* kSkip[] = { "action", "button_clicks_count_1", "button_clicks_count_2", "button_clicks_count_3", "child_lock", "led_indication_type", "neutral_presence", "power_profile", "relay_switches_count_1", "relay_switches_count_2", "resets_count", "serial_number", "uptime" };
constexpr const char* kModels[] = { "SBDV-00200" };

}  // namespace

extern const PreparedDefinition kDef_SBDV_00200{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBDV-00200", .vendor="Sber",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]), .bindings_optional_count=kOptionalBinds,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::sber
