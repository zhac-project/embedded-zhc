// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Immax 07752L — per-socket hand port (z2m v26.139.0 parity).
// NEO smart internal double socket (TS011F _TZ3000_jak16dll)
// z2m-source: immax.ts #07752L
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({electricalMeasurements, powerOutageMemory, indicatorMode, childLock,
//                                endpoints: ["l1", "l2"]})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint, multiEndpointSkip: [power, current, voltage, energy]}
//   configure: tuya.configureMagicPacket; bind genOnOff + haElectricalMeasurement + seMetering on 1;
//              rmsVoltage {5, 3600, 5}, rmsCurrent {5, 3600, 50}, activePower {5, 3600, 10},
//              currentSummDelivered {5, 3600, 257}; saves acCurrentDivisor 1000, seMetering divisor 100.
//
// state_l1 / state_l2 per socket. The device-wide settings power_outage_memory (genOnOff 0x8002,
// off / on / restore), indicator_mode (0x8001) and child_lock (0x8000) and the meter (endpoint 1)
// are published bare, as z2m exposes them (ruling W2-T1: z2m's power_outage_memory fz postfixes the
// endpoint, a name it never exposes). The hub sends the magic packet after the binds and reports.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::immax {
namespace {
const FzConverter* const kFz_D07752L[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaChildLock,
    &::zhc::tuya::kFzTuyaPlugElectrical,
    &::zhc::tuya::kFzTuyaPlugMetering,
};
const TzConverter* const kTz_D07752L[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const char* kModels_D07752L[] = { "TS011F" };
constexpr const char* kManus_D07752L[] = { "_TZ3000_jak16dll" };

constexpr ::zhc::EndpointLabel kEndpoints_D07752L[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_D07752L[] = {
    "power", "current", "voltage", "energy", "power_outage_memory", "indicator_mode", "child_lock",
};
constexpr const char* kPomOpts[] = { "on", "off", "restore" };
constexpr const char* kIndicatorOpts[] = { "off", "off/on", "on/off", "on" };
constexpr Expose kExposes_D07752L[] = {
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
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
};
constexpr BindingSpec kBindings_D07752L[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702} };
constexpr ReportingSpec kReports_D07752L[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},      // rmsVoltage
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},     // rmsCurrent
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},     // activePower
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},    // currentSummDelivered
};
}  // namespace

extern const PreparedDefinition kDef_D07752L{
    .zigbee_models=kModels_D07752L, .zigbee_models_count=sizeof(kModels_D07752L)/sizeof(kModels_D07752L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_D07752L, .manufacturer_names_count=sizeof(kManus_D07752L)/sizeof(kManus_D07752L[0]),
    .model="07752L", .vendor="Immax",
    .meta=nullptr, .exposes=kExposes_D07752L, .exposes_count=sizeof(kExposes_D07752L)/sizeof(kExposes_D07752L[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07752L, .from_zigbee_count=sizeof(kFz_D07752L)/sizeof(kFz_D07752L[0]),
    .to_zigbee=kTz_D07752L, .to_zigbee_count=sizeof(kTz_D07752L)/sizeof(kTz_D07752L[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D07752L, .bindings_count=sizeof(kBindings_D07752L)/sizeof(kBindings_D07752L[0]),
    .reports=kReports_D07752L, .reports_count=sizeof(kReports_D07752L)/sizeof(kReports_D07752L[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_D07752L, .endpoint_map_count=sizeof(kEndpoints_D07752L)/sizeof(kEndpoints_D07752L[0]),
    .endpoint_skip_keys=kSkip_D07752L, .endpoint_skip_keys_count=sizeof(kSkip_D07752L)/sizeof(kSkip_D07752L[0]),
};

}  // namespace zhc::devices::immax
