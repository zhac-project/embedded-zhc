// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// SONOFF ZBM5-1C / ZBM5-2C / ZBM5-3C wall switches. z2m has one definition per gang count, zigbeeModel
// ["ZBM5-nC-120", "ZBM5-nC-80/86"] with the 80/86 as a white label; the hub keeps a definition for
// each model ID (Son_ZBM5_nC_120.cpp, Son_ZBM5_nC_80_86.cpp, one Zigbee model id each) and both take their tables from here.
//
// z2m-source: sonoff.ts #ZBM5-1C-120 / #ZBM5-2C-120 / #ZBM5-3C-120
//   m.deviceEndpoints({l1: 1, l2: 2[, l3: 3]}) (not on the 1C),
//   m.commandsOnOff({commands: ["toggle"], endpointNames, bind: false}), m.onOff({endpointNames}),
//   m.enumLookup device_work_mode (0xFC11 deviceWorkMode, STATE_GET), m.binary network_indicator
//   (networkLed), sonoffExtend.detachRelayModeControl(n); the definition's configure binds genOnOff on every channel
//   and 0xFC11 on endpoint 1, reports onOff {1, 1800 / 1805 / 1810, 0}, and reads genOnOff [0x0000, 0x4003] on every
//   channel and 0xFC11 [0x0010, 0x0018, 0x0019] on endpoint 1; m.onOff's configure then reports onOff {MIN, MAX, 1} =
//   {0, 65000, 1} on every channel (index.ts:296 runs the definition's first, so the extend's entry is the final one: it is
//   the only one sent here) and reads onOff / startUpOnOff again; device_work_mode and network_indicator add 0x0018 / 0x0001.
//
// state_lN, power_on_behavior_lN; bare device_work_mode, network_indicator, detach_relay_mode
// (z2m's object, see ewelink.hpp); action toggle_lN. The 1C is one gang without a label map: bare keys, action "toggle".

#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::sonoff::zbm5 {

inline constexpr const FzConverter* kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandToggle,
    &kFzEwelinkZbm5,
};
inline constexpr const TzConverter* kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzEwNetworkIndicator,
    &kTzEwDetach,
};
inline constexpr const char* kSkip[] = { "device_work_mode", "network_indicator", "detach_relay_mode" };
inline constexpr EndpointLabel kEndpoints2[] = { {"l1", 1}, {"l2", 2} };
inline constexpr EndpointLabel kEndpoints3[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
inline constexpr const char* kActions2[] = { "toggle_l1", "toggle_l2" };
inline constexpr const char* kActions3[] = { "toggle_l1", "toggle_l2", "toggle_l3" };

#define ZBM5_CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, \
     ::zhc::generic::kPowerOnBehaviorValues, \
     sizeof(::zhc::generic::kPowerOnBehaviorValues) / sizeof(::zhc::generic::kPowerOnBehaviorValues[0]), \
     ExposeCategory::Config}
#define ZBM5_DEVICE(actions) \
    {"device_work_mode", ExposeType::Enum, Access::State, nullptr, \
     "The device runs as a Zigbee End device or Zigbee router.", kEwDeviceWorkModeValues, \
     sizeof(kEwDeviceWorkModeValues) / sizeof(kEwDeviceWorkModeValues[0])}, \
    {"network_indicator", ExposeType::Binary, Access::StateSet, nullptr, \
     "Network indicator settings, turn off/on the blue online status network indicator.", nullptr, 0, \
     ExposeCategory::Config}, \
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", actions, \
     sizeof(actions) / sizeof(actions[0])}
inline constexpr Expose kExposes2[] = {
    ZBM5_CHANNEL("l1"), ZBM5_CHANNEL("l2"), ZBM5_DEVICE(kActions2),
    ZHC_EW_DETACH_EXPOSE("detach_relay_outlet1, detach_relay_outlet2"),
};
inline constexpr Expose kExposes3[] = {
    ZBM5_CHANNEL("l1"), ZBM5_CHANNEL("l2"), ZBM5_CHANNEL("l3"), ZBM5_DEVICE(kActions3),
    ZHC_EW_DETACH_EXPOSE("detach_relay_outlet1, detach_relay_outlet2, detach_relay_outlet3"),
};
#undef ZBM5_CHANNEL
#undef ZBM5_DEVICE

// One gang: bare keys (no EndpointLabel map).
inline constexpr const char* kActions1[] = { "toggle" };
inline constexpr Expose kExposes1[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::generic::kPowerOnBehaviorValues,
     sizeof(::zhc::generic::kPowerOnBehaviorValues) / sizeof(::zhc::generic::kPowerOnBehaviorValues[0]), ExposeCategory::Config},
    {"device_work_mode", ExposeType::Enum, Access::State, nullptr, "The device runs as a Zigbee End device or Zigbee router.",
     kEwDeviceWorkModeValues, sizeof(kEwDeviceWorkModeValues) / sizeof(kEwDeviceWorkModeValues[0])},
    {"network_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "Network indicator settings, turn off/on the blue online status network indicator.", nullptr, 0, ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions1,
     sizeof(kActions1) / sizeof(kActions1[0])},
    ZHC_EW_DETACH_EXPOSE("detach_relay_outlet1"),
};

inline constexpr BindingSpec kBindings1[] = { {1, 0x0006}, {1, 0xFC11} };
inline constexpr BindingSpec kBindings2[] = { {1, 0x0006}, {1, 0xFC11}, {2, 0x0006} };
inline constexpr BindingSpec kBindings3[] = { {1, 0x0006}, {1, 0xFC11}, {2, 0x0006}, {3, 0x0006} };
// m.onOff {MIN, MAX, 1}: the final report on every channel (it replaces the definition's {1, 1800 / 1805 / 1810, 0}).
inline constexpr ReportingSpec kReports1[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
inline constexpr ReportingSpec kReports2[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
inline constexpr ReportingSpec kReports3[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
// The reads: genOnOff [onOff, startUpOnOff] on every channel, 0xFC11 [faultCode, deviceWorkMode, detachRelayMode2] and
// networkLed / deviceWorkMode on every endpoint that lists 0xFC11 (m.binary / m.enumLookup without endpointName).
inline constexpr ConfigStep kSteps1[] = {
    ew_read<0x0000, 0x4003>(0x0006), ew_read<0x0010, 0x0018, 0x0019>(), ew_read_every<0x0001, 0x0018>(),
};
inline constexpr ConfigStep kSteps2[] = {
    ew_read<0x0000, 0x4003>(0x0006), ew_read<0x0010, 0x0018, 0x0019>(), ew_read_every<0x0001, 0x0018>(),
    ew_read<0x0000, 0x4003>(0x0006, 0, 2),
};
inline constexpr ConfigStep kSteps3[] = {
    ew_read<0x0000, 0x4003>(0x0006), ew_read<0x0010, 0x0018, 0x0019>(), ew_read_every<0x0001, 0x0018>(),
    ew_read<0x0000, 0x4003>(0x0006, 0, 2), ew_read<0x0000, 0x4003>(0x0006, 0, 3),
};

}  // namespace zhc::sonoff::zbm5
