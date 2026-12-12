// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_cduqh1l0).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_cduqh1l0_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE200_cduqh1l0_indicator_mode_dp15 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc;

static constexpr const auto& kEntries__TZE200_cduqh1l0 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_2ebb114c9115;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_cduqh1l0{ kEntries__TZE200_cduqh1l0, 8 };
constexpr FzConverter kFzDp__TZE200_cduqh1l0{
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
    .user_config       = &kMap__TZE200_cduqh1l0,
};
const FzConverter* const kFz__TZE200_cduqh1l0[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_cduqh1l0,
};
constexpr TzConverter kTzDp__TZE200_cduqh1l0{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_cduqh1l0,
};
const TzConverter* const kTz__TZE200_cduqh1l0[] = { &kTzDp__TZE200_cduqh1l0 };
constexpr const char* kM__TZE200_cduqh1l0[] = { "TS0601" };
constexpr const char* kN__TZE200_cduqh1l0[] = { "_TZE200_cduqh1l0" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_cduqh1l0_6[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE200_cduqh1l0_7[] = {"none", "relay", "pos"};
constexpr Expose kAutoExposes__TZE200_cduqh1l0[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_cduqh1l0_6, 3, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_cduqh1l0_7, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE200_cduqh1l0 = ::zhc::tuya::z2m_white_labels::kTS0601_switch_6_gang;
extern const PreparedDefinition kDefGen__TZE200_cduqh1l0{
    .zigbee_models=kM__TZE200_cduqh1l0,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_cduqh1l0,.manufacturer_names_count=1,
    .model="TS0601_switch_6_gang",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_cduqh1l0,.exposes_count=sizeof(kAutoExposes__TZE200_cduqh1l0)/sizeof(kAutoExposes__TZE200_cduqh1l0[0]),
    .white_labels=kWL_kDefGen__TZE200_cduqh1l0, .white_labels_count=sizeof(kWL_kDefGen__TZE200_cduqh1l0)/sizeof(kWL_kDefGen__TZE200_cduqh1l0[0]),
    .from_zigbee=kFz__TZE200_cduqh1l0,
    .from_zigbee_count=sizeof(kFz__TZE200_cduqh1l0)/sizeof(kFz__TZE200_cduqh1l0[0]),
    .to_zigbee=kTz__TZE200_cduqh1l0,
    .to_zigbee_count=sizeof(kTz__TZE200_cduqh1l0)/sizeof(kTz__TZE200_cduqh1l0[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .power_source_override=0x01 };
}  // namespace zhc::devices::tuya
