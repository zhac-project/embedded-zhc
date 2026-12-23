// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// hvacThermostat writers beyond _shared.hpp's, in a small header so their users do not rebuild every includer
// of _shared.hpp. Defined in _shared.cpp next to their siblings.

#include "zhc/runtime/definition.hpp"

namespace zhc::generic {

// z2m tz.thermostat_unoccupied_heating_setpoint (°C): attr 0x0014, rounded to half a degree like
// kTzThermostatOccupiedHeatingSetpoint, sent in 0.01 °C.
extern const TzConverter kTzThermostatUnoccupiedHeatingSetpoint;
// tz.thermostat_occupied_cooling_setpoint / _unoccupied_cooling_setpoint: 0x0011 / 0x0013, the same half degree.
extern const TzConverter kTzThermostatOccupiedCoolingSetpoint;
extern const TzConverter kTzThermostatUnoccupiedCoolingSetpoint;
// tz.thermostat_system_mode: 0x001C enum8 by constants.thermostatSystemModes (off, auto, cool, heat,
// emergency_heating, precooling, fan_only, dry, sleep). kTzThermostat knows off / auto / cool / heat only.
extern const TzConverter kTzThermostatSystemModeZ2m;
// The same, but a word that is no mode is refused; z2m writes 0 = off for it. For a device that showed its mode as a
// switch before: a rule made then says `on`, which must not switch the heating off.
extern const TzConverter kTzThermostatSystemModeKnown;
// tz.thermostat_programming_operation_mode: 0x0025 bitmap8 by constants.thermostatProgrammingOperationModes.
extern const TzConverter kTzThermostatProgrammingOperationMode;

// `system_mode` as its word (off, auto, cool, heat, emergency_heating, …), for a definition whose other decoder
// publishes the number: listed after it, so its value stays.
extern const FzConverter kFzThermostatSystemModeZ2m;

// kFzThermostatZ2m with meta.thermostat.dontMapPIHeatingDemand: pi_heating_demand / pi_cooling_demand published
// as sent (0–100) instead of mapped from 0–255.
extern const FzConverter kFzThermostatZ2mUnmapped;

// The half-degree rounding of the setpoint writers (z2m round((value * 2).toFixed(1)) / 2), then written by the
// TzConverter's ZclWriteSpec (thermostat_celsius_spec: × 100, INT16, refused outside the ZCL range). For vendor
// setpoints written the same way (Danfoss floor_min_setpoint / floor_max_setpoint).
bool tz_thermostat_half_degree(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx,
                               std::span<std::uint8_t> out_frame, std::size_t& out_size);

}  // namespace zhc::generic
