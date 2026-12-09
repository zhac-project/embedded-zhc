// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher Pro remotes' 0xFF03 press / rotation decoder (W6-T7a; see _shared.hpp).
// z2m-source: sunricher.ts #SR-ZG2836D5-Pro / SR-ZG9002K16-Pro / SR-ZG9002KR12-Pro / SR-ZG2856-Pro
#include "definitions/sunricher/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cstdio>
#include <cstring>

namespace zhc::sunricher {
namespace {
void put_s(::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* k, const char* v) {
    ::zhc::Value x{}; x.type = ::zhc::ValueType::StringRef; x.str = v; out.put(k, x);
}
constexpr const char* kPress[5] = {"unknown", "short_press", "double_press", "hold", "hold_released"};
constexpr const char* kK[17] = {"", "k1", "k2", "k3", "k4", "k5", "k6", "k7", "k8", "k9", "k10", "k11", "k12",
                                "k13", "k14", "k15", "k16"};
constexpr const char* kD5[6] = {"", "top_left", "top_right", "bottom_left", "bottom_right", "center"};

// Button name for bit i (0-based) of the mask, per model (z2m's lookups).
const char* button_name(ProRemote m, int i) {
    const int b = i + 1;
    switch (m) {
        case ProRemote::D5Pro: return kD5[b];
        case ProRemote::K16Pro: {   // z2m getButtonNumber: the 4×4 grid transposed
            const int row = (b - 1) / 4, col = (b - 1) % 4;
            return kK[col * 4 + row + 1];
        }
        case ProRemote::KR12Pro:
            switch (b) {
                case 9: return "knob";
                case 11: return "k9";
                case 12: return "k10";
                case 15: return "k11";
                case 16: return "k12";
                default: return kK[b];
            }
        case ProRemote::ZG2856Pro: return kK[b];
    }
    return "";
}

bool decode(ProRemote m, std::span<const std::uint8_t> d, ::zhc::RuntimeContext& ctx,
            ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // d = the frame as z2m indexes it: [3] message type, [4] [5] button mask / direction, [6] press type / speed.
    if (d.size() < 4) { put_s(out, "action", "unknown"); return true; }
    const std::uint8_t type = d[3];
    if (type == 1 && d.size() >= 7) {
        put_s(out, "action", d[6] >= 1 && d[6] <= 4 ? kPress[d[6]] : "unknown");
        const unsigned bits = m == ProRemote::D5Pro ? 5u : 16u;
        const unsigned mask = m == ProRemote::D5Pro ? d[5] : (static_cast<unsigned>(d[4]) << 8 | d[5]);
        char buf[16 * 8 + 4];   // ≤ 16 names of ≤ 12 characters + quotes / commas: bounded below
        std::size_t n = 0;
        buf[n++] = '[';
        for (unsigned i = 0; i < bits; ++i) {
            if (!((mask >> i) & 1u)) continue;
            const char* name = button_name(m, static_cast<int>(i));
            const std::size_t len = std::strlen(name);
            if (n + len + 4 >= sizeof(buf)) break;
            if (buf[n - 1] != '[') buf[n++] = ',';
            buf[n++] = '"';
            std::memcpy(buf + n, name, len);
            n += len;
            buf[n++] = '"';
        }
        buf[n++] = ']';
        if (const char* s = ctx.alloc_str(buf, n)) put_s(out, "action_buttons", s);
        return true;
    }
    if (type == 3 && d.size() >= 7 && (m == ProRemote::D5Pro || m == ProRemote::KR12Pro)) {
        const char* a = "unknown_rotation";
        if (m == ProRemote::D5Pro && d[5] == 2) a = "stop_rotation";
        else if (d[4] == 1) a = "clockwise_rotation";
        else if (d[4] == 2) a = "anti_clockwise_rotation";
        put_s(out, "action", a);
        ::zhc::Value v{}; v.type = ::zhc::ValueType::Uint; v.u = d[6];
        out.put("action_speed", v);
        return true;
    }
    put_s(out, "action", "unknown");
    return true;
}
template <ProRemote M>
bool fz_raw(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
            ::zhc::RuntimeContext& ctx, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode(M, msg.raw_data, ctx, out);
}
// commandPress: the parsed body (messageType, button2, button1, pressType) sits at [3..6] of a plain frame.
bool fz_press(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
              ::zhc::RuntimeContext& ctx, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // A body shorter than the 4 parameters: herdsman cannot parse it, z2m publishes nothing (W6-T7a fix 1).
    const auto b = msg.raw_body;
    if (b.size() < 4) return false;
    std::uint8_t d[7] = {};
    for (std::size_t i = 0; i < 4; ++i) d[3 + i] = b[i];
    return decode(ProRemote::ZG2856Pro, std::span<const std::uint8_t>(d, 7), ctx, out);
}
constexpr ::zhc::FzConverter cvt(const char* cluster, std::uint16_t cmd, ::zhc::FromZigbeeFn fn) {
    return ::zhc::FzConverter{.family = ::zhc::FrameFamily::Zcl, .cluster = cluster,
                              .type_mask = ::zhc::type_bit(::zhc::MessageType::Command), .command_id = cmd,
                              .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
                              .frame_flags_mask = 0, .frame_flags_value = 0,
                              .direction = ::zhc::Direction::ClientToServer, .fn = {.zcl_fn = fn}, .user_config = nullptr};
}
}  // namespace

extern const ::zhc::FzConverter kFzProRemoteD5 = cvt("sunricherFF03", ::zhc::WILDCARD_CMD_ID, &fz_raw<ProRemote::D5Pro>);
extern const ::zhc::FzConverter kFzProRemoteK16 = cvt("sunricherFF03", ::zhc::WILDCARD_CMD_ID, &fz_raw<ProRemote::K16Pro>);
extern const ::zhc::FzConverter kFzProRemoteKR12 = cvt("sunricherFF03", ::zhc::WILDCARD_CMD_ID, &fz_raw<ProRemote::KR12Pro>);
extern const ::zhc::FzConverter kFzProRemote2856 = cvt("sunricherRemote", 0x01, &fz_press);

}  // namespace zhc::sunricher
