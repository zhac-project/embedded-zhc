// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_tzyy0rtq).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_tzyy0rtq_mode_l1_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e9a8a92a2cd5;

static constexpr const auto& kEnum__TZE200_tzyy0rtq_mode_l2_dp19 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a67769acc149;

static constexpr const auto& kEnum__TZE200_tzyy0rtq_indicator_status_dp37 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_07d98debab00;

static constexpr const auto& kEnum__TZE200_tzyy0rtq_power_on_behavior_dp38 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEntries__TZE200_tzyy0rtq = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_f72183f44782;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_tzyy0rtq{ kEntries__TZE200_tzyy0rtq, 14 };
constexpr FzConverter kFzDp__TZE200_tzyy0rtq{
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
    .user_config       = &kMap__TZE200_tzyy0rtq,
};
const FzConverter* const kFz__TZE200_tzyy0rtq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_tzyy0rtq,
};
constexpr TzConverter kTzDp__TZE200_tzyy0rtq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_tzyy0rtq,
};
const TzConverter* const kTz__TZE200_tzyy0rtq[] = { &kTzDp__TZE200_tzyy0rtq };
constexpr const char* kM__TZE200_tzyy0rtq[] = { "TS0601" };
constexpr const char* kN__TZE200_tzyy0rtq[] = { "_TZE200_tzyy0rtq" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_7[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_8[] = {"switch_1", "scene_1"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_9[] = {"switch_2", "scene_2"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_10[] = {"off", "relay", "invert"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_11[] = {"ON", "OFF"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_12[] = {"Gear 0", "Gear 1", "Gear 2", "Gear 3"};
constexpr const char* kAutoOpts__TZE200_tzyy0rtq_13[] = {"scene_1", "scene_2"};
constexpr Expose kAutoExposes__TZE200_tzyy0rtq[] = {
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"momentary_1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"momentary_2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_7, 3, ExposeCategory::Config},
    {"mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_8, 2},
    {"mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_9, 2},
    {"indicator_status", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_10, 3},
    {"induction_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_11, 2},
    {"vibration_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_12, 4},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_tzyy0rtq_13, 2, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_tzyy0rtq{
    .zigbee_models=kM__TZE200_tzyy0rtq,.zigbee_models_count=sizeof(kM__TZE200_tzyy0rtq)/sizeof(kM__TZE200_tzyy0rtq[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_tzyy0rtq,.manufacturer_names_count=1,
    .model="TS0601__TZE200_tzyy0rtq",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_tzyy0rtq,.exposes_count=sizeof(kAutoExposes__TZE200_tzyy0rtq)/sizeof(kAutoExposes__TZE200_tzyy0rtq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_tzyy0rtq,
    .from_zigbee_count=sizeof(kFz__TZE200_tzyy0rtq)/sizeof(kFz__TZE200_tzyy0rtq[0]),
    .to_zigbee=kTz__TZE200_tzyy0rtq,
    .to_zigbee_count=sizeof(kTz__TZE200_tzyy0rtq)/sizeof(kTz__TZE200_tzyy0rtq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
