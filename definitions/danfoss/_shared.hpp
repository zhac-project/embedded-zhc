// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Danfoss vendor-shared converters. Wraps the manuSpecific attributes
// added by `danfossExtend.addDanfoss*Cluster()` in z2m's
// `src/devices/danfoss.ts`. Manufacturer code is `0x1246`
// (`Zcl.ManufacturerCode.DANFOSS_A_S`). The bulk of Danfoss attribute
// IDs live in the standard `hvacThermostat` (0x0201) and
// `hvacUserInterfaceCfg` (0x0204) clusters but use mfg-specific
// attribute IDs in the 0x4000-0x4051 / 0x4100-0x4122 ranges.
#pragma once
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::danfoss {

// FzConverter that decodes Danfoss-specific hvacThermostat attributes
// (mfg 0x1246). The standard attrs local_temperature / setpoint /
// system_mode are still handled by the generic `kFzThermostat`; this
// converter emits the vendor-specific ones (mounted_mode_active,
// viewing_direction, heat_required, window_open_internal, etc.) PLUS
// the one standard attr the generic decoder skips: `pi_heating_demand`
// (0x0008, raw 0-100 — Danfoss sets `dontMapPIHeatingDemand`).
extern const ::zhc::FzConverter kFzDanfossThermostat;

// FzConverter for `hvacUserInterfaceCfg` (0x0204) — currently only
// `viewing_direction` (attr 0x4000, mfg 0x1246).
extern const ::zhc::FzConverter kFzDanfossUserInterfaceCfg;

// Per-attribute TzConverters (writeAttributes with mfg 0x1246).
// Each pairs a string-typed expose key with the manuSpec attribute.
//
// hvacThermostat manu-specific writes:
extern const ::zhc::TzConverter kTzDanfossWindowOpenInternal;        // 0x4000 ENUM8
extern const ::zhc::TzConverter kTzDanfossWindowOpenExternal;        // 0x4003 BOOLEAN
extern const ::zhc::TzConverter kTzDanfossMountedModeControl;        // 0x4013 BOOLEAN
extern const ::zhc::TzConverter kTzDanfossThermostatOrientation;     // 0x4014 BOOLEAN
extern const ::zhc::TzConverter kTzDanfossExternalRoomSensor;        // 0x4015 INT16
extern const ::zhc::TzConverter kTzDanfossRadiatorCovered;           // 0x4016 BOOLEAN
extern const ::zhc::TzConverter kTzDanfossAlgorithmScaleFactor;      // 0x4020 UINT8
extern const ::zhc::TzConverter kTzDanfossLoadBalancingEnable;       // 0x4032 BOOLEAN
extern const ::zhc::TzConverter kTzDanfossLoadRoomMean;              // 0x4040 INT16
extern const ::zhc::TzConverter kTzDanfossRegulationSetpointOffset;  // 0x404b INT8 x10
extern const ::zhc::TzConverter kTzDanfossAdaptationRunControl;      // 0x404c ENUM8
extern const ::zhc::TzConverter kTzDanfossAdaptationRunSettings;     // 0x404e BITMAP8
extern const ::zhc::TzConverter kTzDanfossWindowOpenFeatureEnable;   // 0x4051 BOOLEAN

// hvacUserInterfaceCfg manu-specific write:
extern const ::zhc::TzConverter kTzDanfossViewingDirection;          // 0x4000 ENUM8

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
