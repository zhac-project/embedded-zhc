// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_86nbew0j).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_86nbew0j_power_on_behavior_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEntries__TZE200_86nbew0j = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_6c460c2ef7ce;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_86nbew0j{ kEntries__TZE200_86nbew0j, sizeof(kEntries__TZE200_86nbew0j)/sizeof(kEntries__TZE200_86nbew0j[0]) };
constexpr FzConverter kFzDp__TZE200_86nbew0j{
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
    .user_config       = &kMap__TZE200_86nbew0j,
};
const FzConverter* const kFz__TZE200_86nbew0j[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_86nbew0j,
};
constexpr TzConverter kTzDp__TZE200_86nbew0j{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_86nbew0j,
};
const TzConverter* const kTz__TZE200_86nbew0j[] = { &kTzDp__TZE200_86nbew0j };
constexpr const char* kM__TZE200_86nbew0j[] = { "TS0601" };
constexpr const char* kN__TZE200_86nbew0j[] = { "_TZE200_86nbew0j" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_86nbew0j_2[] = {"off", "previous", "on"};
constexpr Expose kAutoExposes__TZE200_86nbew0j[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_86nbew0j_2, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_86nbew0j = ::zhc::shared_tables::kTbl_WhiteLabel_8197580a853b;
extern const PreparedDefinition kDefGen__TZE200_86nbew0j{
    .zigbee_models=kM__TZE200_86nbew0j,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_86nbew0j,.manufacturer_names_count=1,
    .model="TS0601__TZE200_86nbew0j",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_86nbew0j,.exposes_count=sizeof(kAutoExposes__TZE200_86nbew0j)/sizeof(kAutoExposes__TZE200_86nbew0j[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_86nbew0j, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_86nbew0j)/sizeof(kWhiteLabels_Gen_TZE200_86nbew0j[0]),
    .from_zigbee=kFz__TZE200_86nbew0j,
    .from_zigbee_count=sizeof(kFz__TZE200_86nbew0j)/sizeof(kFz__TZE200_86nbew0j[0]),
    .to_zigbee=kTz__TZE200_86nbew0j,
    .to_zigbee_count=sizeof(kTz__TZE200_86nbew0j)/sizeof(kTz__TZE200_86nbew0j[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
