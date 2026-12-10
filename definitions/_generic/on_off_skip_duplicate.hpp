// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m fz.on_off_skip_duplicate_transaction (fromZigbee.ts:986, m.onOff({skipDuplicateTransaction: true})): fz.on_off, but a
// genOnOff report / read response that carries onOff and whose ZCL transaction number this endpoint sent in the last 10 s
// publishes nothing (some relays send each report several times with one TSN, z2m issue #3687). Five numbers are kept, a duplicate
// does not re-arm its 10 s, a frame without onOff does not use up its number, and meta.publishDuplicateTransaction turns the
// filter off (utils.hasAlreadyProcessedMessage). A duplicate returns true: handled, nothing to publish. A host without a
// RuntimeStore keeps every frame.
//
// Its own header: _shared.hpp has thousands of includers (a change there rebuilds every definition).
#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

bool fz_on_off_skip_duplicate(const DecodedMessage& msg,
                              const FzConverter& self,
                              const PreparedDefinition& def,
                              RuntimeContext& ctx,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzOnOffSkipDuplicate;

}  // namespace zhc::generic
