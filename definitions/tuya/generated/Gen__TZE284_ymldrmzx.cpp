// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_ymldrmzx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_ymldrmzx_preset_dp2[] = {
    { 0, "schedule" },
    { 1, "holiday" },
    { 2, "manual" },
};

static constexpr const auto& kEnum__TZE284_ymldrmzx_screen_orientation_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c482fdb1c8d2;

// z2m tuya.ts:13344 `[4, "current_heating_setpoint", divideByWithLimits(10, 0, 35)]`.
constexpr ::zhc::tuya::TuyaClampCfg kSetpointLimits__TZE284_ymldrmzx{ 0.0, 35.0 };
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_ymldrmzx_system_mode_dp113[] = { { 0, "auto" }, { 1, "off" } };   // z2m lookup({auto: false, off: true}) on a bool datapoint (tuya.ts:13383-13390)

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_ymldrmzx[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_ymldrmzx_preset_dp2, sizeof(kEnum__TZE284_ymldrmzx_preset_dp2)/sizeof(kEnum__TZE284_ymldrmzx_preset_dp2[0]) },
    ::zhc::tuya::dp::clamped(4, "current_heating_setpoint", 10, kSetpointLimits__TZE284_ymldrmzx),
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::binary(7, "child_lock"),   // z2m lockUnlock (tuya.ts:13347-13352): LOCK / UNLOCK words on the write
    ::zhc::tuya::dp::binary(14, "window_detection"),   // z2m `raw` behind e.window_detection_bool() (tuya.ts:13355): a bool datapoint
    { 15, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },   // z2m trueFalseEnum1 (v === Enum(1)) differs from a Bool row only for a boolean-typed report: pinned by t12_bool_typing, left
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "anti_scale", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 49, "valve_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "boost_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_trv603wz(103, "schedule_monday"),
    ::zhc::tuya::dp::schedule_trv603wz(104, "schedule_tuesday"),
    ::zhc::tuya::dp::schedule_trv603wz(105, "schedule_wednesday"),
    ::zhc::tuya::dp::schedule_trv603wz(106, "schedule_thursday"),
    ::zhc::tuya::dp::schedule_trv603wz(107, "schedule_friday"),
    ::zhc::tuya::dp::schedule_trv603wz(108, "schedule_saturday"),
    ::zhc::tuya::dp::schedule_trv603wz(109, "schedule_sunday"),
    ::zhc::tuya::dp::holiday_unix_ts(110, "holiday_time"),
    { 111, "screen_orientation", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_ymldrmzx_screen_orientation_dp111, sizeof(kEnum__TZE284_ymldrmzx_screen_orientation_dp111)/sizeof(kEnum__TZE284_ymldrmzx_screen_orientation_dp111[0]) },
    { 112, "antifrost_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "system_mode", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE284_ymldrmzx_system_mode_dp113, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 114, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 115, "programming_mode", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 117, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 118, "fault_code", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_ymldrmzx{ kEntries__TZE284_ymldrmzx, sizeof(kEntries__TZE284_ymldrmzx)/sizeof(kEntries__TZE284_ymldrmzx[0]) };
constexpr FzConverter kFzDp__TZE284_ymldrmzx{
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
    .user_config       = &kMap__TZE284_ymldrmzx,
};
const FzConverter* const kFz__TZE284_ymldrmzx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_ymldrmzx,
};
constexpr TzConverter kTzDp__TZE284_ymldrmzx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_ymldrmzx,
};
const TzConverter* const kTz__TZE284_ymldrmzx[] = { &kTzDp__TZE284_ymldrmzx };
constexpr const char* kM__TZE284_ymldrmzx[] = { "TS0601" };
constexpr const char* kN__TZE284_ymldrmzx[] = { "_TZE284_ymldrmzx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_ymldrmzx_7[] = {"auto", "off"};
constexpr const char* kAutoOpts__TZE284_ymldrmzx_8[] = {"schedule", "manual", "holiday"};
constexpr const char* kAutoOpts__TZE284_ymldrmzx_23[] = {"up", "right", "down", "left"};
constexpr Expose kAutoExposes__TZE284_ymldrmzx[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"window_open", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -70, 70, 5, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ymldrmzx_7, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ymldrmzx_8, 3},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 22, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"holiday_time", ExposeType::String, Access::StateSet, nullptr, "Holiday start and end time in format YYYY/MM/DD HH:MM | YYYY/MM/DD HH:MM", nullptr, 0},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_time", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::State, 0, 30, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...", nullptr, 0},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ymldrmzx_23, 4},
    {"fault_code", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_ymldrmzx{
    .zigbee_models=kM__TZE284_ymldrmzx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_ymldrmzx,.manufacturer_names_count=1,
    .model="TRV603-WZ",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_ymldrmzx,.exposes_count=sizeof(kAutoExposes__TZE284_ymldrmzx)/sizeof(kAutoExposes__TZE284_ymldrmzx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_ymldrmzx,
    .from_zigbee_count=sizeof(kFz__TZE284_ymldrmzx)/sizeof(kFz__TZE284_ymldrmzx[0]),
    .to_zigbee=kTz__TZE284_ymldrmzx,
    .to_zigbee_count=sizeof(kTz__TZE284_ymldrmzx)/sizeof(kTz__TZE284_ymldrmzx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
