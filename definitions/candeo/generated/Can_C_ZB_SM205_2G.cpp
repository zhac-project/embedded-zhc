// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-ZB-SM205-2G — per-channel hand port (z2m v26.139.0 parity).
// Smart 2 gang switch module
// z2m-source: candeo.ts #C-ZB-SM205-2G
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, e11: 11},
//                      multiEndpointSkip: ["power", "current", "voltage", "energy"]})
//   m.onOff({endpointNames: ["l1", "l2"]})
//   m.electricityMeter({...})                                   -> one meter, bare keys
//   fzLocal / tzLocal.switch_type                               -> external_switch_type_e11
//     (z2m's fz publishes a bare external_switch_type + external_switch_type_numeric while it
//     exposes external_switch_type_e11. Ruling (W2-T1): decode under the exposed name, so the
//     endpoint-11 read lands on _e11; _numeric is not ported.)
//   configure: startUpOnOff 0xff (previous) on endpoints 1 / 2, switch type toggle on endpoint 1
//              (genBasic 0x8803, manu 0x1224), read back from endpoint 11
//
// Per gang state_lN and power_on_behavior_lN; the meter stays bare (endpoint_skip_keys, z2m's
// multiEndpointSkip). onOff's configure binds genOnOff and reports onOff {0, 65000, 1} on both
// gangs; electricityMeter binds, reads its multiplier / divisor pairs and reports (the changes this
// definition forces: power {10, 600, 50}, voltage / current {10, 600, 500}, energy {10, 1800, 360000})
// on every endpoint that lists the cluster, and the decoders scale by those pairs (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/candeo/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_SM205_2G[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::candeo::kFzExternalSwitchType
};
const TzConverter* const kTz_C_ZB_SM205_2G[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::candeo::kTzExternalSwitchType
};

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr const char* kSwitchTypes[] = { "momentary", "toggle" };
constexpr Expose kAutoExposes[] = {
    {"external_switch_type_e11", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
    {"state_l1",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_9c24416d8ce1;
constexpr ReportingSpec kReports_C_ZB_SM205_2G[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 600, 50),       // activePower
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 600, 500),      // rmsCurrent
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 600, 500),      // rmsVoltage
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 1800, 360000),  // currentSummDelivered
};
constexpr const char* kSkipKeys_C_ZB_SM205_2G[] = { "power", "current", "voltage", "energy" };

// z2m configure, in order.
constexpr std::uint8_t kPrevious[] = { 0xFF };                    // startUpOnOff previous
constexpr std::uint8_t kStartUpOnOff[] = { 0x03, 0x40 };          // attr 0x4003
constexpr std::uint8_t kToggle[] = { 0x01 };                      // switchTypeValueLookup.toggle
constexpr std::uint8_t kSwitchTypeAttr[] = { 0x03, 0x88 };        // attr 0x8803
constexpr ConfigStep kSteps_C_ZB_SM205_2G[] = {
    ZHC_METER_READS_DEFAULT,   // electricityMeter's configure runs before the definition's own
    { ConfigStepOp::Write, 1, 0x0006, 0, 0, kPrevious, sizeof(kPrevious), 0, 0, 0x4003, 0x30 },
    { ConfigStepOp::Read,  1, 0x0006, 0, 0, kStartUpOnOff, sizeof(kStartUpOnOff), 0, 0 },
    { ConfigStepOp::Write, 2, 0x0006, 0, 0, kPrevious, sizeof(kPrevious), 0, 0, 0x4003, 0x30 },
    { ConfigStepOp::Read,  2, 0x0006, 0, 0, kStartUpOnOff, sizeof(kStartUpOnOff), 0, 0 },
    { ConfigStepOp::Write, 1, 0x0000, 0, 0, kToggle, sizeof(kToggle), 0, 0x1224, 0x8803, 0x20 },
    { ConfigStepOp::Read, 11, 0x0000, 0, 0, kSwitchTypeAttr, sizeof(kSwitchTypeAttr), 0, 0x1224 },
};

constexpr ::zhc::EndpointLabel kEndpoints_C_ZB_SM205_2G[] = { {"l1", 1}, {"l2", 2}, {"e11", 11} };

}  // namespace

constexpr FingerprintPair kFp_C_ZB_SM205_2G[] = { {"C-ZB-SM205-2G", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_SM205_2G{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-SM205-2G", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_SM205_2G, .from_zigbee_count=sizeof(kFz_C_ZB_SM205_2G)/sizeof(kFz_C_ZB_SM205_2G[0]),
    .to_zigbee=kTz_C_ZB_SM205_2G, .to_zigbee_count=sizeof(kTz_C_ZB_SM205_2G)/sizeof(kTz_C_ZB_SM205_2G[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kReports_C_ZB_SM205_2G, .reports_count=sizeof(kReports_C_ZB_SM205_2G)/sizeof(kReports_C_ZB_SM205_2G[0]),
    .config_steps=kSteps_C_ZB_SM205_2G,
    .config_steps_count=sizeof(kSteps_C_ZB_SM205_2G)/sizeof(kSteps_C_ZB_SM205_2G[0]),
    .endpoint_map       = kEndpoints_C_ZB_SM205_2G,
    .endpoint_map_count = sizeof(kEndpoints_C_ZB_SM205_2G)/sizeof(kEndpoints_C_ZB_SM205_2G[0]),
    .endpoint_skip_keys = kSkipKeys_C_ZB_SM205_2G,
    .endpoint_skip_keys_count = sizeof(kSkipKeys_C_ZB_SM205_2G)/sizeof(kSkipKeys_C_ZB_SM205_2G[0]),
    .fingerprints=kFp_C_ZB_SM205_2G, .fingerprints_count=sizeof(kFp_C_ZB_SM205_2G)/sizeof(kFp_C_ZB_SM205_2G[0]),
};

}  // namespace zhc::devices::candeo
