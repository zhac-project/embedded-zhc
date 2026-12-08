// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// State-only writes (round 2026-12-07 C10) — the ToZigbeeFn contract (definition.hpp), documented here so the
// protected header stays untouched:
//   - return false               refuse the value; nothing is sent or kept;
//   - return true, out_size > 0  send the frame (the hub keeps the value as it does for any write);
//   - return true, out_size == 0 keep the value and send nothing (z2m: convertSet returns {state} without a frame).
// For the last case the hub publishes the value as a confirmed state change (the path a device report takes), so
// rules and Lua see it; it is kept (and persisted) even for a key the device never reports, and a converter reads
// it back later through ctx.state_text. The write path's ctx has no configure hooks: a converter cannot send frames
// of its own from there.

#include <cstddef>

namespace zhc {

inline bool state_only(std::size_t& out_size) {
    out_size = 0;
    return true;
}

}  // namespace zhc
