// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZB2GS dual-channel relay — per-channel hand port (z2m v26.139.0 parity).
// z2m-source: sonoff.ts #MINI-ZB2GS
//   m.deviceEndpoints({l1: 1, l2: 2}), sonoffExtend.externalSwitchActions({endpointNames: [l1, l2]}),
//   m.onOff({endpointNames: [l1, l2]}), externalSwitchTriggerMode({endpointNames: [l1, l2]}),
//   detachRelayModeControl(2), inchingControlSet, m.binary network_indicator / turbo_mode /
//   delayed_power_on_state_channel_1 (l1) / _2 (l2), m.numeric delayed_power_on_time (l1, l2),
//   programmableStepperSequence; configure binds genOnOff + 0xFC11 and reports onOff {1, 1800, 0}
//   and externalTriggerMode {0, 3600, 1} on both endpoints.
//
// Per channel: state_lN, power_on_behavior_lN, external_trigger_mode_lN,
// delayed_power_on_state_channel_1_l1 / _2_l2, delayed_power_on_time_lN; device-wide (bare):
// network_indicator, turbo_mode, detach_relay_outlet1 / 2 (see ewelink.hpp). The external
// switch's actions carry the channel in the value, as z2m: toggle_l1, double_click_l2, … (the
// genOnOff toggle command plus 0xFC11 attribute 0x0028 2 double_click / 3 long_press / 4 switch_on /
// 5 switch_off; z2m gates the attribute on firmware >= 1.1.2 — older firmware never sends it).
// Not ported: inching_control_set (one set-only command per channel with control + time + mode),
// programmable_stepper_seq1-4 (composites), the configure-time reads.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kRelayActions_MINI_ZB2GS[] = {
    {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5},
};
constexpr ::zhc::generic::ZclAttrRow kActionRows_MINI_ZB2GS[] = {
    { 0x0028, "action", 1, kRelayActions_MINI_ZB2GS,
      sizeof(kRelayActions_MINI_ZB2GS)/sizeof(kRelayActions_MINI_ZB2GS[0]) },
};
constexpr ::zhc::generic::ZclAttrMap kActionMap_MINI_ZB2GS{
    kActionRows_MINI_ZB2GS, sizeof(kActionRows_MINI_ZB2GS)/sizeof(kActionRows_MINI_ZB2GS[0]) };
constexpr FzConverter kFzRelayAction_MINI_ZB2GS =
    ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kActionMap_MINI_ZB2GS);   // 0xFC11

const FzConverter* const kFz_MINI_ZB2GS[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandToggle,
    &kFzRelayAction_MINI_ZB2GS,
    &::zhc::sonoff::kFzEwelinkMiniZb2gs,
};
const TzConverter* const kTz_MINI_ZB2GS[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::sonoff::kTzEwTriggerMode,
    &::zhc::sonoff::kTzEwNetworkIndicator,
    &::zhc::sonoff::kTzEwTurboMode,
    &::zhc::sonoff::kTzEwDelayedState1,
    &::zhc::sonoff::kTzEwDelayedState2,
    &::zhc::sonoff::kTzEwDelayedTime,
    &::zhc::sonoff::kTzEwDetach1,
    &::zhc::sonoff::kTzEwDetach2,
};
constexpr const char* kModels_MINI_ZB2GS[] = { "MINI-ZB2GS" };

constexpr ::zhc::EndpointLabel kEndpoints_MINI_ZB2GS[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_MINI_ZB2GS[] = { "network_indicator", "turbo_mode", "detach_relay_outlet1",
                                             "detach_relay_outlet2" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kTrigger = ::zhc::sonoff::kEwTriggerModeValues;
constexpr const char* kActionOpts_MINI_ZB2GS[] = {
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
constexpr Expose kExposes_MINI_ZB2GS[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)",
     kActionOpts_MINI_ZB2GS, sizeof(kActionOpts_MINI_ZB2GS)/sizeof(kActionOpts_MINI_ZB2GS[0])},
    CHANNEL("l1"), CHANNEL("l2"),
    {"detach_relay_outlet1", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable detach relay.", nullptr, 0,
     ExposeCategory::Config},
    {"detach_relay_outlet2", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable detach relay.", nullptr, 0,
     ExposeCategory::Config},
    {"network_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "Network indicator settings, turn off/on the blue online status network indicator.", nullptr, 0,
     ExposeCategory::Config},
    {"turbo_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable Radio power turbo mode", nullptr, 0,
     ExposeCategory::Config},
    {"delayed_power_on_state_channel_1_l1", ExposeType::Binary, Access::StateSet, nullptr,
     "Delayed Power-on State(Channel 1)", nullptr, 0, ExposeCategory::Config},
    {"delayed_power_on_state_channel_2_l2", ExposeType::Binary, Access::StateSet, nullptr,
     "Delayed Power-on State(Channel 2)", nullptr, 0, ExposeCategory::Config},
};
#undef CHANNEL

constexpr BindingSpec kBindings_MINI_ZB2GS[] = {
    {1, 0x0006},
    {1, 0xFC11},
    {2, 0x0006},
    {2, 0xFC11},
};
constexpr ReportingSpec kReports_MINI_ZB2GS[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    {1, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
    {2, 0xFC11, 0x0016, 0x20, 0, 3600, 1, 0},
};

}  // namespace

extern const PreparedDefinition kDef_MINI_ZB2GS{
    .zigbee_models=kModels_MINI_ZB2GS, .zigbee_models_count=sizeof(kModels_MINI_ZB2GS)/sizeof(kModels_MINI_ZB2GS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZB2GS", .vendor="Sonoff",
    .meta=nullptr, .exposes=kExposes_MINI_ZB2GS, .exposes_count=sizeof(kExposes_MINI_ZB2GS)/sizeof(kExposes_MINI_ZB2GS[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZB2GS, .from_zigbee_count=sizeof(kFz_MINI_ZB2GS)/sizeof(kFz_MINI_ZB2GS[0]),
    .to_zigbee=kTz_MINI_ZB2GS, .to_zigbee_count=sizeof(kTz_MINI_ZB2GS)/sizeof(kTz_MINI_ZB2GS[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MINI_ZB2GS, .bindings_count=sizeof(kBindings_MINI_ZB2GS)/sizeof(kBindings_MINI_ZB2GS[0]),
    .reports=kReports_MINI_ZB2GS, .reports_count=sizeof(kReports_MINI_ZB2GS)/sizeof(kReports_MINI_ZB2GS[0]),
    .endpoint_map       = kEndpoints_MINI_ZB2GS,
    .endpoint_map_count = sizeof(kEndpoints_MINI_ZB2GS)/sizeof(kEndpoints_MINI_ZB2GS[0]),
    .endpoint_skip_keys=kSkip_MINI_ZB2GS, .endpoint_skip_keys_count=sizeof(kSkip_MINI_ZB2GS)/sizeof(kSkip_MINI_ZB2GS[0]),
    .endpoint_action_value_suffix = true,   // action toggle_l1 / long_press_l2 (z2m postfixWithEndpointName)
};

}  // namespace zhc::devices::sonoff
