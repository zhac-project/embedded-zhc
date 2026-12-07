// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Makegood MG-AUZG01 — graduated from generated/.
// Double Zigbee power point (with power monitoring)
// z2m-source: makegood.ts #MG-AUZG01
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({powerOutageMemory, indicatorMode, endpoints: ["l1", "l2"], electricalMeasurements})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint, multiEndpointSkip: [power, current, voltage, energy]}
//   configure: tuya.configureMagicPacket; bind genOnOff + haElectricalMeasurement + seMetering on 1,
//              genOnOff on 2; rmsVoltage {change 5}, rmsCurrent {change 50}, activePower {change 10},
//              currentSummDelivered (defaults); saves acCurrentDivisor 1000, seMetering divisor 100.
//
// state_l1 / state_l2 per socket; power_outage_memory (genOnOff 0x8002), indicator_mode (0x8001)
// and the meter (endpoint 1) bare, as z2m exposes them (ruling W2-T1: z2m's power_outage_memory
// fz postfixes the endpoint, a name it never exposes). The hub sends the magic packet after the
// binds and reports.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::makegood {
namespace {
const FzConverter* const kFz_MG_AUZG01[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaPlugElectrical,
    &::zhc::tuya::kFzTuyaPlugMetering,
};
const TzConverter* const kTz_MG_AUZG01[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const char* kModels_MG_AUZG01[] = { "TS011F" };
constexpr const char* kManus_MG_AUZG01[] = { "_TZ3000_dd8wwzcy" };

constexpr ::zhc::EndpointLabel kEndpoints_MG_AUZG01[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_MG_AUZG01[] = {
    "power", "current", "voltage", "energy", "power_outage_memory", "indicator_mode",
};
constexpr const char* kPomOpts[] = { "on", "off", "restore" };
constexpr const char* kIndicatorOpts[] = { "off", "off/on", "on/off", "on" };
constexpr Expose kExposes_MG_AUZG01[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage",
     kPomOpts, sizeof(kPomOpts) / sizeof(kPomOpts[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode",
     kIndicatorOpts, sizeof(kIndicatorOpts) / sizeof(kIndicatorOpts[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_MG_AUZG01[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0006} };
constexpr ReportingSpec kReports_MG_AUZG01[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},      // rmsVoltage
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},     // rmsCurrent
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},     // activePower
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},    // currentSummDelivered
};
}  // namespace

extern const PreparedDefinition kDef_MG_AUZG01{
    .zigbee_models=kModels_MG_AUZG01, .zigbee_models_count=sizeof(kModels_MG_AUZG01)/sizeof(kModels_MG_AUZG01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_MG_AUZG01, .manufacturer_names_count=sizeof(kManus_MG_AUZG01)/sizeof(kManus_MG_AUZG01[0]),
    .model="MG-AUZG01", .vendor="Makegood",
    .meta=nullptr, .exposes=kExposes_MG_AUZG01, .exposes_count=sizeof(kExposes_MG_AUZG01)/sizeof(kExposes_MG_AUZG01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MG_AUZG01, .from_zigbee_count=sizeof(kFz_MG_AUZG01)/sizeof(kFz_MG_AUZG01[0]),
    .to_zigbee=kTz_MG_AUZG01, .to_zigbee_count=sizeof(kTz_MG_AUZG01)/sizeof(kTz_MG_AUZG01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MG_AUZG01, .bindings_count=sizeof(kBindings_MG_AUZG01)/sizeof(kBindings_MG_AUZG01[0]),
    .reports=kReports_MG_AUZG01, .reports_count=sizeof(kReports_MG_AUZG01)/sizeof(kReports_MG_AUZG01[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_MG_AUZG01, .endpoint_map_count=sizeof(kEndpoints_MG_AUZG01)/sizeof(kEndpoints_MG_AUZG01[0]),
    .endpoint_skip_keys=kSkip_MG_AUZG01, .endpoint_skip_keys_count=sizeof(kSkip_MG_AUZG01)/sizeof(kSkip_MG_AUZG01[0]),
};

}  // namespace zhc::devices::makegood
