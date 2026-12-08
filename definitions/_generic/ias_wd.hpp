// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// IAS WD siren class (ssIasWd 0x0502). z2m-source: lib/modernExtend.ts iasWarning, converters/toZigbee.ts
// warning / squawk, lib/exposes.ts squawk.
//
// Writers (all in _shared.cpp, tz_warning): kTzWarning / kTzWarningReversed = z2m tz.warning (a stop keeps the
// emergency defaults: level medium, strobe on, 10 s); kTzIasWarning / kTzIasWarningReversed = m.iasWarning (a stop
// defaults to level low, strobe off, 0 s). Reversed = reversePayload (info = mode | strobe << 4 | level << 6).
// `warning` and `squawk` take z2m's composite as an object value (JSON text); ZHAC's shorthands (true / seconds /
// false, "mode,level,strobe,duration") stay. z2m's composites are exposed by their parent key (no composite type
// in the expose table; the UI sends the object).

#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

extern const TzConverter kTzIasWarning;
extern const TzConverter kTzIasWarningReversed;

inline constexpr Expose kExposeWarning{"warning", ExposeType::Binary, Access::Set, nullptr,
                                       "Start or stop the warning: {mode, level, strobe, strobe_level, "
                                       "strobe_duty_cycle, duration} (or true / seconds / false)",
                                       nullptr, 0};
inline constexpr Expose kExposeSquawk{"squawk", ExposeType::Binary, Access::Set, nullptr,
                                      "Squawk: {state system_is_armed|system_is_disarmed, level, strobe}", nullptr,
                                      0};
// m.iasWarning({maxDuration}) default range 0–65534 s.
inline constexpr Expose kExposeMaxDuration{"max_duration", ExposeType::Numeric, Access::StateSet, "s",
                                           "Max duration in seconds of the alarm", nullptr, 0,
                                           ExposeCategory::State, 0, 65534};

}  // namespace zhc::generic
