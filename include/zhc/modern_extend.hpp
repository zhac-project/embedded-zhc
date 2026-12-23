// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// ── modernExtend helper pack ────────────────────────────────────────
//
// `m::Numeric<Opts>`: a `.rodata` converter for one numeric attribute,
// z2m's `modernExtend.numeric`. The caller defines a struct with
// `static constexpr` members and passes the type in (string literals have
// no linkage, so they cannot be NTTP members):
//
//   struct temperature_opts {
//       static constexpr const char*   name    = "temperature";
//       static constexpr const char*   unit    = "\xC2\xB0""C";
//       static constexpr const char*   cluster = "msTemperatureMeasurement";
//       static constexpr std::uint16_t attr    = 0x0000;
//       static constexpr std::uint32_t divisor = 100;
//   };
//   using Temp = m::Numeric<temperature_opts>;
//   static const FzConverter* const fz_list[] = { &Temp::converter };
//
// z2m-source: zigbee-herdsman-converters/src/lib/modernExtend.ts.

#include <cstddef>
#include <cstdint>

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::m {

// Stringify an attribute id into a small fixed buffer. The core decoder
// uses decimal-string fallback keys when no `known` attr_keys table is
// plumbed through, so all factory-generated converters lookup on the
// decimal representation.
inline std::size_t write_attr_key(std::uint16_t attr, char (&buf)[8]) {
    if (attr == 0) { buf[0] = '0'; buf[1] = '\0'; return 1; }
    char tmp[8];
    int  n = 0;
    std::uint16_t v = attr;
    while (v > 0 && n < 7) { tmp[n++] = '0' + (v % 10); v /= 10; }
    int i = 0;
    while (n > 0) buf[i++] = tmp[--n];
    buf[i] = '\0';
    return static_cast<std::size_t>(i);
}

// Common attr-report selector — matches AttributeReport + ReadResponse
// on any endpoint, server→client. Used by every passive helper below.
constexpr std::uint32_t kAttrReportMask =
    type_bit(MessageType::AttributeReport) |
    type_bit(MessageType::ReadResponse);

// ── Numeric ────────────────────────────────────────────────────────
//
// Opts members:
//   const char*   name
//   const char*   unit         (informational; unused by the converter)
//   const char*   cluster
//   std::uint16_t attr
//   std::uint32_t divisor      (0 or 1 → integer pass-through)

template <typename Opts>
struct Numeric {
    static bool fn(const DecodedMessage& msg,
                    const FzConverter&,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
        char key[8];
        write_attr_key(Opts::attr, key);
        const Value* v = msg.payload.find(key);
        if (!v) return false;

        std::int64_t raw;
        if      (v->type == ValueType::Uint) raw = static_cast<std::int64_t>(v->u);
        else if (v->type == ValueType::Int)  raw = v->i;
        else return false;

        constexpr std::uint32_t d = Opts::divisor == 0 ? 1 : Opts::divisor;
        if (d == 1) {
            Value o{}; o.type = ValueType::Int; o.i = raw;
            out.put(Opts::name, o);
        } else {
            Value o{}; o.type = ValueType::Float;
            o.f = static_cast<float>(raw) / static_cast<float>(d);
            out.put(Opts::name, o);
        }
        return true;
    }

    static inline constexpr FzConverter converter{
        .family            = FrameFamily::Zcl,
        .cluster           = Opts::cluster,
        .type_mask         = kAttrReportMask,
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &Numeric::fn },
        .user_config       = nullptr,
    };
};

}  // namespace zhc::m
