// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Danfoss Icon / Icon2 converters shared by the two definitions (z2m fzLocal / tzLocal in src/devices/danfoss.ts).
// Manufacturer code 0x1246 (Zcl.ManufacturerCode.DANFOSS_A_S).
#pragma once
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::danfoss {

// ── Icon / Icon2 (z2m fzLocal / tzLocal in danfoss.ts) ──────────────
// Custom attributes are decoded only from frames carrying the 0x1246 code (herdsman names them only then); a raw
// value the z2m lookup does not know is published as the number (`lookup[raw] ?? raw`).
// danfoss_thermostat + danfoss_icon_floor_sensor (hvacThermostat): room_status_code 0x4100, output_status 0x4110
// (+ running_state heat / idle), room_floor_sensor_mode 0x4120, floor_min / floor_max_setpoint 0x4121 / 0x4122 (°C),
// schedule_type_used 0x4130, icon2_pre_heat 0x4131, icon2_pre_heat_status 0x414F.
extern const ::zhc::FzConverter kFzDanfossIconThermostat;
// danfoss_icon_regulator (haDiagnostic): system_status_code 0x4000, heat_supply_request 0x4031, system_status_water
// 0x4200, multimaster_role 0x4201, icon_application 0x4210, icon_forced_heating_cooling 0x4220.
extern const ::zhc::FzConverter kFzDanfossIconRegulator;
// danfoss_icon_battery: batteryPercentageRemaining / 2 as battery_<room label> (battery_l1 / battery_1), the keys
// the definition lists in endpoint_skip_keys (the dispatcher keeps `battery` device-wide).
extern const ::zhc::FzConverter kFzDanfossIconBattery;    // Icon: rooms 1..15 → battery_l1..battery_l15
extern const ::zhc::FzConverter kFzDanfossIcon2Battery;   // Icon2: rooms 1..15 → battery_1..battery_15
// tzLocal.danfoss_floor_min_setpoint / _max_setpoint: half degree × 100, INT16, code 0x1246.
extern const ::zhc::TzConverter kTzDanfossFloorMinSetpoint;
extern const ::zhc::TzConverter kTzDanfossFloorMaxSetpoint;

}  // namespace zhc::devices::danfoss
