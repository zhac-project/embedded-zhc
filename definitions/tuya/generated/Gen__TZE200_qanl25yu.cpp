// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_qanl25yu).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_qanl25yu_fan_speed_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_db1441ea9305;

static constexpr const auto& kEnum__TZE200_qanl25yu_power_on_behavior_dp11 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEntries__TZE200_qanl25yu = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_dd0ee8d4c8b8;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_qanl25yu{ kEntries__TZE200_qanl25yu, 4 };
constexpr FzConverter kFzDp__TZE200_qanl25yu{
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
    .user_config       = &kMap__TZE200_qanl25yu,
};
const FzConverter* const kFz__TZE200_qanl25yu[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_qanl25yu,
};
constexpr TzConverter kTzDp__TZE200_qanl25yu{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_qanl25yu,
};
const TzConverter* const kTz__TZE200_qanl25yu[] = { &kTzDp__TZE200_qanl25yu };
constexpr const char* kM__TZE200_qanl25yu[] = { "TS0601" };
constexpr const char* kN__TZE200_qanl25yu[] = { "_TZE200_qanl25yu" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_qanl25yu_2[] = {"OFF", "ON"};
constexpr const char* kAutoOpts__TZE200_qanl25yu_3[] = {"minimum", "medium", "maximum"};
constexpr Expose kAutoExposes__TZE200_qanl25yu[] = {
    {"status_indication", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_qanl25yu_2, 2, ExposeCategory::Config},
    {"fan_speed", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_qanl25yu_3, 3},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_qanl25yu = ::zhc::shared_tables::kTbl_WhiteLabel_87f19c66379e;
extern const PreparedDefinition kDefGen__TZE200_qanl25yu{
    .zigbee_models=kM__TZE200_qanl25yu,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_qanl25yu,.manufacturer_names_count=1,
    .model="TS0601_fan_and_light_switch",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_qanl25yu,.exposes_count=sizeof(kAutoExposes__TZE200_qanl25yu)/sizeof(kAutoExposes__TZE200_qanl25yu[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_qanl25yu, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_qanl25yu)/sizeof(kWhiteLabels_Gen_TZE200_qanl25yu[0]),
    .from_zigbee=kFz__TZE200_qanl25yu,
    .from_zigbee_count=sizeof(kFz__TZE200_qanl25yu)/sizeof(kFz__TZE200_qanl25yu[0]),
    .to_zigbee=kTz__TZE200_qanl25yu,
    .to_zigbee_count=sizeof(kTz__TZE200_qanl25yu)/sizeof(kTz__TZE200_qanl25yu[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
