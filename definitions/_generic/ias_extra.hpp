// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Typed IAS zone decoders added after _shared.hpp was frozen (protected header); defined in _shared.cpp with the
// others (ZHC_IAS_TYPED_CVT).
//   kFzIasPressureAlarm — m.iasZoneAlarm({zoneType: "pressure", zoneAttributes: ["alarm_1", "battery_low"]}):
//                         zoneStatus bit 0 → `pressure`, bit 3 → `battery_low` (no tamper).
// z2m-source: lib/modernExtend.ts iasZoneAlarm

#include "zhc/runtime/definition.hpp"

namespace zhc::generic {
extern const FzConverter kFzIasPressureAlarm;
}  // namespace zhc::generic
