// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0225 / _TZ321C_fkzihax8).
// Hand-fixed (z2m v26.139.0, tuya.ts #MTD085-ZB): scene_preset 7 is "factory_default"
// in the lookup and the expose (#13848; they disagreed, so it could not be written).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZ321C_fkzihax8_debug_mode_dp108 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEnum__TZ321C_fkzihax8_scene_preset_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_123766d9f2fc;

static constexpr const auto& kEnum__TZ321C_fkzihax8_sensor_dp112 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3fcbf69a72a1;

static constexpr const auto& kEnum__TZ321C_fkzihax8_status_indication_dp114 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEnum__TZ321C_fkzihax8_distance_report_mode_dp120 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_570095083668;

static constexpr const auto& kEntries__TZ321C_fkzihax8 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_6c6c5a44c5cc;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ321C_fkzihax8{ kEntries__TZ321C_fkzihax8, 19 };
constexpr FzConverter kFzDp__TZ321C_fkzihax8{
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
    .user_config       = &kMap__TZ321C_fkzihax8,
};
// z2m fromZigbee [fz.ias_occupancy_alarm_1, fz.ias_occupancy_alarm_1_report]: occupancy + tamper + battery_low from the status change and from
// a zoneStatus report / read response.
const FzConverter* const kFz__TZ321C_fkzihax8[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzIasOccupancyAlarm1Report,
    &kFzDp__TZ321C_fkzihax8,
};
constexpr TzConverter kTzDp__TZ321C_fkzihax8{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x04,   // z2m meta tuyaSendCommand "sendData" (W6-T7c2, T7c review I-3)
    .fn          = &::zhc::tuya::tz_tuya_send_data,
    .user_config = &kMap__TZ321C_fkzihax8,
};
const TzConverter* const kTz__TZ321C_fkzihax8[] = { &kTzDp__TZ321C_fkzihax8 };
constexpr const char* kM__TZ321C_fkzihax8[] = { "TS0225" };
constexpr const char* kN__TZ321C_fkzihax8[] = { "_TZ321C_fkzihax8" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZ321C_fkzihax8_11[] = {"OFF", "ON"};
constexpr const char* kAutoOpts__TZ321C_fkzihax8_12[] = {"on", "occupied", "unoccupied"};
constexpr const char* kAutoOpts__TZ321C_fkzihax8_13[] = {"Custom", "Toilet", "Kitchen", "Hallway", "Bedroom", "Livingroom", "Meetingroom", "factory_default"};
constexpr const char* kAutoOpts__TZ321C_fkzihax8_14[] = {"Normal", "Occupancy detection"};
constexpr const char* kAutoOpts__TZ321C_fkzihax8_15[] = {"OFF", "ON"};
constexpr Expose kAutoExposes__TZ321C_fkzihax8[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"target_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 10, 100, 10},
    {"detection_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"shield_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"entry_sensitivity", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 10, 100, 10},
    {"entry_distance", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"entry_filter_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 50, 5, 2},
    {"departure_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 7200, 1},
    {"block_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"status_indication", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ321C_fkzihax8_11, 2},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ321C_fkzihax8_12, 3},
    {"scene_preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ321C_fkzihax8_13, 8},
    {"distance_report_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ321C_fkzihax8_14, 2},
    {"debug_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ321C_fkzihax8_15, 2},
    {"debug_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"debug_countdown", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZ321C_fkzihax8{
    .zigbee_models=kM__TZ321C_fkzihax8,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ321C_fkzihax8,.manufacturer_names_count=1,
    .model="MTD085-ZB",.vendor="LeapMMW",
    .meta=nullptr,.exposes=kAutoExposes__TZ321C_fkzihax8,.exposes_count=sizeof(kAutoExposes__TZ321C_fkzihax8)/sizeof(kAutoExposes__TZ321C_fkzihax8[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZ321C_fkzihax8,
    .from_zigbee_count=sizeof(kFz__TZ321C_fkzihax8)/sizeof(kFz__TZ321C_fkzihax8[0]),
    .to_zigbee=kTz__TZ321C_fkzihax8,
    .to_zigbee_count=sizeof(kTz__TZ321C_fkzihax8)/sizeof(kTz__TZ321C_fkzihax8[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
