// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_p2qzzazi).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_p2qzzazi_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum__TZE200_p2qzzazi_motor_direction_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_p2qzzazi[] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_p2qzzazi_state_dp1, sizeof(kEnum__TZE200_p2qzzazi_state_dp1)/sizeof(kEnum__TZE200_p2qzzazi_state_dp1[0]) },
    ::zhc::tuya::dp::cover_position(2, "position"),
    { 3, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "motor_direction", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_p2qzzazi_motor_direction_dp5, sizeof(kEnum__TZE200_p2qzzazi_motor_direction_dp5)/sizeof(kEnum__TZE200_p2qzzazi_motor_direction_dp5[0]) },
    { 101, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_p2qzzazi{ kEntries__TZE200_p2qzzazi, 5 };
constexpr FzConverter kFzDp__TZE200_p2qzzazi{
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
    .user_config       = &kMap__TZE200_p2qzzazi,
};
const FzConverter* const kFz__TZE200_p2qzzazi[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_p2qzzazi,
};
constexpr TzConverter kTzDp__TZE200_p2qzzazi{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_p2qzzazi,
};
const TzConverter* const kTz__TZE200_p2qzzazi[] = { &kTzDp__TZE200_p2qzzazi };
constexpr const char* kM__TZE200_p2qzzazi[] = { "TS0601" };
constexpr const char* kN__TZE200_p2qzzazi[] = { "_TZE200_p2qzzazi" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_p2qzzazi_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE200_p2qzzazi_2[] = {"normal", "reversed"};
constexpr Expose kAutoExposes__TZE200_p2qzzazi[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_p2qzzazi_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_p2qzzazi_2, 2, ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_p2qzzazi{
    .zigbee_models=kM__TZE200_p2qzzazi,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_p2qzzazi,.manufacturer_names_count=1,
    .model="TS0601__TZE200_p2qzzazi",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_p2qzzazi,.exposes_count=sizeof(kAutoExposes__TZE200_p2qzzazi)/sizeof(kAutoExposes__TZE200_p2qzzazi[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_p2qzzazi,
    .from_zigbee_count=sizeof(kFz__TZE200_p2qzzazi)/sizeof(kFz__TZE200_p2qzzazi[0]),
    .to_zigbee=kTz__TZE200_p2qzzazi,
    .to_zigbee_count=sizeof(kTz__TZE200_p2qzzazi)/sizeof(kTz__TZE200_p2qzzazi[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
