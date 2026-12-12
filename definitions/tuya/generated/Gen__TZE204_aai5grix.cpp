// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_aai5grix).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/radar_rows.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_01_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_02_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_03_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_04_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_05_dp105 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_06_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_07_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_08_dp108 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_09_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_10_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_gate_enable_11_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43;

static constexpr const auto& kEnum__TZE204_aai5grix_debug_switch_dp118_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_aai5grix_led_mode_dp119 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a358b5c0cbae;

static constexpr const auto& kEnum__TZE204_aai5grix_judge_logic_dp122 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8cd977b917c7;

static constexpr const auto& kEnum__TZE204_aai5grix_noise_collect_status_dp123 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5dbcf07b70fb;

static constexpr const auto& kEnum__TZE204_aai5grix_device_control_dp124 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d1363d651a0b;

static constexpr const auto& kEnum__TZE204_aai5grix_presence_sensitivity_dp126 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448;

static constexpr const auto& kEnum__TZE204_aai5grix_move_sensitivity_dp127 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448;

static constexpr const auto& kEnum__TZE204_aai5grix_scene_mode_dp128 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b3859f4947d;

static constexpr const auto& kEnum__TZE204_aai5grix_illuminance_report_dp129_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_aai5grix_move_detect_dp130_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_aai5grix_distance_report_dp131_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_aai5grix_speed_report_dp132_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0;   // EnumBool: the true raw value (W6-T7c2)

// z2m tuya.ts:21580 MTD285-ZB: the shared 35 rows + DP1 presence / state + DP123 start_noise_collect (radar_rows.hpp, Task 56).
static constexpr const auto& kEntries__TZE204_aai5grix = ::zhc::tuya::kMtd285Rows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_aai5grix{ kEntries__TZE204_aai5grix, sizeof(kEntries__TZE204_aai5grix)/sizeof(kEntries__TZE204_aai5grix[0]) };
constexpr FzConverter kFzDp__TZE204_aai5grix{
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
    .user_config       = &kMap__TZE204_aai5grix,
};
const FzConverter* const kFz__TZE204_aai5grix[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_aai5grix,
};
constexpr TzConverter kTzDp__TZE204_aai5grix{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_aai5grix,
};
const TzConverter* const kTz__TZE204_aai5grix[] = { &kTzDp__TZE204_aai5grix };
constexpr const char* kM__TZE204_aai5grix[] = { "TS0601" };
constexpr const char* kN__TZE204_aai5grix[] = { "_TZE204_aai5grix" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_aai5grix_1[] = {"none", "presence", "move"};
constexpr const char* kAutoOpts__TZE204_aai5grix_6[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_7[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_8[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_9[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_10[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_11[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_12[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_13[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_14[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_15[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_16[] = {"disable", "enable"};
constexpr const char* kAutoOpts__TZE204_aai5grix_24[] = {"silence", "status"};
constexpr const char* kAutoOpts__TZE204_aai5grix_27[] = {"large_move", "small_move", "custom_move"};
constexpr const char* kAutoOpts__TZE204_aai5grix_28[] = {"start"};
constexpr const char* kAutoOpts__TZE204_aai5grix_29[] = {"start", "ongoing", "complete"};
constexpr const char* kAutoOpts__TZE204_aai5grix_30[] = {"no_action", "restart", "reset_param"};
constexpr const char* kAutoOpts__TZE204_aai5grix_31[] = {"high", "medium", "low", "custom"};
constexpr const char* kAutoOpts__TZE204_aai5grix_32[] = {"high", "medium", "low", "custom"};
constexpr const char* kAutoOpts__TZE204_aai5grix_33[] = {"custom", "toilet", "kitchen", "corridor", "bedroom", "living_room", "meeting_room"};
constexpr Expose kAutoExposes__TZE204_aai5grix[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_1, 3},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"min_distance", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 84, 1, 1},
    {"max_distance", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 84, 1, 1},
    {"target_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 99, 0, 1},
    {"gate_enable_01", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_6, 2},
    {"gate_enable_02", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_7, 2},
    {"gate_enable_03", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_8, 2},
    {"gate_enable_04", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_9, 2},
    {"gate_enable_05", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_10, 2},
    {"gate_enable_06", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_11, 2},
    {"gate_enable_07", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_12, 2},
    {"gate_enable_08", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_13, 2},
    {"gate_enable_09", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_14, 2},
    {"gate_enable_10", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_15, 2},
    {"gate_enable_11", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_16, 2},
    {"configuration_gate", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 11, 0},
    {"move_threshold", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 99, 0},
    {"presence_threshold", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 99, 0},
    {"nearest_target_gate", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 11, 0},
    {"target_countdown", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 3600, 0},
    {"target_velocity", ExposeType::Numeric, Access::State, "m/s", nullptr, nullptr, 0, ExposeCategory::State, -999, 999, 0, 2},
    {"debug_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"led_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_24, 2},
    {"delay_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
    {"block_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 5, 1},
    {"judge_logic", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_27, 3},
    {"start_noise_collect", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_28, 1},
    {"noise_collect_status", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_29, 3},
    {"device_control", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_30, 3},
    {"presence_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_31, 4},
    {"move_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_32, 4},
    {"scene_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_aai5grix_33, 7},
    {"illuminance_report", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"move_detect", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"distance_report", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"speed_report", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_aai5grix{
    .zigbee_models=kM__TZE204_aai5grix,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_aai5grix,.manufacturer_names_count=1,
    .model="MTD285-ZB",.vendor="Wenzhi",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_aai5grix,.exposes_count=sizeof(kAutoExposes__TZE204_aai5grix)/sizeof(kAutoExposes__TZE204_aai5grix[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_aai5grix,
    .from_zigbee_count=sizeof(kFz__TZE204_aai5grix)/sizeof(kFz__TZE204_aai5grix[0]),
    .to_zigbee=kTz__TZE204_aai5grix,
    .to_zigbee_count=sizeof(kTz__TZE204_aai5grix)/sizeof(kTz__TZE204_aai5grix[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
