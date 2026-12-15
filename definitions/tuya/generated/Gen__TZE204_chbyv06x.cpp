// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_chbyv06x).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_chbyv06x_alarm_ringtone_dp6 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_35fb0e814111;

static constexpr const auto& kEnum__TZE204_chbyv06x_self_test_result_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4aaee4e051f2;

static constexpr const auto& kEntries__TZE204_chbyv06x = ::zhc::tuya::kF3Rows_a9f645746510;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_chbyv06x{ kEntries__TZE204_chbyv06x, sizeof(kEntries__TZE204_chbyv06x)/sizeof(kEntries__TZE204_chbyv06x[0]) };
constexpr FzConverter kFzDp__TZE204_chbyv06x{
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
    .user_config       = &kMap__TZE204_chbyv06x,
};
const FzConverter* const kFz__TZE204_chbyv06x[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_chbyv06x,
};
constexpr TzConverter kTzDp__TZE204_chbyv06x{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_chbyv06x,
};
const TzConverter* const kTz__TZE204_chbyv06x[] = { &kTzDp__TZE204_chbyv06x };
constexpr const char* kM__TZE204_chbyv06x[] = { "TS0601" };
constexpr const char* kN__TZE204_chbyv06x[] = { "_TZE204_chbyv06x" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_chbyv06x_3[] = {"checking", "success", "failure", "others"};
constexpr const char* kAutoOpts__TZE204_chbyv06x_5[] = {"melody_1", "melody_2", "melody_3", "melody_4", "melody_5"};
constexpr Expose kAutoExposes__TZE204_chbyv06x[] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"gas_value", ExposeType::Numeric, Access::State, "LEL", nullptr, nullptr, 0},
    {"self_test", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"self_test_result", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_chbyv06x_3, 4},
    {"silence", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"alarm_ringtone", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_chbyv06x_5, 5},
    {"alarm_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 180, 1},
    {"preheat", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_chbyv06x = ::zhc::shared_tables::kTbl_WhiteLabel_32caec84af71;
extern const PreparedDefinition kDefGen__TZE204_chbyv06x{
    .zigbee_models=kM__TZE204_chbyv06x,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_chbyv06x,.manufacturer_names_count=1,
    .model="TS0601_gas_sensor_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_chbyv06x,.exposes_count=sizeof(kAutoExposes__TZE204_chbyv06x)/sizeof(kAutoExposes__TZE204_chbyv06x[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_chbyv06x, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_chbyv06x)/sizeof(kWhiteLabels_Gen_TZE204_chbyv06x[0]),
    .from_zigbee=kFz__TZE204_chbyv06x,
    .from_zigbee_count=sizeof(kFz__TZE204_chbyv06x)/sizeof(kFz__TZE204_chbyv06x[0]),
    .to_zigbee=kTz__TZE204_chbyv06x,
    .to_zigbee_count=sizeof(kTz__TZE204_chbyv06x)/sizeof(kTz__TZE204_chbyv06x[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
