// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// SONOFF MINI-ZB2GS / MINI-ZB2GS-L dual-channel relays: the tables the two definitions share (Son_MINI_ZB2GS.cpp,
// Son_MINI_ZB2GS_L.cpp). z2m-source: sonoff.ts #MINI-ZB2GS (:11975) / #MINI-ZB2GS-L (:12063).
//
// Configure as z2m. The definition's: on both endpoints bind genOnOff + 0xFC11, report onOff {1, 1800, 0} and
// externalTriggerMode {0, 3600, 1}, read genOnOff [onOff, startUpOnOff] and 0xFC11 [0x0014, 0x0015, 0x0016] (+ 0x0019 on endpoint
// 1). m.onOff({endpointNames: [l1, l2]})'s configure then reports onOff {MIN, MAX, 1} = {0, 65000, 1} on both (index.ts:296 runs the
// definition's first: the extend's entry is the final one, and the only one sent here) and reads onOff / startUpOnOff again.
// m.binary network_indicator / turbo_mode (MINI-ZB2GS only, no endpointName) read 0x0001 / 0x0012 on every endpoint that lists the
// cluster.

#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::sonoff::zb2gs {

// externalSwitchActions: the genOnOff toggle command (kFzCommandToggle) plus 0xFC11 attribute 0x0028 (z2m gates it on firmware >=
// 1.1.2 / 1.0.5; older firmware never sends it).
inline constexpr ::zhc::generic::ZclWriteLookup kRelayActions[] = {
    {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5},
};
inline constexpr ::zhc::generic::ZclAttrRow kActionRows[] = {
    { 0x0028, "action", 1, kRelayActions, sizeof(kRelayActions) / sizeof(kRelayActions[0]) },
};
inline constexpr ::zhc::generic::ZclAttrMap kActionMap{ kActionRows, sizeof(kActionRows) / sizeof(kActionRows[0]) };
inline constexpr FzConverter kFzRelayAction = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kActionMap);   // 0xFC11

inline constexpr EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
inline constexpr const char* kActionOpts[] = {
    "toggle_l1", "toggle_l2", "double_click_l1", "double_click_l2", "long_press_l1", "long_press_l2",
    "switch_on_l1", "switch_on_l2", "switch_off_l1", "switch_off_l2",
};
inline constexpr Expose kActionExpose{ "action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)",
                                       kActionOpts, sizeof(kActionOpts) / sizeof(kActionOpts[0]) };
// state, power_on_behavior, external_trigger_mode and delayed_power_on_time of one channel.
#define ZHC_ZB2GS_CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::generic::kPowerOnBehaviorValues, \
     sizeof(::zhc::generic::kPowerOnBehaviorValues) / sizeof(::zhc::generic::kPowerOnBehaviorValues[0]), ExposeCategory::Config}, \
    {"external_trigger_mode_" l, ExposeType::Enum, Access::StateSet, nullptr, ZHC_EW_DESC_TRIGGER, ::zhc::sonoff::kEwTriggerModeValues, \
     sizeof(::zhc::sonoff::kEwTriggerModeValues) / sizeof(::zhc::sonoff::kEwTriggerModeValues[0]), ExposeCategory::Config}, \
    {"delayed_power_on_time_" l, ExposeType::Numeric, Access::StateSet, "seconds", "Delayed Power-on time", \
     nullptr, 0, ExposeCategory::Config, 5, 35995, 5, 1}   /* 0.5..3599.5 step 0.5 */
#define ZHC_ZB2GS_DELAYED_STATES \
    {"delayed_power_on_state_channel_1_l1", ExposeType::Binary, Access::StateSet, nullptr, \
     "Delayed Power-on State(Channel 1)", nullptr, 0, ExposeCategory::Config}, \
    {"delayed_power_on_state_channel_2_l2", ExposeType::Binary, Access::StateSet, nullptr, \
     "Delayed Power-on State(Channel 2)", nullptr, 0, ExposeCategory::Config}

inline constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0xFC11}, {2, 0x0006}, {2, 0xFC11} };
inline constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
    {2, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
};
inline constexpr ConfigStep kStepsL[] = {
    ew_read<0x0000, 0x4003>(0x0006), ew_read<0x0014, 0x0015, 0x0016, 0x0019>(),
    ew_read<0x0000, 0x4003>(0x0006, 0, 2), ew_read<0x0014, 0x0015, 0x0016>(0xFC11, 0, 2),
};
inline constexpr ConfigStep kSteps[] = {
    ew_read<0x0000, 0x4003>(0x0006), ew_read<0x0014, 0x0015, 0x0016, 0x0019>(),
    ew_read<0x0000, 0x4003>(0x0006, 0, 2), ew_read<0x0014, 0x0015, 0x0016>(0xFC11, 0, 2),
    ew_read_every<0x0001, 0x0012>(),
};

}  // namespace zhc::sonoff::zb2gs
