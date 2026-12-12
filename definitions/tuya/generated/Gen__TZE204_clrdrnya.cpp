// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_clrdrnya).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_clrdrnya_breaker_mode_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a;

static constexpr const auto& kEnum__TZE204_clrdrnya_breaker_status_dp108_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_clrdrnya_status_indication_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEnum__TZE204_clrdrnya_breaker_polarity_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7;

static constexpr const auto& kEnum__TZE204_clrdrnya_sensor_dp115 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069;

static constexpr const auto& kEnum__TZE204_clrdrnya_distance_report_dp116_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEntries__TZE204_clrdrnya = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_c6addcffc260;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_clrdrnya{ kEntries__TZE204_clrdrnya, 22 };
constexpr FzConverter kFzDp__TZE204_clrdrnya{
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
    .user_config       = &kMap__TZE204_clrdrnya,
};
const FzConverter* const kFz__TZE204_clrdrnya[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_clrdrnya,
};
constexpr TzConverter kTzDp__TZE204_clrdrnya{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_clrdrnya,
};
const TzConverter* const kTz__TZE204_clrdrnya[] = { &kTzDp__TZE204_clrdrnya };
constexpr const char* kM__TZE204_clrdrnya[] = { "TS0601" };
constexpr const char* kN__TZE204_clrdrnya[] = { "_TZE204_clrdrnya" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_clrdrnya_12[] = {"standard", "local"};
constexpr const char* kAutoOpts__TZE204_clrdrnya_14[] = {"OFF", "ON"};
constexpr const char* kAutoOpts__TZE204_clrdrnya_15[] = {"on", "off", "occupied", "unoccupied"};
constexpr Expose kAutoExposes__TZE204_clrdrnya[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"target_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 9, 1},
    {"detection_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"shield_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"entry_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 9, 1},
    {"entry_distance_indentation", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 80, 1, 1},
    {"entry_filter_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"departure_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 600, 1},
    {"block_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"breaker_status", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"breaker_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_clrdrnya_12, 2},
    {"illuminance_threshold", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 4200, 1, 1},
    {"status_indication", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_clrdrnya_14, 2},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_clrdrnya_15, 4},
    {"distance_report", ExposeType::Binary, Access::StateSet, nullptr, "Report target distance continuously (about once per second), requires MCU firmware 1.0.5 (MTG275-ZB-RL) or 1.0.4 (MTG235-ZB-RL) or newer", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_clrdrnya = ::zhc::shared_tables::kTbl_WhiteLabel_71312a29339c;
extern const PreparedDefinition kDefGen__TZE204_clrdrnya{
    .zigbee_models=kM__TZE204_clrdrnya,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_clrdrnya,.manufacturer_names_count=1,
    .model="MTG075-ZB-RL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_clrdrnya,.exposes_count=sizeof(kAutoExposes__TZE204_clrdrnya)/sizeof(kAutoExposes__TZE204_clrdrnya[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_clrdrnya, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_clrdrnya)/sizeof(kWhiteLabels_Gen_TZE204_clrdrnya[0]),
    .from_zigbee=kFz__TZE204_clrdrnya,
    .from_zigbee_count=sizeof(kFz__TZE204_clrdrnya)/sizeof(kFz__TZE204_clrdrnya[0]),
    .to_zigbee=kTz__TZE204_clrdrnya,
    .to_zigbee_count=sizeof(kTz__TZE204_clrdrnya)/sizeof(kTz__TZE204_clrdrnya[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
