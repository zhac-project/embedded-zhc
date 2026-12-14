// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/engo.ts (fingerprint TS0601 / _TZE200_gtouvmvl).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday, min_floor_temp_cooling; z2m also lists min_floor_temp_coolnig, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::engo {
namespace {

static constexpr const auto& kEnum__TZE200_gtouvmvl_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d9b7da10b22f;

static constexpr const auto& kEnum__TZE200_gtouvmvl_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f93106483afa;

static constexpr const auto& kEnum__TZE200_gtouvmvl_sensor_choose_dp43 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ea4a850bc650;

static constexpr const auto& kEnum__TZE200_gtouvmvl_preset_dp58 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_842f7a71036f;

static constexpr const auto& kEnum__TZE200_gtouvmvl_control_algorithm_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d;

static constexpr const auto& kEnum__TZE200_gtouvmvl_valve_protection_dp108 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d49e67ff1aeb;

static constexpr const auto& kEnum__TZE200_gtouvmvl_temp_resolution_dp117 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_94f9d863d330;

static constexpr const auto& kEnum__TZE200_gtouvmvl_comfort_warm_floor_dp118 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c78603d43323;

static constexpr const auto& kEnum__TZE200_gtouvmvl_sensor_error_dp120 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_49e05d7e300e;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_gtouvmvl[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_system_mode_dp2, sizeof(kEnum__TZE200_gtouvmvl_system_mode_dp2)/sizeof(kEnum__TZE200_gtouvmvl_system_mode_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_running_state_dp3, sizeof(kEnum__TZE200_gtouvmvl_running_state_dp3)/sizeof(kEnum__TZE200_gtouvmvl_running_state_dp3[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 32, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 33, "holiday_days", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 34, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 35, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 43, "sensor_choose", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_sensor_choose_dp43, sizeof(kEnum__TZE200_gtouvmvl_sensor_choose_dp43)/sizeof(kEnum__TZE200_gtouvmvl_sensor_choose_dp43[0]) },
    { 44, "backlight", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_preset_dp58, sizeof(kEnum__TZE200_gtouvmvl_preset_dp58)/sizeof(kEnum__TZE200_gtouvmvl_preset_dp58[0]) },
    { 101, "control_algorithm", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_control_algorithm_dp101, sizeof(kEnum__TZE200_gtouvmvl_control_algorithm_dp101)/sizeof(kEnum__TZE200_gtouvmvl_control_algorithm_dp101[0]) },
    { 102, "max_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "min_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "max_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "min_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "valve_protection", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_valve_protection_dp108, sizeof(kEnum__TZE200_gtouvmvl_valve_protection_dp108)/sizeof(kEnum__TZE200_gtouvmvl_valve_protection_dp108[0]) },
    ::zhc::tuya::dp::schedule_day(109, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(110, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(111, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(112, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(113, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(114, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(115, "schedule_sunday", 4, 7),
    { 116, "floor_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 117, "temp_resolution", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_temp_resolution_dp117, sizeof(kEnum__TZE200_gtouvmvl_temp_resolution_dp117)/sizeof(kEnum__TZE200_gtouvmvl_temp_resolution_dp117[0]) },
    { 118, "comfort_warm_floor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_comfort_warm_floor_dp118, sizeof(kEnum__TZE200_gtouvmvl_comfort_warm_floor_dp118)/sizeof(kEnum__TZE200_gtouvmvl_comfort_warm_floor_dp118[0]) },
    { 120, "sensor_error", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_gtouvmvl_sensor_error_dp120, sizeof(kEnum__TZE200_gtouvmvl_sensor_error_dp120)/sizeof(kEnum__TZE200_gtouvmvl_sensor_error_dp120[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_gtouvmvl{ kEntries__TZE200_gtouvmvl, 34 };
constexpr FzConverter kFzDp__TZE200_gtouvmvl{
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
    .user_config       = &kMap__TZE200_gtouvmvl,
};
const FzConverter* const kFz__TZE200_gtouvmvl[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_gtouvmvl,
};
constexpr TzConverter kTzDp__TZE200_gtouvmvl{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_gtouvmvl,
};
const TzConverter* const kTz__TZE200_gtouvmvl[] = { &kTzDp__TZE200_gtouvmvl };
constexpr const char* kM__TZE200_gtouvmvl[] = { "TS0601" };
constexpr const char* kN__TZE200_gtouvmvl[] = { "_TZE200_gtouvmvl" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kEnum_TZE200_gtouvmvl_system_mode[] = { "heat", "cool" };
constexpr const char* kEnum_TZE200_gtouvmvl_running_state[] = { "idle", "heat", "cool" };
constexpr const char* kEnum_TZE200_gtouvmvl_preset[] = { "manual", "schedule", "holiday", "frost" };
constexpr const char* kEnum_TZE200_gtouvmvl_sensor_error[] = { "normal", "E1", "E2" };
constexpr const char* kEnum_TZE200_gtouvmvl_sensor_choose[] = { "internal", "floor_temp", "external", "external_on_off" };
constexpr const char* kEnum_TZE200_gtouvmvl_control_algorithm[] = { "TPI_UFH", "TPI_RAD", "TPI_ELE", "HIS_02", "HIS_04", "HIS_06", "HIS_08", "HIS_10", "HIS_20", "HIS_30", "HIS_40" };
constexpr const char* kEnum_TZE200_gtouvmvl_valve_protection[] = { "off", "on", "anti_stop" };
constexpr const char* kEnum_TZE200_gtouvmvl_comfort_warm_floor[] = { "OFF", "LEVEL1", "LEVEL2", "LEVEL3", "LEVEL4", "LEVEL5" };
constexpr const char* kEnum_TZE200_gtouvmvl_temp_resolution[] = { "one", "five" };
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "Turn the thermostat ON/OFF", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kEnum_TZE200_gtouvmvl_system_mode, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured room temperature", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -35, 35, 5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kEnum_TZE200_gtouvmvl_running_state, 3},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE200_gtouvmvl_preset, 4},
    {"floor_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured floor temperature", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured humidity", nullptr, 0},
    {"backlight", ExposeType::Numeric, Access::StateSet, "%", "Backlight brightness", nullptr, 0, ExposeCategory::State, 0, 100},
    {"sensor_error", ExposeType::Enum, Access::State, nullptr, "Sensor error status", kEnum_TZE200_gtouvmvl_sensor_error, 3},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"sensor_choose", ExposeType::Enum, Access::StateSet, nullptr, "Sensor selection S1/S2", kEnum_TZE200_gtouvmvl_sensor_choose, 4},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Holiday temperature", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"holiday_days", ExposeType::Numeric, Access::StateSet, "days", "Number of holiday days", nullptr, 0, ExposeCategory::State, 1, 30, 1},
    {"frost_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Frost protection temperature", nullptr, 0, ExposeCategory::State, 50, 170, 5, 1},
    {"max_floor_temp_heating", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Maximum floor temperature while heating (requires sensor mode floor_temp)", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"min_floor_temp_heating", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Minimum floor temperature while heating (requires sensor mode floor_temp)", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"max_floor_temp_cooling", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Maximum floor temperature while cooling (requires sensor mode floor_temp)", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"control_algorithm", ExposeType::Enum, Access::StateSet, nullptr, "Control algorithm", kEnum_TZE200_gtouvmvl_control_algorithm, 11},
    {"valve_protection", ExposeType::Enum, Access::StateSet, nullptr, "Prevents valve blockage during long periods of inactivity", kEnum_TZE200_gtouvmvl_valve_protection, 3},
    {"comfort_warm_floor", ExposeType::Enum, Access::StateSet, nullptr, "Comfort warm floor setting", kEnum_TZE200_gtouvmvl_comfort_warm_floor, 6},
    {"temp_resolution", ExposeType::Enum, Access::StateSet, nullptr, "Temperature resolution", kEnum_TZE200_gtouvmvl_temp_resolution, 2},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Max temperature", nullptr, 0, ExposeCategory::State, 5, 45},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Min temperature", nullptr, 0, ExposeCategory::State, 5, 45},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"min_floor_temp_cooling", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefEng__TZE200_gtouvmvl{
    .zigbee_models=kM__TZE200_gtouvmvl,.zigbee_models_count=sizeof(kM__TZE200_gtouvmvl)/sizeof(kM__TZE200_gtouvmvl[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_gtouvmvl,.manufacturer_names_count=1,
    .model="EONE-BATB",.vendor="Engo",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_gtouvmvl,
    .from_zigbee_count=sizeof(kFz__TZE200_gtouvmvl)/sizeof(kFz__TZE200_gtouvmvl[0]),
    .to_zigbee=kTz__TZE200_gtouvmvl,
    .to_zigbee_count=sizeof(kTz__TZE200_gtouvmvl)/sizeof(kTz__TZE200_gtouvmvl[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::engo
