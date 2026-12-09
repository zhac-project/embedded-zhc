// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_k6jhsr0q).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_k6jhsr0q_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEntries__TZE200_k6jhsr0q = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_4dbac9d2ddaf;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_k6jhsr0q{ kEntries__TZE200_k6jhsr0q, 11 };
constexpr FzConverter kFzDp__TZE200_k6jhsr0q{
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
    .user_config       = &kMap__TZE200_k6jhsr0q,
};
const FzConverter* const kFz__TZE200_k6jhsr0q[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_k6jhsr0q,
};
constexpr TzConverter kTzDp__TZE200_k6jhsr0q{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_k6jhsr0q,
};
const TzConverter* const kTz__TZE200_k6jhsr0q[] = { &kTzDp__TZE200_k6jhsr0q };
constexpr const char* kM__TZE200_k6jhsr0q[] = { "TS0601" };
constexpr const char* kN__TZE200_k6jhsr0q[] = { "_TZE200_k6jhsr0q" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_k6jhsr0q_10[] = {"off", "on", "previous"};
constexpr Expose kAutoExposes__TZE200_k6jhsr0q[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l4", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_k6jhsr0q_10, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_k6jhsr0q = ::zhc::shared_tables::kTbl_WhiteLabel_2b8f547c4969;
extern const PreparedDefinition kDefGen__TZE200_k6jhsr0q{
    .zigbee_models=kM__TZE200_k6jhsr0q,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_k6jhsr0q,.manufacturer_names_count=1,
    .model="TS0601__TZE200_k6jhsr0q",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_k6jhsr0q,.exposes_count=sizeof(kAutoExposes__TZE200_k6jhsr0q)/sizeof(kAutoExposes__TZE200_k6jhsr0q[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_k6jhsr0q, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_k6jhsr0q)/sizeof(kWhiteLabels_Gen_TZE200_k6jhsr0q[0]),
    .from_zigbee=kFz__TZE200_k6jhsr0q,
    .from_zigbee_count=sizeof(kFz__TZE200_k6jhsr0q)/sizeof(kFz__TZE200_k6jhsr0q[0]),
    .to_zigbee=kTz__TZE200_k6jhsr0q,
    .to_zigbee_count=sizeof(kTz__TZE200_k6jhsr0q)/sizeof(kTz__TZE200_k6jhsr0q[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
