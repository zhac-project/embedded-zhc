// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9081A — curtain module + electricity meter (z2m v26.139.0 parity).
// Zigbee curtain control module
// z2m-source: sunricher.ts #SR-ZG9081A
//   m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.windowCovering({controls: ["lift", "tilt"], coverInverted: true, configureReporting: true,
//   endpointNames: ["1"]}), m.electricityMeter({endpointNames: ["3"]}), m.enumLookup curtain_type
//   (closuresWindowCovering 0x1000 enum8), sunricher.extend.motorControl(), m.identify();
//   configure binds closuresWindowCovering on 1 and reports lift / tilt {1, MAX, 1}; the meter clusters
//   bound (optional) on every endpoint that lists them.
//
// state_1 (OPEN / CLOSE / STOP), position_1 and tilt_1 as the device reports them (coverInverted: 100
// = open as reported, CLOSE at lift 0); meter power_3 / voltage_3 / current_3 / energy_3;
// curtain_type (bare). The meter reads its multiplier / divisor pairs and reports on every endpoint that
// lists the cluster (metering.hpp). Not ported: calibrate (motorControl reads attribute 0x0017 and writes it
// back with bit 1 set — a read before the write), identify.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
constexpr ::zhc::generic::ZclWriteSpec kCurtainTypeSpec{
    "curtain_type", 0x1000, 0x30, 0, ::zhc::sunricher::kCurtainTypes,
    sizeof(::zhc::sunricher::kCurtainTypes) / sizeof(::zhc::sunricher::kCurtainTypes[0]) };
constexpr TzConverter kTzCurtainType = ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCurtainTypeSpec);

const FzConverter* const kFz_SR_ZG9081A[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::sunricher::kFzCurtainType,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz_SR_ZG9081A[] = {
    &::zhc::generic::kTzCoverPosition,       // position + state, as given (coverInverted)
    &::zhc::generic::kTzCoverPositionTilt,
    &kTzCurtainType,
};
constexpr const char* kModels_SR_ZG9081A[] = { "ZG9098A-WinOnly" };

static constexpr const auto& kEndpoints_SR_ZG9081A = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
constexpr const char* kSkip_SR_ZG9081A[] = { "curtain_type" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr Expose kExposes_SR_ZG9081A[] = {
    {"state_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position_1", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"tilt_1", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"curtain_type", ExposeType::Enum, Access::StateSet, nullptr, "Configure curtain type",
     ::zhc::sunricher::kCurtainTypeValues,
     sizeof(::zhc::sunricher::kCurtainTypeValues) / sizeof(::zhc::sunricher::kCurtainTypeValues[0]),
     ExposeCategory::Config},
};
constexpr BindingSpec kBindings_SR_ZG9081A[] = { {1, 0x0102}, {0, 0x0B04}, {0, 0x0702} };
static constexpr const auto& kReports_SR_ZG9081A = ::zhc::shared_tables::kTbl_ReportingSpec_425e84064736;
static constexpr const auto& kSteps_SR_ZG9081A = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9081A{
    .zigbee_models=kModels_SR_ZG9081A, .zigbee_models_count=sizeof(kModels_SR_ZG9081A)/sizeof(kModels_SR_ZG9081A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9081A", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9081A, .exposes_count=sizeof(kExposes_SR_ZG9081A)/sizeof(kExposes_SR_ZG9081A[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9081A, .from_zigbee_count=sizeof(kFz_SR_ZG9081A)/sizeof(kFz_SR_ZG9081A[0]),
    .to_zigbee=kTz_SR_ZG9081A, .to_zigbee_count=sizeof(kTz_SR_ZG9081A)/sizeof(kTz_SR_ZG9081A[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9081A, .bindings_count=sizeof(kBindings_SR_ZG9081A)/sizeof(kBindings_SR_ZG9081A[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_SR_ZG9081A, .reports_count=sizeof(kReports_SR_ZG9081A)/sizeof(kReports_SR_ZG9081A[0]),
    .config_steps=kSteps_SR_ZG9081A, .config_steps_count=sizeof(kSteps_SR_ZG9081A)/sizeof(kSteps_SR_ZG9081A[0]),
    .endpoint_map=kEndpoints_SR_ZG9081A, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9081A)/sizeof(kEndpoints_SR_ZG9081A[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9081A, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9081A)/sizeof(kSkip_SR_ZG9081A[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,   // the meter's voltage_3 (z2m), not a bare voltage
};

}  // namespace zhc::devices::sunricher
