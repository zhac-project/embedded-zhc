// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Robb ROB_200-026-1 — auto-generated.
// 2-gang in-wall switch with metering
// z2m-source: robb.ts #ROB_200-026-1
//   m.deviceEndpoints({endpoints: {"1": 1, "2": 2}}), m.onOff({powerOnBehavior: true, endpointNames: ["1", "2"]}),
//   m.electricityMeter(), meta {multiEndpoint}
//
// state_N / power_on_behavior_N per gang; the meter is device-wide and bare, as z2m exposes it.
// Configure: genOnOff bound + onOff {0, 65000, 1} on 1 / 2; the meter binds, reads its multiplier /
// divisor pairs and reports on every endpoint that lists the cluster, and the decoders scale by those
// pairs (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::robb {
namespace {
const FzConverter* const kFz_ROB_200_026_1[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
};
const TzConverter* const kTz_ROB_200_026_1[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_ROB_200_026_1[] = { "ROB_200-026-1" };
constexpr ::zhc::EndpointLabel kEndpoints_ROB_200_026_1[] = { {"1", 1}, {"2", 2} };
constexpr const char* kSkip_ROB_200_026_1[] = { "power", "current", "energy" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ROB_200_026_1[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_ROB_200_026_1[] = { {1, 0x0006}, {2, 0x0006}, ZHC_METER_BIND };   // meter optional
constexpr ReportingSpec kReports_ROB_200_026_1[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kSteps_ROB_200_026_1[] = { ZHC_METER_READS_DEFAULT };
}  // namespace

extern const PreparedDefinition kDef_ROB_200_026_1{
    .zigbee_models=kModels_ROB_200_026_1, .zigbee_models_count=sizeof(kModels_ROB_200_026_1)/sizeof(kModels_ROB_200_026_1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-026-1", .vendor="Robb",
    .meta=nullptr, .exposes=kExposes_ROB_200_026_1, .exposes_count=sizeof(kExposes_ROB_200_026_1)/sizeof(kExposes_ROB_200_026_1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ROB_200_026_1, .from_zigbee_count=sizeof(kFz_ROB_200_026_1)/sizeof(kFz_ROB_200_026_1[0]),
    .to_zigbee=kTz_ROB_200_026_1, .to_zigbee_count=sizeof(kTz_ROB_200_026_1)/sizeof(kTz_ROB_200_026_1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ROB_200_026_1, .bindings_count=sizeof(kBindings_ROB_200_026_1)/sizeof(kBindings_ROB_200_026_1[0]),
    .bindings_optional_count=2,
    .reports=kReports_ROB_200_026_1, .reports_count=sizeof(kReports_ROB_200_026_1)/sizeof(kReports_ROB_200_026_1[0]),
    .config_steps=kSteps_ROB_200_026_1, .config_steps_count=sizeof(kSteps_ROB_200_026_1)/sizeof(kSteps_ROB_200_026_1[0]),
    .endpoint_map=kEndpoints_ROB_200_026_1, .endpoint_map_count=sizeof(kEndpoints_ROB_200_026_1)/sizeof(kEndpoints_ROB_200_026_1[0]),
    .endpoint_skip_keys=kSkip_ROB_200_026_1, .endpoint_skip_keys_count=sizeof(kSkip_ROB_200_026_1)/sizeof(kSkip_ROB_200_026_1[0]),
};

}  // namespace zhc::devices::robb
