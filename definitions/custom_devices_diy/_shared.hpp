// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Converters of z2m's custom_devices_diy.ts fzLocal / tzLocal that more than one
// definition uses (ptvo firmwares, DNCKAT switches; diyruz.ts imports the ptvo ones).
//
// z2m-source: zigbee-herdsman-converters/src/devices/custom_devices_diy.ts
#pragma once

#include <cstddef>

#include "zhc/runtime/definition.hpp"

namespace zhc::custom_devices_diy {

// fzLocal.ptvo_switch_analog_input: genAnalogInput presentValue on endpoint N
// published as `lN`, rounded to 3 decimals. The key carries the endpoint itself,
// so a def with an endpoint map lists l1..lN in endpoint_skip_keys. (z2m's extra
// `<unit>_lN` / `device_lN` keys from the description attribute are not ported.)
extern const FzConverter kFzPtvoAnalogInput;
// The same with z2m's description attribute (genAnalogInput 0x001C, "<unit>,<device id>") honoured:
// `device_lN` = the id, `<name>_lN` = the value rounded to 1 decimal (3 for A / pf below 1, 2 for the
// mcpm / ncpm particle units), name by z2m's unit lookup (C temperature, % humidity, V voltage, A current,
// W power, Wh energy, …) or `val<unit>` for a numeric unit. (The brightness_lN branch for endpoints with a
// genLevelCtrl cluster is not ported: a converter does not know an endpoint's clusters.)
extern const FzConverter kFzPtvoAnalogInputDescribed;

// fzLocal.ptvo_multistate_action: genMultistateInput presentValue
// {0 release, 1 single, 2 double, 3 tripple, 4 hold} -> `action`; with
// endpoint_action_value_suffix the value carries the endpoint (`single_l1`).
extern const FzConverter kFzPtvoMultistateAction;

// tzLocal.ptvo_switch_analog_input, keys l1 .. l8: presentValue (single float)
// written to genAnalogInput on endpoint N. kTzPtvoAnalogInput[N - 1] is `lN`.
inline constexpr std::size_t kPtvoChannels = 8;
extern const TzConverter kTzPtvoAnalogInput[kPtvoChannels];

// fzLocal.DNCKAT_S00X_buttons: a genOnOff onOff report is also a button event,
// 1 -> `release`, 0 -> `hold` (suffixed per endpoint: `release_left`).
extern const FzConverter kFzDnckatButtons;

}  // namespace zhc::custom_devices_diy
