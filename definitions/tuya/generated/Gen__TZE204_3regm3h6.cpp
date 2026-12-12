// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_3regm3h6).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_3regm3h6_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771;

static constexpr const auto& kEnum__TZE204_3regm3h6_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_616cb4def771;

static constexpr const auto& kEnum__TZE204_3regm3h6_window_dp17 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_33a3b3036e6e;

static constexpr const auto& kEnum__TZE204_3regm3h6_device_mode_type_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1a9c736c0183;

static constexpr const auto& kEntries__TZE204_3regm3h6 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_efe3b9907450;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_3regm3h6{ kEntries__TZE204_3regm3h6, sizeof(kEntries__TZE204_3regm3h6)/sizeof(kEntries__TZE204_3regm3h6[0]) };
constexpr FzConverter kFzDp__TZE204_3regm3h6{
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
    .user_config       = &kMap__TZE204_3regm3h6,
};
const FzConverter* const kFz__TZE204_3regm3h6[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_3regm3h6,
};
constexpr TzConverter kTzDp__TZE204_3regm3h6{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_3regm3h6,
};
const TzConverter* const kTz__TZE204_3regm3h6[] = { &kTzDp__TZE204_3regm3h6 };
constexpr const char* kM__TZE204_3regm3h6[] = { "TS0601" };
constexpr const char* kN__TZE204_3regm3h6[] = { "_TZE204_3regm3h6" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_3regm3h6_5[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_3regm3h6_6[] = {"comfort", "eco", "antifrost", "off", "comfort_1", "comfort_2", "program", "manual"};
constexpr const char* kAutoOpts__TZE204_3regm3h6_7[] = {"comfort", "eco", "antifrost", "off", "comfort_1", "comfort_2", "program", "manual"};
constexpr const char* kAutoOpts__TZE204_3regm3h6_15[] = {"close", "open"};
constexpr const char* kAutoOpts__TZE204_3regm3h6_22[] = {"four", "six", "switch"};
constexpr Expose kAutoExposes__TZE204_3regm3h6[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_3regm3h6_5, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_3regm3h6_6, 8},
    {"mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_3regm3h6_7, 8, ExposeCategory::Diagnostic},
    {"radiators_without_integrated_regulation", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, 50, 350, 5, 1},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, 50, 300, 5, 1},
    {"antifrost_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, 50, 150, 5, 1},
    {"temperature_sensibility", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, 5, 50, 5, 1},
    {"antifrost", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"window", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_3regm3h6_15, 2, ExposeCategory::Diagnostic},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_today", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_yesterday", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"device_mode_type", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_3regm3h6_22, 3, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_3regm3h6 = ::zhc::shared_tables::kTbl_WhiteLabel_ade302ad09bc;
extern const PreparedDefinition kDefGen__TZE204_3regm3h6{
    .zigbee_models=kM__TZE204_3regm3h6,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_3regm3h6,.manufacturer_names_count=1,
    .model="_TZE204_3regm3h6",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_3regm3h6,.exposes_count=sizeof(kAutoExposes__TZE204_3regm3h6)/sizeof(kAutoExposes__TZE204_3regm3h6[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_3regm3h6, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_3regm3h6)/sizeof(kWhiteLabels_Gen_TZE204_3regm3h6[0]),
    .from_zigbee=kFz__TZE204_3regm3h6,
    .from_zigbee_count=sizeof(kFz__TZE204_3regm3h6)/sizeof(kFz__TZE204_3regm3h6[0]),
    .to_zigbee=kTz__TZE204_3regm3h6,
    .to_zigbee_count=sizeof(kTz__TZE204_3regm3h6)/sizeof(kTz__TZE204_3regm3h6[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
