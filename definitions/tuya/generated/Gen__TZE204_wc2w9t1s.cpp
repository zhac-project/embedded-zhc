// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_wc2w9t1s).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_wc2w9t1s_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5eccfabae18d;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_wc2w9t1s_valve_dp36[] = { { 0, "close" }, { 1, "open" } };
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_wc2w9t1s_running_dp36[] = { { 0, "idle" }, { 1, "heat" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_wc2w9t1s[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_wc2w9t1s_preset_dp2, sizeof(kEnum__TZE204_wc2w9t1s_preset_dp2)/sizeof(kEnum__TZE204_wc2w9t1s_preset_dp2[0]) },
    { 10, "frost", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 18, "min_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m tuya.ts:29631-29641 `[36, null, from: v => ({valve_state: open|close, running_state: heat|idle})]`: one boolean datapoint, two keys (read only).
    { 36, "valve_state", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_wc2w9t1s_valve_dp36, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    { 36, "running_state", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE204_wc2w9t1s_running_dp36, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    ::zhc::tuya::dp::schedule_day(65, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(66, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(67, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(68, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(69, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(70, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(71, "schedule_sunday", 6, 7),
    { 107, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 112, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 116, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_wc2w9t1s{ kEntries__TZE204_wc2w9t1s, sizeof(kEntries__TZE204_wc2w9t1s)/sizeof(kEntries__TZE204_wc2w9t1s[0]) };
constexpr FzConverter kFzDp__TZE204_wc2w9t1s{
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
    .user_config       = &kMap__TZE204_wc2w9t1s,
};
const FzConverter* const kFz__TZE204_wc2w9t1s[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_wc2w9t1s,
};
constexpr TzConverter kTzDp__TZE204_wc2w9t1s{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_wc2w9t1s,
};
const TzConverter* const kTz__TZE204_wc2w9t1s[] = { &kTzDp__TZE204_wc2w9t1s };
constexpr const char* kM__TZE204_wc2w9t1s[] = { "TS0601" };
constexpr const char* kN__TZE204_wc2w9t1s[] = { "_TZE204_wc2w9t1s" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_wc2w9t1s_3[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_wc2w9t1s_4[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_wc2w9t1s_5[] = {"auto", "manual", "eco"};
constexpr const char* kAutoOpts__TZE204_wc2w9t1s_8[] = {"open", "close"};
constexpr Expose kAutoExposes__TZE204_wc2w9t1s[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 600, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_wc2w9t1s_3, 2},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_wc2w9t1s_4, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_wc2w9t1s_5, 3},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"valve_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_wc2w9t1s_8, 2},
    {"frost", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 50, 5, 1},
    {"min_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 600, 5, 1},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_wc2w9t1s{
    .zigbee_models=kM__TZE204_wc2w9t1s,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_wc2w9t1s,.manufacturer_names_count=1,
    .model="BOT-R9V-ZB",.vendor="Beok",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_wc2w9t1s,.exposes_count=sizeof(kAutoExposes__TZE204_wc2w9t1s)/sizeof(kAutoExposes__TZE204_wc2w9t1s[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_wc2w9t1s,
    .from_zigbee_count=sizeof(kFz__TZE204_wc2w9t1s)/sizeof(kFz__TZE204_wc2w9t1s[0]),
    .to_zigbee=kTz__TZE204_wc2w9t1s,
    .to_zigbee_count=sizeof(kTz__TZE204_wc2w9t1s)/sizeof(kTz__TZE204_wc2w9t1s[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_time_start=1 };   // timeStart "1970" (z2m v26.133.0, #13713)
}  // namespace zhc::devices::tuya
