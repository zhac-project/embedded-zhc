// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Vendor-parity rewrite: Avatto ME168_AVATTO — Thermostatic radiator valve.
// z2m-source: avatto.ts #ME168_AVATTO (fingerprint TS0601 / _TZE200_ybsqljjg, _TZE200_cxakecfo, _TZE200_4aijvczq, _TZE200_r5ksy7qo).
// Tier 2: DP47 local_temperature_calibration divisor fixed 100 -> 1. z2m wires
// `localTempCalibration2`, whose decode is identity (from: (v) => v) — the value
// is already in whole degrees (withLocalTemperatureCalibration(-30,30,1)). The
// generated /100 divisor turned a +3 °C offset into 0.03 °C (100x under-read).
// (TRV26/TRV60 use `localTempCalibration1` = v/10, correctly divisor=10.)
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: system_mode, preset, error_status; z2m also lists error, running_mode, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::avatto {
namespace {

static constexpr const auto& kEnum__TZE200_4aijvczq_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

// DP2 multiplex — z2m's thermostatSystemModeAndPresetMap publishes both
// system_mode and preset from one wire value, and accepts writes on either
// key with its own toMap. After Phase A dispatcher fix the rows fire all
// matches, so we register two Enum entries — each with the z2m toMap shape.
// fz read coverage: wire 0/1/2 decode system_mode (auto/heat/off); wire
// 1/3/4/5 decode preset (none/eco/comfort/boost). The third axis z2m calls
// `deviceMode` is the cross-product of these two — derive it downstream if
// the SPA needs it.
static constexpr const auto& kEnum__TZE200_4aijvczq_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_4aijvczq_preset_dp2[] = {
    { 1, "none" },
    { 3, "eco" },
    { 4, "comfort" },
    { 5, "boost" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_4aijvczq[] = {
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1,
        kEnum__TZE200_4aijvczq_system_mode_dp2,
        sizeof(kEnum__TZE200_4aijvczq_system_mode_dp2)/sizeof(kEnum__TZE200_4aijvczq_system_mode_dp2[0]) },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1,
        kEnum__TZE200_4aijvczq_preset_dp2,
        sizeof(kEnum__TZE200_4aijvczq_preset_dp2)/sizeof(kEnum__TZE200_4aijvczq_preset_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_4aijvczq_running_state_dp3, sizeof(kEnum__TZE200_4aijvczq_running_state_dp3)/sizeof(kEnum__TZE200_4aijvczq_running_state_dp3[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 6, 7),
    // DP35 — z2m's `errorOrBatteryLow` decoder splits one wire value into
    // either `battery_low` (wire 0 / 1) or `error` (wire >= 2). ZHC has no
    // bitmap-extract / multi-emit primitive today, so emit the raw value
    // as `error_status` (Numeric). Downstream derives battery_low from
    // error_status == 1 if needed. Documented in [[feedback-generator-scope]].
    { 35, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "boost_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "boost_timeset_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_4aijvczq{ kEntries__TZE200_4aijvczq, 24 };

constexpr const char* kSystemModeValues_ME168[] = { "auto", "heat", "off" };
constexpr const char* kPresetValues_ME168[] = { "none", "eco", "comfort", "boost" };
constexpr FzConverter kFzDp__TZE200_4aijvczq{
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
    .user_config       = &kMap__TZE200_4aijvczq,
};
const FzConverter* const kFz__TZE200_4aijvczq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_4aijvczq,
};
constexpr TzConverter kTzDp__TZE200_4aijvczq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_4aijvczq,
};
const TzConverter* const kTz__TZE200_4aijvczq[] = { &kTzDp__TZE200_4aijvczq };
constexpr const char* kM__TZE200_4aijvczq[] = { "TS0601" };
constexpr const char* kN__TZE200_4aijvczq[] = { "_TZE200_ybsqljjg", "_TZE200_cxakecfo", "_TZE200_4aijvczq", "_TZE200_r5ksy7qo" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kEnum_TZE200_ybsqljjg_running_state[] = { "idle", "heat" };
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::Config},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr,
        "Thermostat operating mode (z2m thermostatSystemModeAndPresetMap)",
        kSystemModeValues_ME168, sizeof(kSystemModeValues_ME168)/sizeof(kSystemModeValues_ME168[0])},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr,
        "Thermostat preset",
        kPresetValues_ME168, sizeof(kPresetValues_ME168)/sizeof(kPresetValues_ME168[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kEnum_TZE200_ybsqljjg_running_state, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 4, 35, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0, ExposeCategory::Config},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Indicates if window is open", nullptr, 0, ExposeCategory::Diagnostic},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, "When the room temperature is lower than 5 \xc2\xb0""C, the valve opens; when the temperature rises to 8 \xc2\xb0""C, the valve closes.", nullptr, 0, ExposeCategory::Config},
    {"scale_protection", ExposeType::Binary, Access::StateSet, nullptr, "If the heat sink is not fully opened within two weeks or is not used for a long time, the valve will be blocked due to silting up and the heat sink will not be able to be used. To ensure normal use of the heat sink, the controller will automatically open the valve fully every two weeks. It will run for 30 seconds per time with the screen displaying \"Ad\", then return to its normal working state again.", nullptr, 0, ExposeCategory::Config},
    {"boost_time", ExposeType::Numeric, Access::StateSet, "min", "Boost running time", nullptr, 0, ExposeCategory::Config, 0, 255},
    {"boost_timeset_countdown", ExposeType::Numeric, Access::State, "min", "Boost time remaining", nullptr, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Eco temperature", nullptr, 0, ExposeCategory::Config, 5, 35, 1},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Comfort temperature", nullptr, 0, ExposeCategory::Config, 5, 35, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0\"", nullptr, 0, ExposeCategory::Config},
    {"error_status", ExposeType::Numeric, Access::State, nullptr,
        "Combined error/battery_low byte; 0=ok, 1=battery_low, >=2=error code",
        nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefAva__TZE200_4aijvczq{
    .zigbee_models=kM__TZE200_4aijvczq,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_4aijvczq,.manufacturer_names_count=4,
    .model="ME168_AVATTO",.vendor="Avatto",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_4aijvczq,
    .from_zigbee_count=sizeof(kFz__TZE200_4aijvczq)/sizeof(kFz__TZE200_4aijvczq[0]),
    .to_zigbee=kTz__TZE200_4aijvczq,
    .to_zigbee_count=sizeof(kTz__TZE200_4aijvczq)/sizeof(kTz__TZE200_4aijvczq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::avatto
