// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Shelly S4PL-00416EU — auto-generated.
// Power strip 4 Gen4
// z2m-source: shelly.ts #S4PL-00416EU
//   m.deviceEndpoints({endpoints: {"1": 1, "2": 2, "3": 3, "4": 4}}),
//   m.onOff({powerOnBehavior: false, endpointNames: ["1".."4"]}),
//   m.electricityMeter({endpointNames: ["1".."4"], acFrequency, current, voltage, power, energy}),
//   shellyCustomClusters(), shellyRPCSetup(["PowerstripUI", "PowerstripPowerOnBehavior"]),
//   shellyWiFiSetup(), m.identify()
//
// Per outlet: state_N and the meter (power_N, voltage_N, ac_frequency_N, current_N, energy_N; voltage
// suffixed too). Configure: genOnOff bound + onOff {0, 65000, 1}, haElectricalMeasurement + seMetering
// bound on every outlet; the meter reporting (divisor-dependent) is not ported.
// Not ported (see the W2-T4 report): the Shelly RPC settings (LED UI, power_on_behavior_N) and the
// Wi-Fi setup cluster — both talk on endpoint 239 with Shelly's own profile id (RPC as chunked JSON),
// which the hub cannot send; identify.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::shelly {
namespace {
// fz.electrical_measurement acFrequency (0x0300), published as reported like the generic meter rows.
constexpr ::zhc::generic::ZclAttrRow kAcFrequencyRows[] = { { 0x0300, "ac_frequency" } };
constexpr ::zhc::generic::ZclAttrMap kAcFrequencyMap{ kAcFrequencyRows, 1 };
constexpr FzConverter kFzAcFrequency = ::zhc::generic::zcl_attr_fz("haElectricalMeasurement", &kAcFrequencyMap);
const FzConverter* const kFz_S4PL_00416EU[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &kFzAcFrequency,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz_S4PL_00416EU[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr ::zhc::EndpointLabel kEndpoints_S4PL_00416EU[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} };
constexpr Expose kExposes_S4PL_00416EU[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_1", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_2", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_4", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_1", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_2", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_4", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"ac_frequency_1", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"ac_frequency_2", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"ac_frequency_3", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"ac_frequency_4", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"current_1", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_2", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_4", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_4", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_S4PL_00416EU[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0B04}, {2, 0x0702}, {3, 0x0B04}, {3, 0x0702}, {4, 0x0B04}, {4, 0x0702} };
constexpr ReportingSpec kReports_S4PL_00416EU[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr FingerprintPair kFp_S4PL_00416EU[] = { {"Power Strip", "Shelly"} };
}  // namespace

extern const PreparedDefinition kDef_S4PL_00416EU{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S4PL-00416EU", .vendor="Shelly",
    .meta=nullptr, .exposes=kExposes_S4PL_00416EU, .exposes_count=sizeof(kExposes_S4PL_00416EU)/sizeof(kExposes_S4PL_00416EU[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_S4PL_00416EU, .from_zigbee_count=sizeof(kFz_S4PL_00416EU)/sizeof(kFz_S4PL_00416EU[0]),
    .to_zigbee=kTz_S4PL_00416EU, .to_zigbee_count=sizeof(kTz_S4PL_00416EU)/sizeof(kTz_S4PL_00416EU[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_S4PL_00416EU, .bindings_count=sizeof(kBindings_S4PL_00416EU)/sizeof(kBindings_S4PL_00416EU[0]),
    .reports=kReports_S4PL_00416EU, .reports_count=sizeof(kReports_S4PL_00416EU)/sizeof(kReports_S4PL_00416EU[0]),
    .endpoint_map=kEndpoints_S4PL_00416EU, .endpoint_map_count=sizeof(kEndpoints_S4PL_00416EU)/sizeof(kEndpoints_S4PL_00416EU[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
    .fingerprints=kFp_S4PL_00416EU, .fingerprints_count=sizeof(kFp_S4PL_00416EU)/sizeof(kFp_S4PL_00416EU[0]),
};

}  // namespace zhc::devices::shelly
