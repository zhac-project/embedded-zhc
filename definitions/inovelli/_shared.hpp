// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Inovelli (Red / Blue series) vendor converters. Inovelli
// stuffs ~80 configuration parameters into the manufacturer-specific
// cluster `manuSpecificInovelli` (0xFC31, mfg `INOVELLI` = 0x122f) on
// endpoint 1, with a parallel mmWave companion cluster
// `manuSpecificInovelliMMWave` only on the VZM32-SN.
//
// z2m's `inovelliExtend.device({attrs, ...})` walks a JS attribute
// table at runtime, building one writeAttributes call per parameter.
// We can't build that table dynamically inside the static-memory
// runtime, so each writeable parameter we want to surface gets its
// own `ZclWriteSpec` + `TzConverter`.
//
// SCOPE: This first cut wires the 12 most commonly-tweaked
// configuration parameters from `COMMON_ATTRIBUTES` —
// ramp/dim speeds, default levels, auto-off timer, switch invert,
// state-after-power-restored, output-mode, smart-bulb-mode, and a
// pair of LED-bar globals (ledColorWhenOn, ledColorWhenOff). Per-
// device specialised attributes (relayClick, fan gears, mmWave,
// LED-effect *commands*, scene/button-tap raw frames) are tracked in
// `docs/parity/INOVELLI_PARITY.md`.
//
// z2m-source: zigbee-herdsman-converters/src/lib/inovelli.ts
//             COMMON_ATTRIBUTES, COMMON_DIMMER_ATTRIBUTES,
//             COMMON_DIMMER_ON_OFF_ATTRIBUTES.

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::devices::inovelli {

// Scene / button-tap action decoder. Inovelli switches/dimmers/fan with
// `supportsButtonTaps: true` emit a manufacturer-specific raw frame on
// endpoint 2 (cluster 0xFC31, cmd 0x00) carrying { button, click } and
// z2m turns it into `action: "<button>_<click>"` (e.g. `up_double`,
// `config_held`). See `_shared.cpp` for the full lookup tables.
//
// z2m-source: inovelli.ts fzLocal.inovelli (the `msg.type === "raw"`
//             branch) + `buttonLookup` / `clickLookup` / e.action(
//             BUTTON_TAP_SEQUENCES).
extern const FzConverter kFzInovelliSceneAction;

// z2m: `INOVELLI = 0x122f`. Used for every manuSpec write/report.
constexpr std::uint16_t kInovelliMfgCode = 0x122f;

// Manufacturer-specific cluster IDs (from z2m's `addCustomCluster()`).
//   0xFC31 manuSpecificInovelli
//   0xFC32 manuSpecificInovelliMMWave   (VZM32-SN only)
constexpr std::uint16_t kInovelliClusterId       = 0xFC31;
constexpr std::uint16_t kInovelliMMWaveClusterId = 0xFC32;

// ── COMMON_ATTRIBUTES — writeable scalars ─────────────────────────
//
// Every key matches the camelCase property name z2m uses in
// `inovelliExtend.device({attrs:[{attributes: VZM*_ATTRIBUTES, ...}]})`,
// which is what the SPA / front-ends learned to send.

extern const TzConverter kTzInoDimmingSpeedUpRemote;     // attr 1 u8
extern const TzConverter kTzInoDimmingSpeedUpLocal;      // attr 2 u8
extern const TzConverter kTzInoRampRateOffToOnRemote;    // attr 3 u8
extern const TzConverter kTzInoRampRateOffToOnLocal;     // attr 4 u8
extern const TzConverter kTzInoDimmingSpeedDownRemote;   // attr 5 u8
extern const TzConverter kTzInoDimmingSpeedDownLocal;    // attr 6 u8
extern const TzConverter kTzInoRampRateOnToOffRemote;    // attr 7 u8
extern const TzConverter kTzInoRampRateOnToOffLocal;     // attr 8 u8
extern const TzConverter kTzInoInvertSwitch;             // attr 11 bool
extern const TzConverter kTzInoAutoTimerOff;             // attr 12 u16
extern const TzConverter kTzInoDefaultLevelLocal;        // attr 13 u8
extern const TzConverter kTzInoDefaultLevelRemote;       // attr 14 u8
extern const TzConverter kTzInoStateAfterPowerRestored;  // attr 15 u8

// COMMON_DIMMER_ATTRIBUTES — writeable scalars (dimmer-only)
extern const TzConverter kTzInoMinimumLevel;             // attr 9  u8
extern const TzConverter kTzInoMaximumLevel;             // attr 10 u8
extern const TzConverter kTzInoOutputMode;               // attr 21 bool
extern const TzConverter kTzInoSmartBulbMode;            // attr 22 bool

// W6-T7b4 (_effects.cpp): inovelli.m.ledEffects / energyReset / fan.
//   led_effect, individual_led_effect: object values (JSON text) → ledEffect (0x01) / individualLedEffect (0x03),
//   values clamped as z2m; an unknown effect, a missing or non-numeric field, a led that is no number refused.
//   energy_reset → energyReset (0x02). notificationComplete ← ledEffectComplete (0x24).
//   Fan on endpoint 1 (VZM35-SN) or 2 (VZM36): fan_state (genOnOff), fan_mode (moveToLevelWithOnOff, FAN_MODES),
//   breezeMode (UINT32 0x0081, code 0x122F) and its decode breeze_mode (JSON object).
extern const TzConverter kTzInoLedEffect;
extern const TzConverter kTzInoIndividualLedEffect;
extern const TzConverter kTzInoEnergyReset;
extern const FzConverter kFzInoLedEffectComplete;
extern const TzConverter kTzInoFanStateEp1;
extern const TzConverter kTzInoFanStateEp2;
extern const TzConverter kTzInoFanModeEp1;
extern const TzConverter kTzInoFanModeEp2;
extern const TzConverter kTzInoBreezeModeEp1;
extern const TzConverter kTzInoBreezeModeEp2;
extern const FzConverter kFzInoFanStateEp1;
extern const FzConverter kFzInoFanStateEp2;
extern const FzConverter kFzInoFanModeEp1;
extern const FzConverter kFzInoFanModeEp2;
extern const FzConverter kFzInoBreezeModeEp1;
extern const FzConverter kFzInoBreezeModeEp2;

// Their exposes (z2m exposeLedEffects / exposeIndividualLedEffects / exposeLedEffectComplete / exposeEnergyReset /
// e.fan().withState("fan_state").withModes(FAN_MODES) / exposeBreezeMode). Composites are JSON-object texts (C10).
inline constexpr const char* kInoNotificationValues[] = {"LED_1", "LED_2", "LED_3", "LED_4", "LED_5", "LED_6",
                                                         "LED_7", "ALL_LEDS", "CONFIG_BUTTON_DOUBLE_PRESS"};
inline constexpr const char* kInoEnergyResetValues[] = {"reset"};
inline constexpr const char* kInoFanModeValues[] = {"off", "low", "smart", "medium", "high", "on"};
#define ZHC_INO_LED_EFFECT_EXPOSES                                                                                     \
    {"led_effect", ExposeType::String, Access::StateSet, nullptr,                                                      \
     "Object {effect (off, solid, fast_blink, slow_blink, pulse, chase, open_close, small_to_big, aurora, "            \
     "slow_falling, medium_falling, fast_falling, slow_rising, medium_rising, fast_rising, medium_blink, slow_chase, "  \
     "fast_chase, fast_siren, slow_siren, clear_effect), color 0-255 (hue circle value/255*360, 255 = white), "         \
     "level 0-100, duration 0-255 (1-60 s, 61-120 min (value-60), 121-254 h (value-120), 255 indefinitely)}",          \
     nullptr, 0, ExposeCategory::Config},                                                                              \
    {"individual_led_effect", ExposeType::String, Access::StateSet, nullptr,                                           \
     "Object {led \"1\"-\"7\", effect (off, solid, fast_blink, slow_blink, pulse, chase, falling, rising, aurora, "    \
     "clear_effect), color 0-255, level 0-100, duration 0-255}", nullptr, 0, ExposeCategory::Config},                  \
    {"notificationComplete", ExposeType::Enum, Access::State, nullptr,                                                 \
     "Indication that a specific notification has completed.", ::zhc::devices::inovelli::kInoNotificationValues,      \
     sizeof(::zhc::devices::inovelli::kInoNotificationValues) /                                                         \
         sizeof(::zhc::devices::inovelli::kInoNotificationValues[0]),                                                  \
     ExposeCategory::Diagnostic}
#define ZHC_INO_ENERGY_RESET_EXPOSE                                                                                    \
    {"energy_reset", ExposeType::Enum, Access::Set, nullptr, "Reset energy meter",                                    \
     ::zhc::devices::inovelli::kInoEnergyResetValues,                                                                  \
     sizeof(::zhc::devices::inovelli::kInoEnergyResetValues) /                                                         \
         sizeof(::zhc::devices::inovelli::kInoEnergyResetValues[0]),                                                   \
     ExposeCategory::Config}
#define ZHC_INO_FAN_EXPOSES                                                                                            \
    {"fan_state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this fan", nullptr, 0},             \
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this fan",                                     \
     ::zhc::devices::inovelli::kInoFanModeValues,                                                                      \
     sizeof(::zhc::devices::inovelli::kInoFanModeValues) / sizeof(::zhc::devices::inovelli::kInoFanModeValues[0])},   \
    {"breezeMode", ExposeType::String, Access::StateSet, nullptr,                                                      \
     "Object {speed1..speed5 (low, medium, high), time1..time5 (1-80 s)}; the steps after the first one without a "    \
     "speed are left out. Reported back as breeze_mode {speed1, duration1, ...}.", nullptr, 0, ExposeCategory::Config}

}  // namespace zhc::devices::inovelli
