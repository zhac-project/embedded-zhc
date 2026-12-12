// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0301 cover (zigbeeModel TS0301, any manufacturer no other definition names).
// z2m-source: tuya.ts #TS0301 (:7471-7478): extend [m.battery(), m.windowCovering({controls: ["lift"]})]
//   fz.cover_position_tilt NOT coverInverted: position = 100 - lift, state CLOSE at lift 100 (kFzCoverPositionTiltZ2m); fz.battery (percentage / 2);
//   tz cover_state + cover_position_tilt (goToLiftPercentage 100 - position: kTzCoverState / kTzCoverPositionZ2m);
//   configure: bind genPowerCfg, batteryPercentageRemaining report {1 h, MAX, 10} + read; bind closuresWindowCovering, currentPositionLiftPercentage
//   report {1 s, MAX, 1} + read (the bind / report tables of TS0301_dual_rail_2, the same m.battery + windowCovering).
// The registered definition was the generator's placeholder (McuSyncTime + a Tuya on / off `action` converter, one `action` expose, binds 0xEF00 + genOnOff):
// a cover motor showed up as a button.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFzGen_TS0301[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
    &::zhc::generic::kFzBattery,
};
const TzConverter* const kTzGen_TS0301[] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
};
constexpr const char* kModelsGen_TS0301[] = { "TS0301" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr Expose kExposesGen_TS0301[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
};
static constexpr const auto& kBindingsGen_TS0301 = ::zhc::shared_tables::kTbl_BindingSpec_276ba25732f1;
static constexpr const auto& kReportsGen_TS0301 = ::zhc::shared_tables::kTbl_ReportingSpec_73ed82e06528;
// setupConfigureForReporting reads the attribute back after the report: the battery first (m.battery comes first), then the lift position.
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadLift[] = { 0x08, 0x00 };
constexpr ConfigStep kStepsGen_TS0301[] = {
    { ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery, sizeof(kReadBattery), 0 },
    { ConfigStepOp::Read, 1, 0x0102, 0, 0, kReadLift, sizeof(kReadLift), 0 },
};
}

constexpr WhiteLabel kWhiteLabels_Gen_TS0301[] = {
    {"Yookee","D10110_1"},
};
extern const PreparedDefinition kDefGen_TS0301{
    .zigbee_models=kModelsGen_TS0301,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0301",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposesGen_TS0301,.exposes_count=sizeof(kExposesGen_TS0301)/sizeof(kExposesGen_TS0301[0]),
    .white_labels=kWhiteLabels_Gen_TS0301, .white_labels_count=sizeof(kWhiteLabels_Gen_TS0301)/sizeof(kWhiteLabels_Gen_TS0301[0]),
    .from_zigbee=kFzGen_TS0301,.from_zigbee_count=sizeof(kFzGen_TS0301)/sizeof(kFzGen_TS0301[0]),
    .to_zigbee=kTzGen_TS0301,.to_zigbee_count=sizeof(kTzGen_TS0301)/sizeof(kTzGen_TS0301[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindingsGen_TS0301,.bindings_count=sizeof(kBindingsGen_TS0301)/sizeof(kBindingsGen_TS0301[0]),
    .reports=kReportsGen_TS0301,.reports_count=sizeof(kReportsGen_TS0301)/sizeof(kReportsGen_TS0301[0]),
    .config_steps=kStepsGen_TS0301,.config_steps_count=sizeof(kStepsGen_TS0301)/sizeof(kStepsGen_TS0301[0]),
    .power_source_when_unknown=0x03,
};
}
