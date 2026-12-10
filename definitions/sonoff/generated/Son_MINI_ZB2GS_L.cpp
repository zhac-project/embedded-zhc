// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZB2GS-L dual-channel relay — per-channel hand port (z2m v26.139.0 parity).
// Zigbee dual-channel smart switch
// z2m-source: sonoff.ts #MINI-ZB2GS-L
//   as MINI-ZB2GS without inching, network_indicator, turbo_mode and the stepper sequence:
//   m.deviceEndpoints({l1: 1, l2: 2}), externalSwitchActions, m.onOff({endpointNames: [l1, l2]}),
//   externalSwitchTriggerMode, detachRelayModeControl(2), delayed_power_on_state_channel_1 (l1) / _2 (l2),
//   delayed_power_on_time (l1, l2); configure as in zb2gs.hpp.
//
// Keys and actions as MINI-ZB2GS (state_lN, power_on_behavior_lN, external_trigger_mode_lN,
// delayed_power_on_*, detach_relay_mode (object, W6-T7c3); actions toggle_l1, double_click_l2, …).
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/sonoff/zb2gs.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
namespace z = ::zhc::sonoff::zb2gs;
const FzConverter* const kFz_MINI_ZB2GS_L[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandToggle,
    &z::kFzRelayAction,
    &s::kFzEwelinkMiniZb2gsL,
};
const TzConverter* const kTz_MINI_ZB2GS_L[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &s::kTzEwTriggerMode,
    &s::kTzEwDelayedState1,
    &s::kTzEwDelayedState2,
    &s::kTzEwDelayedTime,
    &s::kTzEwDetach,
};
constexpr const char* kModels_MINI_ZB2GS_L[] = { "MINI-ZB2GS-L" };
constexpr const char* kSkip_MINI_ZB2GS_L[] = { "detach_relay_mode" };
constexpr Expose kExposes_MINI_ZB2GS_L[] = {
    z::kActionExpose,
    ZHC_ZB2GS_CHANNEL("l1"), ZHC_ZB2GS_CHANNEL("l2"),
    ZHC_EW_DETACH_EXPOSE("detach_relay_outlet1, detach_relay_outlet2"),
    ZHC_ZB2GS_DELAYED_STATES,
};
}  // namespace

extern const PreparedDefinition kDef_MINI_ZB2GS_L{
    .zigbee_models=kModels_MINI_ZB2GS_L, .zigbee_models_count=sizeof(kModels_MINI_ZB2GS_L)/sizeof(kModels_MINI_ZB2GS_L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZB2GS-L", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_MINI_ZB2GS_L, .exposes_count=sizeof(kExposes_MINI_ZB2GS_L)/sizeof(kExposes_MINI_ZB2GS_L[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZB2GS_L, .from_zigbee_count=sizeof(kFz_MINI_ZB2GS_L)/sizeof(kFz_MINI_ZB2GS_L[0]),
    .to_zigbee=kTz_MINI_ZB2GS_L, .to_zigbee_count=sizeof(kTz_MINI_ZB2GS_L)/sizeof(kTz_MINI_ZB2GS_L[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=z::kBindings, .bindings_count=sizeof(z::kBindings)/sizeof(z::kBindings[0]),
    .reports=z::kReports, .reports_count=sizeof(z::kReports)/sizeof(z::kReports[0]),
    .config_steps=z::kStepsL, .config_steps_count=sizeof(z::kStepsL)/sizeof(z::kStepsL[0]),
    .endpoint_map       = z::kEndpoints,
    .endpoint_map_count = sizeof(z::kEndpoints)/sizeof(z::kEndpoints[0]),
    .endpoint_skip_keys=kSkip_MINI_ZB2GS_L, .endpoint_skip_keys_count=sizeof(kSkip_MINI_ZB2GS_L)/sizeof(kSkip_MINI_ZB2GS_L[0]),
    .endpoint_action_value_suffix = true,   // action toggle_l1 / long_press_l2 (z2m postfixWithEndpointName)
};

}  // namespace zhc::devices::sonoff
