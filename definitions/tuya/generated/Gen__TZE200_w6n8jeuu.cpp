// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_w6n8jeuu).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_w6n8jeuu_battery_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEnum__TZE200_w6n8jeuu_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

static constexpr const auto& kEnum__TZE200_w6n8jeuu_temperature_alarm_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00;

static constexpr const auto& kEnum__TZE200_w6n8jeuu_humidity_alarm_dp15 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_403baa773c00;

static constexpr const auto& kEntries__TZE200_w6n8jeuu = ::zhc::tuya::kF3Rows_89c8475a10af;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_w6n8jeuu{ kEntries__TZE200_w6n8jeuu, 16 };
constexpr FzConverter kFzDp__TZE200_w6n8jeuu{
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
    .user_config       = &kMap__TZE200_w6n8jeuu,
};
const FzConverter* const kFz__TZE200_w6n8jeuu[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_w6n8jeuu,
};
constexpr TzConverter kTzDp__TZE200_w6n8jeuu{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_w6n8jeuu,
};
const TzConverter* const kTz__TZE200_w6n8jeuu[] = { &kTzDp__TZE200_w6n8jeuu };
constexpr const char* kM__TZE200_w6n8jeuu[] = { "TS0601" };
constexpr const char* kN__TZE200_w6n8jeuu[] = { "_TZE200_w6n8jeuu" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_w6n8jeuu_2[] = {"celsius", "fahrenheit"};
constexpr const char* kAutoOpts__TZE200_w6n8jeuu_7[] = {"lower_alarm", "upper_alarm", "cancel"};
constexpr const char* kAutoOpts__TZE200_w6n8jeuu_8[] = {"lower_alarm", "upper_alarm", "cancel"};
constexpr Expose kAutoExposes__TZE200_w6n8jeuu[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_w6n8jeuu_2, 2},
    {"max_temperature_alarm", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -20, 60, 0},
    {"min_temperature_alarm", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -20, 60, 0},
    {"max_humidity_alarm", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"min_humidity_alarm", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"temperature_alarm", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_w6n8jeuu_7, 3},
    {"humidity_alarm", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_w6n8jeuu_8, 3},
    {"temperature_periodic_report", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::State, 1, 120, 0},
    {"humidity_periodic_report", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::State, 1, 120, 0},
    {"temperature_sensitivity", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 3, 10, 1, 1},
    {"humidity_sensitivity", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 3, 10, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_w6n8jeuu = ::zhc::shared_tables::kTbl_WhiteLabel_fcd8241c9ca6;
extern const PreparedDefinition kDefGen__TZE200_w6n8jeuu{
    .zigbee_models=kM__TZE200_w6n8jeuu,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_w6n8jeuu,.manufacturer_names_count=1,
    .model="ZTH05Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_w6n8jeuu,.exposes_count=sizeof(kAutoExposes__TZE200_w6n8jeuu)/sizeof(kAutoExposes__TZE200_w6n8jeuu[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_w6n8jeuu, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_w6n8jeuu)/sizeof(kWhiteLabels_Gen_TZE200_w6n8jeuu[0]),
    .from_zigbee=kFz__TZE200_w6n8jeuu,
    .from_zigbee_count=sizeof(kFz__TZE200_w6n8jeuu)/sizeof(kFz__TZE200_w6n8jeuu[0]),
    .to_zigbee=kTz__TZE200_w6n8jeuu,
    .to_zigbee_count=sizeof(kTz__TZE200_w6n8jeuu)/sizeof(kTz__TZE200_w6n8jeuu[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
