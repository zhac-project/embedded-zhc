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

#include <cstdint>

namespace zhc {

// True and *value when the host keeps a value for the attribute of the device's endpoint and cluster.
using ClusterAttrGetFn  = bool (*)(std::uint16_t device_index, std::uint8_t endpoint, std::uint16_t cluster,
                                   std::uint16_t attr, std::uint32_t* value);
// Keep it (replacing the one kept); the host persists a change.
using ClusterAttrSaveFn = void (*)(std::uint16_t device_index, std::uint8_t endpoint, std::uint16_t cluster,
                                   std::uint16_t attr, std::uint32_t value);

struct ClusterAttrStore {
    ClusterAttrGetFn  get  = nullptr;
    ClusterAttrSaveFn save = nullptr;
};

inline ClusterAttrStore g_cluster_attr_store{};

// ConfigStep::flags bit for a Read step with endpoint 0: the read goes to every endpoint whose simple descriptor
// lists the cluster, like a bind / report row with endpoint 0 (z2m reads the meter's multiplier / divisor on each
// endpoint getEndpointsWithCluster finds). Its failure does not abort the configure, like the meter's optional
// bind / report rows. Without the flag endpoint 0 means 1, as before.
inline constexpr std::uint8_t kStepFlagEveryEndpoint = 0x04;

}  // namespace zhc
