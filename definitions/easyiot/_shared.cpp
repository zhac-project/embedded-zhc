// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Easyiot converters.
//
// z2m-source: zigbee-herdsman-converters/src/devices/easyiot.ts
//             (fzLocal.easyiot_action; the seTunneling data-point converters, W6-T7b5).

#include "definitions/easyiot/_shared.hpp"
#include "definitions/_generic/_shared.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "zhc/types.hpp"

namespace zhc::devices::easyiot {

namespace {

// z2m `easyiot_action` verb remap (note: NOT the standard on/off/toggle):
//   commandOff    (0x00) -> "long"
//   commandOn     (0x01) -> "double"
//   commandToggle (0x02) -> "single"
enum class Verb : std::uint8_t { Long = 0, Double, Single, Count };

// Indexed by [src_endpoint - 1][Verb]. 8 buttons x 3 verbs. Static
// rodata; the string pointers outlive any FixedPayload that borrows them
// via Value::StringRef. z2m always prefixes the button (buttonMapping
// covers ep1..ep8 for every WB0x model — there is no un-prefixed case),
// so we mirror that and always emit "<button>_<verb>".
constexpr const char* const kEpLabels[8][static_cast<std::size_t>(Verb::Count)] = {
    {"1_long", "1_double", "1_single"},
    {"2_long", "2_double", "2_single"},
    {"3_long", "3_double", "3_single"},
    {"4_long", "4_double", "4_single"},
    {"5_long", "5_double", "5_single"},
    {"6_long", "6_double", "6_single"},
    {"7_long", "7_double", "7_single"},
    {"8_long", "8_double", "8_single"},
};

bool fz_easyiot_action(const DecodedMessage& msg,
                       const FzConverter&,
                       const PreparedDefinition&,
                       RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Verb verb;
    switch (msg.command_id) {
        case 0x00: verb = Verb::Long;   break;  // commandOff
        case 0x01: verb = Verb::Double; break;  // commandOn
        case 0x02: verb = Verb::Single; break;  // commandToggle
        default: return false;
    }

    const std::uint8_t ep = msg.src_endpoint;
    if (ep < 1 || ep > 8) return false;

    Value a{};
    a.type = ValueType::StringRef;
    a.str  = kEpLabels[ep - 1][static_cast<std::size_t>(verb)];
    out.put("action", a);
    return true;
}

}  // namespace

extern const FzConverter kFzEasyiotAction{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_easyiot_action },
    .user_config       = nullptr,
};

// ── seTunneling data-point protocol (z2m-source: easyiot.ts easyiot_ir_recv_command / easyiot_ir_send_command /
//    easyiot_rs485_set_config) ──────────────────────────────────────────────────────────────────────────────────
bool easyiot_tunnel_frame(std::uint16_t tunnel, const std::uint8_t* data, std::size_t len, std::span<std::uint8_t> out,
                          std::size_t& n) {
    if (out.size() < 5 + len) return false;
    out[0] = 0x11; out[1] = 0x00; out[2] = 0x02;   // disableDefaultResponse; TSN patched by the sender
    out[3] = static_cast<std::uint8_t>(tunnel & 0xFF); out[4] = static_cast<std::uint8_t>(tunnel >> 8);
    if (len) std::memcpy(out.data() + 5, data, len);
    n = 5 + len;
    return true;
}

const char* const kEasyiotBauds[11] = {
    "1200", "2400", "4800", "9600", "19200", "38400", "57600", "115200", "230400", "460800", "921600"};
const char* const kEasyiotParity[3] = {"none", "even", "odd"};
const char* const kEasyiotStopBits[3] = {"1", "1.5", "2"};

namespace {
int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
// z2m: Buffer.from(value, "hex") — a cut payload (odd length, bad digit) is refused here instead.
bool tz_send_command(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                     std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str) return false;
    constexpr std::size_t kMaxData = 55;   // the hub's 64-byte frame less the ZCL header and the tunnel id (as W5-T2)
    const std::size_t len = ::strnlen(v.str, 2 * kMaxData + 1);
    if (len == 0 || len % 2 || len / 2 > kMaxData) return false;
    std::uint8_t data[kMaxData];
    for (std::size_t i = 0; i < len / 2; ++i) {
        const int hi = hex_digit(v.str[2 * i]), lo = hex_digit(v.str[2 * i + 1]);
        if (hi < 0 || lo < 0) return false;
        data[i] = static_cast<std::uint8_t>(hi << 4 | lo);
    }
    return easyiot_tunnel_frame(0x0000, data, len / 2, out, n);
}
// String(payload.x) of a member: a JSON string as is, a JSON number as JS prints it (9600, 1.5); anything else
// (bool, null, object) gives a word no map knows. False when the member is absent.
bool member_text(JsonSpan obj, const char* key, char* buf, std::size_t cap, bool& present) {
    JsonSpan f{};
    present = json_member(obj, key, f);
    if (!present) return false;
    if (json_string(f, buf, cap)) return true;
    double d;
    if (!json_number(f, d) || !std::isfinite(d)) return false;
    // JS String(number) for the values the maps hold: an integer without a fraction, else the shortest form.
    if (d == std::trunc(d) && std::fabs(d) < 1e15) std::snprintf(buf, cap, "%.0f", d);
    else std::snprintf(buf, cap, "%g", d);
    return true;
}
template <std::size_t N>
int index_of(const char* s, const char* const (&labels)[N]) {
    for (std::size_t i = 0; i < N; ++i)
        if (std::strcmp(s, labels[i]) == 0) return static_cast<int>(i);
    return -1;
}
constexpr std::uint32_t kBaudValues[] = {1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600};
// One transferData (tunnel 1): baud [01 02 04 23 u32 LE], parity [05 02 01 30 v], stop bits [09 02 01 30 v], in that
// order, for the members given. A given member with a value outside its list refuses the whole object.
bool tz_serial_config(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    if (v.type != ValueType::StringRef || !v.str || !json_parse(v.str, kTextMax + 1, o) || o.kind() != '{')
        return false;
    std::uint8_t data[18];
    std::size_t len = 0;
    char b[24];
    bool present = false;
    if (member_text(o, "baud_rate", b, sizeof b, present)) {
        const int i = index_of(b, kEasyiotBauds);
        if (i < 0) return false;
        const std::uint32_t r = kBaudValues[i];
        const std::uint8_t f[] = {0x01, 0x02, 0x04, 0x23, std::uint8_t(r), std::uint8_t(r >> 8), std::uint8_t(r >> 16),
                                  std::uint8_t(r >> 24)};
        std::memcpy(data + len, f, sizeof f);
        len += sizeof f;
    } else if (present) return false;
    if (member_text(o, "parity", b, sizeof b, present)) {
        const int i = index_of(b, kEasyiotParity);
        if (i < 0) return false;
        const std::uint8_t f[] = {0x05, 0x02, 0x01, 0x30, std::uint8_t(i)};
        std::memcpy(data + len, f, sizeof f);
        len += sizeof f;
    } else if (present) return false;
    if (member_text(o, "stop_bits", b, sizeof b, present)) {
        const int i = index_of(b, kEasyiotStopBits);
        if (i < 0) return false;
        const std::uint8_t f[] = {0x09, 0x02, 0x01, 0x30, std::uint8_t(i)};
        std::memcpy(data + len, f, sizeof f);
        len += sizeof f;
    } else if (present) return false;
    return len > 0 && easyiot_tunnel_frame(0x0001, data, len, out, n);
}
// transferData from the device: tunnelId u16 + data → last_received_command (hex). Bounded: at most 64 data bytes.
bool fz_received(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if ((msg.command_id != 0x01 && msg.command_id != 0x02) || msg.raw_body.size() < 2) return false;
    const auto data = msg.raw_body.subspan(2);
    char hex[2 * 64 + 1];
    const std::size_t len = data.size() < 64 ? data.size() : 64;
    static constexpr char kDigits[] = "0123456789abcdef";
    for (std::size_t i = 0; i < len; ++i) { hex[2 * i] = kDigits[data[i] >> 4]; hex[2 * i + 1] = kDigits[data[i] & 15]; }
    const char* s = ctx.alloc_str(hex, 2 * len);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put("last_received_command", v);
}
constexpr FzConverter tunnel_fz(Direction dir) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = "seTunneling", .type_mask = type_bit(MessageType::Command),
                       .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
                       .frame_flags_mask = 0, .frame_flags_value = 0, .direction = dir, .fn = {.zcl_fn = fz_received},
                       .user_config = nullptr};
}
constexpr TzConverter tunnel_tz(const char* key, ToZigbeeFn fn) {
    return TzConverter{.key = key, .cluster = "seTunneling", .cluster_id = 0x0704, .command_id = 0x02, .fn = fn,
                       .user_config = nullptr};
}
}  // namespace

// The device answers as the cluster's server (0x01) or sends transferData as a client (0x02).
extern const FzConverter kFzEasyiotTunnelReceived = tunnel_fz(Direction::ServerToClient);
extern const FzConverter kFzEasyiotTunnelReceivedC2S = tunnel_fz(Direction::ClientToServer);
extern const TzConverter kTzEasyiotSendCommand = tunnel_tz("send_command", &tz_send_command);
extern const TzConverter kTzEasyiotRs485Config = tunnel_tz("rs485_config", &tz_serial_config);
extern const TzConverter kTzEasyiotRs232Config = tunnel_tz("rs232_config", &tz_serial_config);

}  // namespace zhc::devices::easyiot
