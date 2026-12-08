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

}  // namespace zhc::generic
