// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstddef>
#include <span>

#include "zhc/runtime/definition.hpp"

namespace zhc {

// Resolve a device's Basic-cluster `modelIdentifier` and `manufacturerName`
// to a prepared definition. Pure function, no state; the caller owns the registry.
//
// Match rules, in order:
//   0. A def whose `fingerprints` hold the exact (model_id,
//      manufacturer_name) pair wins before everything below, first in
//      registry order. Needs a non-null `manufacturer_name`. A def may
//      carry only pairs (`zigbee_models` null, count 0).
//   1. zigbee_models exact-match on `model_id`. Skip on miss.
//   2. If the candidate has neither `manufacturer_name_prefix` nor
//      `manufacturer_names`, the zigbeeModel match alone wins.
//   3. If `manufacturer_names_count > 0`, `manufacturer_name` must
//      appear verbatim in the list.
//   4. Else if `manufacturer_name_prefix` is set, `manufacturer_name`
//      must begin with that prefix.
//   5. When no Tuya-style entry matched and `manufacturer_name` carries
//      one of Tuya's newer family prefixes (`_TZE2841000000_`,
//      `_TZE28C1000000_`), rules 3-4 are retried with the same suffix
//      under `_TZE284_`, `_TZE204_` and `_TZE200_` in that order. The
//      suffix is the product id; the prefix only names the radio family.
//
// Returns the first candidate that passes. When `manufacturer_name` is
// null, Tuya-discriminated entries are skipped. When nothing matches exactly, a
// model id is compared case-insensitively, then as the longest `zigbee_models`
// string contained in it (never for Tuya-style entries).
const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> registry);

// One endpoint of the device as its Simple Descriptor gives it.
struct DeviceEndpoint {
    std::uint8_t                   id;
    std::uint16_t                  profile_id;
    std::uint16_t                  device_id;
    std::span<const std::uint16_t> in_clusters;
    std::span<const std::uint16_t> out_clusters;
};

// The same, with the device's endpoints known (the host's interview):
// fingerprint rows carrying an EndpointLayout can match, and a definition
// whose layout rows for the model id all miss is out of every later pass
// (z2m: a fingerprint with `endpoints` that does not fit falls through to
// another definition). An empty `endpoints` = the overload above.
const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> registry,
    std::span<const DeviceEndpoint> endpoints);

// The same, with the device's Basic applicationVersion (0x0001) known as well: fingerprint rows whose layout names
// an `app_version` match only when it is this one (z2m isFingerprintMatch applicationVersion). -1 = unknown: such
// rows never match (z2m: undefined !== 145), the overloads above.
const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> registry,
    std::span<const DeviceEndpoint> endpoints,
    int app_version);

}  // namespace zhc
