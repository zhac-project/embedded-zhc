// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Easyiot vendor-specific shared converters.
//
// Currently a single converter: kFzEasyiotAction — the embedded-zhc
// equivalent of z2m's `easyiot_action` fz (easyiot.ts), used by the
// ZB-WB01/02/03/08 multi-button scene remotes.
#pragma once

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::easyiot {

// genOnOff cluster-command → "<button>_<single|double|long>" action.
//
// Mirrors z2m `easyiot_action`: the WB0x remotes emit genOnOff
// On/Off/Toggle *commands* (device is the client), and z2m remaps them
//   commandToggle (0x02) -> "single"
//   commandOn     (0x01) -> "double"
//   commandOff    (0x00) -> "long"
// then prefixes the originating button derived from `msg.src_endpoint`
// (ep1 -> "1_", ep2 -> "2_", ...). The generic kFzCommandOn/Off/Toggle
// converters emit the *standard* literals ("on"/"off"/"toggle") with no
// button prefix, so they produce neither the right verb nor the button
// identity for these devices.
extern const ::zhc::FzConverter kFzEasyiotAction;

// seTunneling (0x0704) data-point protocol (z2m easyiot_ir_recv_command / easyiot_ir_send_command /
// easyiot_rs485_set_config), shared by ZB-RS232 / ZB-RS485 / ZB-WC02 / ZB-24GMS02:
//   last_received_command <- transferData from the device (either direction), the data as lower-case hex;
//   send_command (hex text) -> transferData tunnel 0;
//   rs485_config / rs232_config (composite object: baud_rate / parity / stop_bits, any of them, at least one)
//     -> one transferData tunnel 1 carrying each given setting's data point.
extern const ::zhc::FzConverter kFzEasyiotTunnelReceived;
extern const ::zhc::FzConverter kFzEasyiotTunnelReceivedC2S;
extern const ::zhc::TzConverter kTzEasyiotSendCommand;
extern const ::zhc::TzConverter kTzEasyiotRs485Config;
extern const ::zhc::TzConverter kTzEasyiotRs232Config;
extern const char* const kEasyiotBauds[11];
extern const char* const kEasyiotParity[3];
extern const char* const kEasyiotStopBits[3];
// transferData frame [fc 0x11, tsn, 0x02, tunnel lo, tunnel hi, data...]; false when it does not fit.
bool easyiot_tunnel_frame(std::uint16_t tunnel, const std::uint8_t* data, std::size_t len, std::span<std::uint8_t> out,
                          std::size_t& n);

}  // namespace zhc::devices::easyiot
