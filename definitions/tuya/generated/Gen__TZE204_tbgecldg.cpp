// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_tbgecldg).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_tbgecldg_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a88e89a0e568;

static constexpr const auto& kEntries__TZE204_tbgecldg = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_c9ca6372f60c;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_tbgecldg{ kEntries__TZE204_tbgecldg, sizeof(kEntries__TZE204_tbgecldg)/sizeof(kEntries__TZE204_tbgecldg[0]) };
constexpr FzConverter kFzDp__TZE204_tbgecldg{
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
    .user_config       = &kMap__TZE204_tbgecldg,
};
const FzConverter* const kFz__TZE204_tbgecldg[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_tbgecldg,
};
constexpr TzConverter kTzDp__TZE204_tbgecldg{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_tbgecldg,
};
const TzConverter* const kTz__TZE204_tbgecldg[] = { &kTzDp__TZE204_tbgecldg };
constexpr const char* kM__TZE204_tbgecldg[] = { "TS0601" };
constexpr const char* kN__TZE204_tbgecldg[] = { "_TZE204_tbgecldg" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_tbgecldg_6[] = {"auto", "manual", "holiday"};
constexpr Expose kAutoExposes__TZE204_tbgecldg[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 295, 0, 1},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 295, 0, 1},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 295, 0, 1},
    {"auto_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 295, 5, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_tbgecldg_6, 3},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -55, 55, 1, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 295, 5, 1},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 900, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"open_window_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 25, 0},
    {"open_window_time", ExposeType::Numeric, Access::StateSet, "minutes", nullptr, nullptr, 0, ExposeCategory::State, 0, 60, 1},
    {"error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_tbgecldg{
    .zigbee_models=kM__TZE204_tbgecldg,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_tbgecldg,.manufacturer_names_count=1,
    .model="PO-THCO-EAU",.vendor="Powernity",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_tbgecldg,.exposes_count=sizeof(kAutoExposes__TZE204_tbgecldg)/sizeof(kAutoExposes__TZE204_tbgecldg[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_tbgecldg,
    .from_zigbee_count=sizeof(kFz__TZE204_tbgecldg)/sizeof(kFz__TZE204_tbgecldg[0]),
    .to_zigbee=kTz__TZE204_tbgecldg,
    .to_zigbee_count=sizeof(kTz__TZE204_tbgecldg)/sizeof(kTz__TZE204_tbgecldg[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
