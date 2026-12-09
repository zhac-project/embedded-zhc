// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Yokis MTV300E-UP — Remote dimmer with timer 300W.
// T6b-yokis: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: yokis.ts #MTV300E-UP.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yokis {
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
constexpr ZclWriteLookup kLk_2[] = { {"seconds", 0}, {"minutes", 1} };
constexpr ZclWriteLookup kLk_4[] = { {"timer", 0}, {"staircase", 1}, {"pulse", 2} };
constexpr ZclWriteLookup kLk_9[] = { {"previous", 0}, {"off", 1}, {"on", 2}, {"infinite", 3} };
constexpr ZclWriteLookup kLk_12[] = { {"last_state", 0}, {"off", 1}, {"on", 2}, {"blink", 3} };
constexpr ZclWriteLookup kLk_18[] = { {"unknown", 0}, {"push_button", 1}, {"switch", 2}, {"relay", 3}, {"fp_in", 4} };
constexpr ZclWriteLookup kLk_20[] = { {"nc", 0}, {"no", 1} };
constexpr ZclAttrRow kRows0[] = { {0x0001, "prev_state", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("manuSpecificYokisLightControl", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0002, "on_timer"}, {0x0005, "enable_pre_on_delay", 1, nullptr, 0, kZclAttrFlagBool}, {0x0004, "pre_on_delay"}, {0x0009, "enable_pre_off_delay", 1, nullptr, 0, kZclAttrFlagBool}, {0x0008, "pre_off_delay"}, {0x000A, "pulse_duration"}, {0x000B, "time_type", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x000C, "long_on_duration"}, {0x000D, "operating_mode", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])}, {0x0014, "enable_stop_announce", 1, nullptr, 0, kZclAttrFlagBool}, {0x0013, "stop_announce_time"}, {0x0015, "enable_deaf", 1, nullptr, 0, kZclAttrFlagBool}, {0x001A, "deaf_blink_amount"}, {0x001B, "deaf_blink_time"}, {0x0016, "enable_blink", 1, nullptr, 0, kZclAttrFlagBool}, {0x0017, "blink_amount"}, {0x0018, "blink_on_time"}, {0x0019, "blink_off_time"}, {0x001C, "state_after_blink", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x001D, "enable_nc_command", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x132D};
constexpr FzConverter kFzA1 = zcl_attr_fz("manuSpecificYokisLightControl", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0001, "power_failure_mode", 1, kLk_12, sizeof(kLk_12) / sizeof(kLk_12[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x132D};
constexpr FzConverter kFzA2 = zcl_attr_fz("manuSpecificYokisSubSystem", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0000, "current_position"}, {0x0001, "memory_position"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("manuSpecificYokisDimmer", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x0002, "enable_ramp_up", 1, nullptr, 0, kZclAttrFlagBool}, {0x0003, "ramp_up"}, {0x0004, "enable_ramp_down", 1, nullptr, 0, kZclAttrFlagBool}, {0x0005, "ramp_down"}, {0x0006, "ramp_continuous_time"}, {0x0007, "step_up"}, {0x0008, "low_dim_limit"}, {0x0009, "high_dim_limit"}, {0x000C, "nightlight_starting_delay"}, {0x000D, "nightlight_starting_brightness"}, {0x000E, "nightlight_ending_brightness"}, {0x000F, "nightlight_ramp_time"}, {0x0010, "nightlight_on_time"}, {0x0011, "favorite_position_1"}, {0x0012, "favorite_position_2"}, {0x0013, "favorite_position_3"}, {0x0014, "step_controller_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x0015, "memory_position_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x0016, "step_down"}, {0x0017, "step_continuous"}, {0x0018, "step_nightlight"} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x132D};
constexpr FzConverter kFzA4 = zcl_attr_fz("manuSpecificYokisDimmer", &kMap4);
constexpr ZclAttrRow kRows5[] = { {0x0000, "input_mode", 1, kLk_18, sizeof(kLk_18) / sizeof(kLk_18[0])}, {0x0001, "contact_mode", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x132D};
constexpr FzConverter kFzA5 = zcl_attr_fz("manuSpecificYokisInput", &kMap5);
constexpr ZclAttrRow kRows6[] = { {0x0002, "last_local_command_state", 1, nullptr, 0, kZclAttrFlagBool}, {0x0003, "last_bp_connect_state", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = zcl_attr_fz("manuSpecificYokisInput", &kMap6);
constexpr ZclAttrRow kRows7[] = { {0x0001, "enable_short_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0002, "enable_long_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0003, "long_press_duration"}, {0x0004, "time_between_press"}, {0x0005, "enable_R12M_long_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0006, "enable_local_config_lock", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x132D};
constexpr FzConverter kFzA7 = zcl_attr_fz("manuSpecificYokisEntryConfigurator", &kMap7);
constexpr ZclWriteSpec kSpec0{"on_timer", 0x0002, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec0);
constexpr ZclWriteSpec kSpec1{"enable_pre_on_delay", 0x0005, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec1);
constexpr ZclWriteSpec kSpec2{"pre_on_delay", 0x0004, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec2);
constexpr ZclWriteSpec kSpec3{"enable_pre_off_delay", 0x0009, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA3 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec3);
constexpr ZclWriteSpec kSpec4{"pre_off_delay", 0x0008, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec4);
constexpr ZclWriteSpec kSpec5{"pulse_duration", 0x000A, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec5);
constexpr ZclWriteSpec kSpec6{"time_type", 0x000B, 0x30, 0x132D, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])};
constexpr TzConverter kTzA6 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec6);
constexpr ZclWriteSpec kSpec7{"long_on_duration", 0x000C, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec7);
constexpr ZclWriteSpec kSpec8{"operating_mode", 0x000D, 0x30, 0x132D, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA8 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec8);
constexpr ZclWriteSpec kSpec9{"enable_stop_announce", 0x0014, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA9 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec9);
constexpr ZclWriteSpec kSpec10{"stop_announce_time", 0x0013, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA10 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec10);
constexpr ZclWriteSpec kSpec11{"enable_deaf", 0x0015, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA11 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec11);
constexpr ZclWriteSpec kSpec12{"deaf_blink_amount", 0x001A, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA12 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec12);
constexpr ZclWriteSpec kSpec13{"deaf_blink_time", 0x001B, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA13 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec13);
constexpr ZclWriteSpec kSpec14{"enable_blink", 0x0016, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA14 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec14);
constexpr ZclWriteSpec kSpec15{"blink_amount", 0x0017, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA15 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec15);
constexpr ZclWriteSpec kSpec16{"blink_on_time", 0x0018, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA16 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec16);
constexpr ZclWriteSpec kSpec17{"blink_off_time", 0x0019, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA17 = type_range_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec17);
constexpr ZclWriteSpec kSpec18{"state_after_blink", 0x001C, 0x30, 0x132D, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])};
constexpr TzConverter kTzA18 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec18);
constexpr ZclWriteSpec kSpec19{"enable_nc_command", 0x001D, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA19 = zcl_write_tz("manuSpecificYokisLightControl", 0xFC06, &kSpec19);
constexpr ZclWriteSpec kSpec20{"power_failure_mode", 0x0001, 0x30, 0x132D, kLk_12, sizeof(kLk_12) / sizeof(kLk_12[0])};
constexpr TzConverter kTzA20 = zcl_write_tz("manuSpecificYokisSubSystem", 0xFC04, &kSpec20);
constexpr ZclWriteSpec kSpec21{"enable_ramp_up", 0x0002, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA21 = zcl_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec21);
constexpr ZclWriteSpec kSpec22{"ramp_up", 0x0003, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA22 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec22);
constexpr ZclWriteSpec kSpec23{"enable_ramp_down", 0x0004, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA23 = zcl_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec23);
constexpr ZclWriteSpec kSpec24{"ramp_down", 0x0005, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA24 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec24);
constexpr ZclWriteSpec kSpec25{"ramp_continuous_time", 0x0006, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA25 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec25);
constexpr ZclWriteSpec kSpec26{"step_up", 0x0007, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA26 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec26);
constexpr ZclWriteSpec kSpec27{"low_dim_limit", 0x0008, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA27 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec27);
constexpr ZclWriteSpec kSpec28{"high_dim_limit", 0x0009, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA28 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec28);
constexpr ZclWriteSpec kSpec29{"nightlight_starting_delay", 0x000C, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA29 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec29);
constexpr ZclWriteSpec kSpec30{"nightlight_starting_brightness", 0x000D, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA30 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec30);
constexpr ZclWriteSpec kSpec31{"nightlight_ending_brightness", 0x000E, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA31 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec31);
constexpr ZclWriteSpec kSpec32{"nightlight_ramp_time", 0x000F, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA32 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec32);
constexpr ZclWriteSpec kSpec33{"nightlight_on_time", 0x0010, 0x23, 0x132D, nullptr, 0};
constexpr TzConverter kTzA33 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec33);
constexpr ZclWriteSpec kSpec34{"favorite_position_1", 0x0011, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA34 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec34);
constexpr ZclWriteSpec kSpec35{"favorite_position_2", 0x0012, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA35 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec35);
constexpr ZclWriteSpec kSpec36{"favorite_position_3", 0x0013, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA36 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec36);
constexpr ZclWriteSpec kSpec37{"step_controller_mode", 0x0014, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA37 = zcl_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec37);
constexpr ZclWriteSpec kSpec38{"memory_position_mode", 0x0015, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA38 = zcl_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec38);
constexpr ZclWriteSpec kSpec39{"step_down", 0x0016, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA39 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec39);
constexpr ZclWriteSpec kSpec40{"step_continuous", 0x0017, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA40 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec40);
constexpr ZclWriteSpec kSpec41{"step_nightlight", 0x0018, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA41 = type_range_write_tz("manuSpecificYokisDimmer", 0xFC07, &kSpec41);
constexpr ZclWriteSpec kSpec42{"input_mode", 0x0000, 0x30, 0x132D, kLk_18, sizeof(kLk_18) / sizeof(kLk_18[0])};
constexpr TzConverter kTzA42 = zcl_write_tz("manuSpecificYokisInput", 0xFC02, &kSpec42);
constexpr ZclWriteSpec kSpec43{"contact_mode", 0x0001, 0x10, 0x132D, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])};
constexpr TzConverter kTzA43 = zcl_write_tz("manuSpecificYokisInput", 0xFC02, &kSpec43);
constexpr ZclWriteSpec kSpec44{"enable_short_press", 0x0001, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA44 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec44);
constexpr ZclWriteSpec kSpec45{"enable_long_press", 0x0002, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA45 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec45);
constexpr ZclWriteSpec kSpec46{"long_press_duration", 0x0003, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA46 = type_range_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec46);
constexpr ZclWriteSpec kSpec47{"time_between_press", 0x0004, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA47 = type_range_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec47);
constexpr ZclWriteSpec kSpec48{"enable_R12M_long_press", 0x0005, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA48 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec48);
constexpr ZclWriteSpec kSpec49{"enable_local_config_lock", 0x0006, 0x10, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA49 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec49);
constexpr const char* kV_time_type[] = { "seconds", "minutes" };
constexpr const char* kV_operating_mode[] = { "timer", "staircase", "pulse" };
constexpr const char* kV_state_after_blink[] = { "previous", "off", "on", "infinite" };
constexpr const char* kV_power_failure_mode[] = { "last_state", "off", "on", "blink" };
constexpr const char* kV_input_mode[] = { "unknown", "push_button", "switch", "relay", "fp_in" };
constexpr const char* kV_contact_mode[] = { "nc", "no" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,   // m.light brightness — kept from before W6-T6b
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
    &::zhc::generic::kTzBrightness,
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
    &kTzA15,
    &kTzA16,
    &kTzA17,
    &kTzA18,
    &kTzA19,
    &kTzA20,
    &kTzA21,
    &kTzA22,
    &kTzA23,
    &kTzA24,
    &kTzA25,
    &kTzA26,
    &kTzA27,
    &kTzA28,
    &kTzA29,
    &kTzA30,
    &kTzA31,
    &kTzA32,
    &kTzA33,
    &kTzA34,
    &kTzA35,
    &kTzA36,
    &kTzA37,
    &kTzA38,
    &kTzA39,
    &kTzA40,
    &kTzA41,
    &kTzA42,
    &kTzA43,
    &kTzA44,
    &kTzA45,
    &kTzA46,
    &kTzA47,
    &kTzA48,
    &kTzA49,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"prev_state", ExposeType::Binary, Access::State, nullptr, "Indicate the previous state before action", nullptr, 0, ExposeCategory::Diagnostic},
    {"on_timer", ExposeType::Numeric, Access::StateSet, "s", "Define the ON embedded timer duration in seconds. A `0` value will deactivate the timer", nullptr, 0, ExposeCategory::Config, 0, 3600, 1},
    {"enable_pre_on_delay", ExposeType::Binary, Access::StateSet, nullptr, "Enable (`0x01`) / Disable (`0x00`) PreOn delay", nullptr, 0, ExposeCategory::Config},
    {"pre_on_delay", ExposeType::Numeric, Access::StateSet, "s", "Define the PreOn embedded delay in seconds", nullptr, 0, ExposeCategory::Config, 0, 3600, 1},
    {"enable_pre_off_delay", ExposeType::Binary, Access::StateSet, nullptr, "Enable (`0x01`) / Disable (`0x00`) PreOff delay", nullptr, 0, ExposeCategory::Config},
    {"pre_off_delay", ExposeType::Numeric, Access::StateSet, "s", "Define the PreOff embedded delay in seconds", nullptr, 0, ExposeCategory::Config, 0, 3600, 1},
    {"pulse_duration", ExposeType::Numeric, Access::StateSet, "ms", "Set the value of ON pulse length", nullptr, 0, ExposeCategory::Config, 20, 65534, 1},
    {"time_type", ExposeType::Enum, Access::StateSet, nullptr, "Indicates the current Type of time selected that will be used during push button configuration:\n        - 0x00 -> Seconds\n        - 0x01 -> Minutes", kV_time_type, sizeof(kV_time_type) / sizeof(kV_time_type[0]), ExposeCategory::Config},
    {"long_on_duration", ExposeType::Numeric, Access::StateSet, "s", "Set the value of the LONG ON embedded timer in seconds", nullptr, 0, ExposeCategory::Config, 0, 4233600, 1},
    {"operating_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicates the operating mode", kV_operating_mode, sizeof(kV_operating_mode) / sizeof(kV_operating_mode[0]), ExposeCategory::Config},
    {"enable_stop_announce", ExposeType::Binary, Access::StateSet, nullptr, "Enable (`0x01`) / Disable (`0x00`) the announcement before turning OFF", nullptr, 0, ExposeCategory::Config},
    {"stop_announce_time", ExposeType::Numeric, Access::StateSet, "s", "Time before goes off after the stop announce blinking. (In seconds)", nullptr, 0, ExposeCategory::Config, 0, 4233600, 1},
    {"enable_deaf", ExposeType::Binary, Access::StateSet, nullptr, "Enable (`0x01`) / Disable (`0x00`) Deaf Actions", nullptr, 0, ExposeCategory::Config},
    {"deaf_blink_amount", ExposeType::Numeric, Access::StateSet, nullptr, "Define number of blink to do when receiving the DEAF action. One blink is considered as one ON step followed by one OFF step", nullptr, 0, ExposeCategory::Config, 0, 20, 1},
    {"deaf_blink_time", ExposeType::Numeric, Access::StateSet, nullptr, "Define duration of a blink ON (In millisecond)", nullptr, 0, ExposeCategory::Config, 100, 20000, 1},
    {"enable_blink", ExposeType::Binary, Access::StateSet, nullptr, "Enable (`0x01`) / Disable (`0x00`) Blink  Actions", nullptr, 0, ExposeCategory::Config},
    {"blink_amount", ExposeType::Numeric, Access::StateSet, nullptr, "Number of blinks done when receiving the corresponding order. One blink is considered as one ON step followed by one OFF step", nullptr, 0, ExposeCategory::Config, 0, 20, 1},
    {"blink_on_time", ExposeType::Numeric, Access::StateSet, nullptr, "Duration for the ON time on a blink period (In millisecond)", nullptr, 0, ExposeCategory::Config, 0, 4233600, 1},
    {"blink_off_time", ExposeType::Numeric, Access::StateSet, nullptr, "Duration for the OFF time on a blink period (In millisecond)", nullptr, 0, ExposeCategory::Config, 0, 4233600, 1},
    {"state_after_blink", ExposeType::Enum, Access::StateSet, nullptr, "Indicate which state must be apply after a blink sequence", kV_state_after_blink, sizeof(kV_state_after_blink) / sizeof(kV_state_after_blink[0]), ExposeCategory::Config},
    {"enable_nc_command", ExposeType::Binary, Access::StateSet, nullptr, "Define the output relay as Normally close", nullptr, 0, ExposeCategory::Config},
    {"power_failure_mode", ExposeType::Enum, Access::StateSet, nullptr, "Define the device behavior after power failure", kV_power_failure_mode, sizeof(kV_power_failure_mode) / sizeof(kV_power_failure_mode[0]), ExposeCategory::Config},
    {"current_position", ExposeType::Numeric, Access::State, nullptr, "This attribute defines the current position, in %", nullptr, 0, ExposeCategory::Diagnostic},
    {"memory_position", ExposeType::Numeric, Access::State, nullptr, "This attribute defines the memory position, in %", nullptr, 0, ExposeCategory::Diagnostic},
    {"enable_ramp_up", ExposeType::Binary, Access::StateSet, nullptr, "This attribute defines if a ramp up should be used or not", nullptr, 0, ExposeCategory::Config},
    {"ramp_up", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the time taken during the ramp up in ms", nullptr, 0, ExposeCategory::Config, 0, 86400000, 1000},
    {"enable_ramp_down", ExposeType::Binary, Access::StateSet, nullptr, "This attribute defines if a ramp down should be used or not", nullptr, 0, ExposeCategory::Config},
    {"ramp_down", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the time taken during the ramp down in ms", nullptr, 0, ExposeCategory::Config, 0, 86400000, 1000},
    {"ramp_continuous_time", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the time taken during the ramp loop in ms", nullptr, 0, ExposeCategory::Config, 0, 86400000, 1000},
    {"step_up", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of each step during a dimming up. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"low_dim_limit", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of the low dim limit, used during a dimming loop, on a long press for example. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"high_dim_limit", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of the high dim limit, used during a dimming loop, on a long press for example. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"nightlight_starting_delay", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the time before the nightlight begin. This value is set in seconds", nullptr, 0, ExposeCategory::Config},
    {"nightlight_starting_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the dimming value at the start of the nightlight. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"nightlight_ending_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the dimming value at the last step of the nightlight. This attribute must be lower than 0x000D : Nightlight starting brightness. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"nightlight_ramp_time", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the ramp duration of the nightlight. The ramp is running after the end of the starting delay and until the ending bright is reached. This value is set in seconds", nullptr, 0, ExposeCategory::Config, 0, 86400000, 10},
    {"nightlight_on_time", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the total duration of the nightlight. It must not be lower than 0x000F : Nightlight ramp time. This value is set in seconds", nullptr, 0, ExposeCategory::Config, 0, 4233600, 10},
    {"favorite_position_1", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of the favorite position 1. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"favorite_position_2", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of the favorite position 2. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"favorite_position_3", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of the favorite position 3. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"step_controller_mode", ExposeType::Binary, Access::StateSet, nullptr, "This attribute enables or disables the 2-step controller mode. This mode enable product to run without any ramp before and after ON or OFF. It acts like a relay", nullptr, 0, ExposeCategory::Config},
    {"memory_position_mode", ExposeType::Binary, Access::StateSet, nullptr, "This attribute enables or disables the memory position mode at first push button release", nullptr, 0, ExposeCategory::Config},
    {"step_down", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of each step during a dimming down. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"step_continuous", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of each step during a dimming loop. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"step_nightlight", ExposeType::Numeric, Access::StateSet, nullptr, "This attribute defines the value of each step during the ramp down of the nightlight mode. This value is set in %", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"input_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicate how the input should be handled", kV_input_mode, sizeof(kV_input_mode) / sizeof(kV_input_mode[0]), ExposeCategory::Config},
    {"contact_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicate the contact nature of the entry", kV_contact_mode, sizeof(kV_contact_mode) / sizeof(kV_contact_mode[0]), ExposeCategory::Config},
    {"last_local_command_state", ExposeType::Binary, Access::State, nullptr, "Indicate the last known state of the local BP", nullptr, 0, ExposeCategory::Diagnostic},
    {"last_bp_connect_state", ExposeType::Binary, Access::State, nullptr, "Indicate the last known state of the Bp connect", nullptr, 0, ExposeCategory::Diagnostic},
    {"enable_short_press", ExposeType::Binary, Access::StateSet, nullptr, "Use to enable short press action", nullptr, 0, ExposeCategory::Config},
    {"enable_long_press", ExposeType::Binary, Access::StateSet, nullptr, "Use to enable long press action", nullptr, 0, ExposeCategory::Config},
    {"long_press_duration", ExposeType::Numeric, Access::StateSet, "ms", "Define long Press duration in milliseconds", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"time_between_press", ExposeType::Numeric, Access::StateSet, "ms", "Define the maximum time between 2 press to keep in a sequence (In milliseconds)", nullptr, 0, ExposeCategory::Config, 100, 600, 1},
    {"enable_R12M_long_press", ExposeType::Binary, Access::StateSet, nullptr, "Enable R12M Long Press action", nullptr, 0, ExposeCategory::Config},
    {"enable_local_config_lock", ExposeType::Binary, Access::StateSet, nullptr, "Disable local configuration", nullptr, 0, ExposeCategory::Config},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0A, 0x40, 0x0B, 0x40, 0x0C, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0300, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr const char* kModels[] = { "MTV300E-UP" };

}  // namespace

extern const PreparedDefinition kDef_MTV300E_UP{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MTV300E-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::yokis
