// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_laokfqwu).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_laokfqwu[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "minimum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 4, "maximum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 9, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 103, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "interval_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "detection_delay", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "fading_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_laokfqwu{ kEntries__TZE204_laokfqwu, 9 };
constexpr FzConverter kFzDp__TZE204_laokfqwu{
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
    .user_config       = &kMap__TZE204_laokfqwu,
};
const FzConverter* const kFz__TZE204_laokfqwu[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_laokfqwu,
};
constexpr TzConverter kTzDp__TZE204_laokfqwu{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_laokfqwu,
};
const TzConverter* const kTz__TZE204_laokfqwu[] = { &kTzDp__TZE204_laokfqwu };
constexpr const char* kM__TZE204_laokfqwu[] = { "TS0601" };
constexpr const char* kN__TZE204_laokfqwu[] = { "_TZE204_laokfqwu" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE204_laokfqwu[] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"target_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 1000, 1, 2},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 9, 1},
    {"minimum_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"maximum_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"interval_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 3600, 1},
    {"detection_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 1500, 5},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_laokfqwu{
    .zigbee_models=kM__TZE204_laokfqwu,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_laokfqwu,.manufacturer_names_count=1,
    .model="WZ-M100",.vendor="Wenzhi",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_laokfqwu,.exposes_count=sizeof(kAutoExposes__TZE204_laokfqwu)/sizeof(kAutoExposes__TZE204_laokfqwu[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_laokfqwu,
    .from_zigbee_count=sizeof(kFz__TZE204_laokfqwu)/sizeof(kFz__TZE204_laokfqwu[0]),
    .to_zigbee=kTz__TZE204_laokfqwu,
    .to_zigbee_count=sizeof(kTz__TZE204_laokfqwu)/sizeof(kTz__TZE204_laokfqwu[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
