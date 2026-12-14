// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// A device's ZCL string (CHAR_STR bytes off the air) as text for a JSON string.
// The text ends at the first NUL (a C string, as the arena copy would end there anyway). A
// control byte (below 0x20, 0x7F) or a byte sequence that is no UTF-8 (a lone continuation or
// lead byte, a cut sequence, an overlong form, a surrogate, above U+10FFFF) makes the whole
// text unusable: false, and the report publishes no text (as text_codecs does for a bad read).

#include <cstddef>
#include <cstdint>
#include <span>

namespace zhc {

inline bool device_text(std::span<const std::uint8_t> b, std::size_t& len) {
    std::size_t i = 0;
    while (i < b.size() && b[i] != 0) {
        const std::uint8_t c = b[i];
        if (c < 0x20 || c == 0x7F) return false;
        if (c < 0x80) { ++i; continue; }
        const std::size_t extra = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC2 ? 1 : 0;   // 0x80 .. 0xC1: a continuation byte or an overlong lead
        if (extra == 0 || c > 0xF4 || i + extra >= b.size()) return false;
        std::uint32_t cp = c & (0x3Fu >> extra);
        for (std::size_t k = 1; k <= extra; ++k) {
            if ((b[i + k] & 0xC0) != 0x80) return false;
            cp = (cp << 6) | (b[i + k] & 0x3Fu);
        }
        if ((extra == 2 && cp < 0x800) || (extra == 3 && cp < 0x10000) || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return false;
        i += extra + 1;
    }
    len = i;
    return true;
}

}  // namespace zhc
