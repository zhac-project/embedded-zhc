// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared sonoff converter — SONOFF eWeLink 0xFC11 relay settings decoder + detach / inching / overload writers,
// see ewelink.hpp.
// W6-T7c3: detach_relay_mode is z2m's object (was flat detach_relay_outletN).
// 2026-12-10 (SONOFF + MiBoxer parity, task 6): a detach write clears the outlets its object leaves out (z2m); rf_turbo_mode.
// z2m-source: sonoff.ts sonoffExtend (externalSwitchTriggerMode, detachRelayModeControl, inchingControlSet,
// overloadProtection) + the m.binary / m.numeric / m.enumLookup rows of the multi-channel switches.
// #S60ZBTPF #S60ZBTPG
#include "definitions/sonoff/ewelink.hpp"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/sonoff/ewelink_cmd.hpp"   // ewelink_protocol_frame
#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::device_state
#include "zhc/runtime/json_text.hpp"

namespace zhc::sonoff {
namespace {

constexpr std::size_t kMaxOutlets = 3;   // z2m's detach_relay_mode composite has outlets 1..3 whatever the relay count

const Value* attr(const DecodedMessage& msg, std::uint16_t id) {
    char key[8];
    std::snprintf(key, sizeof(key), "%u", static_cast<unsigned>(id));
    return msg.payload.find(key);
}

bool as_int(const Value* v, std::int64_t& out) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { out = static_cast<std::int64_t>(v->u); return true; }
    if (v->type == ValueType::Int)  { out = v->i; return true; }
    if (v->type == ValueType::Bool) { out = v->b ? 1 : 0; return true; }
    return false;
}

bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}
bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}

}  // namespace

bool fz_ewelink_switch(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                       RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* cfg = static_cast<const EwelinkCfg*>(self.user_config);
    if (!cfg) return false;
    const std::uint8_t f = cfg->features;
    bool any = false;
    std::int64_t v = 0;
    // m.binary valueOn [true, 1] / [true, 0x14]: the on value is true, anything else false.
    if ((f & kEwNetworkIndicator) && as_int(attr(msg, 0x0001), v)) any |= put_bool(out, "network_indicator", v == 1);
    if ((f & kEwTurboMode) && as_int(attr(msg, 0x0012), v)) any |= put_bool(out, "turbo_mode", v == 0x14);
    // radioPowerWithManuCode: z2m's getAttributeValue finds it only in a frame that carries manufacturer code 0x1286; valueOn [true, 0x14].
    if ((f & kEwRfTurboMode) && msg.manufacturer_specific && msg.manufacturer_code == 0x1286 && as_int(attr(msg, 0x0012), v))
        any |= put_bool(out, "rf_turbo_mode", v == 0x14);
    if (f & kEwDelayedPowerOn) {
        // endpointName l1 / l2: the channel's own key, from its endpoint only.
        static constexpr const char* kStateKeys[] = { "delayed_power_on_state_channel_1",
                                                      "delayed_power_on_state_channel_2" };
        if (msg.src_endpoint >= 1 && msg.src_endpoint <= 2 && as_int(attr(msg, 0x0014), v))
            any |= put_bool(out, kStateKeys[msg.src_endpoint - 1], v == 1);
        if (as_int(attr(msg, 0x0015), v)) {
            Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v) / 2.0f;   // scale 2
            any |= out.put("delayed_power_on_time", o);
        }
    }
    if ((f & kEwExternalTrigger) && as_int(attr(msg, 0x0016), v)) {
        const char* mode = "edge";   // z2m: a value the lookup lacks reads as edge
        for (const auto& m : kEwTriggerModes)
            if (static_cast<std::int64_t>(m.value) == v) mode = m.label;
        any |= put_str(out, "external_trigger_mode", mode);
    }
    if ((f & kEwDeviceWorkMode) && as_int(attr(msg, 0x0018), v) && v >= 0 && v <= 1)
        any |= put_str(out, "device_work_mode", kEwDeviceWorkModeValues[v]);
    if ((f & kEwDetachRelay) && as_int(attr(msg, 0x0019), v)) {
        // z2m's detach_relay_mode object: all three outlets, ENABLE / DISABLE, whatever the relay count.
        ZHC_PSRAM_BSS static char buf[128];   // 118 bytes; .bss
        const auto word = [&](int i) { return (v >> i) & 1 ? "ENABLE" : "DISABLE"; };
        const int w = std::snprintf(buf, sizeof buf, "%c{\"detach_relay_outlet1\":\"%s\",\"detach_relay_outlet2\":\"%s\","
                                    "\"detach_relay_outlet3\":\"%s\"}", kJsonTextMark, word(0), word(1), word(2));
        if (w > 0 && static_cast<std::size_t>(w) < sizeof buf) any |= put_str(out, "detach_relay_mode", buf);
    }
    return any;
}

bool tz_ewelink_detach(std::string_view, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    JsonSpan o{};
    if (input.type != ValueType::StringRef || !input.str ||
        !json_parse(input.str[0] == kJsonTextMark ? input.str + 1 : input.str, kTextMax + 1, o) || o.kind() != '{')
        return false;
    // z2m: a bit is set when value["detach_relay_outletN"] === "ENABLE", and every other outlet (left out, DISABLE) is 0.
    std::uint8_t mask = 0;
    static constexpr const char* kOutletKeys[kMaxOutlets] = { "detach_relay_outlet1", "detach_relay_outlet2",
                                                              "detach_relay_outlet3" };
    for (std::size_t i = 0; i < kMaxOutlets; ++i) {
        JsonSpan f{};
        if (!json_member(o, kOutletKeys[i], f)) continue;   // left out: cleared
        char w[10];
        bool on = false;
        if (!json_bool(f, on)) {   // a Bool, or z2m's ENABLE / DISABLE
            if (!json_string(f, w, sizeof w) || (std::strcmp(w, "ENABLE") && std::strcmp(w, "DISABLE"))) return false;
            on = w[0] == 'E';
        }
        if (on) mask = static_cast<std::uint8_t>(mask | (1u << i));
    }
    static constexpr ::zhc::generic::ZclWriteSpec kSpec{ nullptr, 0x0019, 0x18, 0, nullptr, 0,
                                                         ::zhc::generic::kZclWriteFlagDefaultResponse };
    static constexpr TzConverter kWrite = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpec);
    Value v{}; v.type = ValueType::Uint; v.u = mask;
    return ::zhc::generic::tz_zcl_write_attr(self.key, v, kWrite, def, ctx, out_frame, out_size);
}

// ── Composite writers' helpers ───────────────────────────────────────
bool object_of(const Value& v, JsonSpan& o) {
    if (v.type != ValueType::StringRef || !v.str) return false;
    const char* t = v.str[0] == kJsonTextMark ? v.str + 1 : v.str;
    return json_parse(t, kTextMax + 1, o) && o.kind() == '{';
}

namespace {
std::atomic_flag g_kept_busy = ATOMIC_FLAG_INIT;
char* kept_storage() {
    ZHC_PSRAM_BSS static char buf[kKeptCap];   // .bss
    return buf;
}
}  // namespace
KeptBuf::KeptBuf() : p(g_kept_busy.test_and_set(std::memory_order_acquire) ? nullptr : kept_storage()) {}
KeptBuf::~KeptBuf() { if (p) g_kept_busy.clear(std::memory_order_release); }

bool kept_object(const RuntimeContext& ctx, const char* key, char* buf, std::size_t cap, JsonSpan& o) {
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, buf, cap)) return false;
    buf[cap - 1] = '\0';
    Value v{}; v.type = ValueType::StringRef; v.str = buf;
    return object_of(v, o);
}

bool member_of(JsonSpan w, const JsonSpan* kept, const char* name, JsonSpan& v) {
    return json_member(w, name, v) || (kept && json_member(*kept, name, v));
}

bool json_num_of(JsonSpan v, double& d) {
    if (json_number(v, d)) return std::isfinite(d);
    char b[32];
    char* end = nullptr;
    return json_string(v, b, sizeof b) && *b && ((d = std::strtod(b, &end)), *end == '\0') && std::isfinite(d);
}

namespace {
// The endpoint_map label of the endpoint a write goes to (the sender's RuntimeContext::tz_endpoint), nullptr if none.
const char* tz_label(const PreparedDefinition& def, const RuntimeContext& ctx) {
    for (std::size_t i = 0; ctx.tz_endpoint && i < def.endpoint_map_count; ++i)
        if (def.endpoint_map[i].endpoint == ctx.tz_endpoint && def.endpoint_map[i].label) return def.endpoint_map[i].label;
    return nullptr;
}
// dst = base, or base_label.
bool named(char (&dst)[48], const char* base, const char* label) {
    const int w = label ? std::snprintf(dst, sizeof dst, "%s_%s", base, label) : std::snprintf(dst, sizeof dst, "%s", base);
    return w > 0 && static_cast<std::size_t>(w) < sizeof dst;
}
}  // namespace

// ── inching_control_set ──────────────────────────────────────────────
bool tz_ewelink_inching(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const auto* cfg = static_cast<const EwInchingCfg*>(self.user_config);
    JsonSpan w, k, f;
    if (!cfg || !object_of(v, w)) return false;
    const char* label = cfg->per_channel ? tz_label(def, ctx) : nullptr;
    char control_key[48], time_key[48], mode_key[48], kept_key[48];
    if (!named(control_key, "inching_control", label) || !named(time_key, "inching_time", label) ||
        !named(mode_key, "inching_mode", label) || !named(kept_key, "inching_control_set", label))
        return false;
    const KeptBuf lease;
    char* const kept = lease.p;
    if (!kept) return false;
    const JsonSpan* kp = kept_object(ctx, kept_key, kept, kKeptCap, k) ? &k : nullptr;
    const auto word = [&](const char* name, const char* on, const char* off) {   // 1 / 0, -1 refused
        bool b = true;
        char t[12];
        if (!member_of(w, kp, name, f) || json_bool(f, b)) return b ? 1 : 0;
        if (!json_string(f, t, sizeof t)) return -1;
        return !std::strcmp(t, on) ? 1 : !std::strcmp(t, off) ? 0 : -1;
    };
    const int control = word(control_key, "ENABLE", "DISABLE"), mode = word(mode_key, "ON", "OFF");
    double time = 0;
    if (control < 0 || mode < 0) return false;
    if (member_of(w, kp, time_key, f) && (!json_num_of(f, time) || time < 0.5 || time > cfg->max_time)) return false;
    // Math.round(Number((time * 2).toFixed(1))): rounded twice, to tenths first (0.73 s -> 1.5 -> 2 half seconds).
    const double tenths = std::floor(time * 20 + 0.5) / 10;
    const long half = static_cast<long>(std::floor(tenths + 0.5));
    const std::uint8_t channel = label && !std::strcmp(label, "l2") ? 0x01 : 0x00;   // z2m: endpoint_name === "l2"
    const std::uint8_t data[] = { std::uint8_t((control != 0 ? 0x80 : 0x00) | (mode != 0 ? 0x01 : 0x00)), channel,
                                  std::uint8_t(half & 0xFF), std::uint8_t((half >> 8) & 0xFF), 0x00, 0x00 };
    return ewelink_protocol_frame(out, n, 0x17, data, sizeof(data));
}

// ── programmable_stepper_seq1..4 ─────────────────────────────────────
namespace {
constexpr std::size_t kStepperSeqs = 4;
constexpr std::size_t kStepperText = 416;   // the longest object is 409 bytes with its mark
}  // namespace

bool fz_ewelink_stepper(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr(msg, 0x0022);
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 3 + 3) return false;
    const auto a = v->bytes.subspan(3);   // after the element type and the count
    if (a[0] != 0x01) return false;
    ZHC_PSRAM_BSS static char bufs[kStepperSeqs][kStepperText];   // one text per sequence of the report; .bss (~1.6 KB)
    static constexpr const char* kKeys[kStepperSeqs] = { "programmable_stepper_seq1", "programmable_stepper_seq2",
                                                         "programmable_stepper_seq3", "programmable_stepper_seq4" };
    const auto flag = [](std::uint8_t on) { return on ? "true" : "false"; };
    bool any = false;
    for (std::size_t i = 0, off = 3; i < a[2] && off + 8 <= a.size(); ++i, off += 8) {
        const std::size_t seq = (a[off] & 0x7F) + 1;
        if (seq > kStepperSeqs) continue;   // z2m would publish an unexposed key
        char* const buf = bufs[seq - 1];
        int w = std::snprintf(buf, kStepperText, "%c{\"enable_stepper\":%s,\"switch_outlet\":%u,\"enable_double_press\":%s,"
                              "\"double_press_interval\":%u", kJsonTextMark, flag(a[off] & 0x80), unsigned(a[off + 1]) + 1,
                              flag(a[off + 2] & 0x80), unsigned(((a[off + 2] & 0x7F) << 8) | a[off + 3]));
        for (std::size_t j = 0; j < 4 && w > 0 && static_cast<std::size_t>(w) < kStepperText; ++j) {
            const std::uint8_t b = a[off + 4 + j];
            const int t = std::snprintf(buf + w, kStepperText - static_cast<std::size_t>(w),
                ",\"step_%u\":{\"enable_step\":%s,\"relay_outlet_1\":%s,\"relay_outlet_2\":%s}", unsigned(j) + 1, flag(b & 0x80),
                flag(b & 0x01), flag(b & 0x02));
            w = t < 0 ? t : w + t;
        }
        if (w > 0 && static_cast<std::size_t>(w) + 1 < kStepperText) {
            buf[w] = '}';
            buf[w + 1] = '\0';
            any |= put_str(out, kKeys[seq - 1], buf);
        }
    }
    return any;
}

bool tz_ewelink_stepper(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                        std::span<std::uint8_t> out, std::size_t& n) {
    static constexpr std::string_view kPrefix = "programmable_stepper_seq";
    if (key.size() != kPrefix.size() + 1 || key.substr(0, kPrefix.size()) != kPrefix) return false;
    const int seq = key.back() - '0';
    JsonSpan o, f;
    if (seq < 1 || seq > static_cast<int>(kStepperSeqs) || !object_of(v, o)) return false;
    // A flag: a JSON Bool, absent = false (undefined is falsy in z2m); anything else is refused.
    const auto flag = [](JsonSpan obj, const char* name, bool& b) {
        JsonSpan m{};
        b = false;
        return !json_member(obj, name, m) || json_bool(m, b);
    };
    // A whole number in [lo, hi], absent = `absent` (z2m: undefined gives 0 after its `& 0xff`).
    const auto whole = [&](const char* name, double lo, double hi, double absent, double& d) {
        d = absent;
        if (!json_member(o, name, f)) return true;
        return json_num_of(f, d) && d >= lo && d <= hi && d == std::floor(d);
    };
    bool enable = false, dbl = false;
    double outlet = 1, interval = 0;
    if (!flag(o, "enable_stepper", enable) || !flag(o, "enable_double_press", dbl) || !whole("switch_outlet", 1, 2, 1, outlet) ||
        !whole("double_press_interval", 0, 32767, 0, interval)) return false;
    const auto iv = static_cast<unsigned>(interval);
    std::uint8_t el[11] = { 0x01, 9, 1, static_cast<std::uint8_t>((enable ? 0x80 : 0x00) | ((seq - 1) & 0x7F)),
                            static_cast<std::uint8_t>(outlet - 1), static_cast<std::uint8_t>((dbl ? 0x80 : 0x00) | ((iv >> 8) & 0x7F)),
                            static_cast<std::uint8_t>(iv & 0xFF) };
    static constexpr const char* kSteps[4] = { "step_1", "step_2", "step_3", "step_4" };
    for (std::size_t i = 0; i < 4; ++i) {
        JsonSpan step{};
        bool e = false, r1 = false, r2 = false;
        if (json_member(o, kSteps[i], step)) {   // `value.step_N ?? {}`
            if (step.kind() != '{' || !flag(step, "enable_step", e) || !flag(step, "relay_outlet_1", r1) || !flag(step, "relay_outlet_2", r2))
                return false;
        }
        el[7 + i] = static_cast<std::uint8_t>((e ? 0x80 : 0) | (r1 ? 0x01 : 0) | (r2 ? 0x02 : 0));
    }
    return ew_array_write(out, n, 0x0022, el, sizeof el);
}

// ── overload_protection ──────────────────────────────────────────────
namespace {
constexpr std::uint16_t kOverloadAttr = 0x7003;

// JavaScript's `x & 0xff` / `x >> 8` on a double: ToInt32, i.e. the value cut toward zero and wrapped to 32 bits.
std::uint32_t js_int32_bits(double x) {
    if (!std::isfinite(x)) return 0;
    double t = std::trunc(x);
    t = std::fmod(t, 4294967296.0);
    if (t < 0) t += 4294967296.0;
    return static_cast<std::uint32_t>(t);
}
}  // namespace

bool fz_ewelink_overload(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr(msg, kOverloadAttr);
    if (!v || v->type != ValueType::BytesRef || v->bytes.empty()) return false;
    const auto c = v->bytes;   // the CHAR_STR content: [config type, sub-length, flag bytes, values]
    // z2m reads flags at raw offsets that are c[2..] of a single-record read response (config type 1: a current byte,
    // 2: voltage, 3: power, 4: all three; other types carry none).
    std::size_t i = 2;
    std::uint8_t cur = 0, vol = 0, pow = 0;
    const auto flag = [&](std::uint8_t& dst) { if (i >= c.size()) return false; dst = c[i++]; return true; };
    switch (c[0]) {
        case 1: if (!flag(cur)) return false; break;
        case 2: if (!flag(vol)) return false; break;
        case 3: if (!flag(pow)) return false; break;
        case 4: if (!flag(cur) || !flag(vol) || !flag(pow)) return false; break;
        default: break;
    }
    // Flag 1 = maximum, 2 = minimum, 3 = both; the values follow in the order below, only those that are set.
    const auto has_max = [](std::uint8_t f) { return f == 1 || f == 3; };
    const auto has_min = [](std::uint8_t f) { return f == 2 || f == 3; };
    double max_c = 0, min_c = 0, max_v = 0, min_v = 0, max_p = 0, min_p = 0;
    const auto value = [&](bool present, double& dst) {
        if (!present) return true;
        if (i + 4 > c.size()) return false;   // z2m's readUInt32LE throws: nothing is published
        const std::uint32_t u = std::uint32_t(c[i]) | std::uint32_t(c[i + 1]) << 8 | std::uint32_t(c[i + 2]) << 16 |
                                std::uint32_t(c[i + 3]) << 24;
        dst = u / 1000.0;
        i += 4;
        return true;
    };
    if (!value(has_max(cur), max_c) || !value(has_min(cur), min_c) || !value(has_max(vol), max_v) ||
        !value(has_min(vol), min_v) || !value(has_max(pow), max_p) || !value(has_min(pow), min_p))
        return false;
    const auto word = [](bool on) { return on ? "ENABLE" : "DISABLE"; };
    ZHC_PSRAM_BSS static char buf[320];   // ~290 bytes at most; .bss
    const int w = std::snprintf(buf, sizeof buf,
        "%c{\"enable_max_voltage\":\"%s\",\"enable_min_current\":\"%s\",\"enable_min_power\":\"%s\","
        "\"enable_min_voltage\":\"%s\",\"max_current\":%.15g,\"max_power\":%.15g,\"max_voltage\":%.15g,"
        "\"min_current\":%.15g,\"min_power\":%.15g,\"min_voltage\":%.15g}", kJsonTextMark, word(has_max(vol)),
        word(has_min(cur)), word(has_min(pow)), word(has_min(vol)), max_c, max_p, max_v, min_c, min_p, min_v);
    if (w <= 0 || static_cast<std::size_t>(w) >= sizeof buf) return false;
    return put_str(out, "overload_protection", buf);
}

bool tz_ewelink_overload(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition&,
                         RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const auto* lim = static_cast<const EwOverloadLimits*>(self.user_config);
    JsonSpan w, f;
    if (!lim || !object_of(v, w)) return false;
    // 1000 * Number(value.x ?? 0): absent = 0, a JSON number or numeric text; anything else is refused (house rule).
    const auto number = [&](const char* name, double& d) {
        d = 0;
        if (!json_member(w, name, f)) return true;
        if (!json_num_of(f, d)) return false;
        d *= 1000;
        return true;
    };
    const auto enabled = [&](const char* name) {   // only the exact word ENABLE enables
        char t[10];
        return json_member(w, name, f) && json_string(f, t, sizeof t) && !std::strcmp(t, "ENABLE");
    };
    double max_c, min_c, max_v, min_v, max_p, min_p;
    if (!number("max_current", max_c) || !number("min_current", min_c) || !number("max_voltage", max_v) ||
        !number("min_voltage", min_v) || !number("max_power", max_p) || !number("min_power", min_p))
        return false;
    if (max_c == 0) max_c = lim->max_current_a * 1000;
    if (max_p == 0) max_p = lim->max_power_w * 1000;
    // [N-1, 0x04, N-3, current flags, voltage flags, power flags, values...]; byte 0 is the ZCL string length, which
    // herdsman writes as the array's first byte (a CHAR_STR byte array goes out raw).
    std::uint8_t b[30] = { 0, 0x04, 0, 1, 0, 1 };
    std::size_t i = 6;
    const auto put = [&](double x) {
        const std::uint32_t u = js_int32_bits(x);
        for (int s = 0; s < 32; s += 8) b[i++] = static_cast<std::uint8_t>(u >> s);
    };
    put(max_c);
    if (enabled("enable_min_current")) { b[3] |= 2; put(min_c); }
    if (enabled("enable_max_voltage")) { b[4] |= 1; put(max_v); }
    if (enabled("enable_min_voltage")) { b[4] |= 2; put(min_v); }
    put(max_p);
    if (enabled("enable_min_power")) { b[5] |= 2; put(min_p); }
    b[0] = static_cast<std::uint8_t>(i - 1);
    b[2] = static_cast<std::uint8_t>(b[0] - 2);
    // z2m throws when an enabled minimum is not below its maximum (the maxima after their defaults).
    if ((b[3] == 3 && min_c >= max_c) || (b[4] == 3 && min_v >= max_v) || (b[5] == 3 && min_p >= max_p)) return false;
    // writeAttributes 0x7003 CHAR_STR, default response requested (z2m defaultResponseOptions), then read it back.
    if (out.size() < 6 + i) return false;
    const std::uint8_t head[] = { 0x00, 0x00, 0x02, static_cast<std::uint8_t>(kOverloadAttr & 0xFF),
                                  static_cast<std::uint8_t>(kOverloadAttr >> 8), 0x42 };
    std::memcpy(out.data(), head, sizeof head);
    std::memcpy(out.data() + sizeof head, b, i);
    n = sizeof head + i;
    ctx.read_back = TzReadBack{};
    ctx.read_back.cluster[0] = 0xFC11;
    ctx.read_back.attr[0]    = kOverloadAttr;
    ctx.read_back.count      = 1;
    ctx.read_back.delay_ms   = 500;
    return true;
}

// ── Temperature / humidity sensors (Task 5) ──────────────────────────
namespace {
// measuredValue (attribute 0, INT16 or UINT16) as the raw number.
bool measured_raw(const DecodedMessage& msg, double& raw) {
    const Value* v = attr(msg, 0x0000);
    if (!v) return false;
    if (v->type == ValueType::Uint) { raw = static_cast<double>(v->u); return true; }
    if (v->type == ValueType::Int)  { raw = static_cast<double>(v->i); return true; }
    return false;
}
// utils.precisionRound: Math.round(x * 10^p) / 10^p (round half up), no negative zero.
double precision_round(double x, int digits) {
    const double f = digits == 1 ? 10.0 : 100.0;
    const double r = std::floor(x * f + 0.5) / f;
    return r == 0 ? 0.0 : r;
}
bool put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double d) {
    if (!std::isfinite(d)) return false;   // z2m would publish NaN / Infinity (JSON null); the hub keeps no such value
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(d);
    return out.put(key, v);
}
// sonoff.ts:8228 `calculate`.
bool put_calculated(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, double temperature, double humidity) {
    const double saturated = 0.61078 * std::exp((17.27 * temperature) / (temperature + 237.3));
    const double actual = (humidity / 100) * saturated;
    const double vpd = precision_round(saturated - actual, 2);
    if (humidity <= 0) return put_float(out, "vpd", vpd);
    const double alpha = (17.27 * temperature) / (temperature + 237.7) + std::log(humidity / 100);
    const double dew_point = precision_round((237.7 * alpha) / (17.27 - alpha), 1);
    const bool d = put_float(out, "dew_point", dew_point);
    return put_float(out, "vpd", vpd) || d;
}
}  // namespace

bool ew_kept_text(const RuntimeContext& ctx, const char* key, char* buf, std::size_t cap) {
    if (!ctx.state_text || !cap || !ctx.state_text(ctx.device_index, key, buf, cap)) return false;
    buf[cap - 1] = '\0';
    return true;
}

bool ew_kept_number(const RuntimeContext& ctx, const char* key, double& d) {
    char b[48];
    if (!ew_kept_text(ctx, key, b, sizeof b)) return false;
    char* end = nullptr;
    d = std::strtod(b, &end);
    return end != b && *end == '\0' && std::isfinite(d);
}

bool ew_array_write(std::span<std::uint8_t> out, std::size_t& n, std::uint16_t attr, const std::uint8_t* elements, std::size_t len) {
    n = 0;
    if (len > 0xFFFF || out.size() < 9 + len) return false;
    const std::uint8_t head[] = { 0x10, 0x00, 0x02, static_cast<std::uint8_t>(attr & 0xFF), static_cast<std::uint8_t>(attr >> 8), 0x48, 0x20,
                                  static_cast<std::uint8_t>(len & 0xFF), static_cast<std::uint8_t>(len >> 8) };
    std::memcpy(out.data(), head, sizeof head);
    if (len) std::memcpy(out.data() + sizeof head, elements, len);
    n = sizeof head + len;
    return true;
}

bool fz_ewelink_battery_pct(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr(msg, 0x0021);   // batteryPercentageRemaining, half percent; 255 = invalid
    if (!v || v->type != ValueType::Uint || v->u >= 255) return false;
    Value b{};
    if (v->u % 2) { b.type = ValueType::Float; b.f = static_cast<float>(v->u) / 2.0f; }   // precisionRound(raw / 2, 2)
    else          { b.type = ValueType::Uint;  b.u = v->u / 2; }
    return out.put("battery", b);
}

bool fz_ewelink_temperature_sane(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double raw = 0;
    if (!measured_raw(msg, raw)) return false;
    const double t = raw / 100.0;
    if (!(t > -33 && t < 100)) return false;   // https://github.com/Koenkk/zigbee2mqtt/issues/13640
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(raw) / 100.0f;
    return out.put("temperature", v);
}

bool fz_ewelink_humidity_sane(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double raw = 0;
    if (!measured_raw(msg, raw)) return false;
    const double h = raw / 100.0;
    if (!(h >= 0 && h <= 100)) return false;   // https://github.com/Koenkk/zigbee2mqtt/issues/798
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(raw) / 100.0f;
    return out.put("humidity", v);
}

bool fz_ewelink_dew_temperature(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double raw = 0, humidity = 0;
    if (!measured_raw(msg, raw) || !ew_kept_number(ctx, "humidity", humidity)) return false;
    return put_calculated(out, raw / 100.0, humidity);
}

bool fz_ewelink_dew_humidity(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double raw = 0, temperature = 0;
    if (!measured_raw(msg, raw) || !ew_kept_number(ctx, "temperature", temperature)) return false;
    return put_calculated(out, temperature, raw / 100.0);
}

}  // namespace zhc::sonoff
