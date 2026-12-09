// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Slacky-DIY thermostat schedules (W6-T7b5), defined in Sla_THERM_SLACKY_DIY.cpp:
//   kFzSlackyWeeklySchedule    hvacThermostat getWeeklyScheduleRsp (0x00) → weekly_schedule
//                              {days: [...], transitions: [{time, heating_setpoint?, cooling_setpoint?}]} (JSON text)
//                              — z2m fz.thermostat_weekly_schedule;
//   kFzSlackyScheduleText(C2S) setWeeklySchedule (0x01, from the device) / getWeeklyScheduleRsp → schedule_<day>
//                              "HH:MM/21.5°C HH:MM/…" for every day bit — z2m slacky fzLocal.thermostat_schedule;
//   kTzSlackyWeeklySchedule    weekly_schedule {dayofweek, transitions} → setWeeklySchedule — z2m
//                              tz.thermostat_weekly_schedule.
#pragma once

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::slacky_diy {

extern const FzConverter kFzSlackyWeeklySchedule;
extern const FzConverter kFzSlackyScheduleText;
extern const FzConverter kFzSlackyScheduleTextC2S;
extern const TzConverter kTzSlackyWeeklySchedule;

}  // namespace zhc::devices::slacky_diy
