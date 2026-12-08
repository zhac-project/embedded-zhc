// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Robb ROB_200-026-0 — auto-generated.
// 2-gang in-wall switch
// z2m-source: robb.ts #ROB_200-026-0
//   fz [on_off, electrical_measurement, metering, power_on_behavior], endpoint {l1: 1, l2: 2},
//   meta {multiEndpoint, multiEndpointSkip: ["power", "energy"]}
//
// state_l1 / state_l2; energy and power_on_behavior bare as z2m exposes them (fz.power_on_behavior
// postfixes the endpoint, a name z2m never exposes: ruling W2-T1). power / voltage / current, which
// fz.electrical_measurement also publishes, stay exposed bare as the port had them.
// Configure as z2m: genOnOff bound + onOff {0, 1 h, 0} on 1 / 2; haElectricalMeasurement + seMetering
// bound on 1, activePower {5, 1 h, 1}, currentSummDelivered {60, 1 h, 1}; reads [acPowerMultiplier,
// acPowerDivisor] and [multiplier, divisor] on 1, which the meter decoders scale by (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::robb {
namespace {
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;   // e.power_on_behavior()
const FzConverter* const kFz_ROB_200_026_0[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
};
const TzConverter* const kTz_ROB_200_026_0[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_ROB_200_026_0[] = { "ROB_200-026-0" };
constexpr ::zhc::EndpointLabel kEndpoints_ROB_200_026_0[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_ROB_200_026_0[] = { "power_on_behavior", "power", "energy", "current" };
constexpr Expose kExposes_ROB_200_026_0[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_ROB_200_026_0[] = { {1, 0x0006}, {2, 0x0006}, {1, 0x0B04}, {1, 0x0702} };
constexpr ReportingSpec kReports_ROB_200_026_0[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
    {1, 0x0702, 0x0000, 0x25, 60, 3600, 1, 0},
};
constexpr std::uint8_t kReadAcPower[] = { 0x04, 0x06, 0x05, 0x06 };    // acPowerMultiplier, acPowerDivisor
constexpr std::uint8_t kReadMetering[] = { 0x01, 0x03, 0x02, 0x03 };   // multiplier, divisor
constexpr ConfigStep kSteps_ROB_200_026_0[] = {
    {ConfigStepOp::Read, 1, 0x0B04, 0, 0, kReadAcPower, sizeof(kReadAcPower), 0, 0},
    {ConfigStepOp::Read, 1, 0x0702, 0, 0, kReadMetering, sizeof(kReadMetering), 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ROB_200_026_0{
    .zigbee_models=kModels_ROB_200_026_0, .zigbee_models_count=sizeof(kModels_ROB_200_026_0)/sizeof(kModels_ROB_200_026_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-026-0", .vendor="Robb",
    .meta=nullptr, .exposes=kExposes_ROB_200_026_0, .exposes_count=sizeof(kExposes_ROB_200_026_0)/sizeof(kExposes_ROB_200_026_0[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ROB_200_026_0, .from_zigbee_count=sizeof(kFz_ROB_200_026_0)/sizeof(kFz_ROB_200_026_0[0]),
    .to_zigbee=kTz_ROB_200_026_0, .to_zigbee_count=sizeof(kTz_ROB_200_026_0)/sizeof(kTz_ROB_200_026_0[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ROB_200_026_0, .bindings_count=sizeof(kBindings_ROB_200_026_0)/sizeof(kBindings_ROB_200_026_0[0]),
    .reports=kReports_ROB_200_026_0, .reports_count=sizeof(kReports_ROB_200_026_0)/sizeof(kReports_ROB_200_026_0[0]),
    .config_steps=kSteps_ROB_200_026_0, .config_steps_count=sizeof(kSteps_ROB_200_026_0)/sizeof(kSteps_ROB_200_026_0[0]),
    .endpoint_map=kEndpoints_ROB_200_026_0, .endpoint_map_count=sizeof(kEndpoints_ROB_200_026_0)/sizeof(kEndpoints_ROB_200_026_0[0]),
    .endpoint_skip_keys=kSkip_ROB_200_026_0, .endpoint_skip_keys_count=sizeof(kSkip_ROB_200_026_0)/sizeof(kSkip_ROB_200_026_0[0]),
};

}  // namespace zhc::devices::robb
