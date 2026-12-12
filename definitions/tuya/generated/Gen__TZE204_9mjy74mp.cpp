// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_9mjy74mp).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_9mjy74mp_display_brightness_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3;

static constexpr const auto& kEnum__TZE204_9mjy74mp_screen_orientation_dp113 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c482fdb1c8d2;

static constexpr const auto& kEnum__TZE204_9mjy74mp_mode_dp114 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9;

static constexpr const auto& kEntries__TZE204_9mjy74mp = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_9e5009307d24;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_9mjy74mp{ kEntries__TZE204_9mjy74mp, sizeof(kEntries__TZE204_9mjy74mp)/sizeof(kEntries__TZE204_9mjy74mp[0]) };
constexpr FzConverter kFzDp__TZE204_9mjy74mp{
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
    .user_config       = &kMap__TZE204_9mjy74mp,
};
const FzConverter* const kFz__TZE204_9mjy74mp[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_9mjy74mp,
};
constexpr TzConverter kTzDp__TZE204_9mjy74mp{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_9mjy74mp,
};
const TzConverter* const kTz__TZE204_9mjy74mp[] = { &kTzDp__TZE204_9mjy74mp };
constexpr const char* kM__TZE204_9mjy74mp[] = { "TS0601" };
// z2m lists `_TZE200_9mjy74mp` (Moes TRV801) on this definition too (tuya.ts:12923); it was the fan-speed stub (Task 42).
constexpr const char* kN__TZE204_9mjy74mp[] = { "_TZE204_9mjy74mp", "_TZE200_9mjy74mp" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_9mjy74mp_11[] = {"auto", "manual", "off", "on"};
constexpr const char* kAutoOpts__TZE204_9mjy74mp_12[] = {"auto", "heat", "off"};
constexpr const char* kAutoOpts__TZE204_9mjy74mp_13[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_9mjy74mp_21[] = {"high", "medium", "low"};
constexpr const char* kAutoOpts__TZE204_9mjy74mp_22[] = {"up", "right", "down", "left"};
constexpr const char* kAutoOpts__TZE204_9mjy74mp_23[] = {"comfort", "eco"};
constexpr Expose kAutoExposes__TZE204_9mjy74mp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 15, 0},
    {"position", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"alarm_switch", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -300, 300, 1, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_11, 4},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_12, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_13, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"display_brightness", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_21, 3},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_22, 4},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_9mjy74mp_23, 2},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_9mjy74mp = ::zhc::shared_tables::kTbl_WhiteLabel_55e594390b51;
extern const PreparedDefinition kDefGen__TZE204_9mjy74mp{
    .zigbee_models=kM__TZE204_9mjy74mp,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_9mjy74mp,.manufacturer_names_count=sizeof(kN__TZE204_9mjy74mp)/sizeof(kN__TZE204_9mjy74mp[0]),
    .model="TRV602",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_9mjy74mp,.exposes_count=sizeof(kAutoExposes__TZE204_9mjy74mp)/sizeof(kAutoExposes__TZE204_9mjy74mp[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_9mjy74mp, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_9mjy74mp)/sizeof(kWhiteLabels_Gen_TZE204_9mjy74mp[0]),
    .from_zigbee=kFz__TZE204_9mjy74mp,
    .from_zigbee_count=sizeof(kFz__TZE204_9mjy74mp)/sizeof(kFz__TZE204_9mjy74mp[0]),
    .to_zigbee=kTz__TZE204_9mjy74mp,
    .to_zigbee_count=sizeof(kTz__TZE204_9mjy74mp)/sizeof(kTz__TZE204_9mjy74mp[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
