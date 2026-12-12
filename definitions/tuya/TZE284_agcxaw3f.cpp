// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya BOT-R15W thermostat (_TZE284_agcxaw3f) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE284_agcxaw3f.cpp — z2m parity v26.92.0.
//
// Reason: local_temperature_calibration (DP19) was generated with divisor 1,
// but z2m has always applied /10 here. Until this window the triple read
// `tuya.valueConverter.localTempCalibration3`, whose body is
//     from: v => (v > 0x7fffffff ? v - 0x100000000 : v) / 10
// i.e. signed AND divided by ten. The parity tool defaulted every
// localTempCalibrationN to /1 because it could not see inside the named
// helper, so the mismatch was written off as a false flag in the previous
// window's B3 triage. v26.92.0 deleted the five localTempCalibrationN helpers
// and the triple now reads plainly as `tuya.valueConverter.divideBy10`,
// which settles it: the ez divisor was wrong and every reported calibration
// value was 10x too large (a -3.0 C offset surfaced as -30).
//
// This file is otherwise a verbatim copy of the generated definition; the only
// change is that one divisor.
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_agcxaw3f).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_agcxaw3f_preset_dp4[] = {
    { 0, "manual" },
    { 1, "auto" },
    { 2, "mixed" },
    { 3, "away" },
};

static constexpr const auto& kEnum__TZE284_agcxaw3f_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_agcxaw3f[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_agcxaw3f_preset_dp4, sizeof(kEnum__TZE284_agcxaw3f_preset_dp4)/sizeof(kEnum__TZE284_agcxaw3f_preset_dp4[0]) },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_agcxaw3f_running_state_dp101, sizeof(kEnum__TZE284_agcxaw3f_running_state_dp101)/sizeof(kEnum__TZE284_agcxaw3f_running_state_dp101[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "temperature_delta", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 113, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_agcxaw3f{ kEntries__TZE284_agcxaw3f, sizeof(kEntries__TZE284_agcxaw3f)/sizeof(kEntries__TZE284_agcxaw3f[0]) };
constexpr FzConverter kFzDp__TZE284_agcxaw3f{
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
    .user_config       = &kMap__TZE284_agcxaw3f,
};
const FzConverter* const kFz__TZE284_agcxaw3f[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_agcxaw3f,
};
constexpr TzConverter kTzDp__TZE284_agcxaw3f{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_agcxaw3f,
};
const TzConverter* const kTz__TZE284_agcxaw3f[] = { &kTzDp__TZE284_agcxaw3f };
constexpr const char* kM__TZE284_agcxaw3f[] = { "TS0601" };
constexpr const char* kN__TZE284_agcxaw3f[] = { "_TZE284_agcxaw3f" };
// Exposes: z2m's own list (tuya.ts #BOT-R15W), the keys this definition has a converter for (Task 36).
constexpr const char* kExposeOpts_TZE284_agcxaw3f_system_mode[] = {"off", "heat"};
constexpr const char* kExposeOpts_TZE284_agcxaw3f_preset[] = {"manual", "auto", "mixed", "away"};
constexpr const char* kExposeOpts_TZE284_agcxaw3f_running_state[] = {"idle", "heat"};
constexpr Expose kExposes_TZE284_agcxaw3f[] = {
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE284_agcxaw3f_system_mode, 2 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE284_agcxaw3f_preset, 4 },
    { "current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE284_agcxaw3f_running_state, 2 },
    { "local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1 },
    { "frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 900, 5, 1 },
    { "temperature_delta", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 100, 5, 1 },
    { "factory_reset", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE284_agcxaw3f{
    .zigbee_models=kM__TZE284_agcxaw3f,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_agcxaw3f,.manufacturer_names_count=1,
    .model="BOT-R15W",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE284_agcxaw3f,.exposes_count=sizeof(kExposes_TZE284_agcxaw3f)/sizeof(kExposes_TZE284_agcxaw3f[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_agcxaw3f,
    .from_zigbee_count=sizeof(kFz__TZE284_agcxaw3f)/sizeof(kFz__TZE284_agcxaw3f[0]),
    .to_zigbee=kTz__TZE284_agcxaw3f,
    .to_zigbee_count=sizeof(kTz__TZE284_agcxaw3f)/sizeof(kTz__TZE284_agcxaw3f[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
