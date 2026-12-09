// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya TS0726 scene switches (QA QAT42Z1/Z2/Z3): m.actionEnumLookup over genOnOff
// commandTuyaAction (0xFD, body {value u8, data}) with actionLookup {button: 0} and
// buttonLookup {"1_up": 4, "1_down": 1, "2_up": 5, "2_down": 2, "3_up": 6, "3_down": 3}:
// value 0 on endpoint N publishes action "button_" + the buttonLookup name of N. Any other
// value or endpoint is not in the lookups (z2m getFromLookupByValue throws: nothing published).
// Header-only: a small header of its own so its users do not rebuild every includer of
// tuya/_shared.hpp.
// z2m-source: qa.ts #QAT42Z1, lib/modernExtend.ts actionEnumLookup.

#include <cstdint>

#include "zhc/runtime/definition.hpp"

namespace zhc::tuya {

inline constexpr const char* kSceneButtonActions[] = {
    "button_1_up", "button_1_down", "button_2_up", "button_2_down", "button_3_up", "button_3_down" };

inline bool fz_tuya_scene_button(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                 RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0xFD) return false;
    const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
    if (msg.raw_data.size() < hdr + 1 || msg.raw_data[hdr] != 0) return false;
    // endpoint -> kSceneButtonActions index (endpoint 1 = 1_down … 6 = 3_up).
    constexpr std::int8_t kByEndpoint[] = {-1, 1, 3, 5, 0, 2, 4};
    if (msg.src_endpoint >= sizeof(kByEndpoint) || kByEndpoint[msg.src_endpoint] < 0) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = kSceneButtonActions[kByEndpoint[msg.src_endpoint]];
    out.put("action", v);
    return true;
}

inline constexpr FzConverter kFzTuyaSceneButton{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0xFD,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = &fz_tuya_scene_button },
    .user_config       = nullptr,
};

}  // namespace zhc::tuya
