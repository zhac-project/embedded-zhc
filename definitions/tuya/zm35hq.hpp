// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m tzLocal.ZM35HQ_attr (Tuya PIR sensors IH012-RT01, IH012-RT02, ZM-35H-Q): ssIasZone attr 0x0013 (UINT8)
// sensitivity {low 0, medium 1, high 2}, attr 0xF001 (UINT8) keep_time {30 0, 60 1, 120 2}. The decoder is the
// library's kFzIasZoneConfig (fzLocal.ZM35HQ_attr). Same writes as tuya/ZP01.cpp's local pair.
// Header-only, as tuya/scene_button.hpp: its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: tuya.ts #IH012-RT01 (tzLocal.ZM35HQ_attr).

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::tuya {

inline constexpr ::zhc::generic::ZclWriteLookup kZm35hqSensitivityLut[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
inline constexpr ::zhc::generic::ZclWriteLookup kZm35hqKeepTimeLut[] = { {"30", 0}, {"60", 1}, {"120", 2} };
inline constexpr ::zhc::generic::ZclWriteSpec kZm35hqSensitivitySpec{"sensitivity", 0x0013, 0x20, 0, kZm35hqSensitivityLut, 3};
inline constexpr ::zhc::generic::ZclWriteSpec kZm35hqKeepTimeSpec{"keep_time", 0xF001, 0x20, 0, kZm35hqKeepTimeLut, 3};
inline constexpr TzConverter kTzTuyaZm35hqSensitivity = ::zhc::generic::zcl_write_tz("ssIasZone", 0x0500, &kZm35hqSensitivitySpec);
inline constexpr TzConverter kTzTuyaZm35hqKeepTime = ::zhc::generic::zcl_write_tz("ssIasZone", 0x0500, &kZm35hqKeepTimeSpec);

}  // namespace zhc::tuya
