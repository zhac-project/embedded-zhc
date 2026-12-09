// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya U86KCJ-ZP — Smart 6 key scene wall switch (zigbeeModel HY0017, 005f0c3b).
// fzLocal.scenes_recall_scene_65029 (W6-H): any frame on cluster 65029 (0xFE05, raw or attributeReport) publishes
// action scene_<id>, id = the frame's last byte (005f0c3b: its first byte). z2m reads msg.data, the whole raw frame:
// here DecodedMessage::raw_data. A frame shorter than a ZCL header (3 bytes; 5 with the manufacturer bit) is not
// decoded by the library and publishes nothing. The two model ids differ in that byte, so they are two definitions.
// z2m-source: tuya.ts #U86KCJ-ZP
#include <cstdio>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::tuya {
namespace {

bool fz_scene_65029(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Only a cluster-specific frame reaches z2m as `raw` (its data the frame); a global one on 65029 parses to an
    // attributeReport there (W6-H2, review M7).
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
constexpr std::uint32_t kAnyType = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse) |
                                   type_bit(MessageType::Read) | type_bit(MessageType::Write) |
                                   type_bit(MessageType::Command) | type_bit(MessageType::Raw);
constexpr int kFirstByte = 1;
constexpr FzConverter scene_fz(Direction d, const void* first) {
    return FzConverter{ .family = FrameFamily::Zcl, .cluster = "65029", .type_mask = kAnyType,
                        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
                        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = d,
                        .fn = { .zcl_fn = fz_scene_65029 }, .user_config = first };
}
// The frame's direction bit is whatever its first byte holds: both directions.
constexpr FzConverter kFzLastS2C = scene_fz(Direction::ServerToClient, nullptr);
constexpr FzConverter kFzLastC2S = scene_fz(Direction::ClientToServer, nullptr);
constexpr FzConverter kFzFirstS2C = scene_fz(Direction::ServerToClient, &kFirstByte);
constexpr FzConverter kFzFirstC2S = scene_fz(Direction::ClientToServer, &kFirstByte);
const FzConverter* const kFzLast[] = { &kFzLastS2C, &kFzLastC2S };
const FzConverter* const kFzFirst[] = { &kFzFirstS2C, &kFzFirstC2S };

constexpr const char* kScenes[] = { "scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6" };
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kScenes,
     sizeof(kScenes) / sizeof(kScenes[0])},
};
constexpr const char* kModels[] = { "HY0017" };
constexpr const char* kModels005f[] = { "005f0c3b" };
}  // namespace

extern const PreparedDefinition kDefU86KCJ_ZP{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U86KCJ-ZP", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLast, .from_zigbee_count=sizeof(kFzLast)/sizeof(kFzLast[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr };
extern const PreparedDefinition kDefU86KCJ_ZP_005f{
    .zigbee_models=kModels005f, .zigbee_models_count=sizeof(kModels005f)/sizeof(kModels005f[0]),
    .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U86KCJ-ZP", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzFirst, .from_zigbee_count=sizeof(kFzFirst)/sizeof(kFzFirst[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr };
}  // namespace zhc::devices::tuya
