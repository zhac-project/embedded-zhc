// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// ETOP HT-08 / HT-10 (z2m tuya.ts #HT-08, #HT-10): z2m's legacy `etop_thermostat` converters, ported from lib/legacy.ts.
//   kFz          fromZigbee.etop_thermostat (lib/legacy.ts:2329-2376), the FIRST datapoint of a message only (firstDpValue):
//                  DP1  bool   -> system_mode "off" when false, nothing when true (heat / auto come from DP4)
//                  DP2  value  -> current_heating_setpoint (/10)     DP3 value -> local_temperature (/10)
//                  DP4  enum   -> 0 manual: system_mode heat, away_mode false, preset none; 1 away: heat, true, away; 2 auto: auto, false, none;
//                                 any other value publishes nothing
//                  DP7  bool   -> child_lock (true = locked)
//                  DP13 bitmap -> six error flags (bit 0 high_temperature .. bit 5 device_offline; the ON / OFF words) and battery_low = bit 4 (Bool)
//                  DP14        -> running_state (heat when non-zero, else idle)
//                  DP101..107 (weekly schedule) and every other datapoint publish nothing.
//   kTz          toZigbee etop_thermostat_system_mode / _away_mode (lib/legacy.ts:5279-5313), tuya_thermostat_child_lock (:5395-5399) and
//                tuya_thermostat_current_heating_setpoint (:5419-5425):
//                  system_mode off  -> DP1 false;   heat -> DP1 true, 500 ms, DP4 enum 0;   auto -> DP1 true, 500 ms, DP4 enum 2
//                  away_mode   ON   -> DP1 true, 500 ms, DP4 enum 1;   OFF -> DP4 enum 0
//                  child_lock  -> DP7 bool;   current_heating_setpoint -> DP2 value Math.round(v * 10)
//                The second frame of a two-frame write is the frame AFTER the main one (tz_frames_after) with tz_gap_ms = 500: the sender sends
//                it only when the DP1 frame went (z2m awaits it and throws before DP4), and waits the gap before it (tz_send.hpp).
// Not ported (the hub has no object values): the `weekly_schedule` of the schedule converters (DP101-107), in no expose of either model.
// Header-only: HT-08 and HT-10 differ only in their expose list. (Immax 07703L carries a private copy of the same converters.)
// z2m-source: lib/legacy.ts etop_thermostat / etop_thermostat_system_mode / etop_thermostat_away_mode; tuya.ts #HT-08, #HT-10.

#include <cmath>
#include <cstdint>
#include <cstring>

#include "definitions/_generic/zcl_extend.hpp"   // float_as_decimal
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::tuya::etop {

// One datapoint in a setData frame: fc, tsn (patched), cmd 0x00, seq 0x0001, dp, type, length, data.
inline bool put_dp_frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t dp, TuyaDpType type, std::uint8_t v) {
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, dp, static_cast<std::uint8_t>(type), 0x00, 0x01, v};
    if (out.size() < sizeof f) return false;
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}

// ZHAC's binary exposes (child_lock, away_mode) publish true / false: true / 1 / "1" is the on word, false / 0 / "0" the off word, and the
// word of z2m's own text ("LOCK" / "UNLOCK", "ON" / "OFF") is the same. Anything else: "".
inline const char* word_of(const Value& in, const char* on, const char* off) {
    if (in.type == ValueType::Bool) return in.b ? on : off;
    if ((in.type == ValueType::Uint && in.u <= 1) || (in.type == ValueType::Int && (in.i == 0 || in.i == 1)))
        return (in.type == ValueType::Uint ? in.u : static_cast<std::uint64_t>(in.i)) ? on : off;
    if (in.type == ValueType::Float && (in.f == 0.0f || in.f == 1.0f)) return in.f == 1.0f ? on : off;
    if (in.type != ValueType::StringRef || !in.str) return "";
    if (!std::strcmp(in.str, "1")) return on;
    if (!std::strcmp(in.str, "0")) return off;
    return in.str;
}

// etop_thermostat_system_mode: any other word sends nothing (z2m's switch has no default).
inline bool tz_system_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                           std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    const bool off = !std::strcmp(in.str, "off"), heat = !std::strcmp(in.str, "heat"), aut = !std::strcmp(in.str, "auto");
    if (!off && !heat && !aut) return false;
    if (ctx.tz_frame == 0) {
        if (!off) ctx.tz_frames_after = 1;
        return put_dp_frame(out, n, 1, TuyaDpType::Bool, off ? 0 : 1);
    }
    if (off || ctx.tz_frame > 1) return false;
    ctx.tz_gap_ms = 500;   // z2m: await utils.sleep(500) between the two datapoints
    return put_dp_frame(out, n, 4, TuyaDpType::Enum, heat ? 0 : 2);
}

// etop_thermostat_away_mode: ON -> DP1 true, 500 ms, DP4 enum 1 (away); OFF -> DP4 enum 0 (manual); anything else nothing.
inline bool tz_away_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                         std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const char* w = word_of(in, "ON", "OFF");
    const bool on = !std::strcmp(w, "ON"), offw = !std::strcmp(w, "OFF");
    if (!on && !offw) return false;
    if (offw) return ctx.tz_frame == 0 && put_dp_frame(out, n, 4, TuyaDpType::Enum, 0);
    if (ctx.tz_frame == 0) { ctx.tz_frames_after = 1; return put_dp_frame(out, n, 1, TuyaDpType::Bool, 1); }
    if (ctx.tz_frame != 1) return false;
    ctx.tz_gap_ms = 500;   // utils.sleep(500), as system_mode
    return put_dp_frame(out, n, 4, TuyaDpType::Enum, 1);
}

// tuya_thermostat_child_lock: DP7 bool `value === "LOCK"`. A word that is neither form is refused (z2m would send false = unlocked).
inline bool tz_child_lock(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                          std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const char* w = word_of(in, "LOCK", "UNLOCK");
    const bool lock = !std::strcmp(w, "LOCK");
    if (!lock && std::strcmp(w, "UNLOCK") != 0) return false;
    return put_dp_frame(out, n, 7, TuyaDpType::Bool, lock);
}

// tuya_thermostat_current_heating_setpoint: DP2 value Math.round(v * 10), as the 4 bytes of legacy convertDecimalValueTo4ByteHexArray.
inline bool tz_setpoint(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                        std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    if (in.type == ValueType::Float) v = ::zhc::generic::float_as_decimal(in.f);   // 20.05 -> 201 as z2m
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else return false;
    const double temp = std::floor(v * 10 + 0.5);   // JS Math.round
    std::uint8_t b[4];
    if (std::fabs(temp) > 9007199254740991.0 || out.size() < 13 || !::zhc::tuya::legacy_dp_value_bytes(temp, b)) return false;
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, 2, static_cast<std::uint8_t>(TuyaDpType::Numeric), 0x00, 0x04, b[0], b[1], b[2], b[3]};
    std::memcpy(out.data(), f, sizeof f);
    out_size = sizeof f;
    return true;
}

// etop_thermostat (fz): the first datapoint of the message only. Exposed binary keys publish true / false.
inline bool fz_etop(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (dps.empty()) return false;
    const TuyaDpRecord& r = dps[0];
    std::uint64_t v = 0;
    for (std::uint8_t b : r.value) v = (v << 8) | b;
    auto str = [&](const char* k, const char* w) { Value x{}; x.type = ValueType::StringRef; x.str = w; return out.put(k, x); };
    auto boo = [&](const char* k, bool b) { Value x{}; x.type = ValueType::Bool; x.b = b; return out.put(k, x); };
    auto tenth = [&](const char* k) {
        Value x{}; x.type = ValueType::Float;
        x.f = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(v))) / 10.0f;
        return out.put(k, x);
    };
    if (r.dp_id >= 101 && r.dp_id <= 107) return false;   // weekly schedule (not ported)
    switch (r.dp_id) {
        case 1: if (v == 0) str("system_mode", "off"); return true;
        case 7: return boo("child_lock", v != 0);
        case 2: return tenth("current_heating_setpoint");
        case 3: return tenth("local_temperature");
        case 4:
            if (v > 2) return true;   // z2m logs "Preset N is not recognized", publishes nothing
            str("system_mode", v == 2 ? "auto" : "heat");
            str("preset", v == 1 ? "away" : "none");
            return boo("away_mode", v == 1);
        case 13: {   // etopErrorStatus: bits 0..5, the ON / OFF words z2m publishes; battery_low (bit 4) a Bool
            static constexpr const char* kBits[] = {"high_temperature", "low_temperature", "internal_sensor_error",
                                                    "external_sensor_error", nullptr, "device_offline"};
            for (unsigned b = 0; b < 6; ++b)
                if (kBits[b]) str(kBits[b], (v & (1u << b)) ? "ON" : "OFF");
            return boo("battery_low", (v & (1u << 4)) != 0);
        }
        case 14: return str("running_state", v ? "heat" : "idle");
        default: return true;   // claimed: z2m publishes nothing for it (no dp_N key)
    }
}

inline constexpr FzConverter kFz{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_etop }, .user_config = nullptr };
inline constexpr TzConverter kTzSystemMode{
    .key = "system_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_system_mode, .user_config = nullptr };
inline constexpr TzConverter kTzAwayMode{
    .key = "away_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_away_mode, .user_config = nullptr };
inline constexpr TzConverter kTzChildLock{
    .key = "child_lock", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_child_lock, .user_config = nullptr };
inline constexpr TzConverter kTzSetpoint{
    .key = "current_heating_setpoint", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_setpoint, .user_config = nullptr };

// The MCU clock request (cmd 0x24) is answered by kFzTuyaMcuSyncTime in the epoch tuya::time_start() names (2000 for both models).
inline const FzConverter* const kFzList[] = {&kFzTuyaMcuSyncTime, &kFz};
inline const TzConverter* const kTzList[] = {&kTzSystemMode, &kTzAwayMode, &kTzChildLock, &kTzSetpoint};

}  // namespace zhc::tuya::etop
