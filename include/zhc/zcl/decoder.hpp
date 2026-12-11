// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <span>

#include "zhc/types.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc {

// Orchestrator: parse an inbound APS frame into a DecodedMessage.
//
//   * Parses the ZCL header from `frame.data`.
//   * Classifies `family` (Zcl vs TuyaDp) from cluster id + FC.
//   * Classifies `type` from foundation command id or cluster-specific bit.
//   * For AttributeReport / ReadResponse, runs the foundation record
//     walker and fills `out.payload`. Unknown attribute ids are formatted
//     into `out.unknown_key_scratch`.
//   * For other types (Read / Write / Command / Raw) the caller / dispatch
//     layer walks `out.raw_data` directly — the core parser stays out of
//     the way until domain-specific converters decide what to do.
//
// `known` is a caller-supplied attr_id → static_string_key table used to
// resolve well-known attributes. Pass `{}` when the caller only wants the
// decimal-string fallback.
//
// `accept_tuya_data_request` (default false): the caller's definition has
// `tuya_accepts_data_request`. Only then is a manuSpecificTuya (0xEF00)
// cluster-specific command 0x00 a Tuya DP frame (family TuyaDp, the same DP
// list as a report, after the 2-byte sequence) and only when it comes with the
// direction bit clear: z2m's `commandDataRequest` is herdsman's client-to-server
// command 0 (zclFrame.ts:132-137), a frame the DEVICE sends the way a gateway
// would (the M9Pro panel, the smart scene knob); with the direction bit set the
// command is not a request in herdsman either. Without the flag command 0x00
// stays a plain ZCL command, as it always was.
//
// Returns false on malformed frames (header truncated, value-length
// mismatch, scratch / payload overflow). On failure `out` is partially
// populated but not safe to consume.
bool decode_frame(const InboundApsFrame& frame,
                  std::span<const AttrKeyEntry> known,
                  DecodedMessage& out,
                  bool accept_tuya_data_request = false);

}  // namespace zhc
