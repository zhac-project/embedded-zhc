// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0026 — 6 button scene wall switch (zigbeeModel TS0026), z2m tuya.ts:15071-15079. A plain Zigbee scene switch, no 0xEF00 datapoints.
// fromZigbee [fzLocal.scenes_recall_scene_65029, fzLocal.scene_recall]: a cluster-specific frame on cluster 65029 publishes `scene_<last byte>` (no transaction
// filter), a genScenes recall publishes `scene_<sceneid>` (+ `action_group`; the same transaction number within 10 s is a re-send and publishes nothing).
// Exposes: action scene_1..scene_6. No configure, no bind, no toZigbee (z2m has none): the generated stub's 0xEF00 / genOnOff binds fail at join on a device
// without that cluster, and its Tuya on / off action converter (single / double / hold) and time sync never fed a scene switch. The converters are shared
// with U86KCJ-ZP (tuya/scene_recall.hpp).
// z2m-source: tuya.ts #TS0026.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/scene_recall.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzScene65029LastS2C, &::zhc::tuya::kFzScene65029LastC2S,   // the frame's direction bit is whatever its first byte holds
    &::zhc::tuya::kFzSceneRecall,
};
constexpr const char* kModels[] = { "TS0026" };
constexpr const char* kScenes[] = { "scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6" };
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kScenes, sizeof(kScenes) / sizeof(kScenes[0]),
     ExposeCategory::Diagnostic},
};
}

extern const PreparedDefinition kDefGen_TS0026{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0026",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
};
}
