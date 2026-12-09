// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_ax8a8ahx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_ax8a8ahx_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5db547cd40cf;

static constexpr const auto& kEnum__TZE200_ax8a8ahx_opening_mode_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_73d1e1826580;

static constexpr const auto& kEnum__TZE200_ax8a8ahx_work_state_dp7 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d665114fea3d;

static constexpr const auto& kEnum__TZE200_ax8a8ahx_motor_direction_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ccde803e604d;

static constexpr const auto& kEnum__TZE200_ax8a8ahx_set_upper_limit_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_be6ff5048ba6;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_ax8a8ahx[] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ax8a8ahx_state_dp1, sizeof(kEnum__TZE200_ax8a8ahx_state_dp1)/sizeof(kEnum__TZE200_ax8a8ahx_state_dp1[0]) },
    { 2, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 3, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 4, "opening_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ax8a8ahx_opening_mode_dp4, sizeof(kEnum__TZE200_ax8a8ahx_opening_mode_dp4)/sizeof(kEnum__TZE200_ax8a8ahx_opening_mode_dp4[0]) },
    { 7, "work_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ax8a8ahx_work_state_dp7, sizeof(kEnum__TZE200_ax8a8ahx_work_state_dp7)/sizeof(kEnum__TZE200_ax8a8ahx_work_state_dp7[0]) },
    { 101, "motor_direction", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ax8a8ahx_motor_direction_dp101, sizeof(kEnum__TZE200_ax8a8ahx_motor_direction_dp101)/sizeof(kEnum__TZE200_ax8a8ahx_motor_direction_dp101[0]) },
    { 102, "set_upper_limit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ax8a8ahx_set_upper_limit_dp102, sizeof(kEnum__TZE200_ax8a8ahx_set_upper_limit_dp102)/sizeof(kEnum__TZE200_ax8a8ahx_set_upper_limit_dp102[0]) },
    { 107, "factory_reset", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ax8a8ahx{ kEntries__TZE200_ax8a8ahx, 8 };
constexpr FzConverter kFzDp__TZE200_ax8a8ahx{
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
    .user_config       = &kMap__TZE200_ax8a8ahx,
};
const FzConverter* const kFz__TZE200_ax8a8ahx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ax8a8ahx,
};
constexpr TzConverter kTzDp__TZE200_ax8a8ahx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ax8a8ahx,
};
const TzConverter* const kTz__TZE200_ax8a8ahx[] = { &kTzDp__TZE200_ax8a8ahx };
constexpr const char* kM__TZE200_ax8a8ahx[] = { "TS0601" };
constexpr const char* kN__TZE200_ax8a8ahx[] = { "_TZE200_ax8a8ahx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_ax8a8ahx_1[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE200_ax8a8ahx_3[] = {"tilt", "lift"};
constexpr const char* kAutoOpts__TZE200_ax8a8ahx_4[] = {"left", "right"};
constexpr const char* kAutoOpts__TZE200_ax8a8ahx_5[] = {"start", "stop"};
constexpr const char* kAutoOpts__TZE200_ax8a8ahx_6[] = {"SET"};
constexpr Expose kAutoExposes__TZE200_ax8a8ahx[] = {
    {"work_state", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ax8a8ahx_1, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"opening_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ax8a8ahx_3, 2},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ax8a8ahx_4, 2, ExposeCategory::Config},
    {"set_upper_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ax8a8ahx_5, 2},
    {"factory_reset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ax8a8ahx_6, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ax8a8ahx{
    .zigbee_models=kM__TZE200_ax8a8ahx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ax8a8ahx,.manufacturer_names_count=1,
    .model="TS0601__TZE200_ax8a8ahx",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ax8a8ahx,.exposes_count=sizeof(kAutoExposes__TZE200_ax8a8ahx)/sizeof(kAutoExposes__TZE200_ax8a8ahx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ax8a8ahx,
    .from_zigbee_count=sizeof(kFz__TZE200_ax8a8ahx)/sizeof(kFz__TZE200_ax8a8ahx[0]),
    .to_zigbee=kTz__TZE200_ax8a8ahx,
    .to_zigbee_count=sizeof(kTz__TZE200_ax8a8ahx)/sizeof(kTz__TZE200_ax8a8ahx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
