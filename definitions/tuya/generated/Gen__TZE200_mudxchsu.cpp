// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m devices/tuya.ts TV02-Zigbee (tuya.ts:11935), fingerprint TS0601 / _TZE200_mudxchsu: the same datapoints (and table) as the other 14 ids, but
// tv02Preset writes holiday as enum 2 for this manufacturer (lib/tuya.ts:2593-2608, z2m#20486): tz_tv02_mudxchsu_datapoints. Split off kDefGen__TZE200_sur6q7ko in Task 46.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/tv02_frost.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_mudxchsu_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_194998109966;

static constexpr const auto& kEnum__TZE200_mudxchsu_working_day_dp31 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d770e51a7df9;

static constexpr const auto& kEnum__TZE200_mudxchsu_system_mode_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_78acccfd248f;

static constexpr const auto& kEnum__TZE200_mudxchsu_heating_stop_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_78acccfd248f;

static constexpr const auto& kEntries__TZE200_mudxchsu = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d81ed6db9c49;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_mudxchsu{ kEntries__TZE200_mudxchsu, sizeof(kEntries__TZE200_mudxchsu)/sizeof(kEntries__TZE200_mudxchsu[0]) };
constexpr FzConverter kFzDp__TZE200_mudxchsu{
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
    .user_config       = &kMap__TZE200_mudxchsu,
};
const FzConverter* const kFz__TZE200_mudxchsu[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_mudxchsu,
};
constexpr TzConverter kTzDp__TZE200_mudxchsu{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tv02_mudxchsu_datapoints,   // preset holiday = enum 2; frost_protection: TV02FrostProtection
    .user_config = &kMap__TZE200_mudxchsu,
};
const TzConverter* const kTz__TZE200_mudxchsu[] = { &kTzDp__TZE200_mudxchsu };
constexpr const char* kM__TZE200_mudxchsu[] = { "TS0601" };
constexpr const char* kN__TZE200_mudxchsu[] = { "_TZE200_mudxchsu" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_mudxchsu_6[] = {"auto", "manual", "holiday"};
constexpr const char* kAutoOpts__TZE200_mudxchsu_10[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE200_mudxchsu_16[] = {"mon_sun", "mon_fri+sat+sun", "separate"};
constexpr Expose kAutoExposes__TZE200_mudxchsu[] = {
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"open_window_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_mudxchsu_6, 3},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -50, 50, 1, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_mudxchsu_10, 2},
    {"heating_stop", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_timeset_countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 465, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"holiday_start_stop", ExposeType::String, Access::StateSet, nullptr, "The holiday mode will automatically start at the set time starting point and run the holiday temperature. Can be defined in the following format: `startYear/startMonth/startDay startHours:startMinutes | endYear/endMonth/endDay endHours:endMinutes`. For example: `2022/10/01 16:30 | 2022/10/21 18:10`. After the end of holiday mode, it switches to \"auto\" mode and uses schedule.", nullptr, 0},
    {"working_day", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_mudxchsu_16, 3},
    {"schedule", ExposeType::String, Access::Set, nullptr, "Schedule will work with \"auto\" preset. In this mode, the device executes a preset week programming temperature time and temperature. Before using these properties, check `working_day` property. Each day can contain up to 10 segments. At least 1 segment should be defined. Different count of segments can be defined for each day, e.g., 3 segments for Monday, 5 segments for Thursday, etc. It should be defined in the following format: `hours:minutes/temperature`. Minutes can be only tens, i.e., 00, 10, 20, 30, 40, 50. Segments should be divided by space symbol. Each day should end with the last segment of 24:00. Examples: `04:00/20 08:30/22 10:10/18 18:40/24 22:50/19.5`; `06:00/21.5 17:20/26 24:00/18`. The temperature will be set from the beginning/start of one period and until the next period, e.g., `04:00/20 24:00/22` means that from 00:00 to 04:00 temperature will be 20 degrees and from 04:00 to 00:00 temperature will be 22 degrees.", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for monday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Schedule for tuesday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Schedule for wednesday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Schedule for thursday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Schedule for friday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Schedule for saturday, example: \"HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Schedule for sunday, example: \"HH:MM/C\"", nullptr, 0},
    {"online", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_mudxchsu = ::zhc::shared_tables::kTbl_WhiteLabel_bf3f7ec3e6df;
extern const PreparedDefinition kDefGen__TZE200_mudxchsu{
    .zigbee_models=kM__TZE200_mudxchsu,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_mudxchsu,.manufacturer_names_count=sizeof(kN__TZE200_mudxchsu)/sizeof(kN__TZE200_mudxchsu[0]),
    .model="TV02-Zigbee",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_mudxchsu,.exposes_count=sizeof(kAutoExposes__TZE200_mudxchsu)/sizeof(kAutoExposes__TZE200_mudxchsu[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_mudxchsu, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_mudxchsu)/sizeof(kWhiteLabels_Gen_TZE200_mudxchsu[0]),
    .from_zigbee=kFz__TZE200_mudxchsu,
    .from_zigbee_count=sizeof(kFz__TZE200_mudxchsu)/sizeof(kFz__TZE200_mudxchsu[0]),
    .to_zigbee=kTz__TZE200_mudxchsu,
    .to_zigbee_count=sizeof(kTz__TZE200_mudxchsu)/sizeof(kTz__TZE200_mudxchsu[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
