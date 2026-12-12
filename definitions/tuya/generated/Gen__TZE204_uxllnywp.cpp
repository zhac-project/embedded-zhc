// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_uxllnywp).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/zy_m100.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_uxllnywp[] = {
    { 101, "target_distance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "detection_distance_max", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "detection_distance_min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "presence_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // z2m tuya.ts:23696 trueFalse(4): DP1 `presence` is true only when the datapoint is 4 (Task 55); an enum datapoint and a value datapoint both read.
    { 1, "presence", ::zhc::TuyaDpType::Enum, 1, ::zhc::tuya::kZyM100Four, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    ::zhc::tuya::dp::value_is(1, "presence", ::zhc::tuya::kZyM100Four, 1),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_uxllnywp{ kEntries__TZE204_uxllnywp, sizeof(kEntries__TZE204_uxllnywp)/sizeof(kEntries__TZE204_uxllnywp[0]) };
constexpr FzConverter kFzDp__TZE204_uxllnywp{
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
    .user_config       = &kMap__TZE204_uxllnywp,
};
const FzConverter* const kFz__TZE204_uxllnywp[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_uxllnywp,
};
constexpr TzConverter kTzDp__TZE204_uxllnywp{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_uxllnywp,
};
const TzConverter* const kTz__TZE204_uxllnywp[] = { &kTzDp__TZE204_uxllnywp };
constexpr const char* kM__TZE204_uxllnywp[] = { "TS0601" };
constexpr const char* kN__TZE204_uxllnywp[] = { "_TZE204_uxllnywp" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE204_uxllnywp[] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"detection_distance_max", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 840, 1},
    {"detection_distance_min", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 840, 1},
    {"target_distance", ExposeType::Numeric, Access::State, "cm", nullptr, nullptr, 0},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 59, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_uxllnywp{
    .zigbee_models=kM__TZE204_uxllnywp,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_uxllnywp,.manufacturer_names_count=1,
    .model="RT_ZCZ03Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_uxllnywp,.exposes_count=sizeof(kAutoExposes__TZE204_uxllnywp)/sizeof(kAutoExposes__TZE204_uxllnywp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_uxllnywp,
    .from_zigbee_count=sizeof(kFz__TZE204_uxllnywp)/sizeof(kFz__TZE204_uxllnywp[0]),
    .to_zigbee=kTz__TZE204_uxllnywp,
    .to_zigbee_count=sizeof(kTz__TZE204_uxllnywp)/sizeof(kTz__TZE204_uxllnywp[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
