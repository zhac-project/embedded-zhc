// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shelly Gen4 switch-input decoders (She_Gen4_W5.cpp), for the other Gen4 definitions: z2m fzLocal
// switch_inputs_events / one_switch_input_events (genOnOff on / off / toggle -> action input_N_<on|off|toggle>),
// *_scene_events (genScenes recall -> input_N_<single|double|triple|hold|toggle>) and switch_input_type
// (genOnOffSwitchCfg switchType toggle 0 / momentary 1 -> switch_type[_swN]). N comes from the endpoint's "swN"
// label in the definition's endpoint_map; an endpoint without one publishes nothing (z2m shellyInputNumber).
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::shelly {

extern const FzConverter kFzShellyInputOn;
extern const FzConverter kFzShellyInputOff;
extern const FzConverter kFzShellyInputToggle;
extern const FzConverter kFzShellyInputScene;
extern const FzConverter kFzShellySwitchType;
// Shelly RPC writers (z2m shellyRpcSend, She_Gen4_W5.cpp): switch_type -> Input.SetConfig {type} (tzLocal.
// switch_input_type), power_on_behavior -> Switch.SetConfig {initial_state} per socket (PowerstripPowerOnBehavior).
// txCtl then 40-character data chunks on 0xFC01, endpoint 239, APS profile 0xC001.
extern const TzConverter kTzShellySwitchType;
extern const TzConverter kTzShellyPowerOnBehavior;

}  // namespace zhc::devices::shelly
