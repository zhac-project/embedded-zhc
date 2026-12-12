// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_ijxvkhd0).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/zy_m100.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_ijxvkhd0[] = {
    { 112, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m tuya.ts:21119-21120 divideBy10FromOnly: read v / 10, the write sends the number as given (Task 55; it sent 10 times too much before).
    ::zhc::tuya::dp::numeric_div10_read(106, "motion_sensitivity"),
    ::zhc::tuya::dp::numeric_div10_read(111, "presence_sensitivity"),
    { 107, "max_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 109, "distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 110, "presence_timeout", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance_treshold_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "illuminance_treshold_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // z2m tuya.ts:21127 `[105, "state", lookup({none: 0, presence: 1, move: 2})]`: plain numbers, a value row and an enum twin (Task 55).
    ::zhc::tuya::dp::numeric_lookup(105, "state", ::zhc::tuya::kZyM100State, sizeof(::zhc::tuya::kZyM100State)/sizeof(::zhc::tuya::kZyM100State[0])),
    ::zhc::tuya::dp::lookup_twin(105, "state", ::zhc::tuya::kZyM100State, sizeof(::zhc::tuya::kZyM100State)/sizeof(::zhc::tuya::kZyM100State[0]), ::zhc::TuyaDpType::Enum),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ijxvkhd0{ kEntries__TZE204_ijxvkhd0, sizeof(kEntries__TZE204_ijxvkhd0)/sizeof(kEntries__TZE204_ijxvkhd0[0]) };
constexpr FzConverter kFzDp__TZE204_ijxvkhd0{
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
    .user_config       = &kMap__TZE204_ijxvkhd0,
};
const FzConverter* const kFz__TZE204_ijxvkhd0[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ijxvkhd0,
};
constexpr TzConverter kTzDp__TZE204_ijxvkhd0{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ijxvkhd0,
};
const TzConverter* const kTz__TZE204_ijxvkhd0[] = { &kTzDp__TZE204_ijxvkhd0 };
constexpr const char* kM__TZE204_ijxvkhd0[] = { "TS0601" };
constexpr const char* kN__TZE204_ijxvkhd0[] = { "_TZE204_ijxvkhd0" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_ijxvkhd0_0[] = {"none", "presence", "move"};
constexpr Expose kAutoExposes__TZE204_ijxvkhd0[] = {
    {"state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_ijxvkhd0_0, 3},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"motion_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 1, 10, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 1, 10, 1},
    {"max_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 15, 55, 10, 1},
    {"presence_timeout", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 1500, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_ijxvkhd0{
    .zigbee_models=kM__TZE204_ijxvkhd0,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ijxvkhd0,.manufacturer_names_count=1,
    .model="ZY-M100-24G",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_ijxvkhd0,.exposes_count=sizeof(kAutoExposes__TZE204_ijxvkhd0)/sizeof(kAutoExposes__TZE204_ijxvkhd0[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_ijxvkhd0,
    .from_zigbee_count=sizeof(kFz__TZE204_ijxvkhd0)/sizeof(kFz__TZE204_ijxvkhd0[0]),
    .to_zigbee=kTz__TZE204_ijxvkhd0,
    .to_zigbee_count=sizeof(kTz__TZE204_ijxvkhd0)/sizeof(kTz__TZE204_ijxvkhd0[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
