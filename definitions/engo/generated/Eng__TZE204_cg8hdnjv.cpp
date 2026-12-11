// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/engo.ts (fingerprint TS0601 / _TZE204_cg8hdnjv).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::engo {
namespace {

static constexpr const auto& kEnum__TZE204_cg8hdnjv_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d9b7da10b22f;

// z2m: lookup({heat: enum(2), cool: enum(3)}, "idle") — every other raw value is idle (read-only key).
// The last row is the fallback word (kTuyaDpFlagLookupFallback, W6-H): any other raw value publishes idle.
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_cg8hdnjv_running_state_dp3[] = {
    { 2, "heat" },
    { 3, "cool" },
    { 0, "idle" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_cg8hdnjv_preset_dp58[] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 3, "frost protection" },   // z2m dp 58 "frost protection": tuya.enum(3) (W6-T7c2, T7c review I-2)
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_cg8hdnjv_control_type_dp101[] = {
    { 0, "TPI_UFH" },
    { 1, "TPI_RAD" },
    { 2, "TPI_ELE" },
    { 3, "HIS_02" },
    { 4, "HIS_04" },
    { 5, "HIS_08" },
    { 6, "HIS_12" },
    { 7, "HIS_16" },
    { 8, "HIS_20" },
    { 9, "HIS_30" },
    { 10, "HIS_40" },
};

static constexpr const auto& kEnum__TZE204_cg8hdnjv_device_pair_state_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c2bf962d66b9;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_cg8hdnjv[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_cg8hdnjv_system_mode_dp2, sizeof(kEnum__TZE204_cg8hdnjv_system_mode_dp2)/sizeof(kEnum__TZE204_cg8hdnjv_system_mode_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_cg8hdnjv_running_state_dp3, sizeof(kEnum__TZE204_cg8hdnjv_running_state_dp3)/sizeof(kEnum__TZE204_cg8hdnjv_running_state_dp3[0]), ::zhc::tuya::kTuyaDpFlagLookupFallback },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 35, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 44, "backlight_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_cg8hdnjv_preset_dp58, sizeof(kEnum__TZE204_cg8hdnjv_preset_dp58)/sizeof(kEnum__TZE204_cg8hdnjv_preset_dp58[0]) },
    { 101, "control_type", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_cg8hdnjv_control_type_dp101, sizeof(kEnum__TZE204_cg8hdnjv_control_type_dp101)/sizeof(kEnum__TZE204_cg8hdnjv_control_type_dp101[0]) },
    { 102, "delta_t_rcwc_alg", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "device_pair_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_cg8hdnjv_device_pair_state_dp103, sizeof(kEnum__TZE204_cg8hdnjv_device_pair_state_dp103)/sizeof(kEnum__TZE204_cg8hdnjv_device_pair_state_dp103[0]) },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "valve_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(109, "schedule_monday", 6, 0),
    ::zhc::tuya::dp::schedule_day(110, "schedule_tuesday", 6, 0),
    ::zhc::tuya::dp::schedule_day(111, "schedule_wednesday", 6, 0),
    ::zhc::tuya::dp::schedule_day(112, "schedule_thursday", 6, 0),
    ::zhc::tuya::dp::schedule_day(113, "schedule_friday", 6, 0),
    ::zhc::tuya::dp::schedule_day(114, "schedule_saturday", 6, 0),
    ::zhc::tuya::dp::schedule_day(115, "schedule_sunday", 6, 0),
    { 123, "trv_work_state", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 128, "trv_frost_protection", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 136, "trv_latest_firmware", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 137, "trv_firmware", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_cg8hdnjv{ kEntries__TZE204_cg8hdnjv, 28 };
constexpr FzConverter kFzDp__TZE204_cg8hdnjv{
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
    .user_config       = &kMap__TZE204_cg8hdnjv,
};
const FzConverter* const kFz__TZE204_cg8hdnjv[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_cg8hdnjv,
};
constexpr TzConverter kTzDp__TZE204_cg8hdnjv{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_cg8hdnjv,
};
const TzConverter* const kTz__TZE204_cg8hdnjv[] = { &kTzDp__TZE204_cg8hdnjv };
constexpr const char* kM__TZE204_cg8hdnjv[] = { "TS0601" };
constexpr const char* kN__TZE204_cg8hdnjv[] = { "_TZE204_cg8hdnjv" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kAutoExposes_control_type_values[] = { "TPI_UFH", "TPI_RAD", "TPI_ELE", "HIS_02", "HIS_04", "HIS_08", "HIS_12", "HIS_16", "HIS_20", "HIS_30", "HIS_40" };
constexpr const char* kAutoExposes_device_pair_state_values[] = { "none", "commutation_center", "trv" };
constexpr const char* kAutoExposes_preset_values[] = { "manual", "schedule", "frost protection" };
constexpr const char* kAutoExposes_running_state_values[] = { "idle", "heat", "cool" };
constexpr const char* kAutoExposes_system_mode_values[] = { "heat", "cool" };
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
    {"battery", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight_brightness", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_preset_values, sizeof(kAutoExposes_preset_values)/sizeof(kAutoExposes_preset_values[0])},
    {"control_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_control_type_values, sizeof(kAutoExposes_control_type_values)/sizeof(kAutoExposes_control_type_values[0])},
    {"delta_t_rcwc_alg", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_pair_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoExposes_device_pair_state_values, sizeof(kAutoExposes_device_pair_state_values)/sizeof(kAutoExposes_device_pair_state_values[0])},
    {"frost_set", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"valve_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"trv_work_state", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"trv_frost_protection", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"trv_latest_firmware", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"trv_firmware", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefEng__TZE204_cg8hdnjv{
    .zigbee_models=kM__TZE204_cg8hdnjv,.zigbee_models_count=sizeof(kM__TZE204_cg8hdnjv)/sizeof(kM__TZE204_cg8hdnjv[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_cg8hdnjv,.manufacturer_names_count=1,
    .model="E25-BATB",.vendor="Engo",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_cg8hdnjv,
    .from_zigbee_count=sizeof(kFz__TZE204_cg8hdnjv)/sizeof(kFz__TZE204_cg8hdnjv[0]),
    .to_zigbee=kTz__TZE204_cg8hdnjv,
    .to_zigbee_count=sizeof(kTz__TZE204_cg8hdnjv)/sizeof(kTz__TZE204_cg8hdnjv[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::engo
