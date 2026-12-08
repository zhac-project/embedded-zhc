// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored port, per channel (z2m v26.139.0 parity).
// Candeo C-ZB-SM30-2G — Smart 2 gang switch module.
//
// z2m-source: candeo.ts #C-ZB-SM30-2G
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, e3: 3},
//                      multiEndpointSkip: ["power", "current", "voltage", "energy"]})
//   m.onOff({powerOnBehavior: false, endpointNames: ["l1", "l2"]})
//   m.electricityMeter({...})                                   -> one meter, bare keys
//   exposes: e.power_on_behavior(["off", "on", "previous"]).withEndpoint("l1" / "l2")
//   fz / tz.power_on_behavior (genOnOff startUpOnOff 0x4003)
//
// Per gang state_lN and power_on_behavior_lN; the meter stays bare (endpoint_skip_keys, z2m's
// multiEndpointSkip). onOff's configure binds genOnOff and reports onOff {0, 65000, 1} on both
// gangs; electricityMeter binds, reads its multiplier / divisor pairs and reports (the changes this
// definition forces: power {5, 300, 10}, voltage {5, 600, 500}, current {5, 900, 10}, energy
// {5, 1800, 50}) on every endpoint that lists the cluster, and the decoders scale by those pairs
// (metering.hpp). z2m's startUpOnOff read is not ported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_SM30_2G[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1
};
const TzConverter* const kTz_C_ZB_SM30_2G[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1
};

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kAutoExposes[] = {
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"state_l1",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
    ZHC_METER_BIND,   // optional (the last two rows)
};
constexpr ReportingSpec kReports_C_ZB_SM30_2G[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 5, 300, 10),     // activePower
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 5, 900, 10),     // rmsCurrent
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 5, 600, 500),    // rmsVoltage
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 5, 1800, 50),    // currentSummDelivered
};
constexpr ConfigStep kSteps_C_ZB_SM30_2G[] = { ZHC_METER_READS_DEFAULT };
constexpr const char* kSkipKeys_C_ZB_SM30_2G[] = { "power", "current", "voltage", "energy" };

constexpr ::zhc::EndpointLabel kEndpoints_C_ZB_SM30_2G[] = { {"l1", 1}, {"l2", 2}, {"e3", 3} };

}  // namespace

constexpr FingerprintPair kFp_C_ZB_SM30_2G[] = { {"C-ZB-SM30-2G", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_SM30_2G{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-SM30-2G", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_SM30_2G, .from_zigbee_count=sizeof(kFz_C_ZB_SM30_2G)/sizeof(kFz_C_ZB_SM30_2G[0]),
    .to_zigbee=kTz_C_ZB_SM30_2G, .to_zigbee_count=sizeof(kTz_C_ZB_SM30_2G)/sizeof(kTz_C_ZB_SM30_2G[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kReports_C_ZB_SM30_2G, .reports_count=sizeof(kReports_C_ZB_SM30_2G)/sizeof(kReports_C_ZB_SM30_2G[0]),
    .config_steps=kSteps_C_ZB_SM30_2G, .config_steps_count=sizeof(kSteps_C_ZB_SM30_2G)/sizeof(kSteps_C_ZB_SM30_2G[0]),
    .endpoint_map       = kEndpoints_C_ZB_SM30_2G,
    .endpoint_map_count = sizeof(kEndpoints_C_ZB_SM30_2G)/sizeof(kEndpoints_C_ZB_SM30_2G[0]),
    .endpoint_skip_keys = kSkipKeys_C_ZB_SM30_2G,
    .endpoint_skip_keys_count = sizeof(kSkipKeys_C_ZB_SM30_2G)/sizeof(kSkipKeys_C_ZB_SM30_2G[0]),
    .fingerprints=kFp_C_ZB_SM30_2G, .fingerprints_count=sizeof(kFp_C_ZB_SM30_2G)/sizeof(kFp_C_ZB_SM30_2G[0]),
};

}  // namespace zhc::devices::candeo
