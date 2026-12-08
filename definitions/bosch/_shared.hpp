// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::bosch {

// ── Light-class bundle (kept for any future Bosch-branded light ─────
// device — currently no model in bosch.ts uses this). Existing ports
// that incorrectly referenced these have been re-targeted, but the
// symbols remain so Bos_*.cpp files which still link against them
// continue to build during the staged port sweep.
extern const ::zhc::FzConverter* const kFzBoschLight[];
inline constexpr std::uint8_t          kFzBoschLightCount = 3;
extern const ::zhc::TzConverter* const kTzBoschLight[];
inline constexpr std::uint8_t          kTzBoschLightCount = 3;
extern const ::zhc::Expose             kExposesBoschLight[];
inline constexpr std::uint8_t          kExposesBoschLightCount = 3;
extern const ::zhc::BindingSpec        kBindingsBoschLight[];
inline constexpr std::uint8_t          kBindingsBoschLightCount = 3;

// ── IAS-zone battery sensor (motion / contact / smoke / water) ──────
// Bundle: kFzBattery + kFzIasZone + battery/alarm/tamper exposes.
// Used by BSEN-M, BSEN-C2, BSEN-C2D, BSEN-CV, BSD-2, BSEN-W, BSIR-EZ
// at the IAS-Zone level (their per-device manuSpec extras still need
// dedicated work — see BOSCH_PARITY.md).
extern const ::zhc::FzConverter* const kFzBoschIasBattery[];
inline constexpr std::uint8_t          kFzBoschIasBatteryCount = 2;
extern const ::zhc::Expose             kExposesBoschIasBattery[];
inline constexpr std::uint8_t          kExposesBoschIasBatteryCount = 5;
extern const ::zhc::BindingSpec        kBindingsBoschIasBattery[];
inline constexpr std::uint8_t          kBindingsBoschIasBatteryCount = 2;

// ── Typed IAS-zone sensor bundles (semantic key, not bare `alarm`) ──
// Same genPowerCfg + ssIasZone bindings as kBindingsBoschIasBattery, but
// wire the zone-type-specific converter so the runtime emits z2m's
// semantic key. Contact → `contact`, Motion → `occupancy`, Water →
// `water_leak`. Use kBindingsBoschIasBattery for .bindings.
extern const ::zhc::FzConverter* const kFzBoschContact[];
inline constexpr std::uint8_t          kFzBoschContactCount = 2;
extern const ::zhc::Expose             kExposesBoschContact[];
inline constexpr std::uint8_t          kExposesBoschContactCount = 5;
extern const ::zhc::FzConverter* const kFzBoschMotion[];
inline constexpr std::uint8_t          kFzBoschMotionCount = 2;
extern const ::zhc::Expose             kExposesBoschMotion[];
inline constexpr std::uint8_t          kExposesBoschMotionCount = 5;
extern const ::zhc::FzConverter* const kFzBoschWaterLeak[];
inline constexpr std::uint8_t          kFzBoschWaterLeakCount = 2;
extern const ::zhc::Expose             kExposesBoschWaterLeak[];
inline constexpr std::uint8_t          kExposesBoschWaterLeakCount = 5;
extern const ::zhc::FzConverter* const kFzBoschSmoke[];
inline constexpr std::uint8_t          kFzBoschSmokeCount = 2;
extern const ::zhc::Expose             kExposesBoschSmoke[];
inline constexpr std::uint8_t          kExposesBoschSmokeCount = 5;

// ── boschEnergyDevice auto-off (0xFCA0, mfg 0x1209) ─────────────────
// z2m boschGeneralEnergyDeviceExtend.autoOff(): autoOffEnabled 0x0006
// (BOOLEAN) → `auto_off_enabled`, autoOffTime 0x0007 (UINT16 s) →
// `auto_off_time` in minutes (÷ 60, written × 60, 0..720 min).
extern const ::zhc::FzConverter kFzBoschAutoOff;
extern const ::zhc::TzConverter kTzBoschAutoOffEnabled;
extern const ::zhc::TzConverter kTzBoschAutoOffTime;
inline constexpr ::zhc::Expose  kExposeBoschAutoOffEnabled{
    "auto_off_enabled", ::zhc::ExposeType::Binary, ::zhc::Access::StateSet, nullptr,
    "Enable/disable the automatic turn-off feature", nullptr, 0, ::zhc::ExposeCategory::Config };
// 0..720 min step 0.5 upstream: the int32 step stays unset.
inline constexpr ::zhc::Expose  kExposeBoschAutoOffTime{
    "auto_off_time", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "min",
    "Turn off the output after the specified amount of time. Only in action when the automatic turn-off is enabled.",
    nullptr, 0, ::zhc::ExposeCategory::Config, 0, 720 };

// ── Smart-plug bundle (BSP-FZ2 / BSP-FD): on/off + electrical meter ─
// + auto-off.
extern const ::zhc::FzConverter* const kFzBoschPlug[];
inline constexpr std::uint8_t          kFzBoschPlugCount = 5;
extern const ::zhc::TzConverter* const kTzBoschPlug[];
inline constexpr std::uint8_t          kTzBoschPlugCount = 4;
extern const ::zhc::Expose             kExposesBoschPlug[];
inline constexpr std::uint8_t          kExposesBoschPlugCount = 6;
extern const ::zhc::BindingSpec        kBindingsBoschPlug[];
inline constexpr std::uint8_t          kBindingsBoschPlugCount = 4;

// ── Bosch thermostats BTH-RA / BTH-RM / BTH-RM230Z (lib/bosch.ts boschThermostatExtend, W6-T6a) ──
// Custom attributes (code 0x1209) decoded only with the code. kFzBoschThermostat: operating_mode, window_detection,
// boost_heating, remote_temperature, cable_sensor_temperature, valve_type, cable_sensor_mode, heater_type,
// valve_adapt_status, automatic_valve_adapt. kFzBoschErrorState: error_state ("ok" / "E01 - E03"). kFzBoschHeatingDemand
// (BTH-RA): pi_heating_demand + running_state. kFzBoschHumidityAlarmLed (BTH-RM230Z: 0x07 on). kFzBoschUiAttrs:
// display_switch_on_duration, display_orientation, displayed_temperature, activity_led. kFzBoschUi: child_lock
// (keypadLockout), display_brightness (raw × 10).
extern const ::zhc::FzConverter kFzBoschThermostat;
extern const ::zhc::FzConverter kFzBoschErrorState;
extern const ::zhc::FzConverter kFzBoschHeatingDemand;
extern const ::zhc::FzConverter kFzBoschHumidityAlarmLed;
extern const ::zhc::FzConverter kFzBoschUiAttrs;
extern const ::zhc::FzConverter kFzBoschUi;
extern const ::zhc::TzConverter kTzBoschOperatingMode;
extern const ::zhc::TzConverter kTzBoschWindowDetection;
extern const ::zhc::TzConverter kTzBoschBoostHeating;          // ON refused unless kept system_mode heat / heater radiator
extern const ::zhc::TzConverter kTzBoschRemoteTemperature;
extern const ::zhc::TzConverter kTzBoschValveType;
extern const ::zhc::TzConverter kTzBoschCableSensorMode;
extern const ::zhc::TzConverter kTzBoschHeaterType;
extern const ::zhc::TzConverter kTzBoschHeatingDemand;         // pi_heating_demand (BTH-RA)
extern const ::zhc::TzConverter kTzBoschHumidityAlarmLed;
extern const ::zhc::TzConverter kTzBoschChildLock;
extern const ::zhc::TzConverter kTzBoschDisplaySwitchOnDuration;
extern const ::zhc::TzConverter kTzBoschDisplayOrientation;
extern const ::zhc::TzConverter kTzBoschDisplayedTemperature;
extern const ::zhc::TzConverter kTzBoschActivityLed;
extern const ::zhc::TzConverter kTzBoschDisplayBrightness;     // value × 0.1 (ENUM8)
extern const ::zhc::TzConverter kTzBoschValveAdaptProcess;     // calibrateValve 0x41 when ready_to_calibrate / error

// Twinguard sensitivity write — twinguardSmokeDetector (0xE000) attr
// 0x4003 UINT16 with mfgcode 0x1209.
extern const ::zhc::TzConverter kTzBoschTwinguardSensitivity;

}  // namespace zhc::devices::bosch
