// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya U86KCJ-ZP — Smart 6 key scene wall switch (zigbeeModel HY0017, 005f0c3b).
// fzLocal.scenes_recall_scene_65029 (W6-H): any frame on cluster 65029 (0xFE05, raw or attributeReport) publishes
// action scene_<id>, id = the frame's last byte (005f0c3b: its first byte). z2m reads msg.data, the whole raw frame:
// here DecodedMessage::raw_data. A frame shorter than a ZCL header (3 bytes; 5 with the manufacturer bit) is not
// decoded by the library and publishes nothing. The two model ids differ in that byte, so they are two definitions.
// The converter lives in tuya/scene_recall.hpp (TS0026 uses it too).
// z2m-source: tuya.ts #U86KCJ-ZP
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/scene_recall.hpp"   // fz_scene_65029 (shared with TS0026, which also has the genScenes recall)
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::tuya {
namespace {

// The frame's direction bit is whatever its first byte holds: both directions.
const FzConverter* const kFzLast[] = { &::zhc::tuya::kFzScene65029LastS2C, &::zhc::tuya::kFzScene65029LastC2S };
const FzConverter* const kFzFirst[] = { &::zhc::tuya::kFzScene65029FirstS2C, &::zhc::tuya::kFzScene65029FirstC2S };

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
