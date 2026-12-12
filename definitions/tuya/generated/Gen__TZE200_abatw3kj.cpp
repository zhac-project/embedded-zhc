// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_abatw3kj).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/din_meter.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_abatw3kj = ::zhc::tuya::kDin4Rows;   // Task 50: own rows (DP102 / 104 / 105 / 127 / 134 added)
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_abatw3kj{ kEntries__TZE200_abatw3kj, sizeof(kEntries__TZE200_abatw3kj)/sizeof(kEntries__TZE200_abatw3kj[0]) };
constexpr FzConverter kFzDp__TZE200_abatw3kj{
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
    .user_config       = &kMap__TZE200_abatw3kj,
};
const FzConverter* const kFz__TZE200_abatw3kj[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_abatw3kj,
};
constexpr TzConverter kTzDp__TZE200_abatw3kj{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_abatw3kj,
};
const TzConverter* const kTz__TZE200_abatw3kj[] = { &kTzDp__TZE200_abatw3kj };
constexpr const char* kM__TZE200_abatw3kj[] = { "TS0601" };
constexpr const char* kN__TZE200_abatw3kj[] = { "_TZE200_abatw3kj" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_abatw3kj_5[] = {"off", "previous", "on"};
constexpr Expose kAutoExposes__TZE200_abatw3kj[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_abatw3kj_5, 3, ExposeCategory::Config},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"leakage", ExposeType::Numeric, Access::State, "mA", nullptr, nullptr, 0},
    {"reclosing_allowed_times", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 30, 0},
    {"reclosing_enable", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"timer", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 86400, 0},
    {"clear_energy", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"faults", ExposeType::String, Access::State, nullptr, "List of current faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_abatw3kj = ::zhc::shared_tables::kTbl_WhiteLabel_0716a7e4e2a4;
extern const PreparedDefinition kDefGen__TZE200_abatw3kj{
    .zigbee_models=kM__TZE200_abatw3kj,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_abatw3kj,.manufacturer_names_count=1,
    .model="TS0601_din_4",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_abatw3kj,.exposes_count=sizeof(kAutoExposes__TZE200_abatw3kj)/sizeof(kAutoExposes__TZE200_abatw3kj[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_abatw3kj, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_abatw3kj)/sizeof(kWhiteLabels_Gen_TZE200_abatw3kj[0]),
    .from_zigbee=kFz__TZE200_abatw3kj,
    .from_zigbee_count=sizeof(kFz__TZE200_abatw3kj)/sizeof(kFz__TZE200_abatw3kj[0]),
    .to_zigbee=kTz__TZE200_abatw3kj,
    .to_zigbee_count=sizeof(kTz__TZE200_abatw3kj)/sizeof(kTz__TZE200_abatw3kj[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
