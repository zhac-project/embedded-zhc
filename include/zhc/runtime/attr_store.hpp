// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Attribute values a device answered or reported that a converter needs again later, kept by the host across a
// restart: z2m keeps every one in its database and reads it back with endpoint.getClusterAttributeValue (written
// by a read response, a report, or saveClusterAttributeKeyValue). Used today for the meters' multiplier / divisor
// (seMetering 0x0301 / 0x0302, haElectricalMeasurement 0x0200-0x0205, 0x0400-0x0401, 0x0600-0x0605), which the
// meter decoders scale every reading by (definitions/_generic/metering.hpp).
//
// A small header of its own (not RuntimeContext) so adding it did not rebuild every definition. The host sets
// `g_cluster_attr_store` once at start-up; null hooks = nothing kept (a frame's own values still apply to it).

#include <cstddef>
#include <cstdint>

namespace zhc {

// True and *value when the host keeps a value for the attribute of the device's endpoint and cluster.
using ClusterAttrGetFn  = bool (*)(std::uint16_t device_index, std::uint8_t endpoint, std::uint16_t cluster,
                                   std::uint16_t attr, std::uint32_t* value);
// Keep it (replacing the one kept); the host persists a change.
using ClusterAttrSaveFn = void (*)(std::uint16_t device_index, std::uint8_t endpoint, std::uint16_t cluster,
                                   std::uint16_t attr, std::uint32_t value);

// The endpoints whose simple descriptor lists `cluster` as an input cluster, into out[0..cap); how many, -1 when the
// node's descriptors are not known (the hub's interview data, as for its endpoint-0 rows).
using ClusterEndpointsFn = int (*)(std::uint16_t device_index, std::uint16_t cluster, std::uint8_t* out,
                                   std::size_t cap);

struct ClusterAttrStore {
    ClusterAttrGetFn   get       = nullptr;
    ClusterAttrSaveFn  save      = nullptr;
    ClusterEndpointsFn endpoints = nullptr;
};

inline ClusterAttrStore g_cluster_attr_store{};

// ConfigStep::flags bit for a Read step with endpoint 0: the read goes to every endpoint whose simple descriptor
// lists the cluster, like a bind / report row with endpoint 0 (z2m reads the meter's multiplier / divisor on each
// endpoint getEndpointsWithCluster finds). Its failure does not abort the configure, like the meter's optional
// bind / report rows. Without the flag endpoint 0 means 1, as before.
inline constexpr std::uint8_t kStepFlagEveryEndpoint = 0x04;

// ReportingSpec::flags bit (next to kReportFlagOptional 0x01) for a meter reading's report row: its
// `reportable_change` is z2m's change in thousandths of the reading's unit (5 W = 5000, 0.05 A = 50, 0.1 kWh = 100),
// and the row is sent as z2m's genericMeter sends it: after the configure steps that read the pairs (the walker
// waits a bounded time for their answers), once per endpoint that lists the cluster (endpoint 0) or on its own
// endpoint, with change × divisor / multiplier from that endpoint's pair (its integer part, as herdsman writes it);
// with no pair known, the change for divisor = multiplier = 1.
inline constexpr std::uint8_t kReportFlagMeterChange = 0x02;

}  // namespace zhc
