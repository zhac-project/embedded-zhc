// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Sinope vendor converters. Devices that pull from this header
// should carry a `// Tier 2: uses shared sinope converters` comment
// and a `// z2m-source:` provenance line.
//
// Two manufacturer-specific clusters are modelled:
//   - manuSpecificSinope (0xFF01) — display/eco/load/keypad/backlight
//   - hvacThermostat    (0x0201) manuSpec attributes 0x0400-0x0404
//
// All writes use mfgcode 0x119C (SINOPE_TECHNOLOGIES) and tunnel
// through the generic `tz_zcl_write_attr` encoder (fc=0x14, mfg
// bytes prepended automatically when `manufacturer_code != 0`).

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::sinope {

// W6-T6a2: z2m v26.139.0 sinope.ts, attribute ids from its manuSpecificSinope custom cluster (0xFF01, cluster code
// 0x119C, so every write carries it; frames often arrive without it and decode by id either way).
//
// kFzSinopeManu = fzLocal.sinope: gfci_status (0x0115), floor_limit_status (0x010C), second_display_mode (0x0012),
// outdoor_temperature_timeout + enable_outdoor_temperature (0x0011; 12 = off), thermostat_outdoor_temperature
// (0x0010, / 100), current_time_to_display (0x0020), floor_control_mode (0x0105), ambiant_max_heat_setpoint /
// floor_min_heat_setpoint / floor_max_heat_setpoint (0x0108..0x010A, / 100, -32768 = "off"),
// floor_temperature_sensor (0x010B), floor_temperature / room_temperature (0x0107 / 0x010D, / 100), time_format
// (0x0114), connected_load (0x0119), aux_connected_load (0x0118, 65535 = "disabled"), pump_protection (0x0128 == 1),
// timer_seconds (0x00A0), led_intensity_on / _off (0x0052 / 0x0053), minimum_brightness (0x0055), action (0x0054),
// keypad_lockout (0x0002), low_water_temp_protection (0x0076), eco_mode (0x0071, / 10). A raw value a lookup does not
// know publishes nothing for that key (z2m's getFromLookup throws).
// z2m-source: sinope.ts fzLocal.sinope.
bool fz_sinope_manu_specific(const DecodedMessage& msg,
                              const FzConverter& self,
                              const PreparedDefinition& def,
                              RuntimeContext& ctx,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzSinopeManu;       // cluster 0xFF01

// kFzSinopeThermostat = fzLocal.thermostat (hvacThermostat): local_temperature, outdoor_temperature, the four
// setpoints, min / max / abs limits (/ 100), local_temperature_calibration (/ 10), control_sequence_of_operation,
// system_mode, pi_heating_demand as sent + running_state (heat at 10 or more), and Sinope's 0x0400 thermostat_occupancy,
// 0x0401 main_cycle_output, 0x0402 backlight_auto_dim, 0x0404 aux_cycle_output (with or without the code). Every
// hvacThermostat report is taken (the hub adds no generic thermostat keys). kFzSinopeThermostatAltBacklight: the same
// with meta.sinopeAlternateBacklightAutoDim (0 on_demand, 1 off, 2 sensing; TH1123ZB-G2 / TH1124ZB-G2).
extern const FzConverter kFzSinopeThermostat;
extern const FzConverter kFzSinopeThermostatAltBacklight;
// fz.ignore_temperature_report: msTemperatureMeasurement taken, nothing published.
extern const FzConverter kFzSinopeIgnoreTemperature;
// TH1300ZB / TH1400ZB: a localTemp report re-reads floor/room temperature
// (0xFF01 0x0107 / 0x010D, mfg 0x119C), which the device cannot report.
// Pair it with a Read config step on the same list for the initial value.
extern const FzConverter kFzSinopeFloorRoomRefresh;
inline constexpr std::uint8_t kSinopeFloorRoomAttrs[] = { 0x07, 0x01, 0x0D, 0x01 };

// ── Sinopé water-valve (VA42xx) position/state ────────────────────────
//
// The Sedna/valve family reports position through `genLevelCtrl`
// currentLevel (0-255) and open/closed through `genOnOff` — NOT the
// `closuresWindowCovering` cluster the generic cover converter reads.
// z2m models these with `fz.cover_position_via_brightness` (emits both
// `position` 0-100 and `state` OPEN/CLOSE) and `fz.cover_state_via_onoff`
// (emits `state` OPEN/CLOSE).
//
// `kFzSinopeValvePosition` — genLevelCtrl currentLevel 0-255 → `position`
//   (0-100, mapNumberRange) + `state` ("OPEN" when position>0 else "CLOSE").
// `kFzSinopeValveState`    — genOnOff onOff → `state` ("OPEN"|"CLOSE").
//
// z2m-source: converters/fromZigbee.ts cover_position_via_brightness /
//             cover_state_via_onoff.
extern const FzConverter kFzSinopeValvePosition;  // cluster genLevelCtrl
extern const FzConverter kFzSinopeValveState;     // cluster genOnOff

// `kTzSinopeValvePosition` — write `position` (0-100) by scaling to
// genLevelCtrl level 0-255 and issuing moveToLevelWithOnOff (cmd 0x04).
// Mirrors z2m `tz.cover_via_brightness` numeric path.
extern const TzConverter kTzSinopeValvePosition;  // key "position"

// ── Sinopé tank-level monitor (LM4110ZB) ──────────────────────────────
//
// The LM4110ZB gauge reports a dial angle on `genAnalogInput`
// presentValue (attr 0x0055). z2m's `fzLocal.tank_level` maps that angle
// to a 0-100 % remaining via a fixed calibration. presentValue == -1 is
// the "empty / not-readable" sentinel → 0 %.
//
// z2m-source: sinope.ts fzLocal.tank_level.
extern const FzConverter kFzSinopeTankLevel;      // cluster genAnalogInput

// sinope.ts tzLocal writers (writeAttributes, code 0x119C), z2m's checks: a value z2m does not write is refused.
//
// manuSpecificSinope (0xFF01):
extern const TzConverter kTzSinopeKeypadLockout;          // "keypad_lockout" 0x0002 unlock / lock (SW2500ZB, RM3500ZB)
extern const TzConverter kTzSinopeTimeFormat;             // "time_format" 0x0114
extern const TzConverter kTzSinopeSecondDisplayMode;      // "second_display_mode" 0x0012
extern const TzConverter kTzSinopeOutdoorTemperature;     // "thermostat_outdoor_temperature" 0x0010, -99.5..99.5, × 100
extern const TzConverter kTzSinopeOutdoorTempTimeout;     // "outdoor_temperature_timeout" 0x0011, 30..64800
extern const TzConverter kTzSinopeEnableOutdoorTemperature;  // "enable_outdoor_temperature" ON 10800 / OFF 12 -> 0x0011
extern const TzConverter kTzSinopeConnectedLoad;          // "connected_load" 0x0119
extern const TzConverter kTzSinopeAuxConnectedLoad;       // "aux_connected_load" 0x0118
extern const TzConverter kTzSinopeEcoMode;                // "eco_mode" 0x0071 int8, × 10
extern const TzConverter kTzSinopeFloorControlMode;       // "floor_control_mode" 0x0105
extern const TzConverter kTzSinopeAmbiantMaxHeatSetpoint; // 0x0108, 5..36 or "off" (-32768), × 100
extern const TzConverter kTzSinopeFloorMinHeatSetpoint;   // 0x0109, 5..34 or "off"
extern const TzConverter kTzSinopeFloorMaxHeatSetpoint;   // 0x010A, 7..36 or "off"
extern const TzConverter kTzSinopeFloorTemperatureSensor; // "floor_temperature_sensor" 0x010B 10k / 12k
extern const TzConverter kTzSinopePumpProtection;         // "pump_protection" 0x0128 ON 1 / OFF 255
extern const TzConverter kTzSinopeLowWaterTempProtection; // "low_water_temp_protection" 0x0076 (RM3500ZB)
// sinope.ts SW2500ZB / DM2500ZB / DM2550ZB tz led_intensity: 0x0052 / 0x0053 UINT8, 0..100 only (z2m refuses the
// rest). Decoders stay per definition (frames arrive without the code, see dispatch.cpp vendor_alias).
extern const TzConverter kTzSinopeLedIntensityOn;         // "led_intensity_on"
extern const TzConverter kTzSinopeLedIntensityOff;        // "led_intensity_off"
//
// hvacThermostat (0x0201) manuSpec:
extern const TzConverter kTzSinopeOccupancy;              // "thermostat_occupancy"
extern const TzConverter kTzSinopeMainCycleOutput;        // "main_cycle_output"
extern const TzConverter kTzSinopeBacklightAutoDim;       // "backlight_auto_dim" on_demand 0 / sensing 1 / off 2
extern const TzConverter kTzSinopeBacklightAutoDimAlt;    // sinopeAlternateBacklightAutoDim: on_demand 0 / off 1 / sensing 2
extern const TzConverter kTzSinopeAuxCycleOutput;         // "aux_cycle_output"

}  // namespace zhc::sinope
