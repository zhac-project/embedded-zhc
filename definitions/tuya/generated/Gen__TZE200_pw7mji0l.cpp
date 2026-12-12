// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_pw7mji0l).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_pw7mji0l_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum__TZE200_pw7mji0l_reverse_direction_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778;

static constexpr const auto& kEnum__TZE200_pw7mji0l_border_dp16 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_109ac005fc47;

static constexpr const auto& kEnum__TZE200_pw7mji0l_click_control_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e;

static constexpr const auto& kEntries__TZE200_pw7mji0l = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_b9ca134ee4ce;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_pw7mji0l{ kEntries__TZE200_pw7mji0l, 8 };
constexpr FzConverter kFzDp__TZE200_pw7mji0l{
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
    .user_config       = &kMap__TZE200_pw7mji0l,
};
const FzConverter* const kFz__TZE200_pw7mji0l[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_pw7mji0l,
};
constexpr TzConverter kTzDp__TZE200_pw7mji0l{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_pw7mji0l,
};
const TzConverter* const kTz__TZE200_pw7mji0l[] = { &kTzDp__TZE200_pw7mji0l };
constexpr const char* kM__TZE200_pw7mji0l[] = { "TS0601" };
constexpr const char* kN__TZE200_pw7mji0l[] = { "_TZE200_pw7mji0l" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_pw7mji0l_1[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE200_pw7mji0l_3[] = {"forward", "back"};
constexpr const char* kAutoOpts__TZE200_pw7mji0l_4[] = {"set_up", "set_down", "delete_up", "delete_down", "delete_both"};
constexpr const char* kAutoOpts__TZE200_pw7mji0l_5[] = {"up", "down"};
constexpr Expose kAutoExposes__TZE200_pw7mji0l[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pw7mji0l_1, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pw7mji0l_3, 2},
    {"cover_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pw7mji0l_4, 5, ExposeCategory::Config},
    {"click_control", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pw7mji0l_5, 2},
    {"motor_fault", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE200_pw7mji0l = ::zhc::tuya::z2m_white_labels::kTS0601_cover_3;
extern const PreparedDefinition kDefGen__TZE200_pw7mji0l{
    .zigbee_models=kM__TZE200_pw7mji0l,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_pw7mji0l,.manufacturer_names_count=1,
    .model="TS0601_cover_3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_pw7mji0l,.exposes_count=sizeof(kAutoExposes__TZE200_pw7mji0l)/sizeof(kAutoExposes__TZE200_pw7mji0l[0]),
    .white_labels=kWL_kDefGen__TZE200_pw7mji0l, .white_labels_count=sizeof(kWL_kDefGen__TZE200_pw7mji0l)/sizeof(kWL_kDefGen__TZE200_pw7mji0l[0]),
    .from_zigbee=kFz__TZE200_pw7mji0l,
    .from_zigbee_count=sizeof(kFz__TZE200_pw7mji0l)/sizeof(kFz__TZE200_pw7mji0l[0]),
    .to_zigbee=kTz__TZE200_pw7mji0l,
    .to_zigbee_count=sizeof(kTz__TZE200_pw7mji0l)/sizeof(kTz__TZE200_pw7mji0l[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
