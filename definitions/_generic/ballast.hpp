// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// lightingBallastCfg (0x0301) class map, header-only.
// z2m-source: converters/fromZigbee.ts lighting_ballast_configuration, converters/toZigbee.ts ballast_config
// (writes minLevel / maxLevel / powerOnLevel, uint8, profile-wide).
// Not ported: ballast_status_* / lamp_alarm bits and lamp text attributes (z2m publishes them, no definition exposes
// them); the `ballast_config` object key (no definition exposes it).

#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

inline constexpr ZclAttrRow kBallastRows[] = {
    {0x0010, "ballast_minimum_level"},
    {0x0011, "ballast_maximum_level"},
    {0x0012, "ballast_power_on_level"},
    {0x0013, "ballast_power_on_fade_time"},
    {0x0014, "ballast_intrinsic_ballast_factor"},
    {0x0015, "ballast_ballast_factor_adjustment"},
    {0x0020, "ballast_lamp_quantity"},
    {0x0032, "ballast_lamp_rated_hours"},
    {0x0033, "ballast_lamp_burn_hours"},
    {0x0035, "ballast_lamp_burn_hours_trip_point"},
};
inline constexpr ZclAttrMap kBallastMap{kBallastRows, sizeof(kBallastRows) / sizeof(kBallastRows[0]), 0};
inline constexpr FzConverter kFzLightingBallast = zcl_attr_fz("lightingBallastCfg", &kBallastMap);

inline constexpr ZclWriteSpec kBallastMinimumLevelSpec{"ballast_minimum_level", 0x0010, 0x20, 0, nullptr, 0, kZclWriteRaw, 1, 1, 254};
inline constexpr ZclWriteSpec kBallastMaximumLevelSpec{"ballast_maximum_level", 0x0011, 0x20, 0, nullptr, 0, kZclWriteRaw, 1, 1, 254};
inline constexpr ZclWriteSpec kBallastPowerOnLevelSpec{"ballast_power_on_level", 0x0012, 0x20, 0, nullptr, 0, kZclWriteRaw, 1, INT32_MIN, 254};
inline constexpr TzConverter kTzBallastMinimumLevel = zcl_write_tz("lightingBallastCfg", 0x0301, &kBallastMinimumLevelSpec);
inline constexpr TzConverter kTzBallastMaximumLevel = zcl_write_tz("lightingBallastCfg", 0x0301, &kBallastMaximumLevelSpec);
inline constexpr TzConverter kTzBallastPowerOnLevel = zcl_write_tz("lightingBallastCfg", 0x0301, &kBallastPowerOnLevelSpec);

// z2m's common exposes (1–254; power-on level 1–255). Devices with other ranges (CTM) declare their own rows.
inline constexpr Expose kExposeBallastMinimumLevel{"ballast_minimum_level", ExposeType::Numeric, Access::StateSet,
                                                   nullptr, "Specifies the minimum light output of the ballast",
                                                   nullptr, 0, ExposeCategory::Config, 1, 254};
inline constexpr Expose kExposeBallastMaximumLevel{"ballast_maximum_level", ExposeType::Numeric, Access::StateSet,
                                                   nullptr, "Specifies the maximum light output of the ballast",
                                                   nullptr, 0, ExposeCategory::Config, 1, 254};
inline constexpr Expose kExposeBallastPowerOnLevel{"ballast_power_on_level", ExposeType::Numeric, Access::StateSet,
                                                   nullptr, "Specifies the initialisation light level", nullptr, 0,
                                                   ExposeCategory::Config, 1, 255};

}  // namespace zhc::generic
