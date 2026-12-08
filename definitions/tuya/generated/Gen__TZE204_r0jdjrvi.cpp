// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_cover_8
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_r0jdjrvi).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_r0jdjrvi_state_dp1[] = {
    { 0, "OPEN" },
    { 1, "STOP" },
    { 2, "CLOSE" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_r0jdjrvi_reverse_direction_dp5[] = {
    { 0, "forward" },
    { 1, "back" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_r0jdjrvi_motor_working_mode_dp106[] = {
    { 0, "continuous" },
    { 1, "intermittently" },
};

// z2m lookup {SET: true, RESET: false} on BOOL DPs 103-105 (exposed, but the
// generator dropped the rows).
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_r0jdjrvi_stroke_limit[] = { {0, "RESET"}, {1, "SET"} };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_r0jdjrvi[] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_r0jdjrvi_state_dp1, sizeof(kEnum__TZE204_r0jdjrvi_state_dp1)/sizeof(kEnum__TZE204_r0jdjrvi_state_dp1[0]) },
    { 2, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 3, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 5, "reverse_direction", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_r0jdjrvi_reverse_direction_dp5, sizeof(kEnum__TZE204_r0jdjrvi_reverse_direction_dp5)/sizeof(kEnum__TZE204_r0jdjrvi_reverse_direction_dp5[0]) },
    { 12, "motor_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "upper_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_r0jdjrvi_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 104, "middle_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_r0jdjrvi_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 105, "lower_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_r0jdjrvi_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 106, "motor_working_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_r0jdjrvi_motor_working_mode_dp106, sizeof(kEnum__TZE204_r0jdjrvi_motor_working_mode_dp106)/sizeof(kEnum__TZE204_r0jdjrvi_motor_working_mode_dp106[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_r0jdjrvi{ kEntries__TZE204_r0jdjrvi, sizeof(kEntries__TZE204_r0jdjrvi)/sizeof(kEntries__TZE204_r0jdjrvi[0]) };
constexpr FzConverter kFzDp__TZE204_r0jdjrvi{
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
    .user_config       = &kMap__TZE204_r0jdjrvi,
};
const FzConverter* const kFz__TZE204_r0jdjrvi[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_r0jdjrvi,
};
constexpr TzConverter kTzDp__TZE204_r0jdjrvi{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_r0jdjrvi,
};
const TzConverter* const kTz__TZE204_r0jdjrvi[] = { &kTzDp__TZE204_r0jdjrvi };
constexpr const char* kM__TZE204_r0jdjrvi[] = { "TS0601" };
constexpr const char* kN__TZE204_r0jdjrvi[] = { "_TZE204_r0jdjrvi", "_TZE28C1000000_alh14edn" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_2[] = {"forward", "back"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_4[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_5[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_6[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_7[] = {"continuous", "intermittently"};
constexpr Expose kAutoExposes__TZE204_r0jdjrvi[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_2, 2},
    {"motor_fault", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"upper_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_4, 2, ExposeCategory::Config},
    {"middle_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_5, 2, ExposeCategory::Config},
    {"lower_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_6, 2, ExposeCategory::Config},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_7, 2, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TZE204_r0jdjrvi[] = {
    {"Lilistore","TS0601_lilistore"},
    {"Zemismart","ZM90E-DT250N/A400"},
    {"Nova Digital","CMR-1"},
};
extern const PreparedDefinition kDefGen__TZE204_r0jdjrvi{
    .zigbee_models=kM__TZE204_r0jdjrvi,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_r0jdjrvi,.manufacturer_names_count=sizeof(kN__TZE204_r0jdjrvi)/sizeof(kN__TZE204_r0jdjrvi[0]),
    .model="TS0601__TZE204_r0jdjrvi",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_r0jdjrvi,.exposes_count=sizeof(kAutoExposes__TZE204_r0jdjrvi)/sizeof(kAutoExposes__TZE204_r0jdjrvi[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_r0jdjrvi, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_r0jdjrvi)/sizeof(kWhiteLabels_Gen_TZE204_r0jdjrvi[0]),
    .from_zigbee=kFz__TZE204_r0jdjrvi,
    .from_zigbee_count=sizeof(kFz__TZE204_r0jdjrvi)/sizeof(kFz__TZE204_r0jdjrvi[0]),
    .to_zigbee=kTz__TZE204_r0jdjrvi,
    .to_zigbee_count=sizeof(kTz__TZE204_r0jdjrvi)/sizeof(kTz__TZE204_r0jdjrvi[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
