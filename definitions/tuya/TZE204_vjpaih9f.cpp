// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601_thermostat_14 (_TZE204_vjpaih9f) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE204_vjpaih9f.cpp — z2m parity v26.92.0.
//
// Reason: local_temperature_calibration (DP47) was generated with divisor 1,
// but z2m has always applied /10 here. Until this window the triple read
// `tuya.valueConverter.localTempCalibration3`, whose body is
//     from: v => (v > 0x7fffffff ? v - 0x100000000 : v) / 10
// i.e. signed AND divided by ten. The parity tool defaulted every
// localTempCalibrationN to /1 because it could not see inside the named
// helper, so the mismatch was written off as a false flag in the previous
// window's B3 triage. v26.92.0 deleted the five localTempCalibrationN helpers
// and the triple now reads plainly as `tuya.valueConverter.divideBy10`,
// which settles it: the ez divisor was wrong and every reported calibration
// value was 10x too large (a -3.0 C offset surfaced as -30).
//
// This file is otherwise a verbatim copy of the generated definition; the only
// change is that one divisor.
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_vjpaih9f).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday; z2m also lists scale_protection, boost_heating, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/thermostat_14.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_vjpaih9f_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779;

// DP2 also carries system_mode (z2m thermostatSystemModeAndPresetMap, v26.125.0):
// decode fans out with `preset`; a system_mode write hits the first match
// (heat=0, auto=1, off=6), same as upstream's toMap.
static constexpr const auto& kEnum__TZE204_vjpaih9f_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_820397c66188;

static constexpr const auto& kEntries__TZE204_vjpaih9f = ::zhc::tuya::kThermostat14Rows;   // Task 49: own rows (DP3 running_state, DP15 window_open added)
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_vjpaih9f{ kEntries__TZE204_vjpaih9f, sizeof(kEntries__TZE204_vjpaih9f)/sizeof(kEntries__TZE204_vjpaih9f[0]) };
constexpr FzConverter kFzDp__TZE204_vjpaih9f{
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
    .user_config       = &kMap__TZE204_vjpaih9f,
};
const FzConverter* const kFz__TZE204_vjpaih9f[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_vjpaih9f,
};
constexpr TzConverter kTzDp__TZE204_vjpaih9f{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_vjpaih9f,
};
const TzConverter* const kTz__TZE204_vjpaih9f[] = { &kTzDp__TZE204_vjpaih9f };
constexpr const char* kM__TZE204_vjpaih9f[] = { "TS0601" };
constexpr const char* kN__TZE204_vjpaih9f[] = { "_TZE204_vjpaih9f" };
// Exposes: z2m's own list (tuya.ts #TS0601_thermostat_14), the keys this definition has a converter for (Task 36).
constexpr const char* kEnum_TZE204_vjpaih9f_preset[] = { "manual", "schedule", "eco", "comfort", "frost_protection", "holiday", "off" };
constexpr const char* kEnum_TZE204_vjpaih9f_system_mode[] = { "off", "heat", "auto" };
constexpr const char* kEnum_TZE204_vjpaih9f_running_state[] = { "idle", "heat" };
constexpr Expose kExposes_TZE204_vjpaih9f[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE204_vjpaih9f_preset, 7},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kEnum_TZE204_vjpaih9f_system_mode, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kEnum_TZE204_vjpaih9f_running_state, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -95, 95, 5, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0},
    { "schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Eco temperature", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Comfort temperature", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Holiday temperature", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"window_open", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Frost protection: the valve opens when the room temperature falls below this value", nullptr, 0, ExposeCategory::State, 50, 150, 5, 1},
    {"error", ExposeType::Numeric, Access::State, nullptr, "If NTC is damaged, \"Er\" will be on the TRV display.", nullptr, 0},
};
}  // namespace
extern const PreparedDefinition kDef__TZE204_vjpaih9f{
    .zigbee_models=kM__TZE204_vjpaih9f,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_vjpaih9f,.manufacturer_names_count=1,
    .model="TS0601_thermostat_14",.vendor="AVATTO",
    .meta=nullptr,.exposes=kExposes_TZE204_vjpaih9f,.exposes_count=sizeof(kExposes_TZE204_vjpaih9f)/sizeof(kExposes_TZE204_vjpaih9f[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_vjpaih9f,
    .from_zigbee_count=sizeof(kFz__TZE204_vjpaih9f)/sizeof(kFz__TZE204_vjpaih9f[0]),
    .to_zigbee=kTz__TZE204_vjpaih9f,
    .to_zigbee_count=sizeof(kTz__TZE204_vjpaih9f)/sizeof(kTz__TZE204_vjpaih9f[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
