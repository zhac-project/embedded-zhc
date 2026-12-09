// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Inovelli converters (no definition of its own).
//
// Inovelli commands and fan converters (W6-T7b4): led_effect / individual_led_effect (composites, C10: the object
// arrives as JSON text, one command, state = the object), energy_reset, notificationComplete (ledEffectComplete),
// and the fan extend (fan_state, fan_mode, breezeMode write + breeze_mode decode) on a fixed endpoint.
// z2m-source: lib/inovelli.ts tzLocal.inovelli_led_effect / inovelli_individual_led_effect / inovelli_energy_reset /
//             fan_mode / fan_state / breezeMode, fzLocal.led_effect_complete / fan_mode / fan_state / breeze_mode.
#include "definitions/inovelli/_shared.hpp"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::inovelli {
namespace {

struct Word { const char* name; std::uint8_t value; };
constexpr Word kLedEffects[] = {
    {"off", 0}, {"solid", 1}, {"fast_blink", 2}, {"slow_blink", 3}, {"pulse", 4}, {"chase", 5}, {"open_close", 6},
    {"small_to_big", 7}, {"aurora", 8}, {"slow_falling", 9}, {"medium_falling", 10}, {"fast_falling", 11},
    {"slow_rising", 12}, {"medium_rising", 13}, {"fast_rising", 14}, {"medium_blink", 15}, {"slow_chase", 16},
    {"fast_chase", 17}, {"fast_siren", 18}, {"slow_siren", 19}, {"clear_effect", 255},
};
constexpr Word kIndividualLedEffects[] = {
    {"off", 0}, {"solid", 1}, {"fast_blink", 2}, {"slow_blink", 3}, {"pulse", 4}, {"chase", 5}, {"falling", 6},
    {"rising", 7}, {"aurora", 8}, {"clear_effect", 255},
};
constexpr Word kFanModes[] = {{"off", 0}, {"low", 2}, {"smart", 4}, {"medium", 86}, {"high", 170}, {"on", 255}};

template <std::size_t N>
bool word_value(const Word (&t)[N], const char* s, std::uint8_t& out) {
    for (const Word& w : t)
        if (std::strcmp(w.name, s) == 0) { out = w.value; return true; }
    return false;
}

// The set's object (JSON text). Anything else is refused.
bool object_of(const Value& in, JsonSpan& obj) {
    return in.type == ValueType::StringRef && in.str && json_parse(in.str, kTextMax + 1, obj) && obj.kind() == '{';
}
// A member as JS ToNumber takes it in Math.max(0, v): a JSON number or a text that is one whole decimal number.
// Absent / null / bool / other text refused (z2m would send herdsman's NaN sentinel 0xFF).
bool member_number(JsonSpan obj, const char* key, double& out) {
    JsonSpan f{};
    if (!json_member(obj, key, f)) return false;
    if (json_number(f, out)) return std::isfinite(out);
    char b[32];
    if (!json_string(f, b, sizeof b) || !b[0]) return false;
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end && *end == '\0' && std::isfinite(out);
}
// Math.min(Math.max(lo, v), hi), then herdsman's writeUInt8 (a fraction truncated).
std::uint8_t clamp_u8(double v, double lo, double hi) {
    return static_cast<std::uint8_t>(std::trunc(std::fmin(std::fmax(lo, v), hi)));
}
template <std::size_t N>
bool member_word(JsonSpan obj, const char* key, const Word (&t)[N], std::uint8_t& out) {
    JsonSpan f{};
    char b[24];
    return json_member(obj, key, f) && json_string(f, b, sizeof b) && word_value(t, b, out);
}

// Cluster-specific command on manuSpecificInovelli: z2m disableDefaultResponse + the cluster's code → fc 0x15.
bool ino_command(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t cmd, const std::uint8_t* body,
                 std::size_t len) {
    if (out.size() < 5 + len) return false;
    out[0] = 0x15;
    out[1] = static_cast<std::uint8_t>(kInovelliMfgCode & 0xFF);
    out[2] = static_cast<std::uint8_t>(kInovelliMfgCode >> 8);
    out[3] = 0x00;   // TSN, patched by the sender
    out[4] = cmd;
    if (len) std::memcpy(out.data() + 5, body, len);
    n = 5 + len;
    return true;
}

bool tz_led_effect(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition&,
                   RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    std::uint8_t p[4];
    double color, level, duration;
    if (!object_of(in, o) || !member_word(o, "effect", kLedEffects, p[0]) || !member_number(o, "color", color) ||
        !member_number(o, "level", level) || !member_number(o, "duration", duration))
        return false;
    p[1] = clamp_u8(color, 0, 255);
    p[2] = clamp_u8(level, 0, 100);
    p[3] = clamp_u8(duration, 0, 255);
    return ino_command(out, n, static_cast<std::uint8_t>(self.command_id), p, sizeof p);
}

// Number.parseInt(values.led, 10): leading blanks, a sign, then at least one digit (the rest ignored).
bool led_number(JsonSpan obj, double& out) {
    JsonSpan f{};
    if (!json_member(obj, "led", f)) return false;
    char b[32];
    if (json_number(f, out)) {
        if (!std::isfinite(out)) return false;
        out = std::trunc(out);   // parseInt(String(3.7)) = 3
        return true;
    }
    if (!json_string(f, b, sizeof b)) return false;
    const char* p = b;
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') ++p;
    const char* d = (*p == '-' || *p == '+') ? p + 1 : p;
    if (*d < '0' || *d > '9') return false;
    out = static_cast<double>(std::strtol(p, nullptr, 10));
    return true;
}

bool tz_individual_led_effect(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition&,
                              RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    std::uint8_t p[5];
    double led, color, level, duration;
    if (!object_of(in, o) || !led_number(o, led) || !member_word(o, "effect", kIndividualLedEffects, p[1]) ||
        !member_number(o, "color", color) || !member_number(o, "level", level) ||
        !member_number(o, "duration", duration))
        return false;
    p[0] = static_cast<std::uint8_t>(std::fmin(std::fmax(1, led), 7) - 1);
    p[2] = clamp_u8(color, 0, 255);
    p[3] = clamp_u8(level, 0, 100);
    p[4] = clamp_u8(duration, 0, 255);
    return ino_command(out, n, static_cast<std::uint8_t>(self.command_id), p, sizeof p);
}

// z2m sends energyReset whatever the value.
bool tz_energy_reset(std::string_view, const Value&, const TzConverter& self, const PreparedDefinition&,
                     RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    return ino_command(out, n, static_cast<std::uint8_t>(self.command_id), nullptr, 0);
}

// ledEffectComplete (0x24, INT8 notificationType) → notificationComplete. z2m's follow-up publish of "" is not made
// (the hub has no timed publish; deferred).
bool fz_led_effect_complete(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                            RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.empty()) return false;
    static constexpr const char* kLeds[] = {"LED_1", "LED_2", "LED_3", "LED_4", "LED_5", "LED_6", "LED_7"};
    const auto t = static_cast<std::int8_t>(msg.raw_body[0]);
    Value v{};
    v.type = ValueType::StringRef;
    v.str = t >= 0 && t <= 6 ? kLeds[t] : t == 16 ? "ALL_LEDS" : t == -1 ? "CONFIG_BUTTON_DOUBLE_PRESS" : "Unknown";
    out.put("notificationComplete", v);
    return true;
}

// ── Fan ─────────────────────────────────────────────────────────────
// tz.on_off: on / off / toggle (any case); also the Bool forms the hub stores.
int on_off_of(const Value& in) {
    if (in.type == ValueType::Bool) return in.b ? 1 : 0;
    if (in.type == ValueType::Uint) return in.u == 1 ? 1 : in.u == 0 ? 0 : -1;
    if (in.type == ValueType::Int) return in.i == 1 ? 1 : in.i == 0 ? 0 : -1;
    if (in.type != ValueType::StringRef || !in.str) return -1;
    char b[8];
    std::size_t i = 0;
    for (; in.str[i] && i + 1 < sizeof b; ++i) b[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(in.str[i])));
    if (in.str[i]) return -1;
    b[i] = '\0';
    if (!std::strcmp(b, "on") || !std::strcmp(b, "1") || !std::strcmp(b, "true")) return 1;
    if (!std::strcmp(b, "off") || !std::strcmp(b, "0") || !std::strcmp(b, "false")) return 0;
    if (!std::strcmp(b, "toggle")) return 2;
    return -1;
}
bool tz_fan_state(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                  std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const int cmd = on_off_of(in);
    if (cmd < 0 || out.size() < 3) return false;
    out[0] = 0x01;   // genOnOff on / off / toggle: no response → default response asked
    out[1] = 0x00;
    out[2] = static_cast<std::uint8_t>(cmd);
    n = 3;
    return true;
}
// moveToLevelWithOnOff {level: FAN_MODES[value], transtime 0xFFFF, optionsMask 0, optionsOverride 0}.
bool tz_fan_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                 std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    std::uint8_t level = 0;
    if (in.type != ValueType::StringRef || !in.str || !word_value(kFanModes, in.str, level) || out.size() < 8)
        return false;
    const std::uint8_t f[] = {0x01, 0x00, 0x04, level, 0xFF, 0xFF, 0x00, 0x00};
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
// speedToInt: low 1, medium 2, high 3, anything else 0.
int speed_of(JsonSpan obj, const char* key) {
    JsonSpan f{};
    char b[12];
    if (!json_member(obj, key, f) || !json_string(f, b, sizeof b)) return 0;
    return !std::strcmp(b, "low") ? 1 : !std::strcmp(b, "medium") ? 2 : !std::strcmp(b, "high") ? 3 : 0;
}
// z2m's sum, step by step: speed1 + time1 / 5 * 4 always; step k (2..5) while no earlier step stopped the list:
// speed_k * 64^(k-1) + time_k / 5 * 4 * 64^(k-1). The total goes out as UINT32 (herdsman refuses it outside
// 0..0xFFFFFFFF; a fraction is truncated). A time that is used and is no number is refused.
bool tz_breeze_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    if (!object_of(in, o)) return false;
    static constexpr const char* kSpeed[] = {"speed1", "speed2", "speed3", "speed4", "speed5"};
    static constexpr const char* kTime[] = {"time1", "time2", "time3", "time4", "time5"};
    double total = 0, unit = 1, t = 0;
    for (int k = 0; k < 5; ++k, unit *= 64) {
        const int s = speed_of(o, kSpeed[k]);
        if (k > 0 && s == 0) break;
        if (!member_number(o, kTime[k], t)) return false;
        total += s * unit;
        total += t / 5 * 4 * unit;
    }
    if (!(total >= 0 && total <= 4294967295.0) || out.size() < 12) return false;
    const auto v = static_cast<std::uint32_t>(std::trunc(total));
    const std::uint8_t f[] = {0x14, static_cast<std::uint8_t>(kInovelliMfgCode & 0xFF),
                              static_cast<std::uint8_t>(kInovelliMfgCode >> 8), 0x00, 0x02, 0x81, 0x00, 0x23,
                              static_cast<std::uint8_t>(v), static_cast<std::uint8_t>(v >> 8),
                              static_cast<std::uint8_t>(v >> 16), static_cast<std::uint8_t>(v >> 24)};
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}

bool uint_attr(const DecodedMessage& msg, const char* attr, std::uint64_t& v) {
    const Value* p = msg.payload.find(attr);
    if (!p) return false;
    if (p->type == ValueType::Uint) { v = p->u; return true; }
    if (p->type == ValueType::Bool) { v = p->b; return true; }
    return false;
}
bool fz_fan_state(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint64_t v = 0;
    if (!uint_attr(msg, "0", v)) return false;
    Value o{};
    o.type = ValueType::Bool;
    o.b = v == 1;   // z2m: onOff === 1 ? "ON" : "OFF"
    out.put("fan_state", o);
    return true;
}
// intToFanMode(currentLevel || 1).
bool fz_fan_mode(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint64_t v = 0;
    if (!uint_attr(msg, "0", v)) return false;
    if (v == 0) v = 1;
    Value o{};
    o.type = ValueType::StringRef;
    o.str = v == 4 ? "smart" : v >= 170 ? "high" : v >= 86 ? "medium" : "low";
    out.put("fan_mode", o);
    return true;
}
// breezeMode (0x0081) → breeze_mode {speed1, duration1, …, speed5, duration5}: 2 speed bits + 4 time bits (× 5 s)
// per step, step 1 lowest.
bool fz_breeze_mode(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint64_t raw = 0;
    if (!uint_attr(msg, "129", raw)) return false;
    static constexpr const char* kModes[] = {"off", "low", "medium", "high"};
    ZHC_PSRAM_BSS static char buf[256];   // 10 members: at most ~190 bytes; .bss
    int w = std::snprintf(buf, sizeof buf, "%c{", kJsonTextMark);
    for (int k = 0; k < 5 && w > 0 && static_cast<std::size_t>(w) < sizeof buf; ++k) {
        const unsigned word = static_cast<unsigned>((raw >> (6 * k)) & 0x3F);
        w += std::snprintf(buf + w, sizeof buf - static_cast<std::size_t>(w), "%s\"speed%d\":\"%s\",\"duration%d\":%u",
                           k ? "," : "", k + 1, kModes[word & 3], k + 1, (word >> 2) * 5);
    }
    if (w <= 0 || static_cast<std::size_t>(w) + 2 > sizeof buf) return false;
    buf[w++] = '}';
    buf[w] = '\0';
    Value o{};
    o.type = ValueType::StringRef;
    o.str = buf;
    out.put("breeze_mode", o);
    return true;
}

constexpr TzConverter ino_cmd_tz(const char* key, std::uint16_t cmd, ToZigbeeFn fn) {
    return TzConverter{.key = key, .cluster = "manuSpecificInovelli", .cluster_id = kInovelliClusterId,
                       .command_id = cmd, .fn = fn, .user_config = nullptr};
}
constexpr FzConverter ino_fz(const char* cluster, std::uint32_t types, std::uint16_t cmd, std::uint8_t ep,
                             Direction dir, FromZigbeeFn fn) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = cluster, .type_mask = types, .command_id = cmd,
                       .attr_id = WILDCARD_ATTR_ID, .endpoint = ep, .frame_flags_mask = 0, .frame_flags_value = 0,
                       .direction = dir, .fn = {.zcl_fn = fn}, .user_config = nullptr};
}
constexpr std::uint32_t kAttrTypes = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse);
constexpr TzConverter fan_tz(const char* key, const char* cluster, std::uint16_t cluster_id, std::uint8_t ep,
                             ToZigbeeFn fn) {
    return TzConverter{.key = key, .cluster = cluster, .cluster_id = cluster_id, .command_id = 0, .fn = fn,
                       .user_config = nullptr, .endpoint = ep};
}

}  // namespace

extern const TzConverter kTzInoLedEffect = ino_cmd_tz("led_effect", 0x01, &tz_led_effect);
extern const TzConverter kTzInoIndividualLedEffect = ino_cmd_tz("individual_led_effect", 0x03, &tz_individual_led_effect);
extern const TzConverter kTzInoEnergyReset = ino_cmd_tz("energy_reset", 0x02, &tz_energy_reset);
extern const FzConverter kFzInoLedEffectComplete = ino_fz("manuSpecificInovelli", type_bit(MessageType::Command), 0x24,
                                                          WILDCARD_ENDPOINT, Direction::ClientToServer,
                                                          &fz_led_effect_complete);

extern const TzConverter kTzInoFanStateEp1 = fan_tz("fan_state", "genOnOff", 0x0006, 1, &tz_fan_state);
extern const TzConverter kTzInoFanStateEp2 = fan_tz("fan_state", "genOnOff", 0x0006, 2, &tz_fan_state);
extern const TzConverter kTzInoFanModeEp1 = fan_tz("fan_mode", "genLevelCtrl", 0x0008, 1, &tz_fan_mode);
extern const TzConverter kTzInoFanModeEp2 = fan_tz("fan_mode", "genLevelCtrl", 0x0008, 2, &tz_fan_mode);
extern const TzConverter kTzInoBreezeModeEp1 = fan_tz("breezeMode", "manuSpecificInovelli", kInovelliClusterId, 1,
                                                      &tz_breeze_mode);
extern const TzConverter kTzInoBreezeModeEp2 = fan_tz("breezeMode", "manuSpecificInovelli", kInovelliClusterId, 2,
                                                      &tz_breeze_mode);
extern const FzConverter kFzInoFanStateEp1 = ino_fz("genOnOff", kAttrTypes, WILDCARD_CMD_ID, 1,
                                                    Direction::ServerToClient, &fz_fan_state);
extern const FzConverter kFzInoFanStateEp2 = ino_fz("genOnOff", kAttrTypes, WILDCARD_CMD_ID, 2,
                                                    Direction::ServerToClient, &fz_fan_state);
extern const FzConverter kFzInoFanModeEp1 = ino_fz("genLevelCtrl", kAttrTypes, WILDCARD_CMD_ID, 1,
                                                   Direction::ServerToClient, &fz_fan_mode);
extern const FzConverter kFzInoFanModeEp2 = ino_fz("genLevelCtrl", kAttrTypes, WILDCARD_CMD_ID, 2,
                                                   Direction::ServerToClient, &fz_fan_mode);
extern const FzConverter kFzInoBreezeModeEp1 = ino_fz("manuSpecificInovelli", kAttrTypes, WILDCARD_CMD_ID, 1,
                                                      Direction::ServerToClient, &fz_breeze_mode);
extern const FzConverter kFzInoBreezeModeEp2 = ino_fz("manuSpecificInovelli", kAttrTypes, WILDCARD_CMD_ID, 2,
                                                      Direction::ServerToClient, &fz_breeze_mode);

}  // namespace zhc::devices::inovelli
