// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lellki WP30-EU — per-socket hand port (z2m v26.139.0 parity).
// Power cord 4 sockets EU (with power monitoring)
// z2m-source: lellki.ts #WP30-EU
//   fromZigbee [fz.on_off_force_multiendpoint, fz.electrical_measurement, fz.metering,
//               tuya.fz.power_outage_memory], toZigbee [tz.on_off, tuya.tz.power_on_behavior_1]
//   extend [tuya.modernExtend.electricityMeasurementPoll()], endpoint {l1: 1, l2: 2, l3: 3}
//   configure: tuya.configureMagicPacket; per endpoint 1-3 bind genOnOff + reporting.onOff
//              {0, 3600, 0}; saves acCurrentDivisor 1000, seMetering divisor 100.
//
// state_l1 … state_l3 per socket (on_off_force_multiendpoint). No meta.multiEndpoint, so z2m
// publishes the meter and power_outage_memory (genOnOff 0x8002, off / on / restore) bare. The meter
// is polled (haElectricalMeasurement every 60 s, meter_poll), not bound: the port's seMetering /
// haElectricalMeasurement binds were not z2m's. seMetering (energy, and power from instantaneousDemand
// as fz.metering) is decoded when the plug sends it; z2m polls only haElectricalMeasurement.
// The hub sends the magic packet after the binds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::lellki {
namespace {
const FzConverter* const kFz_WP30_EU[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPlugElectrical,
    &::zhc::tuya::kFzTuyaPlugMetering,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
};
const TzConverter* const kTz_WP30_EU[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
};
constexpr const char* kModels_WP30_EU[] = { "TS011F" };
constexpr const char* kManus_WP30_EU[] = { "_TZ3000_c7nc9w3c", "_TZ3210_c7nc9w3c" };

constexpr ::zhc::EndpointLabel kEndpoints_WP30_EU[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kSkip_WP30_EU[] = { "power", "current", "voltage", "energy", "power_outage_memory" };
constexpr const char* kPomOpts[] = { "on", "off", "restore" };
constexpr Expose kExposes_WP30_EU[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage",
     kPomOpts, sizeof(kPomOpts) / sizeof(kPomOpts[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_WP30_EU[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_WP30_EU[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_WP30_EU{
    .zigbee_models=kModels_WP30_EU, .zigbee_models_count=sizeof(kModels_WP30_EU)/sizeof(kModels_WP30_EU[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_WP30_EU, .manufacturer_names_count=sizeof(kManus_WP30_EU)/sizeof(kManus_WP30_EU[0]),
    .model="WP30-EU", .vendor="Lellki",
    .meta=nullptr, .exposes=kExposes_WP30_EU, .exposes_count=sizeof(kExposes_WP30_EU)/sizeof(kExposes_WP30_EU[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WP30_EU, .from_zigbee_count=sizeof(kFz_WP30_EU)/sizeof(kFz_WP30_EU[0]),
    .to_zigbee=kTz_WP30_EU, .to_zigbee_count=sizeof(kTz_WP30_EU)/sizeof(kTz_WP30_EU[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WP30_EU, .bindings_count=sizeof(kBindings_WP30_EU)/sizeof(kBindings_WP30_EU[0]),
    .reports=kReports_WP30_EU, .reports_count=sizeof(kReports_WP30_EU)/sizeof(kReports_WP30_EU[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_WP30_EU, .endpoint_map_count=sizeof(kEndpoints_WP30_EU)/sizeof(kEndpoints_WP30_EU[0]),
    .endpoint_skip_keys=kSkip_WP30_EU, .endpoint_skip_keys_count=sizeof(kSkip_WP30_EU)/sizeof(kSkip_WP30_EU[0]),
    .meter_poll=kMeterPollElectrical,
};

}  // namespace zhc::devices::lellki
