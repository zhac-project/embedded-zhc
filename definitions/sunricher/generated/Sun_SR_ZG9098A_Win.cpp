// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9098A-Win — curtain module + electricity meter (z2m v26.139.0 parity).
// Zigbee curtain control module
// z2m-source: sunricher.ts #SR-ZG9098A-Win
//   sunricher.extend.configureReadModelID(), m.commandsScenes({endpointNames: ["1", "2"]}),
//   m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.windowCovering({controls: ["lift", "tilt"], coverInverted: true, configureReporting: true,
//   endpointNames: ["1"]}), m.electricityMeter({endpointNames: ["3"]}), m.enumLookup dev_mode (genBasic
//   0x0001) and curtain_type (closuresWindowCovering 0x1000), both enum8 with manufacturer code 0x1224,
//   sunricher.extend.motorControl(), m.identify(); configure binds closuresWindowCovering on 1 and
//   reports lift / tilt {1, MAX, 1}; the meter clusters bound (optional) on every endpoint that lists them,
//   with the multiplier / divisor reads and the meter reporting there (metering.hpp).
//
// state_1 (OPEN / CLOSE / STOP), position_1 and tilt_1 as reported (coverInverted); meter power_3 /
// voltage_3 / current_3 / energy_3; dev_mode and curtain_type (bare); scene actions
// recall_<scene>_<endpoint> / store_<scene>_<endpoint>. Not ported: calibrate (a read before the
// write), configureReadModelID, identify, scene add / remove actions.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
constexpr ::zhc::generic::ZclWriteSpec kCurtainTypeSpec{
    "curtain_type", 0x1000, 0x30, ::zhc::sunricher::kManufacturerCode, ::zhc::sunricher::kCurtainTypes,
    sizeof(::zhc::sunricher::kCurtainTypes) / sizeof(::zhc::sunricher::kCurtainTypes[0]) };
constexpr TzConverter kTzCurtainType = ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCurtainTypeSpec);

const FzConverter* const kFz_SR_ZG9098A_Win[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::sunricher::kFzCurtainType,
    &::zhc::sunricher::kFzDevMode,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStore,
};
const TzConverter* const kTz_SR_ZG9098A_Win[] = {
    &::zhc::generic::kTzCoverPosition,       // position + state, as given (coverInverted)
    &::zhc::generic::kTzCoverPositionTilt,
    &kTzCurtainType,
    &::zhc::sunricher::kTzDevMode,
};
constexpr const char* kModels_SR_ZG9098A_Win[] = { "ZG9098A-LightWin", "ZG9098A-Win" };

static constexpr const auto& kEndpoints_SR_ZG9098A_Win = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
constexpr const char* kSkip_SR_ZG9098A_Win[] = { "curtain_type", "dev_mode" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kActions[] = { "recall_1", "recall_2", "store_1", "store_2" };
constexpr Expose kExposes_SR_ZG9098A_Win[] = {
    {"state_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position_1", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"tilt_1", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"dev_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set device type (curtain or light)",
     ::zhc::sunricher::kDevModeValues,
     sizeof(::zhc::sunricher::kDevModeValues) / sizeof(::zhc::sunricher::kDevModeValues[0]), ExposeCategory::Config},
    {"curtain_type", ExposeType::Enum, Access::StateSet, nullptr, "Configure curtain type",
     ::zhc::sunricher::kCurtainTypeValues,
     sizeof(::zhc::sunricher::kCurtainTypeValues) / sizeof(::zhc::sunricher::kCurtainTypeValues[0]),
     ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered scene action (e.g. recall a scene)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_SR_ZG9098A_Win[] = {
    {1, 0x0102}, {1, 0x0005}, {2, 0x0005}, {0, 0x0B04}, {0, 0x0702},
};
static constexpr const auto& kReports_SR_ZG9098A_Win = ::zhc::shared_tables::kTbl_ReportingSpec_425e84064736;
static constexpr const auto& kSteps_SR_ZG9098A_Win = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9098A_Win{
    .zigbee_models=kModels_SR_ZG9098A_Win, .zigbee_models_count=sizeof(kModels_SR_ZG9098A_Win)/sizeof(kModels_SR_ZG9098A_Win[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9098A-Win", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9098A_Win, .exposes_count=sizeof(kExposes_SR_ZG9098A_Win)/sizeof(kExposes_SR_ZG9098A_Win[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9098A_Win, .from_zigbee_count=sizeof(kFz_SR_ZG9098A_Win)/sizeof(kFz_SR_ZG9098A_Win[0]),
    .to_zigbee=kTz_SR_ZG9098A_Win, .to_zigbee_count=sizeof(kTz_SR_ZG9098A_Win)/sizeof(kTz_SR_ZG9098A_Win[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9098A_Win, .bindings_count=sizeof(kBindings_SR_ZG9098A_Win)/sizeof(kBindings_SR_ZG9098A_Win[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_SR_ZG9098A_Win, .reports_count=sizeof(kReports_SR_ZG9098A_Win)/sizeof(kReports_SR_ZG9098A_Win[0]),
    .config_steps=kSteps_SR_ZG9098A_Win, .config_steps_count=sizeof(kSteps_SR_ZG9098A_Win)/sizeof(kSteps_SR_ZG9098A_Win[0]),
    .endpoint_map=kEndpoints_SR_ZG9098A_Win, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9098A_Win)/sizeof(kEndpoints_SR_ZG9098A_Win[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9098A_Win, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9098A_Win)/sizeof(kSkip_SR_ZG9098A_Win[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,   // the meter's voltage_3 (z2m), not a bare voltage
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
