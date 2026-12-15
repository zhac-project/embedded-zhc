// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_g2e6cpnw).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_g2e6cpnw_temperature_alarm_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00;

static constexpr const auto& kEnum__TZE284_g2e6cpnw_humidity_alarm_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00;

static constexpr const auto& kEnum__TZE284_g2e6cpnw_battery_state_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEntries__TZE284_g2e6cpnw = ::zhc::tuya::kF3Rows_4c1735865a22;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_g2e6cpnw{ kEntries__TZE284_g2e6cpnw, 15 };
constexpr FzConverter kFzDp__TZE284_g2e6cpnw{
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
    .user_config       = &kMap__TZE284_g2e6cpnw,
};
const FzConverter* const kFz__TZE284_g2e6cpnw[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_g2e6cpnw,
};
constexpr TzConverter kTzDp__TZE284_g2e6cpnw{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_g2e6cpnw,
};
const TzConverter* const kTz__TZE284_g2e6cpnw[] = { &kTzDp__TZE284_g2e6cpnw };
constexpr const char* kM__TZE284_g2e6cpnw[] = { "TS0601" };
constexpr const char* kN__TZE284_g2e6cpnw[] = { "_TZE284_g2e6cpnw" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_g2e6cpnw_5[] = {"lower_alarm", "upper_alarm", "cancel"};
constexpr const char* kAutoOpts__TZE284_g2e6cpnw_6[] = {"lower_alarm", "upper_alarm", "cancel"};
constexpr const char* kAutoOpts__TZE284_g2e6cpnw_13[] = {"low", "medium", "high"};
constexpr Expose kAutoExposes__TZE284_g2e6cpnw[] = {
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0, ExposeCategory::State, -10, 60, 0},
    {"temperature_f", ExposeType::Numeric, Access::State, "°F", nullptr, nullptr, 0, ExposeCategory::State, 14, 140, 0},
    {"temperature_sensitivity", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 3, 10, 1, 1},
    {"humidity_sensitivity", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 0},
    {"temperature_alarm", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_g2e6cpnw_5, 3},
    {"humidity_alarm", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_g2e6cpnw_6, 3},
    {"max_temperature_alarm", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 60, 0},
    {"min_temperature_alarm", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 60, 0},
    {"max_humidity_alarm", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"min_humidity_alarm", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"schedule_periodic", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::State, 5, 60, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_g2e6cpnw_13, 3, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_g2e6cpnw{
    .zigbee_models=kM__TZE284_g2e6cpnw,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_g2e6cpnw,.manufacturer_names_count=1,
    .model="TS0601_soil_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_g2e6cpnw,.exposes_count=sizeof(kAutoExposes__TZE284_g2e6cpnw)/sizeof(kAutoExposes__TZE284_g2e6cpnw[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_g2e6cpnw,
    .from_zigbee_count=sizeof(kFz__TZE284_g2e6cpnw)/sizeof(kFz__TZE284_g2e6cpnw[0]),
    .to_zigbee=kTz__TZE284_g2e6cpnw,
    .to_zigbee_count=sizeof(kTz__TZE284_g2e6cpnw)/sizeof(kTz__TZE284_g2e6cpnw[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
