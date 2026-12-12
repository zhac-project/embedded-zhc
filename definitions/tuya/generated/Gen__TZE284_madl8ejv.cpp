// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_madl8ejv).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

// DP3 heating_demand (tuya.ts:24693-24701): "ON" when the value is 1, else "OFF"; a Binary State expose, so Bool true = ON. Read from a value
// datapoint (value_is) or an enum one (the EnumBool row), either wire type.
constexpr ::zhc::tuya::TuyaEnumEntry kHeatingDemand_TZE284_madl8ejv[] = { { 1, "true" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_madl8ejv[] = {
    { 3, "heating_demand", ::zhc::TuyaDpType::Enum, 1, kHeatingDemand_TZE284_madl8ejv, 1, ::zhc::tuya::kTuyaDpFlagEnumBool | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    ::zhc::tuya::dp::value_is(3, "heating_demand", kHeatingDemand_TZE284_madl8ejv, 1),
    { 101, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 102, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "temporary_leaving", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_madl8ejv{ kEntries__TZE284_madl8ejv, sizeof(kEntries__TZE284_madl8ejv)/sizeof(kEntries__TZE284_madl8ejv[0]) };
constexpr FzConverter kFzDp__TZE284_madl8ejv{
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
    .user_config       = &kMap__TZE284_madl8ejv,
};
const FzConverter* const kFz__TZE284_madl8ejv[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_madl8ejv,
};
constexpr TzConverter kTzDp__TZE284_madl8ejv{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_madl8ejv,
};
const TzConverter* const kTz__TZE284_madl8ejv[] = { &kTzDp__TZE284_madl8ejv };
constexpr const char* kM__TZE284_madl8ejv[] = { "TS0601" };
constexpr const char* kN__TZE284_madl8ejv[] = { "_TZE284_madl8ejv" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_madl8ejv_2[] = {"off", "heat"};
constexpr Expose kAutoExposes__TZE284_madl8ejv[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_madl8ejv_2, 2},
    {"heating_demand", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temporary_leaving", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_madl8ejv{
    .zigbee_models=kM__TZE284_madl8ejv,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_madl8ejv,.manufacturer_names_count=1,
    .model="SAS936RHB-7-Z03",.vendor="Saswell",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_madl8ejv,.exposes_count=sizeof(kAutoExposes__TZE284_madl8ejv)/sizeof(kAutoExposes__TZE284_madl8ejv[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_madl8ejv,
    .from_zigbee_count=sizeof(kFz__TZE284_madl8ejv)/sizeof(kFz__TZE284_madl8ejv[0]),
    .to_zigbee=kTz__TZE284_madl8ejv,
    .to_zigbee_count=sizeof(kTz__TZE284_madl8ejv)/sizeof(kTz__TZE284_madl8ejv[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
