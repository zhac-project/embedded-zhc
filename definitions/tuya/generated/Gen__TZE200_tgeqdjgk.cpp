// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_tgeqdjgk).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dimmer_rows.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_tgeqdjgk_switch_mode_l1_dp131 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_switch_mode_l2_dp132 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_adjustment_mode_dp105 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_302f4d607864;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_power_on_behavior_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_action_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b34af3727d17;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_action_dp112 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c11bd98961b9;

static constexpr const auto& kEnum__TZE200_tgeqdjgk_mode_dp141 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1e8b6f5dd7f5;

static constexpr const auto& kEntries__TZE200_tgeqdjgk = ::zhc::tuya::kKnobDimmerDp;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_tgeqdjgk{ kEntries__TZE200_tgeqdjgk, sizeof(kEntries__TZE200_tgeqdjgk)/sizeof(kEntries__TZE200_tgeqdjgk[0]) };
constexpr FzConverter kFzDp__TZE200_tgeqdjgk{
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
    .user_config       = &kMap__TZE200_tgeqdjgk,
};
const FzConverter* const kFz__TZE200_tgeqdjgk[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_tgeqdjgk,
};
constexpr TzConverter kTzDp__TZE200_tgeqdjgk{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_tgeqdjgk,
};
const TzConverter* const kTz__TZE200_tgeqdjgk[] = { &::zhc::tuya::kTzKnobColorTemp, &kTzDp__TZE200_tgeqdjgk };
// z2m configure (tuya.ts:26783-26786): genBasic tuyaSetup (cmd 0xF0, no payload, default response off) after the magic packet of tuyaBase.
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Cmd, 1, 0x0000, 0xF0, kStepFlagDisableDefaultResponse, nullptr, 0, 0, 0 },
};
constexpr const char* kM__TZE200_tgeqdjgk[] = { "TS0601" };
constexpr const char* kN__TZE200_tgeqdjgk[] = { "_TZE200_tgeqdjgk" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_3[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_4[] = {"switch", "scene"};
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_8[] = {"brightness", "color_temp"};
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_9[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_10[] = {"knob", "scene"};
constexpr const char* kAutoOpts__TZE200_tgeqdjgk_12[] = {"button_1", "button_2"};
constexpr Expose kAutoExposes__TZE200_tgeqdjgk[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_3, 2, ExposeCategory::Config},
    {"switch_mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_4, 2, ExposeCategory::Config},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 154, 370, 0},
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 154, 370, 0},
    {"adjustment_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_8, 2},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_9, 3, ExposeCategory::Config},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_10, 2},
    {"group_id", ExposeType::Numeric, Access::Set, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10000, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_tgeqdjgk_12, 2, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_tgeqdjgk{
    .zigbee_models=kM__TZE200_tgeqdjgk,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_tgeqdjgk,.manufacturer_names_count=1,
    .model="TS0601_knob_dimmer_switch",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_tgeqdjgk,.exposes_count=sizeof(kAutoExposes__TZE200_tgeqdjgk)/sizeof(kAutoExposes__TZE200_tgeqdjgk[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_tgeqdjgk,
    .from_zigbee_count=sizeof(kFz__TZE200_tgeqdjgk)/sizeof(kFz__TZE200_tgeqdjgk[0]),
    .to_zigbee=kTz__TZE200_tgeqdjgk,
    .to_zigbee_count=sizeof(kTz__TZE200_tgeqdjgk)/sizeof(kTz__TZE200_tgeqdjgk[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .configure_first = true };   // the magic packet goes before tuyaSetup, even when the step is refused
}  // namespace zhc::devices::tuya
