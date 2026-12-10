// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZBRBS roller shutter switch, hand-kept (was auto-generated); SONOFF + MiBoxer parity round
// (2026-12-10, task 6). z2m: m.windowCovering({controls: ["lift"], coverInverted: false}) (state OPEN / CLOSE / STOP and
// position, not inverted), motor_travel_calibration_action (0xFC11 0x5001, ALL), motor_travel_calibration_status (0x5012) and
// moving (0x5013, motorRunStatus) as STATE_GET enums, external_trigger_mode (0x0016) and single_switch_mode (0x6038; z2m
// gates the expose on firmware >= 1.2.0, which the hub does not know: always exposed).
// Configure as z2m: the definition reads radioPower / 0x0016 / 0x5012 / 0x5013 (z2m logs a failed read and goes on; a
// Read step here is only sent), m.windowCovering binds 0x0102, reports currentPositionLiftPercentage {1 s, MAX, 1} and
// reads it, the extends read 0x5001 and 0x6038.
// Deferred: GET of the settings, the firmware gate, OTA.
// z2m-source: sonoff.ts #MINI-ZBRBS.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr const char* kModels_MINI_ZBRBS[] = { "MINI-ZBRBS" };
constexpr g::ZclAttrRow kRows[] = {
    s::kEwRowMotorAction, s::kEwRowMotorStatus, s::kEwRowMoving, s::kEwRowSingleSwitch };
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzRows = g::zcl_attr_fz("manuSpecificWoolley", &kMap);   // 0xFC11
constexpr s::EwelinkCfg kCfg{ s::kEwExternalTrigger };
constexpr FzConverter kFzEw = s::ewelink_fz(&kCfg);
const FzConverter* const kFz_MINI_ZBRBS[] = { &g::kFzCoverPositionTiltZ2m, &kFzRows, &kFzEw };
const TzConverter* const kTz_MINI_ZBRBS[] = {
    &g::kTzCoverPositionZ2m, &g::kTzCoverState, &s::kTzEwMotorAction, &s::kTzEwTriggerMode, &s::kTzEwSingleSwitch };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"motor_travel_calibration_action", ExposeType::Enum, Access::StateSet, nullptr, "Calibrates the motor stroke, or clears the current one.",
     s::kEwMotorActionValues, sizeof(s::kEwMotorActionValues) / sizeof(s::kEwMotorActionValues[0]), ExposeCategory::Config},
    {"motor_travel_calibration_status", ExposeType::Enum, Access::State, nullptr, "The calibration status of the curtain motor's stroke.",
     s::kEwMotorStatusValues, sizeof(s::kEwMotorStatusValues) / sizeof(s::kEwMotorStatusValues[0])},
    {"moving", ExposeType::Enum, Access::State, nullptr,
     "The motor's current operating status, such as forward rotation, reverse rotation, and stop.",
     s::kEwMovingValues, sizeof(s::kEwMovingValues) / sizeof(s::kEwMovingValues[0])},
    s::kEwExposeExternalTrigger,
    {"single_switch_mode", ExposeType::Binary, Access::StateSet, nullptr,
     "Single-button pulse mode: both external switch inputs toggle open/close on a short press, and move the curtain until the switch "
     "is released on a long press. Only effective while the external trigger mode is pulse.", nullptr, 0, ExposeCategory::Config},
};
constexpr BindingSpec kBindings[] = { {1, 0x0102} };
constexpr ReportingSpec kReports[] = { {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0} };
constexpr ConfigStep kSteps[] = {
    s::ew_read<0x0012, 0x0016, 0x5012, 0x5013>(),
    s::ew_read<0x0008>(0x0102),
    s::ew_read<0x5001>(),
    s::ew_read<0x6038>(),
};
}  // namespace

extern const PreparedDefinition kDef_MINI_ZBRBS{
    .zigbee_models=kModels_MINI_ZBRBS, .zigbee_models_count=sizeof(kModels_MINI_ZBRBS)/sizeof(kModels_MINI_ZBRBS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZBRBS", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZBRBS, .from_zigbee_count=sizeof(kFz_MINI_ZBRBS)/sizeof(kFz_MINI_ZBRBS[0]),
    .to_zigbee=kTz_MINI_ZBRBS, .to_zigbee_count=sizeof(kTz_MINI_ZBRBS)/sizeof(kTz_MINI_ZBRBS[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sonoff
