// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: avatto.ts #ZWT100
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_aaeaifez).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_aaeaifez_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

static constexpr const auto& kEnum__TZE284_aaeaifez_sensor_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;

static constexpr const auto& kEnum__TZE284_aaeaifez_backlight_mode_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a;

static constexpr const auto& kEntries__TZE284_aaeaifez = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_babfe4ba171a;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_aaeaifez{ kEntries__TZE284_aaeaifez, 14 };
constexpr FzConverter kFzDp__TZE284_aaeaifez{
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
    .user_config       = &kMap__TZE284_aaeaifez,
};
const FzConverter* const kFz__TZE284_aaeaifez[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_aaeaifez,
};
constexpr TzConverter kTzDp__TZE284_aaeaifez{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_aaeaifez,
};
const TzConverter* const kTz__TZE284_aaeaifez[] = { &kTzDp__TZE284_aaeaifez };
constexpr const char* kM__TZE284_aaeaifez[] = { "TS0601" };
constexpr const char* kN__TZE284_aaeaifez[] = { "_TZE284_aaeaifez", "_TZE204_aaeaifez" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_aaeaifez_4[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE284_aaeaifez_5[] = {"manual", "program", "temporary"};
constexpr const char* kAutoOpts__TZE284_aaeaifez_10[] = {"two-day weekend", "single day off", "no rest", "turn off programming"};
constexpr const char* kAutoOpts__TZE284_aaeaifez_12[] = {"in", "out", "all"};
constexpr const char* kAutoOpts__TZE284_aaeaifez_15[] = {"off", "micro light", "medium light", "high light"};
constexpr Expose kAutoExposes__TZE284_aaeaifez[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 95, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},   // z2m -9.9..9.9 step 0.1
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_aaeaifez_4, 2},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_aaeaifez_5, 3},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"fault", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"upper_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 95, 1},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"work_days", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_aaeaifez_10, 4},
    {"sound", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sensor_selection", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_aaeaifez_12, 3},
    {"temperature_variation", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 0},
    {"sensor_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 25, 95, 1},
    {"backlight", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_aaeaifez_15, 4},
    {"direction_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE284_aaeaifez = ::zhc::shared_tables::kTbl_WhiteLabel_4e5c2c145bc8;
extern const PreparedDefinition kDefGen__TZE284_aaeaifez{
    .zigbee_models=kM__TZE284_aaeaifez,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_aaeaifez,.manufacturer_names_count=sizeof(kN__TZE284_aaeaifez)/sizeof(kN__TZE284_aaeaifez[0]),
    .model="TS0601__TZE284_aaeaifez",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_aaeaifez,.exposes_count=sizeof(kAutoExposes__TZE284_aaeaifez)/sizeof(kAutoExposes__TZE284_aaeaifez[0]),
    .white_labels=kWhiteLabels_Gen_TZE284_aaeaifez, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE284_aaeaifez)/sizeof(kWhiteLabels_Gen_TZE284_aaeaifez[0]),
    .from_zigbee=kFz__TZE284_aaeaifez,
    .from_zigbee_count=sizeof(kFz__TZE284_aaeaifez)/sizeof(kFz__TZE284_aaeaifez[0]),
    .to_zigbee=kTz__TZE284_aaeaifez,
    .to_zigbee_count=sizeof(kTz__TZE284_aaeaifez)/sizeof(kTz__TZE284_aaeaifez[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
