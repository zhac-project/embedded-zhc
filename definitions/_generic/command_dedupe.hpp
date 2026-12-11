// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m utils.hasAlreadyProcessedMessage (lib/utils.ts:107-160) as the fz.command_* converters call it, first thing
// (fromZigbee.ts:1311-1760 command_store ... command_off_state; lib/modernExtend.ts:769 commandsOnOff, :1756
// commandsWindowCovering, :2767 commandsScenes; lib/ikea.ts:683 styrbarCommandOn): a frame whose ZCL transaction number
// the same endpoint of the same device sent in the last 10 s is a re-send and publishes nothing. The key is
// `<ieee>-<endpoint id>` (device + endpoint, not cluster or command), five numbers are kept, a duplicate does not re-arm
// its 10 s, and meta.publishDuplicateTransaction turns the filter off. DeviceRuntimeState / already_processed
// (zhc/runtime/store.hpp) are that store, per device; a host without a device store keeps every frame.
//
// Its own header: _shared.hpp has thousands of includers (a change there rebuilds every definition).
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"   // RuntimeContext (device_state, now)
#include "zhc/runtime/store.hpp"

namespace zhc::generic {

// True when this frame is a re-send. A new number is remembered by the call, so ask once per frame and converter.
inline bool command_retransmit(const DecodedMessage& msg, const PreparedDefinition& def, RuntimeContext& ctx) {
    if (def.publish_duplicate_transaction) return false;
    DeviceRuntimeState* st = ctx.device_state();
    return st && already_processed(*st, msg.src_endpoint, msg.transaction_sequence, ctx.now());
}

// `Fn` with the filter in front: a re-send returns true (handled, nothing to publish, as kFzOnOffSkipDuplicate) without
// reaching `Fn`. Use as `.fn = { .zcl_fn = tsn_deduped<fz_xxx> }`.
template <FromZigbeeFn Fn>
bool tsn_deduped(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (command_retransmit(msg, def, ctx)) return true;
    return Fn(msg, self, def, ctx, out);
}

}  // namespace zhc::generic
