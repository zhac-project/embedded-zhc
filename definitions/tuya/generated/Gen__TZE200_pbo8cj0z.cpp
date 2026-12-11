// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_pbo8cj0z).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_pbo8cj0z_running_state_dp49 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8fc77389277e;

static constexpr const auto& kEnum__TZE200_pbo8cj0z_screen_orientation_dp119 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec6927e5d2dd;

static constexpr const auto& kEntries__TZE200_pbo8cj0z = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_824ef6367cfd;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_pbo8cj0z{ kEntries__TZE200_pbo8cj0z, 45 };
constexpr FzConverter kFzDp__TZE200_pbo8cj0z{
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
    .user_config       = &kMap__TZE200_pbo8cj0z,
};
const FzConverter* const kFz__TZE200_pbo8cj0z[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_pbo8cj0z,
};
constexpr TzConverter kTzDp__TZE200_pbo8cj0z{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_pbo8cj0z,
};
const TzConverter* const kTz__TZE200_pbo8cj0z[] = { &kTzDp__TZE200_pbo8cj0z };
constexpr const char* kM__TZE200_pbo8cj0z[] = { "TS0601" };
constexpr const char* kN__TZE200_pbo8cj0z[] = { "_TZE200_pbo8cj0z" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_pbo8cj0z_7[] = {"manual", "auto", "holiday", "comfort", "eco", "off"};
constexpr const char* kAutoOpts__TZE200_pbo8cj0z_11[] = {"off", "heat", "auto"};
constexpr const char* kAutoOpts__TZE200_pbo8cj0z_12[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE200_pbo8cj0z_26[] = {"up", "right", "down", "left"};
constexpr Expose kAutoExposes__TZE200_pbo8cj0z[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"open_window_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 45, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 15, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pbo8cj0z_7, 6},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 40, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pbo8cj0z_11, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_pbo8cj0z_12, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_timeset_countdown", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 90, 0},
    {"switch_type", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_pbo8cj0z_26, 4},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_pbo8cj0z{
    .zigbee_models=kM__TZE200_pbo8cj0z,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_pbo8cj0z,.manufacturer_names_count=1,
    .model="TS0601__TZE200_pbo8cj0z",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_pbo8cj0z,.exposes_count=sizeof(kAutoExposes__TZE200_pbo8cj0z)/sizeof(kAutoExposes__TZE200_pbo8cj0z[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_pbo8cj0z,
    .from_zigbee_count=sizeof(kFz__TZE200_pbo8cj0z)/sizeof(kFz__TZE200_pbo8cj0z[0]),
    .to_zigbee=kTz__TZE200_pbo8cj0z,
    .to_zigbee_count=sizeof(kTz__TZE200_pbo8cj0z)/sizeof(kTz__TZE200_pbo8cj0z[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
