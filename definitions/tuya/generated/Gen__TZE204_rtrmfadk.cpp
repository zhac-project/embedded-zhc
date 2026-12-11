// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_rtrmfadk).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_rtrmfadk_display_brightness_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ad03a7416240;

static constexpr const auto& kEnum__TZE204_rtrmfadk_screen_orientation_dp113 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_fae6572691fc;

static constexpr const auto& kEnum__TZE204_rtrmfadk_mode_dp114 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9;

// TRV601 DP1 (z2m v26.126.0..v26.133.0 thermostatSystemModeAndPresetMap):
// one Tuya enum feeds both keys. fromMap 0 auto/auto, 1 heat/manual,
// 2 off/off, 3 heat/on; toMap system_mode auto 0 / heat 1 / off 2 (first
// label match), preset auto 0 / manual 1 / off 2 / on 3. Upstream's hidden
// running_mode (deviceMode) is not exposed there, so it is not published here.
static constexpr const auto& kEnum__TZE204_rtrmfadk_system_mode_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a4f48ed93a23;
static constexpr const auto& kEnum__TZE204_rtrmfadk_preset_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2499233f0b99;
// DP6 / DP7: upstream `lookup({heat: 1, idle: 0})` / `lookup({OPEN: 1, CLOSE: 0})` with plain
// numbers, which decode a value DP and an enum DP alike, so each gets a NumericLookup row (first,
// so a write would go out as a value DP, as upstream) plus an Enum row (R10 W2).
static constexpr const auto& kEnum__TZE204_rtrmfadk_running_state_dp6 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427;
static constexpr const auto& kEnum__TZE204_rtrmfadk_window_dp7_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEntries__TZE204_rtrmfadk = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d1f4ca9dae68;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_rtrmfadk{ kEntries__TZE204_rtrmfadk, sizeof(kEntries__TZE204_rtrmfadk)/sizeof(kEntries__TZE204_rtrmfadk[0]) };
constexpr FzConverter kFzDp__TZE204_rtrmfadk{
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
    .user_config       = &kMap__TZE204_rtrmfadk,
};
const FzConverter* const kFz__TZE204_rtrmfadk[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_rtrmfadk,
};
constexpr TzConverter kTzDp__TZE204_rtrmfadk{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_rtrmfadk,
};
const TzConverter* const kTz__TZE204_rtrmfadk[] = { &kTzDp__TZE204_rtrmfadk };
constexpr const char* kM__TZE204_rtrmfadk[] = { "TS0601" };
constexpr const char* kN__TZE204_rtrmfadk[] = { "_TZE204_rtrmfadk" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_rtrmfadk_11[] = {"auto", "manual", "off", "on"};
constexpr const char* kAutoOpts__TZE204_rtrmfadk_12[] = {"auto", "heat", "off"};
constexpr const char* kAutoOpts__TZE204_rtrmfadk_13[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_rtrmfadk_21[] = {"up", "down"};
constexpr const char* kAutoOpts__TZE204_rtrmfadk_22[] = {"high", "middle", "low"};
constexpr const char* kAutoOpts__TZE204_rtrmfadk_23[] = {"comfort", "eco"};
constexpr Expose kAutoExposes__TZE204_rtrmfadk[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 15, 0},
    {"position", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"alarm_switch", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_11, 4},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_12, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_13, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_21, 2},
    {"display_brightness", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_22, 3},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_rtrmfadk_23, 2},
    {"switch_deviation_eco", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 5, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_rtrmfadk = ::zhc::shared_tables::kTbl_WhiteLabel_a6c00eb43f27;
extern const PreparedDefinition kDefGen__TZE204_rtrmfadk{
    .zigbee_models=kM__TZE204_rtrmfadk,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_rtrmfadk,.manufacturer_names_count=1,
    .model="TS0601__TZE204_rtrmfadk",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_rtrmfadk,.exposes_count=sizeof(kAutoExposes__TZE204_rtrmfadk)/sizeof(kAutoExposes__TZE204_rtrmfadk[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_rtrmfadk, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_rtrmfadk)/sizeof(kWhiteLabels_Gen_TZE204_rtrmfadk[0]),
    .from_zigbee=kFz__TZE204_rtrmfadk,
    .from_zigbee_count=sizeof(kFz__TZE204_rtrmfadk)/sizeof(kFz__TZE204_rtrmfadk[0]),
    .to_zigbee=kTz__TZE204_rtrmfadk,
    .to_zigbee_count=sizeof(kTz__TZE204_rtrmfadk)/sizeof(kTz__TZE204_rtrmfadk[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
