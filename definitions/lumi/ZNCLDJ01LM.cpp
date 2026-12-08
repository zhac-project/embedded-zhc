// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNCLDJ01LM curtain controller C3.
// z2m-source: lumi.ts #ZNCLDJ01LM
//
// z2m: m.windowCovering({controls: ["lift"], coverInverted: true, configureReporting:
// true}) — position = the lift percentage as reported, cover_state open / close /
// stop commands, goToLiftPercentage as given; bind closuresWindowCovering and report
// the lift {1 s, MAX, 1} — plus the lumiCurtain* extends (speed, manual open/close,
// adaptive pulling speed, manual stop, reverse via windowCoveringMode, status, last
// manual operation, curtain position, traverse time, calibration status, calibrated,
// identify beep; see the lumi _shared header) and lumi_curtain_limits_calibration
// (0x0407). No lumi_basic.
// Deferred: automatic_calibration (z2m's multi-step routine: a reset, 3 s wait,
// goToLiftPercentage 100, then polling 0x0421 until the motor stops — not one
// frame); identify (no genIdentify writer).
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"

namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiCoverLift,
    &::zhc::lumi::kFzLumiCurtainModeReverse,
    &::zhc::lumi::kFzLumiCurtainStates,
};
// W6-T4b: z2m settings (automatic_calibration) — attribute writes / reports as z2m's converters.
constexpr ::zhc::generic::ZclWriteLookup kW6b_ZNCLDJ01LM_0_lut[] = {{"calibrate", 0}};
constexpr ::zhc::generic::ZclWriteSpec kW6b_ZNCLDJ01LM_0_spec{"automatic_calibration", 0x0407, 0x20, 0x115F, kW6b_ZNCLDJ01LM_0_lut, sizeof(kW6b_ZNCLDJ01LM_0_lut) / sizeof(kW6b_ZNCLDJ01LM_0_lut[0]), 0, 1};
constexpr TzConverter kW6b_ZNCLDJ01LM_0_tz = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kW6b_ZNCLDJ01LM_0_spec);
constexpr const char* kW6b_ZNCLDJ01LM_0_v[] = {"calibrate"};
const TzConverter* const kTz[] = {
    &kW6b_ZNCLDJ01LM_0_tz,
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionLift,
    &::zhc::lumi::kTzLumiCurtainModeReverse,
    &::zhc::lumi::kTzLumiCurtainSpeed,
    &::zhc::lumi::kTzLumiCurtainManualOpenClose,
    &::zhc::lumi::kTzLumiCurtainAdaptivePullingSpeed,
    &::zhc::lumi::kTzLumiCurtainManualStop,
    &::zhc::lumi::kTzLumiCurtainIdentifyBeep,
    &::zhc::lumi::kTzLumiCurtainLimitsCalibration,
};
constexpr const char* kModels[] = { "lumi.curtain.acn04" };

constexpr Expose kExposes[] = {
    {"limits_calibration", ExposeType::Enum, Access::Set, nullptr, "Calibrate the position limits",
     ::zhc::lumi::kLumiLimitsCalibrationValues, std::size(::zhc::lumi::kLumiLimitsCalibrationValues)},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiCoverStates,
     std::size(::zhc::lumi::kLumiCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 1},
    ZHC_LUMI_CURTAIN_EXTEND_EXPOSES,
    {"automatic_calibration", ExposeType::Enum, Access::Set, nullptr, nullptr, kW6b_ZNCLDJ01LM_0_v, sizeof(kW6b_ZNCLDJ01LM_0_v) / sizeof(kW6b_ZNCLDJ01LM_0_v[0]), ExposeCategory::Config},
};

constexpr BindingSpec kBindings[] = {
    {1, 0x0102},   // closuresWindowCovering
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},   // currentPositionLiftPercentage
};
}  // namespace

extern const PreparedDefinition kDefZNCLDJ01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNCLDJ01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};

}  // namespace zhc::devices::lumi
