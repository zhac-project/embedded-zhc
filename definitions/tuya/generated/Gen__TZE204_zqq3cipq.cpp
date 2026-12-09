// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_zqq3cipq).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_zqq3cipq_power_on_behavior_dp117 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE204_zqq3cipq_switch_type_l1_l8_dp118 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de;

static constexpr const auto& kEnum__TZE204_zqq3cipq_switch_type_l9_l16_dp119 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de;

static constexpr const auto& kEnum__TZE204_zqq3cipq_switch_mode_l11_l12_dp120 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEnum__TZE204_zqq3cipq_switch_mode_l13_l14_dp121 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEnum__TZE204_zqq3cipq_switch_mode_l15_l16_dp122 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEntries__TZE204_zqq3cipq = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_b6a60f8fca9c;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_zqq3cipq{ kEntries__TZE204_zqq3cipq, 23 };
constexpr FzConverter kFzDp__TZE204_zqq3cipq{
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
    .user_config       = &kMap__TZE204_zqq3cipq,
};
const FzConverter* const kFz__TZE204_zqq3cipq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_zqq3cipq,
};
constexpr TzConverter kTzDp__TZE204_zqq3cipq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_zqq3cipq,
};
const TzConverter* const kTz__TZE204_zqq3cipq[] = { &kTzDp__TZE204_zqq3cipq };
constexpr const char* kM__TZE204_zqq3cipq[] = { "TS0601" };
constexpr const char* kN__TZE204_zqq3cipq[] = { "_TZE204_zqq3cipq" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_zqq3cipq_0[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE204_zqq3cipq_2[] = {"toggle", "state", "momentary"};
constexpr const char* kAutoOpts__TZE204_zqq3cipq_11[] = {"toggle", "state", "momentary"};
constexpr const char* kAutoOpts__TZE204_zqq3cipq_14[] = {"switch", "curtain"};
constexpr const char* kAutoOpts__TZE204_zqq3cipq_17[] = {"switch", "curtain"};
constexpr const char* kAutoOpts__TZE204_zqq3cipq_20[] = {"switch", "curtain"};
constexpr Expose kAutoExposes__TZE204_zqq3cipq[] = {
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_0, 3, ExposeCategory::Config},
    {"state_all", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_type_l1_l8", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_2, 3, ExposeCategory::Config},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_type_l9_l16", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_11, 3, ExposeCategory::Config},
    {"state_l9", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l10", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l11_l12", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_14, 2, ExposeCategory::Config},
    {"state_l11", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l12", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l13_l14", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_17, 2, ExposeCategory::Config},
    {"state_l13", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l14", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l15_l16", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_zqq3cipq_20, 2, ExposeCategory::Config},
    {"state_l15", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l16", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_zqq3cipq{
    .zigbee_models=kM__TZE204_zqq3cipq,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_zqq3cipq,.manufacturer_names_count=1,
    .model="TS0601__TZE204_zqq3cipq",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_zqq3cipq,.exposes_count=sizeof(kAutoExposes__TZE204_zqq3cipq)/sizeof(kAutoExposes__TZE204_zqq3cipq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_zqq3cipq,
    .from_zigbee_count=sizeof(kFz__TZE204_zqq3cipq)/sizeof(kFz__TZE204_zqq3cipq[0]),
    .to_zigbee=kTz__TZE204_zqq3cipq,
    .to_zigbee_count=sizeof(kTz__TZE204_zqq3cipq)/sizeof(kTz__TZE204_zqq3cipq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
