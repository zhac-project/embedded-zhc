// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Develco ZHOT201 (also zigbeeModel "ZHOT101 - ZigBee Occupancy, Temperature & Light
// Sensor"), motion, temperature and illuminance sensor, new in z2m v26.139.0.
// m.occupancy with pirConfig otu_delay / uto_delay / uto_threshold -> occupancy_timeout
// (0x0010), pir_uto_delay (0x0011), pir_uto_threshold (0x0012) on msOccupancySensing;
// m.temperature, m.illuminance; ssIasZone tamper + battery_low. z2m's raw ssIasZone converter
// reads the short (6-byte) zoneStatusChangeNotification this device sends: kFzIasZoneStatusChange
// needs only the status word, so it decodes that frame too (it also publishes the unexposed
// alarm_1 / alarm_2).
// Binds and reporting use endpoint 0: z2m's m.occupancy / m.temperature / m.illuminance configure
// getEndpointsWithCluster(device, cluster, "input"), and Develco sensors spread their clusters over
// vendor endpoints (35 / 38 / 39 on the MOSZB family) z2m does not name for this model. A row with
// endpoint 0 goes to every endpoint whose simple descriptor lists the cluster as an input cluster
// (resolved in the hub, zhac-components 97341b7). Configure reads not ported (round-wide).
// z2m-source: develco.ts #ZHOT201.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::develco {
namespace {
constexpr ::zhc::generic::ZclAttrRow kPirRows[] = {
    { 0x0010, "occupancy_timeout" },
    { 0x0011, "pir_uto_delay" },
    { 0x0012, "pir_uto_threshold" },
};
constexpr ::zhc::generic::ZclAttrMap kPirMap{ kPirRows, sizeof(kPirRows) / sizeof(kPirRows[0]) };
constexpr FzConverter kFzPir = ::zhc::generic::zcl_attr_fz("msOccupancySensing", &kPirMap);
constexpr ::zhc::generic::ZclWriteSpec kOtuDelaySpec{"occupancy_timeout", 0x0010, 0x21, 0, nullptr, 0, 0, 1, INT32_MIN, 65534};
constexpr ::zhc::generic::ZclWriteSpec kUtoDelaySpec{"pir_uto_delay", 0x0011, 0x21, 0, nullptr, 0, 0, 1, INT32_MIN, 65534};
constexpr ::zhc::generic::ZclWriteSpec kUtoThresholdSpec{"pir_uto_threshold", 0x0012, 0x20, 0, nullptr, 0, 0, 1, 1, 254};
constexpr TzConverter kTzOtuDelay = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kOtuDelaySpec);
constexpr TzConverter kTzUtoDelay = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kUtoDelaySpec);
constexpr TzConverter kTzUtoThreshold = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kUtoThresholdSpec);

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOccupancy,
    &kFzPir,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzIasZoneStatusChange,
};
const TzConverter* const kTz[] = { &kTzOtuDelay, &kTzUtoDelay, &kTzUtoThreshold };
constexpr Expose kExp[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"occupancy_timeout", ExposeType::Numeric, Access::StateSet, "s",
     "Time in seconds before occupancy is cleared after the last detected movement.", nullptr, 0,
     ExposeCategory::Config, 0, 65534, 0},
    {"pir_uto_delay", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config, 0, 65534, 0},
    {"pir_uto_threshold", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config, 1, 254, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr const char* kModels[] = { "ZHOT201", "ZHOT101 - ZigBee Occupancy, Temperature & Light Sensor" };
constexpr BindingSpec kBinds[] = { {0, 0x0406}, {0, 0x0402}, {0, 0x0400} };
constexpr ReportingSpec kReports[] = {
    {0, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},      // m.occupancy {MIN, 1_HOUR, 0}
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},   // m.temperature {10_SECONDS, 1_HOUR, 100}
    {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},     // m.illuminance {10_SECONDS, 1_HOUR, 5}
};
}  // namespace

extern const PreparedDefinition kDef_ZHOT201{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZHOT201", .vendor="Develco",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBinds, .bindings_count=sizeof(kBinds)/sizeof(kBinds[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};

}  // namespace zhc::devices::develco
