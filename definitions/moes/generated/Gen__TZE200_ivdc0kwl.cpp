// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_ivdc0kwl).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_ivdc0kwl_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b81e01a7409f;

static constexpr const auto& kEnum__TZE200_ivdc0kwl_window_dp15 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_39f9322c6a95;

static constexpr const auto& kEnum__TZE200_ivdc0kwl_screen_orientation_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d9be0e2d2d74;

static constexpr const auto& kEntries__TZE200_ivdc0kwl = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_af23f49e5e46;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ivdc0kwl{ kEntries__TZE200_ivdc0kwl, 20 };
constexpr FzConverter kFzDp__TZE200_ivdc0kwl{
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
    .user_config       = &kMap__TZE200_ivdc0kwl,
};
const FzConverter* const kFz__TZE200_ivdc0kwl[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ivdc0kwl,
};
constexpr TzConverter kTzDp__TZE200_ivdc0kwl{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ivdc0kwl,
};
const TzConverter* const kTz__TZE200_ivdc0kwl[] = { &kTzDp__TZE200_ivdc0kwl };
constexpr const char* kM__TZE200_ivdc0kwl[] = { "TS0601" };
constexpr const char* kN__TZE200_ivdc0kwl[] = { "_TZE200_ivdc0kwl" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_ivdc0kwl_3[] = {"auto", "manual", "off", "on"};
constexpr const char* kAutoOpts__TZE200_ivdc0kwl_4[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE200_ivdc0kwl_22[] = {"0", "1"};
constexpr Expose kAutoExposes__TZE200_ivdc0kwl[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -10, 10, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ivdc0kwl_3, 4},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_ivdc0kwl_4, 2},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"eco", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"window", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 15, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 20, 35, 0},
    {"position", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ivdc0kwl_22, 2},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ivdc0kwl{
    .zigbee_models=kM__TZE200_ivdc0kwl,.zigbee_models_count=sizeof(kM__TZE200_ivdc0kwl)/sizeof(kM__TZE200_ivdc0kwl[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ivdc0kwl,.manufacturer_names_count=1,
    .model="TS0601__TZE200_ivdc0kwl",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ivdc0kwl,.exposes_count=sizeof(kAutoExposes__TZE200_ivdc0kwl)/sizeof(kAutoExposes__TZE200_ivdc0kwl[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ivdc0kwl,
    .from_zigbee_count=sizeof(kFz__TZE200_ivdc0kwl)/sizeof(kFz__TZE200_ivdc0kwl[0]),
    .to_zigbee=kTz__TZE200_ivdc0kwl,
    .to_zigbee_count=sizeof(kTz__TZE200_ivdc0kwl)/sizeof(kTz__TZE200_ivdc0kwl[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
