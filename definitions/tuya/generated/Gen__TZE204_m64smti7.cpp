// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_m64smti7).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/raw_write.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m phaseVariant2WithPhase on DP6/7/8 (the generator dropped these rows).
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseA{ "voltage_a", "current_a", "power_a" };
// z2m threshold_2 / threshold_3 (tuya.ts:14222-14247): the converter decodes every record of its alarm lookups, but this model has
// rows (so writes) only for high_temperature (DP17) and over_current / over_voltage / under_voltage (DP18).
constexpr ::zhc::tuya::TuyaThresholdDef kThreshold2Defs__TZE204_m64smti7[] = {
    { 3, "overload_breaker",         "overload_threshold",         true },
    { 4, "leakage_breaker",          "leakage_threshold",          true },
    { 5, "high_temperature_breaker", "high_temperature_threshold" },
};
constexpr ::zhc::tuya::TuyaThresholdTable kThreshold2__TZE204_m64smti7{
    kThreshold2Defs__TZE204_m64smti7, sizeof(kThreshold2Defs__TZE204_m64smti7)/sizeof(kThreshold2Defs__TZE204_m64smti7[0]) };
constexpr ::zhc::tuya::TuyaThresholdDef kThreshold3Defs__TZE204_m64smti7[] = {
    { 1, "over_current_breaker",         "over_current_threshold"         },
    { 3, "over_voltage_breaker",         "over_voltage_threshold"         },
    { 4, "under_voltage_breaker",        "under_voltage_threshold"        },
    { 8, "insufficient_balance_breaker", "insufficient_balance_threshold", true },
};
constexpr ::zhc::tuya::TuyaThresholdTable kThreshold3__TZE204_m64smti7{
    kThreshold3Defs__TZE204_m64smti7, sizeof(kThreshold3Defs__TZE204_m64smti7)/sizeof(kThreshold3Defs__TZE204_m64smti7[0]) };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_m64smti7[] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &kPhaseA),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::threshold_2(17, &kThreshold2__TZE204_m64smti7),
    ::zhc::tuya::dp::threshold_3(18, &kThreshold3__TZE204_m64smti7),
    { 103, "temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::fault_bitmap(9, "faults", &::zhc::tuya::kTuyaCircuitBreakerFaultTable),   // z2m circuitBreakerFaults (tuya.ts:14229),
    ::zhc::tuya::dp::ignored(11),   // z2m `[11, null, null]` (tuya.ts:14243, RMDZB-1PNL63): Switch prepayment
    ::zhc::tuya::dp::ignored(12),   // z2m `[12, null, null]` (tuya.ts:14244, RMDZB-1PNL63): Energy reset
    ::zhc::tuya::dp::ignored(13),   // z2m `[13, null, null]` (tuya.ts:14245, RMDZB-1PNL63): Balance enertgy
    ::zhc::tuya::dp::ignored(14),   // z2m `[14, null, null]` (tuya.ts:14246, RMDZB-1PNL63): Charge energy
    ::zhc::tuya::dp::ignored(105),   // z2m `[105, null, null]` (tuya.ts:14247, RMDZB-1PNL63): Countdown
    ::zhc::tuya::dp::ignored(106),   // z2m `[106, null, null]` (tuya.ts:14248, RMDZB-1PNL63): Cycle time
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_m64smti7{ kEntries__TZE204_m64smti7, sizeof(kEntries__TZE204_m64smti7)/sizeof(kEntries__TZE204_m64smti7[0]) };
constexpr FzConverter kFzDp__TZE204_m64smti7{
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
    .user_config       = &kMap__TZE204_m64smti7,
};
const FzConverter* const kFz__TZE204_m64smti7[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_m64smti7,
};
constexpr TzConverter kTzDp__TZE204_m64smti7{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_m64smti7,
};
const TzConverter* const kTz__TZE204_m64smti7[] = { &kTzDp__TZE204_m64smti7 };
constexpr const char* kM__TZE204_m64smti7[] = { "TS0601" };
constexpr const char* kN__TZE204_m64smti7[] = { "_TZE204_m64smti7" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE204_m64smti7[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"over_current_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", nullptr, nullptr, 0, ExposeCategory::State, 1, 63, 0},
    {"over_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", nullptr, nullptr, 0, ExposeCategory::State, 250, 300, 0},
    {"under_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", nullptr, nullptr, 0, ExposeCategory::State, 150, 200, 0},
    {"high_temperature_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"high_temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 40, 100, 0},
    {"faults", ExposeType::String, Access::State, nullptr, "List of current faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TZE204_m64smti7[] = {
    {"TNCE","RMDZB-1PNL63"},
};
extern const PreparedDefinition kDefGen__TZE204_m64smti7{
    .zigbee_models=kM__TZE204_m64smti7,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_m64smti7,.manufacturer_names_count=1,
    .model="RMDZB-1PNL63",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_m64smti7,.exposes_count=sizeof(kAutoExposes__TZE204_m64smti7)/sizeof(kAutoExposes__TZE204_m64smti7[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_m64smti7, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_m64smti7)/sizeof(kWhiteLabels_Gen_TZE204_m64smti7[0]),
    .from_zigbee=kFz__TZE204_m64smti7,
    .from_zigbee_count=sizeof(kFz__TZE204_m64smti7)/sizeof(kFz__TZE204_m64smti7[0]),
    .to_zigbee=kTz__TZE204_m64smti7,
    .to_zigbee_count=sizeof(kTz__TZE204_m64smti7)/sizeof(kTz__TZE204_m64smti7[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
