// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_kyhbrfyl).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m tuya.ts:22127 `[11, "human_motion_state", lookup({none: 0, small: 1, large: 2})]`: plain numbers, a value row and an enum twin (Task 56).
constexpr ::zhc::tuya::TuyaEnumEntry kHumanMotionState__TZE204_kyhbrfyl[] = { {0, "none"}, {1, "small"}, {2, "large"} };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_kyhbrfyl[] = {
    { 1, "occupancy", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 12, "departure_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "radar_range", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "presence_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "dis_current", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::numeric_lookup(11, "human_motion_state", kHumanMotionState__TZE204_kyhbrfyl, sizeof(kHumanMotionState__TZE204_kyhbrfyl)/sizeof(kHumanMotionState__TZE204_kyhbrfyl[0])),
    ::zhc::tuya::dp::lookup_twin(11, "human_motion_state", kHumanMotionState__TZE204_kyhbrfyl, sizeof(kHumanMotionState__TZE204_kyhbrfyl)/sizeof(kHumanMotionState__TZE204_kyhbrfyl[0]), ::zhc::TuyaDpType::Enum),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_kyhbrfyl{ kEntries__TZE204_kyhbrfyl, sizeof(kEntries__TZE204_kyhbrfyl)/sizeof(kEntries__TZE204_kyhbrfyl[0]) };
constexpr FzConverter kFzDp__TZE204_kyhbrfyl{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE204_kyhbrfyl,
};
const FzConverter* const kFz__TZE204_kyhbrfyl[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_kyhbrfyl,
};
constexpr TzConverter kTzDp__TZE204_kyhbrfyl{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_kyhbrfyl,
};
const TzConverter* const kTz__TZE204_kyhbrfyl[] = { &kTzDp__TZE204_kyhbrfyl };
constexpr const char* kM__TZE204_kyhbrfyl[] = { "TS0601" };
constexpr const char* kN__TZE204_kyhbrfyl[] = { "_TZE204_kyhbrfyl" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_kyhbrfyl_1[] = {"none", "small", "large"};
constexpr Expose kAutoExposes__TZE204_kyhbrfyl[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"human_motion_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_kyhbrfyl_1, 3},
    {"departure_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 3, 600, 1},
    {"radar_range", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 150, 600, 75},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 7, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 7, 1},
    {"dis_current", ExposeType::Numeric, Access::State, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 1000, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_kyhbrfyl{
    .zigbee_models=kM__TZE204_kyhbrfyl,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_kyhbrfyl,.manufacturer_names_count=1,
    .model="NAS-PS09B2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_kyhbrfyl,.exposes_count=sizeof(kAutoExposes__TZE204_kyhbrfyl)/sizeof(kAutoExposes__TZE204_kyhbrfyl[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_kyhbrfyl,
    .from_zigbee_count=sizeof(kFz__TZE204_kyhbrfyl)/sizeof(kFz__TZE204_kyhbrfyl[0]),
    .to_zigbee=kTz__TZE204_kyhbrfyl,
    .to_zigbee_count=sizeof(kTz__TZE204_kyhbrfyl)/sizeof(kTz__TZE204_kyhbrfyl[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
