// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_4qznlkbu).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_4qznlkbu_breaker_mode_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4e447b334f2a;

static constexpr const auto& kEnum__TZE284_4qznlkbu_breaker_status_dp108_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE284_4qznlkbu_status_indication_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEnum__TZE284_4qznlkbu_breaker_polarity_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8808fff079b7;

static constexpr const auto& kEnum__TZE284_4qznlkbu_sensor_dp115 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_26a20d8c9069;

static constexpr const auto& kEntries__TZE284_4qznlkbu = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_54df498a7b79;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_4qznlkbu{ kEntries__TZE284_4qznlkbu, 21 };
constexpr FzConverter kFzDp__TZE284_4qznlkbu{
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
    .user_config       = &kMap__TZE284_4qznlkbu,
};
const FzConverter* const kFz__TZE284_4qznlkbu[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_4qznlkbu,
};
constexpr TzConverter kTzDp__TZE284_4qznlkbu{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_4qznlkbu,
};
const TzConverter* const kTz__TZE284_4qznlkbu[] = { &kTzDp__TZE284_4qznlkbu };
constexpr const char* kM__TZE284_4qznlkbu[] = { "TS0601" };
constexpr const char* kN__TZE284_4qznlkbu[] = { "_TZE284_4qznlkbu" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_4qznlkbu_12[] = {"standard", "local"};
constexpr const char* kAutoOpts__TZE284_4qznlkbu_14[] = {"OFF", "ON"};
constexpr const char* kAutoOpts__TZE284_4qznlkbu_15[] = {"on", "off", "occupied", "unoccupied"};
constexpr Expose kAutoExposes__TZE284_4qznlkbu[] = {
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
    {"breaker_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_4qznlkbu_12, 2},
    {"illuminance_threshold", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 4200, 1, 1},
    {"status_indication", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_4qznlkbu_14, 2},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_4qznlkbu_15, 4},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE284_4qznlkbu = ::zhc::shared_tables::kTbl_WhiteLabel_71312a29339c;
extern const PreparedDefinition kDefGen__TZE284_4qznlkbu{
    .zigbee_models=kM__TZE284_4qznlkbu,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_4qznlkbu,.manufacturer_names_count=1,
    .model="MTG075-ZB-RL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_4qznlkbu,.exposes_count=sizeof(kAutoExposes__TZE284_4qznlkbu)/sizeof(kAutoExposes__TZE284_4qznlkbu[0]),
    .white_labels=kWhiteLabels_Gen_TZE284_4qznlkbu, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE284_4qznlkbu)/sizeof(kWhiteLabels_Gen_TZE284_4qznlkbu[0]),
    .from_zigbee=kFz__TZE284_4qznlkbu,
    .from_zigbee_count=sizeof(kFz__TZE284_4qznlkbu)/sizeof(kFz__TZE284_4qznlkbu[0]),
    .to_zigbee=kTz__TZE284_4qznlkbu,
    .to_zigbee_count=sizeof(kTz__TZE284_4qznlkbu)/sizeof(kTz__TZE284_4qznlkbu[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
