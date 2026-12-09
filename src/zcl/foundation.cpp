// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "zhc/zcl/foundation.hpp"

#include <cstdio>
#include <cstring>

namespace zhc {

int zcl_type_fixed_size(std::uint8_t type) {
    switch (type) {
        // 1-byte
        case 0x08: case 0x10: case 0x18: case 0x20:
        case 0x28: case 0x30:
            return 1;
        // 2-byte
        case 0x09: case 0x19: case 0x21: case 0x29:
        case 0x31: case 0x38:
            return 2;
        // 3-byte
        case 0x0A: case 0x1A: case 0x22: case 0x2A:
            return 3;
        // 4-byte
        case 0x0B: case 0x1B: case 0x23: case 0x2B:
        case 0x39:
            return 4;
        // 5..8-byte
        case 0x0C: case 0x1C: case 0x24: case 0x2C: return 5;
        case 0x0D: case 0x1D: case 0x25: case 0x2D: return 6;
        case 0x0E: case 0x1E: case 0x26: case 0x2E: return 7;
        case 0x0F: case 0x1F: case 0x27: case 0x2F:
        case 0x3A:
        case 0xF0:  // IEEE address (iasCieAddr …)
            return 8;
        // Time of day, date, UTCTime (genTime time), BACnet OID: 4 bytes; cluster / attribute id: 2;
        // 128-bit security key: 16 — kept as their raw integer (the key's first 8 bytes).
        case 0xE0: case 0xE1: case 0xE2: case 0xEA:
            return 4;
        case 0xE8: case 0xE9:
            return 2;
        case 0xF1:
            return 16;
        case 0x00:  // no data
            return 0;
        default:
            return -1;
    }
}

namespace {

// Format the decimal representation of `id` into `scratch[offset..]`.
// Returns pointer into scratch where the NUL-terminated string begins,
// or nullptr when the buffer would overflow. Advances `offset`.
const char* format_decimal_key(std::uint16_t id,
                                char* scratch,
                                std::size_t scratch_cap,
                                std::size_t& offset) {
    // 5 digits + NUL = max 6 bytes per key.
    if (offset + 6 > scratch_cap) return nullptr;
    char* dst = scratch + offset;
    int written = std::snprintf(dst, 6, "%u", static_cast<unsigned>(id));
    if (written < 0 || static_cast<std::size_t>(written) >= 6) return nullptr;
    offset += static_cast<std::size_t>(written) + 1;  // include NUL
    return dst;
}

const char* lookup_key(std::uint16_t attr_id,
                        std::span<const AttrKeyEntry> known) {
    for (const auto& e : known) {
        if (e.attr_id == attr_id) return e.key;
    }
    return nullptr;
}

// CODEX: IEEE 754 binary16 (half) → binary32 (float). Handles ±0, subnormals,
// inf/nan and normals. ZCL type 0x38 (half) previously fell through to the Uint
// default, exposing the raw bit pattern as an integer.
static float half_to_float(std::uint16_t h) {
    const std::uint32_t sign = static_cast<std::uint32_t>(h & 0x8000u) << 16;
    const std::uint32_t hexp = (h >> 10) & 0x1Fu;
    const std::uint32_t hman = h & 0x3FFu;
    std::uint32_t bits;
    if (hexp == 0x1Fu) {                       // inf / nan
        bits = sign | 0x7F800000u | (hman << 13);
    } else if (hexp == 0) {
        if (hman == 0) {
            bits = sign;                       // ±0
        } else {                               // subnormal → normalise
            int e = -1;
            std::uint32_t m = hman;
            do { ++e; m <<= 1; } while ((m & 0x400u) == 0);
            m &= 0x3FFu;
            const std::int32_t fexp = 127 - 15 - e;
            bits = sign | (static_cast<std::uint32_t>(fexp) << 23) | (m << 13);
        }
    } else {                                   // normal
        bits = sign | ((hexp + (127u - 15u)) << 23) | (hman << 13);
    }
    float f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

// Helper: decode a ZCL value into `Value`. Returns bytes consumed or -1.
// Collections nest at most this deep: z2m's deepest attribute is an array of structures (Aqara FP400 zone
// list, 2 levels); 4 leaves room. Radio frames are untrusted, and each level is a recursive call.
constexpr int kMaxCollectionDepth = 4;

int decode_value(std::span<const std::uint8_t> data,
                 std::uint8_t type,
                 Value& out,
                 int depth = 0) {
    const int fixed = zcl_type_fixed_size(type);
    if (fixed > 0) {
        if (data.size() < static_cast<std::size_t>(fixed)) return -1;
        out.type = ValueType::Uint;  // default; refine for signed/float
        std::uint64_t u = 0;
        for (int i = 0; i < fixed && i < 8; ++i) {   // a 16-byte key keeps its first 8 bytes
            u |= static_cast<std::uint64_t>(data[i]) <<
                 (8 * static_cast<unsigned>(i));
        }
        switch (type) {
            case 0x10:  // bool
                out.type = ValueType::Bool;
                out.b = u != 0;
                break;
            case 0x28: case 0x29: case 0x2A: case 0x2B:
            case 0x2C: case 0x2D: case 0x2E: case 0x2F: {
                // signed integer — sign-extend
                std::int64_t signed_val = static_cast<std::int64_t>(u);
                const int bits = fixed * 8;
                if (bits < 64) {
                    const std::int64_t sign_bit = std::int64_t{1} << (bits - 1);
                    if (signed_val & sign_bit) {
                        signed_val |= -(std::int64_t{1} << bits);
                    }
                }
                out.type = ValueType::Int;
                out.i = signed_val;
                break;
            }
            case 0x38: {  // half-precision float (binary16)
                out.type = ValueType::Float;
                out.f = half_to_float(static_cast<std::uint16_t>(u));
                break;
            }
            case 0x39: {
                float f = 0.0f;
                std::memcpy(&f, &u, sizeof(f));
                out.type = ValueType::Float;
                out.f = f;
                break;
            }
            case 0x3A: {  // double-precision float — narrow to float
                double d = 0.0;
                std::memcpy(&d, &u, sizeof(d));
                out.type = ValueType::Float;
                out.f = static_cast<float>(d);
                break;
            }
            default:
                out.u = u;
                break;
        }
        return fixed;
    }
    if (fixed == 0) {
        out.type = ValueType::None;
        return 0;
    }
    // Variable-length: octet-string 0x41 / char-string 0x42 — 1-byte len.
    // Both map to `BytesRef` because `Value::str` can't carry a length; the
    // Xiaomi MI-struct is transported inside a "char string" (0x42) and
    // contains NUL bytes mid-stream. Callers treating the span as text
    // should construct `std::string_view{ (const char*)bytes.data(),
    // bytes.size() }` at the boundary.
    if (type == 0x41 || type == 0x42) {
        if (data.empty()) return -1;
        const std::uint8_t len = data[0];
        // 0xFF = the spec's non-value: herdsman reads it as an empty string and goes on with the next attribute.
        if (len == 0xFF) { out.type = ValueType::BytesRef; out.bytes = data.subspan(1, 0); return 1; }
        if (data.size() < static_cast<std::size_t>(len) + 1) return -1;
        out.type  = ValueType::BytesRef;
        out.bytes = data.subspan(1, len);
        return 1 + len;
    }
    // Long octet / char string: 2-byte length. Both stored as BytesRef:
    // the raw radio buffer is length-prefixed with no trailing NUL, so a
    // StringRef pointer would tempt callers into running strlen/strcmp
    // off the end of the string into adjacent frame bytes. ValueType::
    // StringRef is reserved for converter-constructed literal C strings.
    if (type == 0x43 || type == 0x44) {
        if (data.size() < 2) return -1;
        const std::uint16_t len =
            static_cast<std::uint16_t>(data[0]) |
            (static_cast<std::uint16_t>(data[1]) << 8);
        if (len == 0xFFFF) { out.type = ValueType::BytesRef; out.bytes = data.subspan(2, 0); return 2; }   // non-value
        if (data.size() < static_cast<std::size_t>(len) + 2) return -1;
        out.type  = ValueType::BytesRef;
        out.bytes = data.subspan(2, len);
        return 2 + len;
    }
    // Array / set / bag (element type, count u16, elements) and structure (count u16, then a type byte and a
    // value per field): BytesRef over the whole encoding, header included, for the converter to walk (SONOFF
    // TRV-ZBT 0x601E / 0x6030, Aqara FP400 zone list and absence-timeout bounds). The length comes from
    // walking the elements; a nested collection counts as one element. Refused: more than
    // kMaxCollectionDepth levels, a non-empty array of elements that take no bytes (type 0x00), and a count the bytes left
    // cannot hold (every element or field takes at least one byte), so a hostile frame neither recurses deep
    // nor loops long.
    if (type == 0x48 || type == 0x50 || type == 0x51 || type == 0x4C) {
        const bool st = type == 0x4C;
        const std::size_t head = st ? 2 : 3;
        if (depth >= kMaxCollectionDepth || data.size() < head) return -1;
        const std::uint16_t n = static_cast<std::uint16_t>(data[head - 2] | (data[head - 1] << 8));
        // No-data elements (type 0x00) take no bytes; only an empty collection of them is accepted.
        if (!st && data[0] == 0x00 && n != 0 && n != 0xFFFF) return -1;
        if (n != 0xFFFF && n > data.size() - head) return -1;
        std::size_t pos = head;
        for (std::uint16_t i = 0; i < n && n != 0xFFFF; ++i) {
            if (st && pos >= data.size()) return -1;
            const std::uint8_t et = st ? data[pos++] : data[0];
            Value ev{};
            const int used = decode_value(data.subspan(pos), et, ev, depth + 1);
            if (used < 0) return -1;
            pos += static_cast<std::size_t>(used);
        }
        out.type  = ValueType::BytesRef;
        out.bytes = data.subspan(0, pos);
        return static_cast<int>(pos);
    }
    return -1;
}

}  // namespace

int parse_zcl_value(std::span<const std::uint8_t> data,
                    std::uint8_t type,
                    Value& out) {
    return decode_value(data, type, out);
}

bool parse_report_attributes(std::span<const std::uint8_t> payload,
                              std::span<const AttrKeyEntry> known,
                              char* key_scratch,
                              std::size_t scratch_cap,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::size_t pos = 0;
    std::size_t scratch_offset = 0;
    while (pos + 3 <= payload.size()) {
        const std::uint16_t attr_id =
            static_cast<std::uint16_t>(payload[pos]) |
            (static_cast<std::uint16_t>(payload[pos + 1]) << 8);
        const std::uint8_t type = payload[pos + 2];
        const auto value_span   = payload.subspan(pos + 3);

        Value v{};
        const int consumed = decode_value(value_span, type, v);
        if (consumed < 0) {
            // Undecodable datatype (array 0x48 / struct 0x4C) or a truncated
            // value — its length is unknown, so we cannot skip it and keep
            // walking. Stop, but KEEP everything decoded so far: returning
            // false discarded the whole report and lost valid prefix attrs on
            // multi-attr reports (same spirit as the C-2 scratch fix).
            break;
        }
        // Advance before any skip so we keep walking the frame.
        pos += 3 + static_cast<std::size_t>(consumed);

        const char* key = lookup_key(attr_id, known);
        if (!key) {
            key = format_decimal_key(attr_id, key_scratch,
                                      scratch_cap, scratch_offset);
            // Scratch exhausted — drop this single unknown attr, keep
            // walking. Earlier C-2 behaviour returned `false` here and
            // the adapter discarded every already-decoded attr, which
            // silently lost state on Aqara/Lumi multi-attr reports.
            if (!key) continue;
        }
        if (!out.put(key, v)) break;  // payload full — keep the decoded prefix
    }
    return out.count > 0 || pos == payload.size();
}

bool parse_read_attr_response(std::span<const std::uint8_t> payload,
                               std::span<const AttrKeyEntry> known,
                               char* key_scratch,
                               std::size_t scratch_cap,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::size_t pos = 0;
    std::size_t scratch_offset = 0;
    while (pos + 3 <= payload.size()) {
        const std::uint16_t attr_id =
            static_cast<std::uint16_t>(payload[pos]) |
            (static_cast<std::uint16_t>(payload[pos + 1]) << 8);
        const std::uint8_t status = payload[pos + 2];
        pos += 3;
        if (status != 0x00) {
            // No datatype/value for non-success records — skip.
            continue;
        }
        if (pos >= payload.size()) break;   // truncated record — keep prefix
        const std::uint8_t type = payload[pos++];
        const auto value_span   = payload.subspan(pos);

        Value v{};
        const int consumed = decode_value(value_span, type, v);
        if (consumed < 0) break;   // undecodable/truncated — keep prefix (§2.4)
        pos += static_cast<std::size_t>(consumed);

        const char* key = lookup_key(attr_id, known);
        if (!key) {
            key = format_decimal_key(attr_id, key_scratch,
                                      scratch_cap, scratch_offset);
            // See parse_report_attributes — drop only the unknown attr,
            // not the whole frame (C-2).
            if (!key) continue;
        }
        if (!out.put(key, v)) break;   // payload full — keep prefix
    }
    return out.count > 0 || pos == payload.size();
}

bool parse_mi_struct(std::span<const std::uint8_t> struct_bytes,
                      char* key_scratch,
                      std::size_t scratch_cap,
                      FixedPayload<ZHC_MI_STRUCT_CAP>& arena) {
    // As herdsman's readMiStruct: one byte left after the last record is
    // skipped ("some Xiaomi structs have a trailing byte, skip it"); a record
    // it cannot read (cut short, a type with no known size) throws there, and
    // z2m drops the report. More records than the arena holds keep the ones
    // that fit.
    std::size_t pos = 0;
    std::size_t scratch_offset = 0;
    while (pos + 2 <= struct_bytes.size()) {
        const std::uint8_t tag  = struct_bytes[pos];
        const std::uint8_t type = struct_bytes[pos + 1];
        const auto value_span   = struct_bytes.subspan(pos + 2);

        Value v{};
        const int consumed = decode_value(value_span, type, v);
        if (consumed < 0) return false;

        if (scratch_offset + 6 > scratch_cap) return true;
        char* key = key_scratch + scratch_offset;
        const int n = std::snprintf(key, 6, "%u", static_cast<unsigned>(tag));
        if (n < 0 || static_cast<std::size_t>(n) >= 6) return false;
        scratch_offset += static_cast<std::size_t>(n) + 1;

        if (!arena.put(key, v)) return true;
        pos += 2 + static_cast<std::size_t>(consumed);
    }
    return true;   // nothing left, or the trailing byte
}

bool parse_tuya_dp_stream(std::span<const std::uint8_t> payload,
                           std::span<TuyaDpRecord> out_records,
                           std::size_t& count) {
    count = 0;
    std::size_t pos = 0;
    while (pos + 4 <= payload.size()) {
        const std::uint8_t  dp_id = payload[pos];
        const std::uint8_t  dp_t  = payload[pos + 1];
        const std::uint16_t len   =
            static_cast<std::uint16_t>(payload[pos + 2]) << 8 |
            static_cast<std::uint16_t>(payload[pos + 3]);     // big-endian
        pos += 4;
        if (pos + len > payload.size()) return false;
        if (count >= out_records.size()) {
            // Out of slots: report success with `count == capacity` so
            // the caller still sees the DPs already decoded. Previous
            // `return false` discarded every valid DP in the frame.
            return true;
        }
        out_records[count++] = TuyaDpRecord{
            dp_id, dp_t, payload.subspan(pos, len),
        };
        pos += len;
    }
    return pos == payload.size();
}

}  // namespace zhc
