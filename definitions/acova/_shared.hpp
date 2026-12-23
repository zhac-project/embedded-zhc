// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Acova shared converters.
//
// z2m-source: acova.ts (ALCANTARA2 / TAFFETAS2/PERCALE2 / IHC-Enki).
//
// All three Acova electric-radiator thermostats route inbound through
// z2m's fz.thermostat, which decodes the full hvacThermostat surface.
// The generic kFzThermostat only handles 0x0000 / 0x0012 / 0x001C and —
// critically — emits attr 0x0012 under the key "current_heating_setpoint",
// whereas the Acova exposes declare "occupied_heating_setpoint" (z2m
// e.climate().withSetpoint("occupied_heating_setpoint", ...) +
// fz.thermostat emits "occupied_heating_setpoint"). So under the generic
// decoder the occupied setpoint, the unoccupied setpoint, running_state
// and local_temperature_calibration were ALL dead keys.
//
// kFzAcovaThermostatExtras decodes the exact attrs the Acova family
// exposes, with z2m's keys:
//   0x0000 localTemp                  → local_temperature              (°C, s16 / 100)
//   0x0010 localTemperatureCalibration→ local_temperature_calibration (°C, s8 / 10)
//   0x0012 occupiedHeatingSetpoint    → occupied_heating_setpoint      (°C, s16 / 100)
//   0x0014 unoccupiedHeatingSetpoint  → unoccupied_heating_setpoint    (°C, s16 / 100)
//   0x0029 runningState               → running_state                  (string idle/heat)
//
// Temperatures are °C Floats scaled as z2m fz.thermostat does
// (put_thermostat_celsius). running_state emits z2m's string form
// (matching fz.thermostat getFromLookup); the Acova devices declare only
// {idle, heat}.
//
// 0x001C systemMode → system_mode, a word: IHC-Enki has the standard codes
// (kFzThermostatSystemModeZ2m, kTzThermostat), ALCANTARA2 and TAFFETAS2 /
// PERCALE2 have Acova's own (off 0, heat 1, auto 3, away 4).
#pragma once

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::acova {

extern const ::zhc::FzConverter kFzAcovaThermostatExtras;

// z2m acova.fz.thermostat's system_mode and tz.acova_thermostat_system_mode: Acova's words, a number as given; any
// other word is refused (z2m sends the standard code of `cool`, which is Acova's auto). z2m reads the reports of
// TAFFETAS2 / PERCALE2 with the standard codes although it writes Acova's; here a mode reads back as it was written.
extern const ::zhc::FzConverter kFzAcovaSystemMode;
extern const ::zhc::TzConverter kTzAcovaSystemMode;

}  // namespace zhc::devices::acova
