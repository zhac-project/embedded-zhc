// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_ysm4dsb1).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_ysm4dsb1_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_ysm4dsb1[] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ysm4dsb1_temperature_unit_dp9, sizeof(kEnum__TZE200_ysm4dsb1_temperature_unit_dp9)/sizeof(kEnum__TZE200_ysm4dsb1_temperature_unit_dp9[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "temperature_unit", kEnum__TZE200_ysm4dsb1_temperature_unit_dp9, sizeof(kEnum__TZE200_ysm4dsb1_temperature_unit_dp9)/sizeof(kEnum__TZE200_ysm4dsb1_temperature_unit_dp9[0]), ::zhc::TuyaDpType::Numeric),
    { 23, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ysm4dsb1{ kEntries__TZE200_ysm4dsb1, 7 };
constexpr FzConverter kFzDp__TZE200_ysm4dsb1{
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
    .user_config       = &kMap__TZE200_ysm4dsb1,
};
const FzConverter* const kFz__TZE200_ysm4dsb1[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ysm4dsb1,
};
constexpr TzConverter kTzDp__TZE200_ysm4dsb1{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ysm4dsb1,
};
const TzConverter* const kTz__TZE200_ysm4dsb1[] = { &kTzDp__TZE200_ysm4dsb1 };
constexpr const char* kM__TZE200_ysm4dsb1[] = { "TS0601" };
constexpr const char* kN__TZE200_ysm4dsb1[] = { "_TZE200_ysm4dsb1" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_ysm4dsb1_2[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE200_ysm4dsb1[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ysm4dsb1_2, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ysm4dsb1{
    .zigbee_models=kM__TZE200_ysm4dsb1,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ysm4dsb1,.manufacturer_names_count=1,
    .model="RSH-HS06",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ysm4dsb1,.exposes_count=sizeof(kAutoExposes__TZE200_ysm4dsb1)/sizeof(kAutoExposes__TZE200_ysm4dsb1[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ysm4dsb1,
    .from_zigbee_count=sizeof(kFz__TZE200_ysm4dsb1)/sizeof(kFz__TZE200_ysm4dsb1[0]),
    .to_zigbee=kTz__TZE200_ysm4dsb1,
    .to_zigbee_count=sizeof(kTz__TZE200_ysm4dsb1)/sizeof(kTz__TZE200_ysm4dsb1[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
