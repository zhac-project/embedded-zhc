// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m fz.metering for a meter whose configure saves the seMetering divisor
// (saveClusterAttributeKeyValue("seMetering", {divisor: N, multiplier: 1})):
//   currentSummDelivered (0x0000)  → energy = raw / N            (kWh)
//   instantaneousDemand  (0x0400)  → power  = raw / N × 1000     (W)
// A small header of its own so its users do not rebuild every includer of
// _shared.hpp. Implementation in _shared.cpp.

#include <cstdint>

#include "zhc/runtime/definition.hpp"

namespace zhc::generic {

struct MeteringDivisor { std::uint32_t divisor; };

bool fz_metering_divisor(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                         RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

constexpr FzConverter metering_divisor_fz(const MeteringDivisor* d) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "seMetering",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_metering_divisor },
        .user_config       = d,
    };
}

}  // namespace zhc::generic
