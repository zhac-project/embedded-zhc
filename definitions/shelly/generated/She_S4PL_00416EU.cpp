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
// suffixed too). Configure: genOnOff bound + onOff {0, 65000, 1} on every outlet; electricityMeter binds,
// reads the acPower / acCurrent / acFrequency / acVoltage and seMetering multiplier / divisor pairs and
// reports with the changes this definition forces (power 6, current 60, ac_frequency 125, voltage 625,
// energy 125000) on every endpoint that lists the cluster; the decoders scale each outlet by its own
// pairs (metering.hpp).
// power_on_behavior_N (PowerstripPowerOnBehavior, W6-H): Shelly RPC Switch.SetConfig {id: N - 1, config:
// {initial_state}} as chunked JSON on endpoint 239 with Shelly's profile id 0xC001 (kTzShellyPowerOnBehavior; write
// only, the device cannot report it). Not ported: the LED UI settings (PowerstripUI composites), the Wi-Fi setup
// cluster; identify.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/shelly/_gen4_inputs.hpp"

namespace zhc::devices::shelly {
namespace {
const FzConverter* const kFz_S4PL_00416EU[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,   // ac_frequency too (fz.electrical_measurement)
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz_S4PL_00416EU[] = {
    &::zhc::generic::kTzOnOff,
    &kTzShellyPowerOnBehavior,
};
constexpr ::zhc::EndpointLabel kEndpoints_S4PL_00416EU[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} };
constexpr const char* kPowerOnBehavior_S4PL[] = { "off", "on", "previous", "match_input" };
#define S4PL_POB(n)                                                                                                 \
    {"power_on_behavior_" #n, ExposeType::Enum, Access::StateSet, nullptr,                                          \
     "Behavior of the socket after a power outage. 'previous' restores the last known state.", kPowerOnBehavior_S4PL, \
     sizeof(kPowerOnBehavior_S4PL) / sizeof(kPowerOnBehavior_S4PL[0]), ExposeCategory::Config}
constexpr Expose kExposes_S4PL_00416EU[] = {
    S4PL_POB(1), S4PL_POB(2), S4PL_POB(3), S4PL_POB(4),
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
constexpr BindingSpec kBindings_S4PL_00416EU[] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006},
    ZHC_METER_BIND,   // optional (the last two rows)
};
constexpr ReportingSpec kReports_S4PL_00416EU[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    // "Reduce reporting to prevent crashes" (z2m issue 31183): the changes are forced.
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 6),        // activePower
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 60),       // rmsCurrent
    ZHC_METER_REPORT(0x0B04, 0x0300, 0x21, 10, 65000, 125),      // acFrequency
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 625),      // rmsVoltage
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 125000),   // currentSummDelivered
};
constexpr ConfigStep kSteps_S4PL_00416EU[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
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
    .bindings_optional_count=2,
    .reports=kReports_S4PL_00416EU, .reports_count=sizeof(kReports_S4PL_00416EU)/sizeof(kReports_S4PL_00416EU[0]),
    .config_steps=kSteps_S4PL_00416EU, .config_steps_count=sizeof(kSteps_S4PL_00416EU)/sizeof(kSteps_S4PL_00416EU[0]),
    .endpoint_map=kEndpoints_S4PL_00416EU, .endpoint_map_count=sizeof(kEndpoints_S4PL_00416EU)/sizeof(kEndpoints_S4PL_00416EU[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
    .fingerprints=kFp_S4PL_00416EU, .fingerprints_count=sizeof(kFp_S4PL_00416EU)/sizeof(kFp_S4PL_00416EU[0]),
};

}  // namespace zhc::devices::shelly
