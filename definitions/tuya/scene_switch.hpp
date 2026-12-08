// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya TS0726 switch-with-scene family (z2m TS0726_* in tuya.ts):
//   kFzTuyaSceneAction    — fzLocal.TS0726_action: genOnOff commandTuyaAction (0xFD), any value, publishes
//                           action "scene_<endpoint>".
//   kFz/kTzTuyaSwitchMode — tuyaSwitchMode (m.enumLookup) / tzLocal.TS0726_switch_mode: manuSpecificTuya3
//                           (0xE001) attr 0xD020 enum8 {switch: 0, scene: 1}.
//   kFz/kTzTuyaIndicatorNoneRelayPos — tuyaFz.indicator_mode_none_relay_pos /
//                           tuyaTz.backlight_indicator_mode_none_relay_pos (indicator_mode key) and the TS0726
//                           m.enumLookup: genOnOff tuyaBacklightMode 0x8001 enum8 {none: 0, relay: 1, pos: 2}.
// Header-only, as tuya/scene_button.hpp: its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: tuya.ts #TS0726_1_gang (fzLocal.TS0726_action, tzLocal.TS0726_switch_mode),
//             lib/tuya.ts tuyaSwitchMode / indicator_mode_none_relay_pos.

#include <cstdint>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::tuya {

inline constexpr const char* kSceneActions[] = {
    "scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6", "scene_7", "scene_8" };

inline bool fz_tuya_scene_action(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                 RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0xFD) return false;
    if (msg.src_endpoint < 1 || msg.src_endpoint > sizeof(kSceneActions) / sizeof(kSceneActions[0])) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = kSceneActions[msg.src_endpoint - 1];
    out.put("action", v);
    return true;
}

inline constexpr FzConverter kFzTuyaSceneAction{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0xFD,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = &fz_tuya_scene_action },
    .user_config       = nullptr,
};

inline constexpr ::zhc::generic::ZclWriteLookup kSwitchModeLut[] = { {"switch", 0}, {"scene", 1} };
inline constexpr ::zhc::generic::ZclAttrRow kSwitchModeRows[] = { {0xD020, "switch_mode", 1, kSwitchModeLut, 2} };
inline constexpr ::zhc::generic::ZclAttrMap kSwitchModeMap{kSwitchModeRows, 1};
inline constexpr ::zhc::generic::ZclWriteSpec kSwitchModeSpec{"switch_mode", 0xD020, 0x30, 0, kSwitchModeLut, 2};
// 0xE001 is "manuSpecificTuya2" in the library's cluster names (upstream manuSpecificTuya3).
inline constexpr FzConverter kFzTuyaSwitchMode = ::zhc::generic::zcl_attr_fz("manuSpecificTuya2", &kSwitchModeMap);
inline constexpr TzConverter kTzTuyaSwitchMode =
    ::zhc::generic::zcl_write_tz("manuSpecificTuya2", 0xE001, &kSwitchModeSpec);

inline constexpr ::zhc::generic::ZclWriteLookup kIndicatorNrpLut[] = { {"none", 0}, {"relay", 1}, {"pos", 2} };
inline constexpr ::zhc::generic::ZclAttrRow kIndicatorNrpRows[] = { {0x8001, "indicator_mode", 1, kIndicatorNrpLut, 3} };
inline constexpr ::zhc::generic::ZclAttrMap kIndicatorNrpMap{kIndicatorNrpRows, 1};
inline constexpr ::zhc::generic::ZclWriteSpec kIndicatorNrpSpec{"indicator_mode", 0x8001, 0x30, 0, kIndicatorNrpLut, 3};
inline constexpr FzConverter kFzTuyaIndicatorNoneRelayPos = ::zhc::generic::zcl_attr_fz("genOnOff", &kIndicatorNrpMap);
inline constexpr TzConverter kTzTuyaIndicatorNoneRelayPos =
    ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kIndicatorNrpSpec);

}  // namespace zhc::tuya
