// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: MAZDA TR-M2Z thermostatic radiator valve (TS0601 / _TZE284_k6rdmisz).
// Parity fixes over the auto-port:
//   1. DP map count was 23 while the table holds 24 entries, so DP47
//      local_temperature_calibration was silently truncated and never decoded.
//   2. DP47 carried divisor=1, but z2m wires `localTempCalibration3` whose
//      decode is v/10 (the wire is a signed s32 in tenths of a degree, already
//      sign-reinterpreted by decode_tuya_dp). divisor=10 restores the scale.
// z2m-source: zigbee-herdsman-converters/src/devices/mazda.ts.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday, frost_temperature; z2m also lists running_state, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/word_keys.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::mazda {
namespace {

// z2m (mazda.ts #TR-M2Z): DP2 is thermostatSystemModeAndPresetMap, one enum for two keys: wire 0..5 -> heat, 6 -> off (system_mode; write heat -> 0, off -> 6) and
// 0 / 6 -> none, 1 schedule, 2 eco, 3 comfort, 4 frost_protection, 5 holiday (preset; write none -> 0). The shared map held both as Raw rows, which neither decode nor write.
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_k6rdmisz_system_mode_dp2[] = { { 0, "heat" }, { 1, "heat" }, { 2, "heat" }, { 3, "heat" }, { 4, "heat" }, { 5, "heat" }, { 6, "off" } };
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_k6rdmisz_preset_dp2[] = { { 0, "none" }, { 1, "schedule" }, { 2, "eco" }, { 3, "comfort" }, { 4, "frost_protection" }, { 5, "holiday" }, { 6, "none" } };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_k6rdmisz[] = {
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_k6rdmisz_system_mode_dp2, sizeof(kEnum__TZE284_k6rdmisz_system_mode_dp2)/sizeof(kEnum__TZE284_k6rdmisz_system_mode_dp2[0]) },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_k6rdmisz_preset_dp2, sizeof(kEnum__TZE284_k6rdmisz_preset_dp2)/sizeof(kEnum__TZE284_k6rdmisz_preset_dp2[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "frost_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "temperature_sensitivity", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 35, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 6, 7),
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
// BUGFIX (z2m v26.99.0 parity sweep): the count was the literal 24 while
// kEntries__TZE284_k6rdmisz holds 23 rows — every DP lookup that missed walked one
// element past the end of the array. Made sizeof-derived so it cannot
// drift again when a DP is added or removed.
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_k6rdmisz{
    kEntries__TZE284_k6rdmisz, sizeof(kEntries__TZE284_k6rdmisz) / sizeof(kEntries__TZE284_k6rdmisz[0]) };
constexpr FzConverter kFzDp__TZE284_k6rdmisz{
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
    .user_config       = &kMap__TZE284_k6rdmisz,
};
const FzConverter* const kFz__TZE284_k6rdmisz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_k6rdmisz,
};
// Final review I-2: z2m's thermostatSystemModeAndPresetMap reads a word (getFromLookup throws for a number); a number was the raw DP2 enum value cut to 8 bits (preset 6 or system_mode 262 turned the
// radiator off, system_mode 3 set the comfort preset). system_mode and preset take their words only.
constexpr ::zhc::tuya::TuyaWordKey kWordKeys__TZE284_k6rdmisz[] = { {"system_mode", false}, {"preset", false} };
constexpr TzConverter kTzDp__TZE284_k6rdmisz{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_word_keys<kWordKeys__TZE284_k6rdmisz, 2>,
    .user_config = &kMap__TZE284_k6rdmisz,
};
const TzConverter* const kTz__TZE284_k6rdmisz[] = { &kTzDp__TZE284_k6rdmisz };
constexpr const char* kM__TZE284_k6rdmisz[] = { "TS0601" };
constexpr const char* kN__TZE284_k6rdmisz[] = { "_TZE284_k6rdmisz" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kEnum_TZE284_k6rdmisz_system_mode[] = { "off", "heat" };
constexpr const char* kEnum_TZE284_k6rdmisz_preset[] = { "schedule", "eco", "comfort", "frost_protection", "holiday" };
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0, ExposeCategory::Config},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Indicates if window is open", nullptr, 0, ExposeCategory::Diagnostic},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, "When Anti-Freezing function is activated, the temperature in the house is kept at 8 \xc2\xb0""C.", nullptr, 0},
    {"alarm_switch", ExposeType::Binary, Access::State, nullptr, "Thermostat in error state", nullptr, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Comfort mode temperature", nullptr, 0, ExposeCategory::Config, 5, 35},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Eco mode temperature", nullptr, 0, ExposeCategory::Config, 5, 35},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Holiday mode temperature", nullptr, 0, ExposeCategory::Config, 5, 35},
    {"temperature_sensitivity", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature sensitivity", nullptr, 0, ExposeCategory::State, 5, 50, 5, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Basic modes", kEnum_TZE284_k6rdmisz_system_mode, 2},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE284_k6rdmisz_preset, 5},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -95, 150, 5, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"frost_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefMaz__TZE284_k6rdmisz{
    .zigbee_models=kM__TZE284_k6rdmisz,.zigbee_models_count=sizeof(kM__TZE284_k6rdmisz)/sizeof(kM__TZE284_k6rdmisz[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_k6rdmisz,.manufacturer_names_count=1,
    .model="TR-M2Z",.vendor="Mazda",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_k6rdmisz,
    .from_zigbee_count=sizeof(kFz__TZE284_k6rdmisz)/sizeof(kFz__TZE284_k6rdmisz[0]),
    .to_zigbee=kTz__TZE284_k6rdmisz,
    .to_zigbee_count=sizeof(kTz__TZE284_k6rdmisz)/sizeof(kTz__TZE284_k6rdmisz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::mazda
