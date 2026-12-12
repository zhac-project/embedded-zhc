// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_cgr0rhza).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_cgr0rhza_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6cc28c2134f;

static constexpr const auto& kEnum__TZE284_cgr0rhza_system_mode_dp49 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_cgr0rhza[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_cgr0rhza_preset_dp2, sizeof(kEnum__TZE284_cgr0rhza_preset_dp2)/sizeof(kEnum__TZE284_cgr0rhza_preset_dp2[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 8, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "open_window", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 24, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 25, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 4, 7),
    ::zhc::tuya::dp::error_or_battery_low(35, "fault_alarm"),
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 49, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_cgr0rhza_system_mode_dp49, sizeof(kEnum__TZE284_cgr0rhza_system_mode_dp49)/sizeof(kEnum__TZE284_cgr0rhza_system_mode_dp49[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_cgr0rhza{ kEntries__TZE284_cgr0rhza, 21 };
constexpr FzConverter kFzDp__TZE284_cgr0rhza{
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
    .user_config       = &kMap__TZE284_cgr0rhza,
};
const FzConverter* const kFz__TZE284_cgr0rhza[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_cgr0rhza,
};
constexpr TzConverter kTzDp__TZE284_cgr0rhza{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_cgr0rhza,
};
const TzConverter* const kTz__TZE284_cgr0rhza[] = { &kTzDp__TZE284_cgr0rhza };
constexpr const char* kM__TZE284_cgr0rhza[] = { "TS0601" };
constexpr const char* kN__TZE284_cgr0rhza[] = { "_TZE284_cgr0rhza" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_cgr0rhza_7[] = {"manual", "schedule", "eco", "comfort", "antifrost", "off"};
constexpr const char* kAutoOpts__TZE284_cgr0rhza_8[] = {"off", "heat"};
constexpr Expose kAutoExposes__TZE284_cgr0rhza[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_cgr0rhza_7, 6},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_cgr0rhza_8, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -12, 12, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"scale_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"error", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_cgr0rhza{
    .zigbee_models=kM__TZE284_cgr0rhza,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_cgr0rhza,.manufacturer_names_count=1,
    .model="TS0601_thermostat_6",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_cgr0rhza,.exposes_count=sizeof(kAutoExposes__TZE284_cgr0rhza)/sizeof(kAutoExposes__TZE284_cgr0rhza[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_cgr0rhza,
    .from_zigbee_count=sizeof(kFz__TZE284_cgr0rhza)/sizeof(kFz__TZE284_cgr0rhza[0]),
    .to_zigbee=kTz__TZE284_cgr0rhza,
    .to_zigbee_count=sizeof(kTz__TZE284_cgr0rhza)/sizeof(kTz__TZE284_cgr0rhza[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
