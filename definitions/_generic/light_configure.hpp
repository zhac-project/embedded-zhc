// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m m.light() configure (light.ts configure, called with readColorTempMinMaxAttribute = true): on every
// endpoint with lightingColorCtrl read colorCapabilities (0x400A), then colorTempPhysicalMin / Max
// (0x400B / 0x400C); a failure is caught there. kStepFlagEveryEndpoint gives both: each endpoint that lists
// the cluster, and a failed read does not abort the configure. Kept out of light.hpp (788 includers).
// ponytail: the two reads are independent steps, so the min / max read still goes out on an endpoint whose
// colorCapabilities read failed (z2m skips it there) — one harmless extra read; chain them if one ever matters.
// z2m-source: light.ts configure / readColorCapabilities / readColorTempMinMax; modernExtend.ts light().

#include <cstdint>
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::generic {

inline constexpr std::uint8_t kReadColorCapabilitiesAttr[] = {0x0A, 0x40};
inline constexpr std::uint8_t kReadColorTempPhysicalAttrs[] = {0x0B, 0x40, 0x0C, 0x40};
inline constexpr ConfigStep kConfigReadLightColor[] = {
    {ConfigStepOp::Read, 0, 0x0300, 0, kStepFlagEveryEndpoint, kReadColorCapabilitiesAttr,
     sizeof(kReadColorCapabilitiesAttr), 0, 0},
    {ConfigStepOp::Read, 0, 0x0300, 0, kStepFlagEveryEndpoint, kReadColorTempPhysicalAttrs,
     sizeof(kReadColorTempPhysicalAttrs), 0, 0},
};
inline constexpr std::uint8_t kConfigReadLightColorCount = sizeof(kConfigReadLightColor) / sizeof(kConfigReadLightColor[0]);

}  // namespace zhc::generic
