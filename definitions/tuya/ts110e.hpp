// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya TS110E dimmers (z2m TS110E_1gang_2, TS110E_2gang_2, TS110E_2gang_1, QS-Zigbee-D04, EKAC-T3095Z):
//   kFzTuyaTs110e            — tuya.fz.TS110E: genLevelCtrl 0xFC03 / 0xFC04 (0-1000) → min_brightness /
//                              max_brightness 1-255, 0xF000 (0-1000) → brightness 0-255 (mapNumberRange, rounded).
//   kFz/kTzTuyaTs110eLightType — tuya.fz.TS110E_light_type / tuya.tz.TS110E_options: 0xFC02 uint8
//                              {led 0, incandescent 1, halogen 2}.
//   kTzTuyaTs110eMin/MaxBrightness — tuya.tz.TS110E_options: 0xFC03 / 0xFC04 uint16 = map(1-255 → 0-1000).
//   kTzTuyaTs110eBrightness  — tuya.tz.TS110E_onoff_brightness, brightness: genLevelCtrl moveToLevelTuya (0xF0)
//                              {level = map(0-254 → 0-1000) u16, transtime 100 u16}; while the kept state is OFF
//                              and the kept brightness is within 1 of the new one, genOnOff on instead (z2m: the
//                              light ignores moveToLevelTuya to its own level). `state` alone is plain on / off.
//   kTzTuyaTs110eCountdown   — tzLocal.ts110eCountdown: genOnOff tuyaCountdown (0xF0) {u32 LE seconds}.
//   kTzTuyaTs110eLight       — tuya.tz.TS110E_light_onoff_brightness (TS110E_1gang_1, TS110E_2gang_1): the generic state / brightness writers
//                              (kTzOnOff, kTzBrightness, which must follow it in to_zigbee: they combine state + brightness of one message),
//                              with z2m's extra genOnOff `on` before them (one frame before) when the message has state "ON" or a
//                              brightness above 1 ("does not turn off with physical press otherwise", z2m#15902).
// Header-only, as tuya/scene_button.hpp: its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: lib/tuya.ts TS110E / TS110E_light_type / TS110E_options / TS110E_onoff_brightness,
//             tuya.ts #TS110E_1gang_2 (tzLocal.ts110eCountdown).

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"   // value_as_bool
#include "zhc/runtime/dispatch.hpp"

namespace zhc::tuya {

// utils.mapNumberRange(value, fromLow, fromHigh, toLow, toHigh) with precision 0.
inline long ts110e_map(double v, double fl, double fh, double tl, double th) {
    return std::lround(tl + (v - fl) * (th - tl) / (fh - fl));
}

inline bool fz_tuya_ts110e(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    struct Row { const char* attr; const char* key; double tl, th; };
    static constexpr Row kRows[] = {
        {"64515", "min_brightness", 1, 255}, {"64516", "max_brightness", 1, 255}, {"61440", "brightness", 0, 255} };
    bool any = false;
    for (const Row& r : kRows) {
        const Value* v = msg.payload.find(r.attr);
        if (!v || v->type != ValueType::Uint) continue;
        Value o{}; o.type = ValueType::Uint;
        o.u = static_cast<std::uint64_t>(ts110e_map(static_cast<double>(v->u), 0, 1000, r.tl, r.th));
        out.put(r.key, o);
        any = true;
    }
    return any;
}
inline constexpr FzConverter kFzTuyaTs110e{
    .family = FrameFamily::Zcl, .cluster = "genLevelCtrl",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = &fz_tuya_ts110e }, .user_config = nullptr };

inline constexpr ::zhc::generic::ZclWriteLookup kTs110eLightTypeLut[] = { {"led", 0}, {"incandescent", 1}, {"halogen", 2} };
inline constexpr ::zhc::generic::ZclAttrRow kTs110eLightTypeRows[] = { {0xFC02, "light_type", 1, kTs110eLightTypeLut, 3} };
inline constexpr ::zhc::generic::ZclAttrMap kTs110eLightTypeMap{kTs110eLightTypeRows, 1};
inline constexpr ::zhc::generic::ZclWriteSpec kTs110eLightTypeSpec{"light_type", 0xFC02, 0x20, 0, kTs110eLightTypeLut, 3, ::zhc::generic::kZclWriteParseInt};
inline constexpr FzConverter kFzTuyaTs110eLightType = ::zhc::generic::zcl_attr_fz("genLevelCtrl", &kTs110eLightTypeMap);
inline constexpr TzConverter kTzTuyaTs110eLightType = ::zhc::generic::zcl_write_tz("genLevelCtrl", 0x0008, &kTs110eLightTypeSpec);

inline bool ts110e_number(const Value& v, double& d) {
    if (v.type == ValueType::Uint) { d = static_cast<double>(v.u); return true; }
    if (v.type == ValueType::Int) { d = static_cast<double>(v.i); return true; }
    if (v.type == ValueType::Float) { d = v.f; return true; }
    return false;
}
// Write attributes [fc, tsn, 0x02, attr lo hi, 0x21, value lo hi]; user_config = the attribute id.
inline constexpr std::uint16_t kTs110eMinBrightnessAttr = 0xFC03;
inline constexpr std::uint16_t kTs110eMaxBrightnessAttr = 0xFC04;
inline bool tz_tuya_ts110e_limit(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition&,
                                 RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    double d = 0;
    if (!ts110e_number(v, d) || out.size() < 8) return false;
    const std::uint16_t attr = *static_cast<const std::uint16_t*>(self.user_config);
    const long raw = ts110e_map(d, 1, 255, 0, 1000);
    if (raw < 0 || raw > 0xFFFF) return false;
    out[0] = 0x10; out[1] = 0x00; out[2] = 0x02;   // profile-wide write attributes
    out[3] = static_cast<std::uint8_t>(attr & 0xFF); out[4] = static_cast<std::uint8_t>(attr >> 8); out[5] = 0x21;
    out[6] = static_cast<std::uint8_t>(raw & 0xFF); out[7] = static_cast<std::uint8_t>(raw >> 8);
    n = 8;
    return true;
}
inline constexpr TzConverter kTzTuyaTs110eMinBrightness{ .key = "min_brightness", .cluster = "genLevelCtrl",
    .cluster_id = 0x0008, .command_id = 0x02, .fn = &tz_tuya_ts110e_limit,
    .user_config = &kTs110eMinBrightnessAttr };
inline constexpr TzConverter kTzTuyaTs110eMaxBrightness{ .key = "max_brightness", .cluster = "genLevelCtrl",
    .cluster_id = 0x0008, .command_id = 0x02, .fn = &tz_tuya_ts110e_limit,
    .user_config = &kTs110eMaxBrightnessAttr };

// The kept text of `key`, suffixed with the write's endpoint label when the definition maps endpoints (z2m reads
// state_l<ID> / brightness_l<ID> when the state has such keys).
inline bool ts110e_kept(const PreparedDefinition& def, const RuntimeContext& ctx, const char* key, char (&buf)[48]) {
    if (!ctx.state_text) return false;
    char k[32];
    const char* name = key;
    for (std::size_t i = 0; ctx.tz_endpoint && i < def.endpoint_map_count; ++i)
        if (def.endpoint_map[i].endpoint == ctx.tz_endpoint) {
            std::snprintf(k, sizeof k, "%s_%s", key, def.endpoint_map[i].label);
            name = k;
        }
    if (!ctx.state_text(ctx.device_index, name, buf, sizeof buf)) return false;
    buf[sizeof buf - 1] = '\0';
    return true;
}
inline bool tz_tuya_ts110e_brightness(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition& def,
                                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    double b = 0;
    if (!ts110e_number(v, b) || out.size() < 7) return false;
    char st[48], br[48];
    Value kept_state{}; kept_state.type = ValueType::StringRef; kept_state.str = st;   // the hub keeps a switch as "1" / "0"
    bool on = true;
    if (ts110e_kept(def, ctx, "state", st) && ::zhc::tuya::value_as_bool(binary_input(kept_state), on) && !on &&
        ts110e_kept(def, ctx, "brightness", br)) {
        char* end = nullptr;
        const double kept = std::strtod(br, &end);
        if (end != br && std::fabs(static_cast<double>(ts110e_map(b, 0, 254, 0, 254)) - kept) <= 1) {
            ctx.tz_cluster_override = 0x0006;
            out[0] = 0x01; out[1] = 0x00; out[2] = 0x01;   // genOnOff on
            n = 3;
            return true;
        }
    }
    const long level = ts110e_map(b, 0, 254, 0, 1000);
    if (level < 0 || level > 0xFFFF) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0xF0;   // moveToLevelTuya
    out[3] = static_cast<std::uint8_t>(level & 0xFF); out[4] = static_cast<std::uint8_t>(level >> 8);
    out[5] = 100; out[6] = 0;                      // transtime 100
    n = 7;
    return true;
}
inline constexpr TzConverter kTzTuyaTs110eBrightness{ .key = "brightness", .cluster = "genLevelCtrl",
    .cluster_id = 0x0008, .command_id = 0xF0, .fn = &tz_tuya_ts110e_brightness, .user_config = nullptr };

inline bool tz_tuya_ts110e_countdown(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                                     RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    double d = 0;
    if (!ts110e_number(v, d) || d < 0 || d > 4294967295.0 || out.size() < 7) return false;
    const auto s = static_cast<std::uint32_t>(d);
    out[0] = 0x01; out[1] = 0x00; out[2] = 0xF0;   // genOnOff tuyaCountdown
    for (int i = 0; i < 4; ++i) out[3 + i] = static_cast<std::uint8_t>(s >> (8 * i));
    n = 7;
    return true;
}
inline constexpr TzConverter kTzTuyaTs110eCountdown{ .key = "countdown", .cluster = "genOnOff",
    .cluster_id = 0x0006, .command_id = 0xF0, .fn = &tz_tuya_ts110e_countdown, .user_config = nullptr };

// z2m `message.state === "ON"`: the hub writes a Bool, 0 / 1 or the words (value_as_bool); anything else is not ON.
inline bool ts110e_is_on(const Value& v) {
    bool on = false;
    return ::zhc::tuya::value_as_bool(binary_input(v), on) && on;
}
// tuya.tz.TS110E_light_onoff_brightness (lib/tuya.ts:3563-3573): `if (message.state === "ON" || (typeof message.brightness === "number" &&
// message.brightness > 1)) entity.command("genOnOff", "on")`, then tz.light_onoff_brightness. A wildcard converter, listed before the generic
// writers: for the keys state / brightness it asks them for the main frame (the generic writers see their own converter, so their state +
// brightness combining works) and adds the extra `on` as the frame before (RuntimeContext::tz_frame 1). z2m reads the message, so the look
// covers every key of it (tz_message), not only the one being written.
inline bool tz_tuya_ts110e_light(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition& def,
                                 RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (ctx.tz_frame == 1) {   // the extra genOnOff `on`
        if (out.size() < 3) return false;
        out[0] = 0x11; out[1] = 0x00; out[2] = 0x01;
        n = 3;
        ctx.tz_cluster_override = 0x0006;
        return true;
    }
    const bool state = key == "state";
    if (!state && key != "brightness") return false;
    bool on_first = false;
    auto look = [&on_first](std::string_view k, const Value& val) {
        double d = 0;
        if (k == "state") on_first = on_first || ts110e_is_on(val);
        else if (k == "brightness") on_first = on_first || (ts110e_number(val, d) && d > 1);
    };
    look(key, v);
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count; ++i)
        if (ctx.tz_message[i].key) look(ctx.tz_message[i].key, ctx.tz_message[i].value);
    const TzConverter& gen = state ? ::zhc::generic::kTzOnOff : ::zhc::generic::kTzBrightness;
    if (!gen.fn(key, v, gen, def, ctx, out, n)) return false;
    if (ctx.tz_cluster_override == 0xFFFF) ctx.tz_cluster_override = gen.cluster_id;   // state: genOnOff, brightness: genLevelCtrl
    if (ctx.tz_frame == 0 && on_first) ctx.tz_frames_before = 1;
    return true;
}
inline constexpr TzConverter kTzTuyaTs110eLight{ .key = nullptr, .cluster = "genLevelCtrl", .cluster_id = 0x0008,
    .command_id = 0x04, .fn = &tz_tuya_ts110e_light, .user_config = nullptr };

}  // namespace zhc::tuya
