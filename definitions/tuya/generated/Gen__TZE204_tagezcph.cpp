// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_tagezcph).
// Hand-fixed (z2m v26.139.0, tuya.ts #PRO-900Z): factory_reset is DP28
// `lookup({factory_reset: true})` with the option "factory_reset" (#13848);
// the DP28 row was missing, so the expose wrote nothing.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_tagezcph_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_47ccb84f546d;

static constexpr const auto& kEnum__TZE204_tagezcph_running_state_dp36 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_979ad3339db3;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_tagezcph_sensor_dp43[] = {
    { 0, "IN" },
    { 2, "OU" },
    { 1, "AL" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_tagezcph_factory_reset_dp28[] = {
    { 1, "factory_reset" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_tagezcph[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_tagezcph_preset_dp2, sizeof(kEnum__TZE204_tagezcph_preset_dp2)/sizeof(kEnum__TZE204_tagezcph_preset_dp2[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 28, "factory_reset", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_tagezcph_factory_reset_dp28, sizeof(kEnum__TZE204_tagezcph_factory_reset_dp28)/sizeof(kEnum__TZE204_tagezcph_factory_reset_dp28[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 36, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_tagezcph_running_state_dp36, sizeof(kEnum__TZE204_tagezcph_running_state_dp36)/sizeof(kEnum__TZE204_tagezcph_running_state_dp36[0]) },
    { 39, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },   // z2m lookup({ON: true, OFF: false}) (tuya.ts:23490), Task 49
    { 40, "eco_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },      // tuya.ts:23491
    { 43, "sensor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_tagezcph_sensor_dp43, sizeof(kEnum__TZE204_tagezcph_sensor_dp43)/sizeof(kEnum__TZE204_tagezcph_sensor_dp43[0]) },
    { 102, "external_temperature_input", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(101, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(105, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(106, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(107, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(108, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(109, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(110, "schedule_sunday", 4, 7),
    { 111, "min_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 112, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "display_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_tagezcph{ kEntries__TZE204_tagezcph, sizeof(kEntries__TZE204_tagezcph) / sizeof(kEntries__TZE204_tagezcph[0]) };
constexpr FzConverter kFzDp__TZE204_tagezcph{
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
    .user_config       = &kMap__TZE204_tagezcph,
};
const FzConverter* const kFz__TZE204_tagezcph[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_tagezcph,
};
constexpr TzConverter kTzDp__TZE204_tagezcph{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_tagezcph,
};
const TzConverter* const kTz__TZE204_tagezcph[] = { &kTzDp__TZE204_tagezcph };
constexpr const char* kM__TZE204_tagezcph[] = { "TS0601" };
constexpr const char* kN__TZE204_tagezcph[] = { "_TZE204_tagezcph" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_tagezcph_3[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_tagezcph_4[] = {"manual", "auto"};
constexpr const char* kAutoOpts__TZE204_tagezcph_8[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_tagezcph_14[] = {"IN", "OU", "AL"};
constexpr const char* kAutoOpts__TZE204_tagezcph_25[] = {"factory_reset"};
constexpr Expose kAutoExposes__TZE204_tagezcph[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_tagezcph_3, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_tagezcph_4, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_tagezcph_8, 2},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"min_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_tagezcph_14, 3, ExposeCategory::Config},
    {"external_temperature_input", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"display_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"factory_reset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_tagezcph_25, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_tagezcph{
    .zigbee_models=kM__TZE204_tagezcph,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_tagezcph,.manufacturer_names_count=1,
    .model="PRO-900Z",.vendor="ElectSmart",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_tagezcph,.exposes_count=sizeof(kAutoExposes__TZE204_tagezcph)/sizeof(kAutoExposes__TZE204_tagezcph[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_tagezcph,
    .from_zigbee_count=sizeof(kFz__TZE204_tagezcph)/sizeof(kFz__TZE204_tagezcph[0]),
    .to_zigbee=kTz__TZE204_tagezcph,
    .to_zigbee_count=sizeof(kTz__TZE204_tagezcph)/sizeof(kTz__TZE204_tagezcph[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
