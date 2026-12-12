// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_vjpaih9f).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/thermostat_14.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_vjpaih9f_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779;

// DP2 also carries system_mode (z2m thermostatSystemModeAndPresetMap, v26.125.0):
// decode fans out with `preset`; a system_mode write hits the first match
// (heat=0, auto=1, off=6), same as upstream's toMap.
static constexpr const auto& kEnum__TZE284_vjpaih9f_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_820397c66188;

static constexpr const auto& kEntries__TZE284_vjpaih9f = ::zhc::tuya::kThermostat14Rows;   // Task 49: own rows (DP3 running_state, DP15 window_open added)
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_vjpaih9f{ kEntries__TZE284_vjpaih9f, sizeof(kEntries__TZE284_vjpaih9f)/sizeof(kEntries__TZE284_vjpaih9f[0]) };
constexpr FzConverter kFzDp__TZE284_vjpaih9f{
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
    .user_config       = &kMap__TZE284_vjpaih9f,
};
const FzConverter* const kFz__TZE284_vjpaih9f[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_vjpaih9f,
};
constexpr TzConverter kTzDp__TZE284_vjpaih9f{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_vjpaih9f,
};
const TzConverter* const kTz__TZE284_vjpaih9f[] = { &kTzDp__TZE284_vjpaih9f };
constexpr const char* kM__TZE284_vjpaih9f[] = { "TS0601" };
constexpr const char* kN__TZE284_vjpaih9f[] = { "_TZE284_vjpaih9f" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_vjpaih9f_2[] = {"manual", "schedule", "eco", "comfort", "frost_protection", "holiday", "off"};
constexpr const char* kAutoOpts__TZE284_vjpaih9f_3[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE284_vjpaih9f_sm[] = {"off", "heat", "auto"};
constexpr Expose kAutoExposes__TZE284_vjpaih9f[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_vjpaih9f_2, 7},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_vjpaih9f_sm, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_vjpaih9f_3, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -95, 95, 5, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"window_open", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 150, 5, 1},
    {"scale_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"error", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_vjpaih9f{
    .zigbee_models=kM__TZE284_vjpaih9f,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_vjpaih9f,.manufacturer_names_count=1,
    .model="TS0601_thermostat_14",.vendor="AVATTO",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_vjpaih9f,.exposes_count=sizeof(kAutoExposes__TZE284_vjpaih9f)/sizeof(kAutoExposes__TZE284_vjpaih9f[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_vjpaih9f,
    .from_zigbee_count=sizeof(kFz__TZE284_vjpaih9f)/sizeof(kFz__TZE284_vjpaih9f[0]),
    .to_zigbee=kTz__TZE284_vjpaih9f,
    .to_zigbee_count=sizeof(kTz__TZE284_vjpaih9f)/sizeof(kTz__TZE284_vjpaih9f[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
