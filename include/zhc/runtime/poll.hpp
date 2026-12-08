// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Definition polls (z2m m.poll, round 2026-12-07 C10).
//
// A ConfigStep flagged kStepFlagPoll is not run at configure: the hub runs it on its interval for a device that
// stays awake (mains or router), with the same zhac_meter scheduler as the meter polls.
//   - Read:     {ConfigStepOp::Read, endpoint (0 = the first endpoint listing the cluster, else 1), cluster_id, 0,
//                kStepFlagPoll, attr_ids_le, 2 * n_attrs, interval_s, manu_code}
//   - Callback: {ConfigStepOp::Callback, endpoint (0 = 1), 0, cb_index, kStepFlagPoll, nullptr, 0, interval_s, 0}
//               for a conditional poll. The callback gets the configure hooks except configure_sleep (a poll runs
//               on the hub's wake task and must never wait), plus wall_clock, state_text and the runtime store.
// `wait_ms` carries the interval in SECONDS: 0 = 60 s; under kPollMinS the hub runs it at kPollMinS.
// At most kPollRowsMax flagged steps per definition, Read or Callback only (the guard test in
// tests/test_dispatch_cluster_match.cpp; the hub logs and never runs a flagged Cmd / Write or a fifth row).
// The definition's from-zigbee converters must take MessageType::ReadResponse for the polled attributes.

#include <cstddef>
#include <cstdint>

#include "zhc/runtime/definition.hpp"

namespace zhc {

inline constexpr std::uint8_t  kStepFlagPoll = 0x40;
inline constexpr std::size_t   kPollRowsMax  = 4;
inline constexpr std::uint16_t kPollMinS     = 10;

// The steps run_configure skips and the hub schedules.
constexpr bool is_poll_step(const ConfigStep& s) {
    return (s.flags & kStepFlagPoll) && (s.op == ConfigStepOp::Read || s.op == ConfigStepOp::Callback);
}

}  // namespace zhc
