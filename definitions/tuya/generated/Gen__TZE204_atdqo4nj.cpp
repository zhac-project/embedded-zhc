// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_atdqo4nj).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_atdqo4nj_preset_dp4[] = { { 0, "manual" }, { 1, "auto" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_atdqo4nj[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m tuya.ts:26112-26128: DP4 preset lookup({manual: 0, auto: 1}) and DP102 running_state lookup({heat: 0, idle: 1}) are plain numbers (a value or an enum report), DP19 calibration raw.
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_atdqo4nj_preset_dp4, 2, 0 },
    ::zhc::tuya::dp::lookup_twin(4, "preset", kEnum__TZE204_atdqo4nj_preset_dp4, 2, ::zhc::TuyaDpType::Numeric),
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "running_state", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470, 2, 0 },
    ::zhc::tuya::dp::lookup_twin(102, "running_state", ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470, 2, ::zhc::TuyaDpType::Numeric),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_atdqo4nj{ kEntries__TZE204_atdqo4nj, sizeof(kEntries__TZE204_atdqo4nj)/sizeof(kEntries__TZE204_atdqo4nj[0]) };
constexpr FzConverter kFzDp__TZE204_atdqo4nj{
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
    .user_config       = &kMap__TZE204_atdqo4nj,
};
const FzConverter* const kFz__TZE204_atdqo4nj[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_atdqo4nj,
};
constexpr TzConverter kTzDp__TZE204_atdqo4nj{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_atdqo4nj,
};
const TzConverter* const kTz__TZE204_atdqo4nj[] = { &kTzDp__TZE204_atdqo4nj };
constexpr const char* kM__TZE204_atdqo4nj[] = { "TS0601" };
constexpr const char* kN__TZE204_atdqo4nj[] = { "_TZE204_atdqo4nj" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_atdqo4nj_2[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_atdqo4nj_3[] = {"manual", "auto"};
constexpr const char* kAutoOpts__TZE204_atdqo4nj_5[] = {"idle", "heat"};
constexpr Expose kAutoExposes__TZE204_atdqo4nj[] = {
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_atdqo4nj_2, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_atdqo4nj_3, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_atdqo4nj_5, 2},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_atdqo4nj{
    .zigbee_models=kM__TZE204_atdqo4nj,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_atdqo4nj,.manufacturer_names_count=1,
    .model="ZG-WK-DA-Wh-Zigbee",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_atdqo4nj,.exposes_count=sizeof(kAutoExposes__TZE204_atdqo4nj)/sizeof(kAutoExposes__TZE204_atdqo4nj[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_atdqo4nj,
    .from_zigbee_count=sizeof(kFz__TZE204_atdqo4nj)/sizeof(kFz__TZE204_atdqo4nj[0]),
    .to_zigbee=kTz__TZE204_atdqo4nj,
    .to_zigbee_count=sizeof(kTz__TZE204_atdqo4nj)/sizeof(kTz__TZE204_atdqo4nj[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
