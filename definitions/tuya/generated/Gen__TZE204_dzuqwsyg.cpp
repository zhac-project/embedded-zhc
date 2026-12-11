// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_dzuqwsyg).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_dzuqwsyg_fan_mode_dp28 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;

static constexpr const auto& kEntries__TZE204_dzuqwsyg = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_3530b6c2e695;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_dzuqwsyg{ kEntries__TZE204_dzuqwsyg, sizeof(kEntries__TZE204_dzuqwsyg)/sizeof(kEntries__TZE204_dzuqwsyg[0]) };
constexpr FzConverter kFzDp__TZE204_dzuqwsyg{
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
    .user_config       = &kMap__TZE204_dzuqwsyg,
};
const FzConverter* const kFz__TZE204_dzuqwsyg[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_dzuqwsyg,
};
constexpr TzConverter kTzDp__TZE204_dzuqwsyg{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_dzuqwsyg,
};
// Keyed before the wildcard writer: z2m localTemperatureCalibration (12-bit wrap) on DP27.
const TzConverter* const kTz__TZE204_dzuqwsyg[] = { &::zhc::tuya::Calibration4096<27>::tz, &kTzDp__TZE204_dzuqwsyg };
constexpr const char* kM__TZE204_dzuqwsyg[] = { "TS0601" };
constexpr const char* kN__TZE204_dzuqwsyg[] = { "_TZE204_dzuqwsyg" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_dzuqwsyg_1[] = {"off", "cool", "heat", "fan_only"};
constexpr const char* kAutoOpts__TZE204_dzuqwsyg_2[] = {"low", "medium", "high", "auto"};
constexpr const char* kAutoOpts__TZE204_dzuqwsyg_4[] = {"auto", "manual"};
constexpr Expose kAutoExposes__TZE204_dzuqwsyg[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_dzuqwsyg_1, 4},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_dzuqwsyg_2, 4},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_dzuqwsyg_4, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 35, 45, 0},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 5, 0},
    {"schedule_text", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule in the format \"HH:MM/TT HH:MM/TT ...\".\n                    Example for 12 segments:\n                    \"06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20\".\n                    Each segment contains:\n                    - HH:MM: Time in 24-hour format.\n                    - TT: Temperature in °C.\n                    Ensure all 12 segments are defined and separated by spaces.", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_dzuqwsyg = ::zhc::shared_tables::kTbl_WhiteLabel_f6d82b53ade2;
extern const PreparedDefinition kDefGen__TZE204_dzuqwsyg{
    .zigbee_models=kM__TZE204_dzuqwsyg,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_dzuqwsyg,.manufacturer_names_count=1,
    .model="TS0601__TZE204_dzuqwsyg",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_dzuqwsyg,.exposes_count=sizeof(kAutoExposes__TZE204_dzuqwsyg)/sizeof(kAutoExposes__TZE204_dzuqwsyg[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_dzuqwsyg, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_dzuqwsyg)/sizeof(kWhiteLabels_Gen_TZE204_dzuqwsyg[0]),
    .from_zigbee=kFz__TZE204_dzuqwsyg,
    .from_zigbee_count=sizeof(kFz__TZE204_dzuqwsyg)/sizeof(kFz__TZE204_dzuqwsyg[0]),
    .to_zigbee=kTz__TZE204_dzuqwsyg,
    .to_zigbee_count=sizeof(kTz__TZE204_dzuqwsyg)/sizeof(kTz__TZE204_dzuqwsyg[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .publish_duplicate_transaction=true };   // z2m meta.publishDuplicateTransaction (W6-H2)
}  // namespace zhc::devices::tuya
