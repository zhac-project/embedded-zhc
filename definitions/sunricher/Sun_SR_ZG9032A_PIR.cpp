// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9032A-PIR — per-endpoint hand port (z2m v26.139.0 parity).
// Zigbee motion sensor + light sensor + 0-10V dimming.
// z2m-source: sunricher.ts #SR-ZG9032A-PIR
//   m.deviceEndpoints({"1": 1, "2": 2, "3": 3}), m.light({endpointNames: ["1"]}),
//   m.occupancy({endpointNames: ["2"]}), m.illuminance({endpointNames: ["3"]}),
//   m.commandsOnOff({endpointNames: ["1"]}), m.commandsLevelCtrl({endpointNames: ["1"]}),
//   genBasic fixture settings (m.numeric / m.enumLookup, manufacturer code 0x1224)
//
// The light on endpoint 1 (state_1, brightness_1, effect_1, power_on_behavior_1), occupancy_2,
// illuminance_3, the fixture settings bare (sunricher/_shared.hpp), actions on_1 …
// brightness_stop_1. Configure: genOnOff / genLevelCtrl bound on 1 (the command binds; m.light here
// configures no reporting), msOccupancySensing bound on 2 and occupancy reported {0, 3600, 0},
// msIlluminanceMeasurement bound on 3 and measuredValue reported {10, 3600, 5}.
// Not ported: the configure-time reads.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
SUNRICHER_MOTION_WRITERS(::zhc::sunricher::kManufacturerCode)

const FzConverter* const kFz_SR_ZG9032A_PIR[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzIlluminance,
    &::zhc::sunricher::kFzMotionSettings,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMoveToLevel,
    &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMove,
    &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStep,
    &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
};
const TzConverter* const kTz_SR_ZG9032A_PIR[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
    SUNRICHER_MOTION_TZ,
};
constexpr const char* kModels_SR_ZG9032A_PIR[] = { "HK-DIM-PIR" };

static constexpr const auto& kEndpoints_SR_ZG9032A_PIR = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
constexpr const char* kSkip_SR_ZG9032A_PIR[] = { SUNRICHER_MOTION_SKIP };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
constexpr const char* kActions[] = {
    "on_1", "off_1", "toggle_1", "brightness_move_to_level_1", "brightness_move_up_1", "brightness_move_down_1",
    "brightness_step_up_1", "brightness_step_down_1", "brightness_stop_1",
};
constexpr Expose kExposes_SR_ZG9032A_PIR[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"occupancy_2", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance_3", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    SUNRICHER_MOTION_EXPOSES,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};

constexpr BindingSpec kBindings_SR_ZG9032A_PIR[] = {
    {1, 0x0006},  // genOnOff (commandsOnOff, ep1)
    {1, 0x0008},  // genLevelCtrl (commandsLevelCtrl, ep1)
    {2, 0x0406},  // msOccupancySensing (ep2)
    {3, 0x0400},  // msIlluminanceMeasurement (ep3)
};
constexpr ReportingSpec kReports_SR_ZG9032A_PIR[] = {
    {2, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},    // m.occupancy {MIN, 1_HOUR, 0}
    {3, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},   // m.illuminance {10_SECONDS, 1_HOUR, 5}
};
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9032A_PIR{
    .zigbee_models=kModels_SR_ZG9032A_PIR, .zigbee_models_count=sizeof(kModels_SR_ZG9032A_PIR)/sizeof(kModels_SR_ZG9032A_PIR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9032A-PIR", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9032A_PIR, .exposes_count=sizeof(kExposes_SR_ZG9032A_PIR)/sizeof(kExposes_SR_ZG9032A_PIR[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9032A_PIR, .from_zigbee_count=sizeof(kFz_SR_ZG9032A_PIR)/sizeof(kFz_SR_ZG9032A_PIR[0]),
    .to_zigbee=kTz_SR_ZG9032A_PIR, .to_zigbee_count=sizeof(kTz_SR_ZG9032A_PIR)/sizeof(kTz_SR_ZG9032A_PIR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9032A_PIR, .bindings_count=sizeof(kBindings_SR_ZG9032A_PIR)/sizeof(kBindings_SR_ZG9032A_PIR[0]),
    .reports=kReports_SR_ZG9032A_PIR, .reports_count=sizeof(kReports_SR_ZG9032A_PIR)/sizeof(kReports_SR_ZG9032A_PIR[0]),
    .endpoint_map=kEndpoints_SR_ZG9032A_PIR, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9032A_PIR)/sizeof(kEndpoints_SR_ZG9032A_PIR[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9032A_PIR, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9032A_PIR)/sizeof(kSkip_SR_ZG9032A_PIR[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
