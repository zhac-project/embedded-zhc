// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_lsanae15).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/din_meter.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_lsanae15 = ::zhc::tuya::kDin2Rows;   // Task 50: own rows (DP10 fault, DP18 meter_id as text)
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_lsanae15{ kEntries__TZE200_lsanae15, sizeof(kEntries__TZE200_lsanae15)/sizeof(kEntries__TZE200_lsanae15[0]) };
constexpr FzConverter kFzDp__TZE200_lsanae15{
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
    .user_config       = &kMap__TZE200_lsanae15,
};
const FzConverter* const kFz__TZE200_lsanae15[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_lsanae15,
};
constexpr TzConverter kTzDp__TZE200_lsanae15{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_lsanae15,
};
const TzConverter* const kTz__TZE200_lsanae15[] = { &kTzDp__TZE200_lsanae15 };
constexpr const char* kM__TZE200_lsanae15[] = { "TS0601" };
constexpr const char* kN__TZE200_lsanae15[] = { "_TZE200_lsanae15" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_lsanae15_5[] = {"clear", "over_current_threshold", "over_power_threshold", "over_voltage threshold", "wrong_frequency_threshold"};
constexpr const char* kAutoOpts__TZE200_lsanae15_6[] = {"not_set", "over_current_threshold", "over_voltage_threshold"};
constexpr const char* kAutoOpts__TZE200_lsanae15_9[] = {"not_set", "over_current_threshold", "over_voltage_threshold"};
constexpr Expose kAutoExposes__TZE200_lsanae15[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"fault", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_lsanae15_5, 5},
    {"threshold_1", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_lsanae15_6, 3},
    {"threshold_1_protection", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"threshold_1_value", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"threshold_2", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_lsanae15_9, 3},
    {"threshold_2_protection", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"threshold_2_value", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"clear_fault", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"meter_id", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_lsanae15 = ::zhc::shared_tables::kTbl_WhiteLabel_fd1e66db7d49;
extern const PreparedDefinition kDefGen__TZE200_lsanae15{
    .zigbee_models=kM__TZE200_lsanae15,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_lsanae15,.manufacturer_names_count=1,
    .model="TS0601_din_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_lsanae15,.exposes_count=sizeof(kAutoExposes__TZE200_lsanae15)/sizeof(kAutoExposes__TZE200_lsanae15[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_lsanae15, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_lsanae15)/sizeof(kWhiteLabels_Gen_TZE200_lsanae15[0]),
    .from_zigbee=kFz__TZE200_lsanae15,
    .from_zigbee_count=sizeof(kFz__TZE200_lsanae15)/sizeof(kFz__TZE200_lsanae15[0]),
    .to_zigbee=kTz__TZE200_lsanae15,
    .to_zigbee_count=sizeof(kTz__TZE200_lsanae15)/sizeof(kTz__TZE200_lsanae15[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
