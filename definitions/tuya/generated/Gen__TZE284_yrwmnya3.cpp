// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_yrwmnya3).
// z2m-source: tuya.ts #M9-zigbee-SL-2
// Edited by hand for z2m parity (Tuya round 2026-12-11); the generator is retired.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_yrwmnya3_switch_mode_l1_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE284_yrwmnya3_switch_mode_l2_dp19 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE284_yrwmnya3_switch_mode_l3_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE284_yrwmnya3_switch_mode_l4_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE284_yrwmnya3_power_on_behavior_l0_dp38 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_yrwmnya3_power_on_behavior_l1_dp39 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_yrwmnya3_power_on_behavior_l2_dp40 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_yrwmnya3_power_on_behavior_l3_dp41 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_yrwmnya3_power_on_behavior_l4_dp42 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_yrwmnya3[] = {
    ::zhc::tuya::dp::static_label(1, "action", "scene_1"),
    ::zhc::tuya::dp::static_label(2, "action", "scene_2"),
    ::zhc::tuya::dp::static_label(3, "action", "scene_3"),
    ::zhc::tuya::dp::static_label(4, "action", "scene_4"),
    ::zhc::tuya::dp::static_label(5, "action", "scene_5"),
    ::zhc::tuya::dp::static_label(6, "action", "scene_6"),
    ::zhc::tuya::dp::static_label(7, "action", "scene_7"),
    ::zhc::tuya::dp::static_label(8, "action", "scene_8"),
    ::zhc::tuya::dp::static_label(17, "action", "scene_0"),
    { 18, "switch_mode_l1", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_switch_mode_l1_dp18, sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l1_dp18)/sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l1_dp18[0]) },
    { 19, "switch_mode_l2", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_switch_mode_l2_dp19, sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l2_dp19)/sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l2_dp19[0]) },
    { 20, "switch_mode_l3", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_switch_mode_l3_dp20, sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l3_dp20)/sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l3_dp20[0]) },
    { 21, "switch_mode_l4", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_switch_mode_l4_dp21, sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l4_dp21)/sizeof(kEnum__TZE284_yrwmnya3_switch_mode_l4_dp21[0]) },
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 25, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 36, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 38, "power_on_behavior_l0", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_power_on_behavior_l0_dp38, sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l0_dp38)/sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l0_dp38[0]) },
    { 39, "power_on_behavior_l1", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_power_on_behavior_l1_dp39, sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l1_dp39)/sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l1_dp39[0]) },
    { 40, "power_on_behavior_l2", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_power_on_behavior_l2_dp40, sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l2_dp40)/sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l2_dp40[0]) },
    { 41, "power_on_behavior_l3", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_power_on_behavior_l3_dp41, sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l3_dp41)/sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l3_dp41[0]) },
    { 42, "power_on_behavior_l4", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_yrwmnya3_power_on_behavior_l4_dp42, sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l4_dp42)/sizeof(kEnum__TZE284_yrwmnya3_power_on_behavior_l4_dp42[0]) },
    { 101, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_yrwmnya3{ kEntries__TZE284_yrwmnya3, 25 };
constexpr FzConverter kFzDp__TZE284_yrwmnya3{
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
    .user_config       = &kMap__TZE284_yrwmnya3,
};
const FzConverter* const kFz__TZE284_yrwmnya3[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_yrwmnya3,
};
constexpr TzConverter kTzDp__TZE284_yrwmnya3{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_yrwmnya3,
};
const TzConverter* const kTz__TZE284_yrwmnya3[] = { &kTzDp__TZE284_yrwmnya3 };
constexpr const char* kM__TZE284_yrwmnya3[] = { "TS0601" };
constexpr const char* kN__TZE284_yrwmnya3[] = { "_TZE284_yrwmnya3" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_yrwmnya3_4[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_5[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_6[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_7[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_8[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_9[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_10[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_11[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_12[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE284_yrwmnya3_16[] = {"scene_0", "scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6", "scene_7", "scene_8"};
constexpr Expose kAutoExposes__TZE284_yrwmnya3[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l0", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_4, 3, ExposeCategory::Config},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_5, 3, ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_6, 3, ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_7, 3, ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_8, 3, ExposeCategory::Config},
    {"switch_mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_9, 2, ExposeCategory::Config},
    {"switch_mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_10, 2, ExposeCategory::Config},
    {"switch_mode_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_11, 2, ExposeCategory::Config},
    {"switch_mode_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_12, 2, ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 1000, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_yrwmnya3_16, 9, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_yrwmnya3{
    .zigbee_models=kM__TZE284_yrwmnya3,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_yrwmnya3,.manufacturer_names_count=1,
    .model="TS0601__TZE284_yrwmnya3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_yrwmnya3,.exposes_count=sizeof(kAutoExposes__TZE284_yrwmnya3)/sizeof(kAutoExposes__TZE284_yrwmnya3[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_yrwmnya3,
    .from_zigbee_count=sizeof(kFz__TZE284_yrwmnya3)/sizeof(kFz__TZE284_yrwmnya3[0]),
    .to_zigbee=kTz__TZE284_yrwmnya3,
    .to_zigbee_count=sizeof(kTz__TZE284_yrwmnya3)/sizeof(kTz__TZE284_yrwmnya3[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
