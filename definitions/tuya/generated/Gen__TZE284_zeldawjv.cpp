// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_zeldawjv).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_zeldawjv_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_zeldawjv_switch_type_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de;

static constexpr const auto& kEnum__TZE284_zeldawjv_switch_mode_l1_l2_dp113 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEnum__TZE284_zeldawjv_switch_mode_l3_l4_dp114 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEnum__TZE284_zeldawjv_switch_mode_l5_l6_dp115 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_116c020c38ea;

static constexpr const auto& kEntries__TZE284_zeldawjv = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d5d2bb64e70e;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_zeldawjv{ kEntries__TZE284_zeldawjv, 12 };
constexpr FzConverter kFzDp__TZE284_zeldawjv{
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
    .user_config       = &kMap__TZE284_zeldawjv,
};
const FzConverter* const kFz__TZE284_zeldawjv[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_zeldawjv,
};
constexpr TzConverter kTzDp__TZE284_zeldawjv{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_zeldawjv,
};
const TzConverter* const kTz__TZE284_zeldawjv[] = { &kTzDp__TZE284_zeldawjv };
constexpr const char* kM__TZE284_zeldawjv[] = { "TS0601" };
constexpr const char* kN__TZE284_zeldawjv[] = { "_TZE284_zeldawjv" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_zeldawjv_1[] = {"switch", "curtain"};
constexpr const char* kAutoOpts__TZE284_zeldawjv_4[] = {"switch", "curtain"};
constexpr const char* kAutoOpts__TZE284_zeldawjv_7[] = {"switch", "curtain"};
constexpr const char* kAutoOpts__TZE284_zeldawjv_10[] = {"toggle", "state", "momentary"};
constexpr const char* kAutoOpts__TZE284_zeldawjv_11[] = {"off", "on", "previous"};
constexpr Expose kAutoExposes__TZE284_zeldawjv[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l1_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_zeldawjv_1, 2, ExposeCategory::Config},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l3_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_zeldawjv_4, 2, ExposeCategory::Config},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_mode_l5_l6", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_zeldawjv_7, 2, ExposeCategory::Config},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_zeldawjv_10, 3, ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_zeldawjv_11, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_zeldawjv{
    .zigbee_models=kM__TZE284_zeldawjv,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_zeldawjv,.manufacturer_names_count=1,
    .model="TS0601__TZE284_zeldawjv",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_zeldawjv,.exposes_count=sizeof(kAutoExposes__TZE284_zeldawjv)/sizeof(kAutoExposes__TZE284_zeldawjv[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_zeldawjv,
    .from_zigbee_count=sizeof(kFz__TZE284_zeldawjv)/sizeof(kFz__TZE284_zeldawjv[0]),
    .to_zigbee=kTz__TZE284_zeldawjv,
    .to_zigbee_count=sizeof(kTz__TZE284_zeldawjv)/sizeof(kTz__TZE284_zeldawjv[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
