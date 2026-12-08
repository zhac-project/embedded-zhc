// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Niko-specific shared converters.
//
// Two manufacturer-specific clusters are used by Niko wall switches /
// dimmers / outlets:
//
//   manuSpecificNikoConfig  cluster id 0xFC00, manu code NIKO_NV (0x125F)
//     0x0000 enum8     switchOperationMode  (control_relay=2, decoupled=1)
//     0x0100 uint24    outletLedColor       (RGB-ish lookup)
//     0x0101 uint8     outletChildLock      (0=lock, 1=unlock)
//     0x0104 uint8     ledEnable            (bool)
//     0x0105 bitmap8   ledState             (per-endpoint bit; 0/1)
//     0x0107 bitmap32  ledSyncMode          (4-bit-per-ep field)
//
//   manuSpecificNikoState   cluster id 0xFC01, manu code NIKO_NV
//     0x0001 bitmap8   switchActionReporting (false=0x01, true=0x1F)
//     0x0002 bitmap32  switchAction          (button events; report-only)
//
// z2m-source: niko.ts `local.modernExtend.addCustomClusterManuSpecificNiko*`
// + `local.tz.outlet_*`, `local.tz.switch_*`, `local.fz.*`.
#pragma once

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::niko {

using ::zhc::FzConverter;
using ::zhc::TzConverter;

// ── Tz writes (cluster 0xFC00 — NikoConfig) ────────────────────────
// Shared by 170-33505 outlet, 552-721X1/X2 switches, 552-72201 dimmer.
extern const TzConverter kTzNikoOperationMode;     // operation_mode
extern const TzConverter kTzNikoChildLock;         // child_lock
extern const TzConverter kTzNikoLedEnable;         // led_enable
extern const TzConverter kTzNikoLedColor;          // led_color
extern const TzConverter kTzNikoLedState;          // led_state (single-channel switch)
// led_state / led_sync_mode as niko.ts switch_led_state / switch_led_sync_mode:
// on a two-channel switch a write names its channel (led_state_l1 → the l1
// endpoint, ctx.tz_endpoint) and is merged with the other channel's kept value
// (ctx.state_text) into the one ledState / ledSyncMode bitmap; without a
// channel the value is written as it is.
extern const TzConverter kTzNikoSwitchLedState;      // led_state
extern const TzConverter kTzNikoSwitchLedSyncMode;   // led_sync_mode

// ── Configure reads of the switches (niko.ts 552-721X1 / 552-721X2) ─
// Attribute-id lists (LE) for ConfigStepOp::Read with manufacturer 0x125F:
// switchOperationMode, ledEnable, ledState, outletLedColor; switchActionReporting
// (0xFC01); ledSyncMode; ledState. The answers seed the LED writes' other channel.
inline constexpr std::uint8_t kNikoReadSwitchSettings[] = {0x00, 0x00, 0x04, 0x01, 0x05, 0x01, 0x00, 0x01};
inline constexpr std::uint8_t kNikoReadActionReporting[] = {0x01, 0x00};
inline constexpr std::uint8_t kNikoReadLedSyncMode[] = {0x07, 0x01};
inline constexpr std::uint8_t kNikoReadLedState[] = {0x05, 0x01};

// ── Tz writes (cluster 0xFC01 — NikoState) ─────────────────────────
extern const TzConverter kTzNikoActionReporting;   // action_reporting

// ── Fz reads ───────────────────────────────────────────────────────
//
// kFzNikoConfig  emits `operation_mode`, `child_lock`, `led_enable`,
//                `led_color`, `led_state`, `led_sync_mode` (Off / On /
//                Inverted) from attribute reports on cluster 0xFC00
//                (niko.ts local.fz.switch_operation_mode / switch_status_led).
// kFzNikoConfig2Ep  the same for a two-channel switch (z2m meta.multiEndpoint):
//                `led_state_l1` / `_l2` (bits 0 / 1) and `led_sync_mode_l1` /
//                `_l2` (bits 0-3 / 4-7) instead of the single keys.
extern const FzConverter kFzNikoConfig;
extern const FzConverter kFzNikoConfig2Ep;

// kFzNikoSwitchAction1Btn / 2Btn  emit `action_reporting` and `action` from
//                cluster 0xFC01 (niko.ts local.fz.switch_action): single /
//                hold / release per button — 552-721X1 "" / ext, 552-721X2
//                left / left_ext / right / right_ext.
extern const FzConverter kFzNikoSwitchAction1Btn;
extern const FzConverter kFzNikoSwitchAction2Btn;

}  // namespace zhc::devices::niko
