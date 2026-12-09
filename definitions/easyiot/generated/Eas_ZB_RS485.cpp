// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Easyiot ZB-RS485 (Zigbee to RS485 controller).
// z2m-source: easyiot.ts #ZB-RS485
// seTunneling (0x0704) data-point protocol, the same converters as ZB-RS232 (easyiot/_shared.cpp):
// last_received_command (the device's transferData as hex), send_command (hex text, tunnel 0), rs485_config (composite
// object, C10: baud_rate / parity / stop_bits, the members given in one tunnel-1 frame). z2m binds nothing (no
// configure). Deferred: OTA.
#include "definitions/easyiot/_shared.hpp"

namespace zhc::devices::easyiot {
namespace {

const FzConverter* const kFz_ZB_RS485[] = { &kFzEasyiotTunnelReceived, &kFzEasyiotTunnelReceivedC2S };
const TzConverter* const kTz_ZB_RS485[] = { &kTzEasyiotSendCommand, &kTzEasyiotRs485Config };

constexpr Expose kExposes_ZB_RS485[] = {
    {"last_received_command", ExposeType::String, Access::State, nullptr, "Received data", nullptr, 0},
    {"send_command",          ExposeType::String, Access::Set,   nullptr, "Send data", nullptr, 0},
    {"rs485_config",          ExposeType::String, Access::Set,   nullptr,
     "RS485 serial port configuration: {baud_rate, parity (none / even / odd), stop_bits (1 / 1.5 / 2)}", nullptr, 0},
};

}  // namespace

constexpr FingerprintPair kFp_ZB_RS485[] = { {"ZB-RS485", "easyiot"} };

extern const PreparedDefinition kDef_ZB_RS485{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-RS485", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExposes_ZB_RS485, .exposes_count=sizeof(kExposes_ZB_RS485)/sizeof(kExposes_ZB_RS485[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_RS485, .from_zigbee_count=sizeof(kFz_ZB_RS485)/sizeof(kFz_ZB_RS485[0]),
    .to_zigbee=kTz_ZB_RS485, .to_zigbee_count=sizeof(kTz_ZB_RS485)/sizeof(kTz_ZB_RS485[0]),
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFp_ZB_RS485, .fingerprints_count=sizeof(kFp_ZB_RS485)/sizeof(kFp_ZB_RS485[0]),
};

}  // namespace zhc::devices::easyiot
