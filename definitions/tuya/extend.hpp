// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya modern-extend helpers. `tuya_base_configure()` and `magic_packet()` send z2m's
// configureMagicPacket (the join-time genBasic read) when the definition is configured.
//
// z2m-source: tuya.ts `tuya.modernExtend.*`, lib/tuya.ts configureMagicPacket.

#include <cstdint>

#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::tuya::extend {

namespace detail {
// z2m lib/tuya.ts:1345-1348 configureMagicPacket: genBasic read of manufacturerName, zclVersion,
// appVersion, modelId, powerSource and 0xFFFE on the first endpoint. Tuya TS0601 units start to
// report only after it. z2m ignores an unsupported-attribute error and so does this: the read
// is skipped when the host has no read hook, and a failed read cannot fail configure (a
// ConfigureFn returns nothing). Only a definition whose z2m definition has tuyaBase(),
// tuyaMagicPacket() or configureMagicPacket may carry one of the two ConfigureFns below, and
// not together with kConfigStepsTuyaMagicPacket (the packet would go twice).
inline void send_magic_packet(std::uint16_t device_index, RuntimeContext& ctx) {
    if (ctx.configure_read)
        (void)ctx.configure_read(device_index, 1, 0x0000, ::zhc::tuya::kTuyaMagicPacketAttrs,
                                 static_cast<std::uint8_t>(sizeof(::zhc::tuya::kTuyaMagicPacketAttrs) / 2), 0);
}
inline void tuya_base_configure_fn(std::uint16_t device_index, RuntimeContext& ctx) { send_magic_packet(device_index, ctx); }
inline void magic_packet_fn(std::uint16_t device_index, RuntimeContext& ctx) { send_magic_packet(device_index, ctx); }
}  // namespace detail

// `tuya_base_configure()` → z2m tuyaBase(): sends the magic packet at configure.
constexpr ConfigureFn tuya_base_configure() {
    return &detail::tuya_base_configure_fn;
}

// `magic_packet()` → z2m tuyaMagicPacket(): the same packet, without the rest of tuyaBase.
constexpr ConfigureFn magic_packet() {
    return &detail::magic_packet_fn;
}

}  // namespace zhc::tuya::extend
