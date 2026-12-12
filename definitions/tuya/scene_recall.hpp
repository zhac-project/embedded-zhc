// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The two scene decoders of Tuya's non-DP scene switches (U86KCJ-ZP, TS0026), z2m tuya.ts fzLocal:
//   kFzScene65029{Last,First}{S2C,C2S} — scenes_recall_scene_65029 (tuya.ts:1903-1909): any cluster-specific frame on cluster 65029
//                           (0xFE05) publishes action `scene_<id>`, id = the frame's LAST byte (the model id 005f0c3b: its FIRST byte). z2m reads
//                           msg.data, the whole raw frame: here DecodedMessage::raw_data. A frame shorter than a ZCL header (3 bytes; 5 with the
//                           manufacturer bit) is not decoded by the library and publishes nothing; a global frame (attribute report) parses to an
//                           attributeReport in z2m whose data is no buffer (`scene_undefined`): nothing here. NO transaction filter (z2m has none).
//                           The frame's direction bit is whatever its first byte holds: one converter per direction.
//   kFzSceneRecall        — scene_recall (tuya.ts:1891-1901): genScenes commandRecall (0x05, body groupid u16 + sceneid u8) publishes `scene_<sceneid>`
//                           for any scene id (the generic kFzCommandRecall publishes `recall_<n>`, 0..15 only); `action_group` is added by dispatch
//                           (a group frame on genScenes, is_action_group_cluster). z2m starts with hasAlreadyProcessedMessage, so the same transaction
//                           number from the same endpoint within 10 s publishes nothing (tsn_deduped; meta.publishDuplicateTransaction turns it off).
// Header-only, as tuya/scene_switch.hpp and tuya/scene_button.hpp: its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: tuya.ts #U86KCJ-ZP, #TS0026 (fzLocal.scenes_recall_scene_65029, fzLocal.scene_recall).

#include <cstdint>
#include <cstdio>

#include "definitions/_generic/command_dedupe.hpp"
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::tuya {

// `self.user_config` != nullptr = the id is the frame's first byte (005f0c3b), else its last byte.
inline bool fz_scene_65029(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Only a cluster-specific frame reaches z2m as `raw` (its data the frame); a global one on 65029 parses to an attributeReport there (W6-H2, review M7).
    if (msg.raw_data.empty() || (msg.raw_data.front() & 0x03) != 0x01) return false;
    const bool first = self.user_config != nullptr;
    const unsigned id = first ? msg.raw_data.front() : msg.raw_data.back();
    char buf[12];
    const int w = std::snprintf(buf, sizeof buf, "scene_%u", id);
    const char* s = w > 0 ? ctx.alloc_str(buf, static_cast<std::size_t>(w)) : nullptr;
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put("action", v);
}

inline constexpr std::uint32_t kScene65029Types = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse) |
                                                  type_bit(MessageType::Read) | type_bit(MessageType::Write) |
                                                  type_bit(MessageType::Command) | type_bit(MessageType::Raw);
inline constexpr int kScene65029FirstByte = 1;
inline constexpr FzConverter scene_65029_fz(Direction d, const void* first) {
    return FzConverter{ .family = FrameFamily::Zcl, .cluster = "65029", .type_mask = kScene65029Types,
                        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
                        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = d,
                        .fn = { .zcl_fn = fz_scene_65029 }, .user_config = first };
}
inline constexpr FzConverter kFzScene65029LastS2C  = scene_65029_fz(Direction::ServerToClient, nullptr);
inline constexpr FzConverter kFzScene65029LastC2S  = scene_65029_fz(Direction::ClientToServer, nullptr);
inline constexpr FzConverter kFzScene65029FirstS2C = scene_65029_fz(Direction::ServerToClient, &kScene65029FirstByte);
inline constexpr FzConverter kFzScene65029FirstC2S = scene_65029_fz(Direction::ClientToServer, &kScene65029FirstByte);

inline bool fz_scene_recall(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Body: groupid u16 LE, sceneid u8 (a longer body, a transition time, is ignored: z2m reads sceneid only).
    if (msg.raw_body.size() < 3) return false;
    char buf[12];
    const int w = std::snprintf(buf, sizeof buf, "scene_%u", static_cast<unsigned>(msg.raw_body[2]));
    const char* s = w > 0 ? ctx.alloc_str(buf, static_cast<std::size_t>(w)) : nullptr;
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put("action", v);
}

inline constexpr FzConverter kFzSceneRecall{
    .family            = FrameFamily::Zcl,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x05,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = ::zhc::generic::tsn_deduped<fz_scene_recall> },
    .user_config       = nullptr,
};

}  // namespace zhc::tuya
