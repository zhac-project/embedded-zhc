// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZB2GS-L dual-channel relay — per-channel hand port (z2m v26.139.0 parity).
// Zigbee dual-channel smart switch
// z2m-source: sonoff.ts #MINI-ZB2GS-L
//   as MINI-ZB2GS without inching, network_indicator, turbo_mode and the stepper sequence:
//   m.deviceEndpoints({l1: 1, l2: 2}), externalSwitchActions, m.onOff({endpointNames: [l1, l2]}),
//   externalSwitchTriggerMode, detachRelayModeControl(2), delayed_power_on_state_channel_1 (l1) / _2 (l2),
//   delayed_power_on_time (l1, l2); configure binds genOnOff + 0xFC11 and reports onOff {1, 1800, 0}
//   and externalTriggerMode {0, 3600, 1} on both endpoints.
//
// Keys and actions as MINI-ZB2GS (state_lN, power_on_behavior_lN, external_trigger_mode_lN,
// delayed_power_on_*, detach_relay_outletN; actions toggle_l1, double_click_l2, …).
// Not ported: the configure-time reads.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kRelayActions_MINI_ZB2GS_L[] = {
    {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5},
};
constexpr ::zhc::generic::ZclAttrRow kActionRows_MINI_ZB2GS_L[] = {
    { 0x0028, "action", 1, kRelayActions_MINI_ZB2GS_L,
      sizeof(kRelayActions_MINI_ZB2GS_L)/sizeof(kRelayActions_MINI_ZB2GS_L[0]) },
};
constexpr ::zhc::generic::ZclAttrMap kActionMap_MINI_ZB2GS_L{
    kActionRows_MINI_ZB2GS_L, sizeof(kActionRows_MINI_ZB2GS_L)/sizeof(kActionRows_MINI_ZB2GS_L[0]) };
constexpr FzConverter kFzRelayAction_MINI_ZB2GS_L =
    ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kActionMap_MINI_ZB2GS_L);   // 0xFC11

const FzConverter* const kFz_MINI_ZB2GS_L[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandToggle,
    &kFzRelayAction_MINI_ZB2GS_L,
    &::zhc::sonoff::kFzEwelinkMiniZb2gsL,
};
const TzConverter* const kTz_MINI_ZB2GS_L[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::sonoff::kTzEwTriggerMode,
    &::zhc::sonoff::kTzEwDelayedState1,
    &::zhc::sonoff::kTzEwDelayedState2,
    &::zhc::sonoff::kTzEwDelayedTime,
    &::zhc::sonoff::kTzEwDetach1,
    &::zhc::sonoff::kTzEwDetach2,
};
constexpr const char* kModels_MINI_ZB2GS_L[] = { "MINI-ZB2GS-L" };

constexpr ::zhc::EndpointLabel kEndpoints_MINI_ZB2GS_L[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_MINI_ZB2GS_L[] = { "detach_relay_outlet1", "detach_relay_outlet2" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kTrigger = ::zhc::sonoff::kEwTriggerModeValues;
constexpr const char* kActionOpts_MINI_ZB2GS_L[] = {
    "toggle_l1", "toggle_l2", "double_click_l1", "double_click_l2", "long_press_l1", "long_press_l2",
    "switch_on_l1", "switch_on_l2", "switch_off_l1", "switch_off_l2",
};
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"external_trigger_mode_" l, ExposeType::Enum, Access::StateSet, nullptr, \
     "External trigger mode, which can be one of edge, pulse, following(off), following(on).", kTrigger, \
     sizeof(kTrigger) / sizeof(kTrigger[0]), ExposeCategory::Config}, \
    {"delayed_power_on_time_" l, ExposeType::Numeric, Access::StateSet, "seconds", "Delayed Power-on time", \
     nullptr, 0, ExposeCategory::Config, 0, 3600, 0}
constexpr Expose kExposes_MINI_ZB2GS_L[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)",
     kActionOpts_MINI_ZB2GS_L, sizeof(kActionOpts_MINI_ZB2GS_L)/sizeof(kActionOpts_MINI_ZB2GS_L[0])},
    CHANNEL("l1"), CHANNEL("l2"),
    {"detach_relay_outlet1", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable detach relay.", nullptr, 0,
     ExposeCategory::Config},
    {"detach_relay_outlet2", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable detach relay.", nullptr, 0,
     ExposeCategory::Config},
    {"delayed_power_on_state_channel_1_l1", ExposeType::Binary, Access::StateSet, nullptr,
     "Delayed Power-on State(Channel 1)", nullptr, 0, ExposeCategory::Config},
    {"delayed_power_on_state_channel_2_l2", ExposeType::Binary, Access::StateSet, nullptr,
     "Delayed Power-on State(Channel 2)", nullptr, 0, ExposeCategory::Config},
};
#undef CHANNEL

constexpr BindingSpec kBindings_MINI_ZB2GS_L[] = {
    {1, 0x0006},
    {1, 0xFC11},
    {2, 0x0006},
    {2, 0xFC11},
};
constexpr ReportingSpec kReports_MINI_ZB2GS_L[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    {1, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
    {2, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
};

}  // namespace

extern const PreparedDefinition kDef_MINI_ZB2GS_L{
    .zigbee_models=kModels_MINI_ZB2GS_L, .zigbee_models_count=sizeof(kModels_MINI_ZB2GS_L)/sizeof(kModels_MINI_ZB2GS_L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZB2GS-L", .vendor="Sonoff",
    .meta=nullptr, .exposes=kExposes_MINI_ZB2GS_L, .exposes_count=sizeof(kExposes_MINI_ZB2GS_L)/sizeof(kExposes_MINI_ZB2GS_L[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZB2GS_L, .from_zigbee_count=sizeof(kFz_MINI_ZB2GS_L)/sizeof(kFz_MINI_ZB2GS_L[0]),
    .to_zigbee=kTz_MINI_ZB2GS_L, .to_zigbee_count=sizeof(kTz_MINI_ZB2GS_L)/sizeof(kTz_MINI_ZB2GS_L[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MINI_ZB2GS_L, .bindings_count=sizeof(kBindings_MINI_ZB2GS_L)/sizeof(kBindings_MINI_ZB2GS_L[0]),
    .reports=kReports_MINI_ZB2GS_L, .reports_count=sizeof(kReports_MINI_ZB2GS_L)/sizeof(kReports_MINI_ZB2GS_L[0]),
    .endpoint_map       = kEndpoints_MINI_ZB2GS_L,
    .endpoint_map_count = sizeof(kEndpoints_MINI_ZB2GS_L)/sizeof(kEndpoints_MINI_ZB2GS_L[0]),
    .endpoint_skip_keys=kSkip_MINI_ZB2GS_L, .endpoint_skip_keys_count=sizeof(kSkip_MINI_ZB2GS_L)/sizeof(kSkip_MINI_ZB2GS_L[0]),
    .endpoint_action_value_suffix = true,   // action toggle_l1 / long_press_l2 (z2m postfixWithEndpointName)
};

}  // namespace zhc::devices::sonoff
