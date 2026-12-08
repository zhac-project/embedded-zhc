// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Door lock class bundle (closuresDoorLock 0x0101), shared by the definitions that z2m builds from
// yale.ts lockExtend() or modernExtend m.lock() (+ m.battery()).
// z2m-source: lib/modernExtend.ts lock / devices/yale.ts lockExtend / lib/exposes.ts lock, pincode, lock_action,
// lock_action_source_name, lock_action_user, auto_relock_time, sound_volume.
//
// `state` is an enum LOCK / UNLOCK (z2m: a binary with value_on LOCK / value_off UNLOCK) — the hub's lock card
// (ha_bridge lock_worded) builds the HA lock from that enum + enum lock_state, as on every other ZHAC lock.
// z2m's `pin_code` composite is exposed by its four features (user, user_type, user_enabled, pin_code); the writer
// takes the composite as an object value (JSON text) or the flat features of one message (W6-T1 tz_take).

#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

inline constexpr const char* kLockCmdWords[] = {"LOCK", "UNLOCK"};
inline constexpr const char* kLockStateWords[] = {"not_fully_locked", "locked", "unlocked"};
inline constexpr const char* kLockUserTypes[] = {"unrestricted", "year_day_schedule", "week_day_schedule", "master",
                                                 "non_access"};
inline constexpr const char* kLockActions[] = {
    "unknown", "lock", "unlock", "lock_failure_invalid_pin_or_id", "lock_failure_invalid_schedule",
    "unlock_failure_invalid_pin_or_id", "unlock_failure_invalid_schedule", "one_touch_lock", "key_lock", "key_unlock",
    "auto_lock", "schedule_lock", "schedule_unlock", "manual_lock", "manual_unlock",
    "non_access_user_operational_event"};
inline constexpr const char* kLockSourceNames[] = {"keypad", "rfid", "manual", "rf"};
inline constexpr const char* kLockSoundVolumes[] = {"silent_mode", "low_volume", "high_volume"};
inline constexpr const char* kDoorStates[] = {"open", "closed", "error_jammed", "error_forced_open",
                                              "error_unspecified", "undefined"};

inline constexpr Expose kExposeLockCmd{"state", ExposeType::Enum, Access::StateSet, nullptr, "State of the lock",
                                       kLockCmdWords, sizeof(kLockCmdWords) / sizeof(kLockCmdWords[0])};
inline constexpr Expose kExposeLockState{"lock_state", ExposeType::Enum, Access::State, nullptr,
                                         "Actual state of the lock", kLockStateWords,
                                         sizeof(kLockStateWords) / sizeof(kLockStateWords[0])};
inline constexpr Expose kExposePinUser{"user", ExposeType::Numeric, Access::Set, nullptr,
                                       "User ID to set or clear the pincode for", nullptr, 0};
inline constexpr Expose kExposePinUserType{"user_type", ExposeType::Enum, Access::Set, nullptr, "Type of user",
                                           kLockUserTypes, sizeof(kLockUserTypes) / sizeof(kLockUserTypes[0])};
inline constexpr Expose kExposePinUserEnabled{"user_enabled", ExposeType::Binary, Access::Set, nullptr,
                                              "Whether the user is enabled/disabled", nullptr, 0};
inline constexpr Expose kExposePinCode{"pin_code", ExposeType::Numeric, Access::Set, nullptr,
                                       "Pincode to set, set pincode to null to clear", nullptr, 0};
inline constexpr Expose kExposeLockAction{"action", ExposeType::Enum, Access::State, nullptr,
                                          "Triggered action on the lock", kLockActions,
                                          sizeof(kLockActions) / sizeof(kLockActions[0])};
inline constexpr Expose kExposeLockActionSourceName{"action_source_name", ExposeType::Enum, Access::State, nullptr,
                                                    "Source of the triggered action on the lock", kLockSourceNames,
                                                    sizeof(kLockSourceNames) / sizeof(kLockSourceNames[0])};
inline constexpr Expose kExposeLockActionUser{"action_user", ExposeType::Numeric, Access::State, nullptr,
                                              "ID of user that triggered the action on the lock", nullptr, 0};
inline constexpr Expose kExposeAutoRelockTime{"auto_relock_time", ExposeType::Numeric, Access::StateSet, "s",
                                              "Seconds after unlocking before the lock locks again. 0=disabled",
                                              nullptr, 0, ExposeCategory::State, 0, 3600};
inline constexpr Expose kExposeLockSoundVolume{"sound_volume", ExposeType::Enum, Access::StateSet, nullptr,
                                               "Sound volume of the lock", kLockSoundVolumes,
                                               sizeof(kLockSoundVolumes) / sizeof(kLockSoundVolumes[0])};
inline constexpr Expose kExposeDoorState{"door_state", ExposeType::Enum, Access::State, nullptr, "State of the door",
                                         kDoorStates, sizeof(kDoorStates) / sizeof(kDoorStates[0])};
inline constexpr Expose kExposeLockBattery{"battery", ExposeType::Numeric, Access::State, "%",
                                           "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100};
inline constexpr Expose kExposeLockBatteryLow{"battery_low", ExposeType::Binary, Access::State, nullptr,
                                              "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic};

// yale.ts lockExtend(): e.lock, e.battery, e.pincode, lock action / source / user, auto_relock_time 0–3600,
// sound_volume, battery_low.
inline constexpr Expose kExposesLockExtend[] = {
    kExposeLockCmd, kExposeLockState, kExposeLockBattery, kExposePinUser, kExposePinUserType, kExposePinUserEnabled,
    kExposePinCode, kExposeLockActionSourceName, kExposeLockActionUser, kExposeAutoRelockTime, kExposeLockSoundVolume,
    kExposeLockBatteryLow, kExposeLockAction};
// m.battery() + m.lock(): the same without battery_low.
inline constexpr Expose kExposesBatteryLock[] = {
    kExposeLockBattery, kExposeLockCmd, kExposeLockState, kExposePinUser, kExposePinUserType, kExposePinUserEnabled,
    kExposePinCode, kExposeLockActionSourceName, kExposeLockActionUser, kExposeAutoRelockTime, kExposeLockSoundVolume,
    kExposeLockAction};

// fz.lock, fz.battery (or dontDividePercentage), fz.lock_operation_event, fz.lock_programming_event.
// (fz.lock_pin_code_response / lock_user_status_response publish z2m's `users` map, not exposed: not ported.)
extern const FzConverter* const kFzLockExtend[4];
extern const FzConverter* const kFzLockExtendNoDivide[4];
// tz.lock, tz.pincode_lock, tz.lock_auto_relock_time, tz.lock_sound_volume (tz.lock_userstatus: `user_status`
// is not exposed by z2m — not ported).
extern const TzConverter* const kTzLockExtend[4];

// lockExtend configure: bind closuresDoorLock + genPowerCfg, report lockState (0 / 1 h / 0),
// batteryPercentageRemaining and batteryAlarmState (1 h / MAX / 0; the alarm state optional, z2m tries it).
inline constexpr BindingSpec kBindLockExtend[] = {{1, 0x0101}, {1, 0x0001}};
inline constexpr ReportingSpec kReportLockExtend[] = {
    {1, 0x0101, 0x0000, 0x30, 0, 3600, 0, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0},
    {1, 0x0001, 0x003E, 0x1B, 3600, 65000, 0, 0, kReportFlagOptional},
};
// m.battery() + m.lock(): battery % (1 h / MAX / 10 = m.battery's default change) and lockState (MIN / 1 h / 0).
inline constexpr ReportingSpec kReportBatteryLock[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0101, 0x0000, 0x30, 0, 3600, 0, 0},
};

}  // namespace zhc::generic
