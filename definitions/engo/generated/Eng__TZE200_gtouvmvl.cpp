// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/engo.ts (fingerprint TS0601 / _TZE200_gtouvmvl).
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
constexpr const char* kAutoExposes_comfort_warm_floor_values[] = { "OFF", "LEVEL1", "LEVEL2", "LEVEL3", "LEVEL4", "LEVEL5" };
constexpr const char* kAutoExposes_control_algorithm_values[] = { "TPI_UFH", "TPI_RAD", "TPI_ELE", "HIS_02", "HIS_04", "HIS_06", "HIS_08", "HIS_10", "HIS_20", "HIS_30", "HIS_40" };
constexpr const char* kAutoExposes_preset_values[] = { "manual", "schedule", "holiday", "frost" };
constexpr const char* kAutoExposes_running_state_values[] = { "idle", "heat", "cool" };
constexpr const char* kAutoExposes_sensor_choose_values[] = { "internal", "floor_temp", "external", "external_on_off" };
constexpr const char* kAutoExposes_sensor_error_values[] = { "normal", "E1", "E2" };
constexpr const char* kAutoExposes_system_mode_values[] = { "heat", "cool" };
constexpr const char* kAutoExposes_temp_resolution_values[] = { "one", "five" };
constexpr const char* kAutoExposes_valve_protection_values[] = { "off", "on", "anti_stop" };
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_system_mode_values, sizeof(kAutoExposes_system_mode_values)/sizeof(kAutoExposes_system_mode_values[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoExposes_running_state_values, sizeof(kAutoExposes_running_state_values)/sizeof(kAutoExposes_running_state_values[0])},
    {"current_heating_setpoint", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"holiday_days", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sensor_choose", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_sensor_choose_values, sizeof(kAutoExposes_sensor_choose_values)/sizeof(kAutoExposes_sensor_choose_values[0])},
    {"backlight", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_preset_values, sizeof(kAutoExposes_preset_values)/sizeof(kAutoExposes_preset_values[0])},
    {"control_algorithm", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_control_algorithm_values, sizeof(kAutoExposes_control_algorithm_values)/sizeof(kAutoExposes_control_algorithm_values[0])},
    {"max_floor_temp_heating", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_floor_temp_heating", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"max_floor_temp_cooling", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_floor_temp_cooling", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"frost_set", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"valve_protection", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_valve_protection_values, sizeof(kAutoExposes_valve_protection_values)/sizeof(kAutoExposes_valve_protection_values[0])},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"floor_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"temp_resolution", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_temp_resolution_values, sizeof(kAutoExposes_temp_resolution_values)/sizeof(kAutoExposes_temp_resolution_values[0])},
    {"comfort_warm_floor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_comfort_warm_floor_values, sizeof(kAutoExposes_comfort_warm_floor_values)/sizeof(kAutoExposes_comfort_warm_floor_values[0])},
    {"sensor_error", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoExposes_sensor_error_values, sizeof(kAutoExposes_sensor_error_values)/sizeof(kAutoExposes_sensor_error_values[0])},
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
