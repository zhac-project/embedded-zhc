// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_lzriup1j).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_lzriup1j_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

static constexpr const auto& kEnum__TZE204_lzriup1j_sensor_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;

static constexpr const auto& kEnum__TZE204_lzriup1j_backlight_mode_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a;

static constexpr const auto& kEntries__TZE204_lzriup1j = ::zhc::shared_tables::kTbl_ZWT198_manual_first_TuyaDpMapEntry;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_lzriup1j{ kEntries__TZE204_lzriup1j, sizeof(kEntries__TZE204_lzriup1j)/sizeof(kEntries__TZE204_lzriup1j[0]) };
constexpr FzConverter kFzDp__TZE204_lzriup1j{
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
    .user_config       = &kMap__TZE204_lzriup1j,
};
const FzConverter* const kFz__TZE204_lzriup1j[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_lzriup1j,
};
constexpr TzConverter kTzDp__TZE204_lzriup1j{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_lzriup1j,
};
const TzConverter* const kTz__TZE204_lzriup1j[] = { &kTzDp__TZE204_lzriup1j };
constexpr const char* kM__TZE204_lzriup1j[] = { "TS0601" };
constexpr const char* kN__TZE204_lzriup1j[] = { "_TZE204_lzriup1j" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_lzriup1j_2[] = {"internal", "external", "both"};
constexpr const char* kAutoOpts__TZE204_lzriup1j_3[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_lzriup1j_4[] = {"manual", "auto", "temporary_manual"};
constexpr const char* kAutoOpts__TZE204_lzriup1j_6[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_lzriup1j_12[] = {"off", "low", "medium", "high"};
constexpr const char* kAutoOpts__TZE204_lzriup1j_13[] = {"disabled", "6-1", "5-2", "7"};
constexpr Expose kAutoExposes__TZE204_lzriup1j[] = {
    {"factory_reset", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_2, 3, ExposeCategory::Config},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_3, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_4, 3},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_6, 2},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},   // z2m -9.9..9.9 step 0.1
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 900, 5, 1},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 100, 1, 1},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_12, 4},
    {"working_day", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_lzriup1j_13, 4},
    {"schedule_weekday", ExposeType::String, Access::StateSet, nullptr, "Workdays (6 times `hh:mm/cc.c\xC2\xB0" "C`)", nullptr, 0},
    {"schedule_holiday", ExposeType::String, Access::StateSet, nullptr, "Holidays (2 times `hh:mm/cc.c\xC2\xB0" "C)`", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_lzriup1j = ::zhc::shared_tables::kTbl_WhiteLabel_4e5c2c145bc8;
extern const PreparedDefinition kDefGen__TZE204_lzriup1j{
    .zigbee_models=kM__TZE204_lzriup1j,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_lzriup1j,.manufacturer_names_count=1,
    .model="ZWT198/ZWT100-BH",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_lzriup1j,.exposes_count=sizeof(kAutoExposes__TZE204_lzriup1j)/sizeof(kAutoExposes__TZE204_lzriup1j[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_lzriup1j, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_lzriup1j)/sizeof(kWhiteLabels_Gen_TZE204_lzriup1j[0]),
    .from_zigbee=kFz__TZE204_lzriup1j,
    .from_zigbee_count=sizeof(kFz__TZE204_lzriup1j)/sizeof(kFz__TZE204_lzriup1j[0]),
    .to_zigbee=kTz__TZE204_lzriup1j,
    .to_zigbee_count=sizeof(kTz__TZE204_lzriup1j)/sizeof(kTz__TZE204_lzriup1j[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
