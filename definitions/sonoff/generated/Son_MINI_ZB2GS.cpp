// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZB2GS dual-channel relay — per-channel hand port (z2m v26.139.0 parity).
// z2m-source: sonoff.ts #MINI-ZB2GS
//   m.deviceEndpoints({l1: 1, l2: 2}), sonoffExtend.externalSwitchActions({endpointNames: [l1, l2]}),
//   m.onOff({endpointNames: [l1, l2]}), externalSwitchTriggerMode({endpointNames: [l1, l2]}),
//   detachRelayModeControl(2), inchingControlSet({endpointNames: [l1, l2]}), m.binary network_indicator / turbo_mode /
//   delayed_power_on_state_channel_1 (l1) / _2 (l2), m.numeric delayed_power_on_time (l1, l2),
//   programmableStepperSequence(1..4); configure as in zb2gs.hpp.
//
// Per channel: state_lN, power_on_behavior_lN, external_trigger_mode_lN, inching_control_set_lN (the channel byte of the
// protocolData record is 1 for l2),
// delayed_power_on_state_channel_1_l1 / _2_l2, delayed_power_on_time_lN; device-wide (bare):
// network_indicator, turbo_mode, detach_relay_mode (object, see ewelink.hpp), programmable_stepper_seq1..4 (objects). The external
// switch's actions carry the channel in the value, as z2m: toggle_l1, double_click_l2, … (the
// genOnOff toggle command plus 0xFC11 attribute 0x0028 2 double_click / 3 long_press / 4 switch_on /
// 5 switch_off; z2m gates the attribute on firmware >= 1.1.2 — older firmware never sends it).
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/sonoff/zb2gs.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
namespace z = ::zhc::sonoff::zb2gs;
const FzConverter* const kFz_MINI_ZB2GS[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandToggle,
    &z::kFzRelayAction,
    &s::kFzEwelinkMiniZb2gs,
    &s::kFzEwStepper,
};
const TzConverter* const kTz_MINI_ZB2GS[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &s::kTzEwTriggerMode,
    &s::kTzEwNetworkIndicator,
    &s::kTzEwTurboMode,
    &s::kTzEwDelayedState1,
    &s::kTzEwDelayedState2,
    &s::kTzEwDelayedTime,
    &s::kTzEwDetach,
    &s::kTzEwInchingChannels,
    &s::kTzEwStepper[0], &s::kTzEwStepper[1], &s::kTzEwStepper[2], &s::kTzEwStepper[3],
};
constexpr const char* kModels_MINI_ZB2GS[] = { "MINI-ZB2GS" };
constexpr const char* kSkip_MINI_ZB2GS[] = { "network_indicator", "turbo_mode", "detach_relay_mode",
                                             "programmable_stepper_seq1", "programmable_stepper_seq2", "programmable_stepper_seq3",
                                             "programmable_stepper_seq4" };
constexpr Expose kExposes_MINI_ZB2GS[] = {
    z::kActionExpose,
    ZHC_ZB2GS_CHANNEL("l1"), ZHC_ZB2GS_CHANNEL("l2"),
    ZHC_EW_DETACH_EXPOSE("detach_relay_outlet1, detach_relay_outlet2"),
    ZHC_EW_INCHING_EXPOSE_SFX("inching_control_set_l1", "3599.5", "_l1"), ZHC_EW_INCHING_EXPOSE_SFX("inching_control_set_l2", "3599.5", "_l2"),
    {"network_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "Network indicator settings, turn off/on the blue online status network indicator.", nullptr, 0,
     ExposeCategory::Config},
    {"turbo_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable Radio power turbo mode", nullptr, 0,
     ExposeCategory::Config},
    ZHC_ZB2GS_DELAYED_STATES,
    ZHC_EW_STEPPER_EXPOSE("1"), ZHC_EW_STEPPER_EXPOSE("2"), ZHC_EW_STEPPER_EXPOSE("3"), ZHC_EW_STEPPER_EXPOSE("4"),
};
}  // namespace

extern const PreparedDefinition kDef_MINI_ZB2GS{
    .zigbee_models=kModels_MINI_ZB2GS, .zigbee_models_count=sizeof(kModels_MINI_ZB2GS)/sizeof(kModels_MINI_ZB2GS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZB2GS", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_MINI_ZB2GS, .exposes_count=sizeof(kExposes_MINI_ZB2GS)/sizeof(kExposes_MINI_ZB2GS[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZB2GS, .from_zigbee_count=sizeof(kFz_MINI_ZB2GS)/sizeof(kFz_MINI_ZB2GS[0]),
    .to_zigbee=kTz_MINI_ZB2GS, .to_zigbee_count=sizeof(kTz_MINI_ZB2GS)/sizeof(kTz_MINI_ZB2GS[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=z::kBindings, .bindings_count=sizeof(z::kBindings)/sizeof(z::kBindings[0]),
    .reports=z::kReports, .reports_count=sizeof(z::kReports)/sizeof(z::kReports[0]),
    .config_steps=z::kSteps, .config_steps_count=sizeof(z::kSteps)/sizeof(z::kSteps[0]),
    .endpoint_map       = z::kEndpoints,
    .endpoint_map_count = sizeof(z::kEndpoints)/sizeof(z::kEndpoints[0]),
    .endpoint_skip_keys=kSkip_MINI_ZB2GS, .endpoint_skip_keys_count=sizeof(kSkip_MINI_ZB2GS)/sizeof(kSkip_MINI_ZB2GS[0]),
    .endpoint_action_value_suffix = true,   // action toggle_l1 / long_press_l2 (z2m postfixWithEndpointName)
};

}  // namespace zhc::devices::sonoff
