// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Tuya inching writers (tuyaOnOff inchingSwitch).
// z2m-source: lib/tuya.ts tuyaTz.inchingSwitch / valueConverter.inchingSwitch.to
#include "definitions/tuya/inching.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::tuya {
namespace {

constexpr int kMaxGangs = 6;   // z2m's `to` walks endpoints 1..6

// One endpoint's two fields; control -1 / time -1 = absent.
struct Gang { int control = -1; long time = -1; };

int control_of(const Value& v) {
    if (v.type == ValueType::Bool) return v.b ? 1 : 0;
    if (v.type == ValueType::StringRef && v.str) {
        if (!std::strcmp(v.str, "ENABLE") || !std::strcmp(v.str, "true")) return 1;
        if (!std::strcmp(v.str, "DISABLE") || !std::strcmp(v.str, "false")) return 0;
    }
    return -1;
}
long time_of(const Value& v) {
    double d = -1;
    if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) d = v.f;
    else if (v.type == ValueType::StringRef && v.str) {   // z2m parseInt
        char* end = nullptr;
        const long l = std::strtol(v.str, &end, 10);
        if (end == v.str) return -1;
        d = static_cast<double>(l);
    }
    if (d < 0 || d > 65535) return -1;
    return static_cast<long>(d);
}
Value kept(const RuntimeContext& ctx, const char* key, char* buf, std::size_t cap) {
    Value v{};
    if (ctx.state_text && ctx.state_text(ctx.device_index, key, buf, cap)) {
        buf[cap - 1] = '\0';
        v.type = ValueType::StringRef;
        v.str = buf;
    }
    return v;
}

// The frame: setInchingSwitch, payload = base64 text of [state, hi, lo] per gang that has both fields.
bool build(const Gang* g, std::span<std::uint8_t> out, std::size_t& n) {
    static constexpr char kB64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (out.size() < 3 + 4 * kMaxGangs) return false;
    std::size_t k = 0;
    out[k++] = 0x01;   // cluster-specific, client → server, default response as herdsman sends it
    out[k++] = 0x00;   // TSN (the sender patches it)
    out[k++] = 0xFB;   // setInchingSwitch
    const std::size_t start = k;
    for (int i = 0; i < kMaxGangs; ++i) {
        if (g[i].control < 0 || g[i].time < 0) continue;
        const std::uint32_t state = static_cast<std::uint32_t>(g[i].control) + (i ? (1u << i) : 0u);
        const std::uint32_t w = ((state & 0xFF) << 16) | ((static_cast<std::uint32_t>(g[i].time) >> 8) << 8) |
                                (static_cast<std::uint32_t>(g[i].time) & 0xFF);
        for (int s = 18; s >= 0; s -= 6) out[k++] = static_cast<std::uint8_t>(kB64[(w >> s) & 0x3F]);
    }
    if (k == start) return false;   // nothing complete to send (z2m would send an empty payload)
    n = k;
    return true;
}

}  // namespace

bool tz_tuya_inching(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    Gang g[kMaxGangs];
    if (key == "inching_control_set") {
        if (v.type != ValueType::StringRef || !v.str) return false;
        JsonSpan obj;
        if (!json_parse(v.str, kTextMax + 1, obj) || obj.kind() != '{') return false;
        for (int i = 0; i < kMaxGangs; ++i) {
            char kc[40], kt[40], word[12];
            std::snprintf(kc, sizeof kc, "inching_control_%d", i + 1);
            std::snprintf(kt, sizeof kt, "inching_time_%d", i + 1);
            JsonSpan c, t;
            if (!json_member(obj, kc, c) || !json_member(obj, kt, t)) continue;
            // z2m: === "ENABLE" ? 1 : 0; parseInt(time).
            g[i].control = (json_string(c, word, sizeof word) && !std::strcmp(word, "ENABLE")) ? 1 : 0;
            double d = -1;
            if (!json_number(t, d) && json_string(t, word, sizeof word)) {
                Value tv{}; tv.type = ValueType::StringRef; tv.str = word;
                d = static_cast<double>(time_of(tv));
            }
            if (d < 0 || d > 65535) return false;
            g[i].time = static_cast<long>(d);
        }
        return build(g, out, n);
    }
    // A flat feature: inching_control_<i> or inching_time_<i>.
    const bool is_control = key.rfind("inching_control_", 0) == 0;
    const std::string_view idx = key.substr(is_control ? 16 : 13);
    if (idx.size() != 1 || idx[0] < '1' || idx[0] > '0' + kMaxGangs) return false;
    const int i = idx[0] - '1';
    char kc[40], kt[40], buf[48];
    std::snprintf(kc, sizeof kc, "inching_control_%d", i + 1);
    std::snprintf(kt, sizeof kt, "inching_time_%d", i + 1);
    const char* other = is_control ? kt : kc;
    const Value* sib = tz_take(ctx, other);
    const Value sv = sib ? *sib : kept(ctx, other, buf, sizeof buf);
    g[i].control = control_of(binary_input(is_control ? v : sv));   // the hub keeps a switch as "1" / "0"
    g[i].time = time_of(is_control ? sv : v);
    if (g[i].control < 0 || g[i].time < 0) return false;   // the sibling is unknown: z2m sends both
    return build(g, out, n);
}

}  // namespace zhc::tuya
