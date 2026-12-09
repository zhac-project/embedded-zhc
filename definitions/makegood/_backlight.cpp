// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared MakeGood converters (no definition of its own): DP 20 energy, DP 107 backlight_color (W6-T7b5).
// z2m-source: makegood.ts energyConverter, backlightColorConverter
#include "definitions/makegood/_shared.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::makegood {
namespace {

constexpr std::size_t kChannel = 10;   // BACKLIGHT_CHANNEL_SIZE
constexpr const char* kSockets[] = {"socket1", "socket2", "socket3"};
struct Feature { const char* name; std::uint8_t offset; bool wide; double max; double def; };
constexpr Feature kFeatures[] = {   // backlightDefaults and the clamps of backlightColorConverter.to
    {"on_brightness", 0, false, 100, 100}, {"on_hue", 1, true, 359, 0},     {"on_saturation", 3, true, 1000, 1000},
    {"off_brightness", 5, false, 100, 10}, {"off_hue", 6, true, 359, 240},  {"off_saturation", 8, true, 1000, 1000},
};

// The running total in thousandths of a kWh (Wh), in the device's runtime slot, and the last frame's TSN / time for
// the retransmit filter. ponytail: seeded once from the kept `energy` (the hub's shadow: 2 decimals, and value-only
// changes reach its flash at most every 30 min) — a graceful restart drops < 0.01 kWh, a power cut or crash up to
// 30 min of increments; a persisted counter would keep it exact.
struct EnergySlot { std::uint8_t tag; std::uint8_t seen; std::uint8_t tsn; std::uint8_t pad; std::uint32_t last_ms;
                    std::uint64_t wh; };
static_assert(sizeof(EnergySlot) <= sizeof(DeviceRuntimeState{}.scratch));
constexpr std::uint8_t kEnergyTag = 0xE2;
constexpr std::uint32_t kResendWindowMs = 800;   // the house Tuya action dedup's window (tuya/_shared.cpp)

}  // namespace

bool expand_energy(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint64_t inc = 0;
    if (raw.type == ValueType::Uint) inc = raw.u;
    else if (raw.type == ValueType::Int) inc = raw.i > 0 ? static_cast<std::uint64_t>(raw.i) : 0;
    else return false;
    EnergySlot slot{};
    DeviceRuntimeState* st = ctx.device_state();
    if (st) std::memcpy(&slot, st->scratch.data(), sizeof slot);
    if (slot.tag != kEnergyTag) {   // previous = Number(meta.state.energy) || 0
        slot.wh = 0;                 // the retransmit fields stay
        slot.tag = kEnergyTag;
        char b[32];
        if (ctx.state_text && ctx.state_text(ctx.device_index, "energy", b, sizeof b)) {
            b[sizeof b - 1] = '\0';
            char* end = nullptr;
            const double kwh = std::strtod(b, &end);
            if (end != b && std::isfinite(kwh) && kwh > 0 && kwh < 1e12) slot.wh = static_cast<std::uint64_t>(std::llround(kwh * 1000));
        }
    }
    slot.wh += inc;   // only positive increments count
    if (st) std::memcpy(st->scratch.data(), &slot, sizeof slot);
    Value v{};
    v.type = ValueType::Float;
    v.f = static_cast<float>(static_cast<double>(slot.wh) / 1000.0);
    return out.put("energy", v);
}

// z2m tuya.fz.datapoints starts with utils.hasAlreadyProcessedMessage: a frame whose TSN was just processed is
// dropped. Tuya modules resend a dataReport with the same TSN, and DP 20 is an increment, so a resent one would be
// counted twice. Same TSN within 800 ms (refreshed while the burst lasts): consumed, nothing published.
bool fz_datapoints(std::span<const TuyaDpRecord> dps, const DecodedMessage& msg, const FzConverter& self,
                   const PreparedDefinition& def, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (DeviceRuntimeState* st = ctx.device_state()) {
        EnergySlot slot{};
        std::memcpy(&slot, st->scratch.data(), sizeof slot);
        const std::uint32_t now = ctx.now();
        const bool resent = slot.seen && slot.tsn == msg.transaction_sequence && now - slot.last_ms < kResendWindowMs;
        slot.seen = 1;
        slot.tsn = msg.transaction_sequence;
        slot.last_ms = now;
        std::memcpy(st->scratch.data(), &slot, sizeof slot);
        if (resent) return true;
    }
    return ::zhc::tuya::fz_tuya_datapoints(dps, msg, self, def, ctx, out);
}

bool expand_backlight(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto n = *static_cast<const std::uint8_t*>(e.expand_cfg);
    if (raw.type != ValueType::BytesRef || raw.bytes.size() != 1 + n * kChannel) return false;   // z2m: null
    const auto b = raw.bytes;
    static char buf[512];   // 3 sockets: < 400 bytes; .bss
    int w = std::snprintf(buf, sizeof buf, "%c{\"mode\":\"%s\"", kJsonTextMark, b[0] == 1 ? "multi" : "single");
    for (std::size_t s = 0; s < n && w > 0 && static_cast<std::size_t>(w) < sizeof buf; ++s) {
        const std::size_t o = 1 + s * kChannel;
        w += std::snprintf(buf + w, sizeof buf - static_cast<std::size_t>(w), ",\"%s\":{", kSockets[s]);
        for (std::size_t f = 0; f < std::size(kFeatures) && w > 0 && static_cast<std::size_t>(w) < sizeof buf; ++f) {
            const Feature& ft = kFeatures[f];
            const unsigned v = ft.wide ? unsigned(b[o + ft.offset]) << 8 | b[o + ft.offset + 1] : b[o + ft.offset];
            w += std::snprintf(buf + w, sizeof buf - static_cast<std::size_t>(w), "%s\"%s\":%u", f ? "," : "", ft.name, v);
        }
        if (w > 0 && static_cast<std::size_t>(w) + 1 < sizeof buf) buf[w++] = '}';
    }
    if (w <= 0 || static_cast<std::size_t>(w) + 2 > sizeof buf) return false;
    buf[w++] = '}';
    buf[w] = '\0';
    Value v{};
    v.type = ValueType::StringRef;
    v.str = buf;
    return out.put("backlight_color", v);
}

namespace {
// Number(x) of a written feature: a JSON number or a text that is one whole decimal number. Anything else (null,
// bool, object, other text — z2m would take its minimum) is refused: a malformed object is never written.
bool feature_number(JsonSpan f, double& out) {
    if (json_number(f, out)) return std::isfinite(out);
    char b[32];
    if (!json_string(f, b, sizeof b) || !b[0]) return false;
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end && *end == '\0' && std::isfinite(out);
}
// clampBacklight: Math.max(min, Math.min(max, Math.round(v))) — min is 0 for every feature.
unsigned clamp_round(double v, double max) {
    const double r = std::floor(v + 0.5);
    return static_cast<unsigned>(r < 0 ? 0 : r > max ? max : r);
}

bool tz_backlight(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto sockets = *static_cast<const std::uint8_t*>(self.user_config);
    JsonSpan cfg{};
    if (in.type != ValueType::StringRef || !in.str || !json_parse(in.str, kTextMax + 1, cfg) || cfg.kind() != '{')
        return false;
    // The kept object (meta.state.backlight_color), when there is one that parses; its values came from the device.
    static char kept_buf[kTextMax + 1];   // .bss
    JsonSpan cur{};
    bool have_cur = false;
    if (ctx.state_text && ctx.state_text(ctx.device_index, "backlight_color", kept_buf, sizeof kept_buf)) {
        kept_buf[sizeof kept_buf - 1] = '\0';
        const char* t = kept_buf[0] == kJsonTextMark ? kept_buf + 1 : kept_buf;
        have_cur = json_parse(t, kTextMax + 1, cur) && cur.kind() == '{';
    }
    std::uint8_t data[1 + 3 * kChannel];
    const std::size_t len = 1 + sockets * kChannel;
    // config.mode ?? current.mode ?? "single" — a written mode must be one of the two words.
    JsonSpan m{};
    char word[16];
    if (json_member(cfg, "mode", m)) {
        if (!json_string(m, word, sizeof word) || (std::strcmp(word, "single") && std::strcmp(word, "multi"))) return false;
        data[0] = !std::strcmp(word, "multi");
    } else {
        data[0] = have_cur && json_member(cur, "mode", m) && json_string(m, word, sizeof word) && !std::strcmp(word, "multi");
    }
    for (std::size_t s = 0; s < sockets; ++s) {
        JsonSpan wc{}, kc{};
        const bool has_w = json_member(cfg, kSockets[s], wc);
        if (has_w && wc.kind() != '{') return false;
        const bool has_k = have_cur && json_member(cur, kSockets[s], kc) && kc.kind() == '{';
        const std::size_t o = 1 + s * kChannel;
        for (const Feature& ft : kFeatures) {
            double v = ft.def;
            JsonSpan f{};
            if (has_w && json_member(wc, ft.name, f)) {
                if (!feature_number(f, v)) return false;
            } else if (has_k && json_member(kc, ft.name, f)) {
                if (!feature_number(f, v)) v = 0;   // Number.isFinite fails → the minimum, as z2m
            }
            const unsigned c = clamp_round(v, ft.max);
            if (ft.wide) { data[o + ft.offset] = std::uint8_t(c >> 8); data[o + ft.offset + 1] = std::uint8_t(c); }
            else data[o + ft.offset] = std::uint8_t(c);
        }
    }
    if (out.size() < 9 + len) return false;
    const std::uint8_t h[] = {0x01, 0x00, 0x00, 0x00, 0x01, 107, 0x00, 0x00, std::uint8_t(len)};   // setData, raw DP
    std::memcpy(out.data(), h, sizeof h);
    std::memcpy(out.data() + sizeof h, data, len);
    n = sizeof h + len;
    return true;
}
constexpr TzConverter backlight_tz(const std::uint8_t* sockets) {
    return TzConverter{.key = "backlight_color", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                       .fn = tz_backlight, .user_config = sockets};
}
}  // namespace

extern const TzConverter kTzBacklight1 = backlight_tz(&kSockets1);
extern const TzConverter kTzBacklight2 = backlight_tz(&kSockets2);
extern const TzConverter kTzBacklight3 = backlight_tz(&kSockets3);

}  // namespace zhc::devices::makegood
