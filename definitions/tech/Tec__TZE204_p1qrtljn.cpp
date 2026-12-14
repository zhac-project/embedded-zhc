// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tech VNTH-T2_v2 (TS0601 / _TZE204_p1qrtljn) — DP-mapped thermostatic
// radiator valve (v2 adds DP 39 scale_protection). Hand-promoted from
// auto-generated DP extract; model string renamed from
// "TS0601__TZE204_p1qrtljn" to "VNTH-T2_v2" to match z2m source.
// Graduated out of generated/ to add the dropped system_mode channel: z2m
// fans DP 101 to BOTH `state` (on/off) AND `system_mode` (lookup
// {heat: true, off: false}). The auto extract kept only `state`; the second
// row uses the new kTuyaDpFlagBoolEnum to emit "heat"/"off".
// z2m-source: tech.ts #VNTH-T2_v2.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday, state, fault_alarm; z2m also lists away_mode, valve_alarm, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tech {
namespace {

static constexpr const auto& kEnum__TZE204_p1qrtljn_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

// z2m DP 101 lookup({heat: true, off: false}) over the boolean state DP.
static constexpr const auto& kEnum__TZE204_p1qrtljn_system_mode_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b965c9594bf1;

static constexpr const auto& kEnum__TZE204_p1qrtljn_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b1f5b37dc402;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_p1qrtljn[] = {
    { 101, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "system_mode", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_p1qrtljn_system_mode_dp101, sizeof(kEnum__TZE204_p1qrtljn_system_mode_dp101)/sizeof(kEnum__TZE204_p1qrtljn_system_mode_dp101[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p1qrtljn_running_state_dp3, sizeof(kEnum__TZE204_p1qrtljn_running_state_dp3)/sizeof(kEnum__TZE204_p1qrtljn_running_state_dp3[0]) },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "min_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 35, "fault_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p1qrtljn_preset_dp2, sizeof(kEnum__TZE204_p1qrtljn_preset_dp2)/sizeof(kEnum__TZE204_p1qrtljn_preset_dp2[0]) },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 6, 7),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_p1qrtljn{
    kEntries__TZE204_p1qrtljn,
    sizeof(kEntries__TZE204_p1qrtljn) / sizeof(kEntries__TZE204_p1qrtljn[0]) };
constexpr FzConverter kFzDp__TZE204_p1qrtljn{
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
    .user_config       = &kMap__TZE204_p1qrtljn,
};
const FzConverter* const kFz__TZE204_p1qrtljn[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_p1qrtljn,
};
constexpr TzConverter kTzDp__TZE204_p1qrtljn{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_p1qrtljn,
};
const TzConverter* const kTz__TZE204_p1qrtljn[] = { &kTzDp__TZE204_p1qrtljn };
constexpr const char* kM__TZE204_p1qrtljn[] = { "TS0601" };
constexpr const char* kN__TZE204_p1qrtljn[] = { "_TZE204_p1qrtljn" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kEnum_TZE204_p1qrtljn_system_mode[] = { "heat", "off" };
constexpr const char* kEnum_TZE204_p1qrtljn_preset[] = { "manual", "schedule", "eco", "comfort", "antifrost", "holiday" };
constexpr const char* kEnum_TZE204_p1qrtljn_running_state[] = { "idle", "heat" };
constexpr Expose kAutoExposes[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Indicates if window is open", nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kEnum_TZE204_p1qrtljn_system_mode, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -90, 90, 5, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE204_p1qrtljn_preset, 6},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kEnum_TZE204_p1qrtljn_running_state, 2},
    {"temperature_sensitivity", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature sensitivity", nullptr, 0, ExposeCategory::State, 5, 50, 5, 1},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Comfort temperature", nullptr, 0, ExposeCategory::State, 0, 300, 5, 1},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Eco temperature", nullptr, 0, ExposeCategory::State, 0, 350, 5, 1},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Holiday temperature", nullptr, 0, ExposeCategory::State, 0, 300, 5, 1},
    {"min_temperature_limit", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Minimum temperature limit for frost protection. Turns the thermostat on regardless of setpoint if the temperature drops below this.", nullptr, 0, ExposeCategory::State, 50, 150, 5, 1},
    {"scale_protection", ExposeType::Binary, Access::StateSet, nullptr, "If the heat sink is not fully opened within two weeks or is not used for a long time, the valve will be blocked due to silting up and the heat sink will not be able to be used. To ensure normal use of the heat sink, the controller will automatically open the valve fully every two weeks. It will run for 30 seconds per time with the screen displaying \"Ad\", then return to its normal working state again.", nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, "Indicates if the frost protection mode is enabled", nullptr, 0, ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"fault_alarm", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefTec__TZE204_p1qrtljn{
    .zigbee_models=kM__TZE204_p1qrtljn,.zigbee_models_count=sizeof(kM__TZE204_p1qrtljn)/sizeof(kM__TZE204_p1qrtljn[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_p1qrtljn,.manufacturer_names_count=1,
    .model="VNTH-T2_v2",.vendor="Tech",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_p1qrtljn,
    .from_zigbee_count=sizeof(kFz__TZE204_p1qrtljn)/sizeof(kFz__TZE204_p1qrtljn[0]),
    .to_zigbee=kTz__TZE204_p1qrtljn,
    .to_zigbee_count=sizeof(kTz__TZE204_p1qrtljn)/sizeof(kTz__TZE204_p1qrtljn[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::tech
