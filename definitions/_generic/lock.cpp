// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: door lock class bundle (lock.hpp).
// z2m-source: lib/modernExtend.ts lock / devices/yale.ts lockExtend
#include "definitions/_generic/lock.hpp"

namespace zhc::generic {

extern const FzConverter* const kFzLockExtend[4] = {&kFzLock, &kFzBattery, &kFzLockOperationEvent,
                                                    &kFzLockProgrammingEvent};
extern const FzConverter* const kFzLockExtendNoDivide[4] = {&kFzLock, &kFzBatteryNoDivide, &kFzLockOperationEvent,
                                                            &kFzLockProgrammingEvent};
extern const TzConverter* const kTzLockExtend[4] = {&kTzLock, &kTzLockPinCode, &kTzLockAutoRelockTime,
                                                    &kTzLockSoundVolume};

}  // namespace zhc::generic
