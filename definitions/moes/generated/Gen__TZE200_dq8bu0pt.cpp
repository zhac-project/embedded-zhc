// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_dq8bu0pt).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_dq8bu0pt_mode_l1_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5;

static constexpr const auto& kEnum__TZE200_dq8bu0pt_mode_l2_dp19 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149;

static constexpr const auto& kEnum__TZE200_dq8bu0pt_mode_l3_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_cdc309f41af1;

static constexpr const auto& kEnum__TZE200_dq8bu0pt_mode_l4_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_968edcb2f9ff;

static constexpr const auto& kEnum__TZE200_dq8bu0pt_indicator_status_dp37 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00;

static constexpr const auto& kEnum__TZE200_dq8bu0pt_power_on_behavior_dp38 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEntries__TZE200_dq8bu0pt = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d95f0fe88682;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_dq8bu0pt{ kEntries__TZE200_dq8bu0pt, 24 };
constexpr FzConverter kFzDp__TZE200_dq8bu0pt{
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
    .user_config       = &kMap__TZE200_dq8bu0pt,
};
const FzConverter* const kFz__TZE200_dq8bu0pt[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_dq8bu0pt,
};
constexpr TzConverter kTzDp__TZE200_dq8bu0pt{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_dq8bu0pt,
};
const TzConverter* const kTz__TZE200_dq8bu0pt[] = { &kTzDp__TZE200_dq8bu0pt };
constexpr const char* kM__TZE200_dq8bu0pt[] = { "TS0601" };
constexpr const char* kN__TZE200_dq8bu0pt[] = { "_TZE200_dq8bu0pt" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_12[] = {"switch_1", "scene_1"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_13[] = {"switch_2", "scene_2"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_14[] = {"switch_3", "scene_3"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_15[] = {"switch_4", "scene_4"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_17[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_18[] = {"off", "relay", "invert"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_19[] = {"ON", "OFF"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_20[] = {"Gear 0", "Gear 1", "Gear 2", "Gear 3"};
constexpr const char* kAutoOpts__TZE200_dq8bu0pt_21[] = {"scene_1", "scene_2", "scene_3", "scene_4"};
constexpr Expose kAutoExposes__TZE200_dq8bu0pt[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l4", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"momentary_1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"momentary_2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"momentary_3", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"momentary_4", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_12, 2},
    {"mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_13, 2},
    {"mode_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_14, 2},
    {"mode_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_15, 2},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_17, 3, ExposeCategory::Config},
    {"indicator_status", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_18, 3},
    {"induction_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_19, 2},
    {"vibration_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_20, 4},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_dq8bu0pt_21, 4, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_dq8bu0pt{
    .zigbee_models=kM__TZE200_dq8bu0pt,.zigbee_models_count=sizeof(kM__TZE200_dq8bu0pt)/sizeof(kM__TZE200_dq8bu0pt[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_dq8bu0pt,.manufacturer_names_count=1,
    .model="TS0601__TZE200_dq8bu0pt",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_dq8bu0pt,.exposes_count=sizeof(kAutoExposes__TZE200_dq8bu0pt)/sizeof(kAutoExposes__TZE200_dq8bu0pt[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_dq8bu0pt,
    .from_zigbee_count=sizeof(kFz__TZE200_dq8bu0pt)/sizeof(kFz__TZE200_dq8bu0pt[0]),
    .to_zigbee=kTz__TZE200_dq8bu0pt,
    .to_zigbee_count=sizeof(kTz__TZE200_dq8bu0pt)/sizeof(kTz__TZE200_dq8bu0pt[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
