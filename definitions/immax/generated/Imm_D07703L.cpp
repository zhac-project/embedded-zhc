// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Immax 07703L — auto-generated.
// Radiator valve
// z2m-source: immax.ts #07703L.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::immax {
namespace {
// z2m-source: v26.139.0 immax.ts 07703L is a Tuya TRV: legacy.tz.tuya_thermostat_current_heating_setpoint sends
// datapoint 2 (heatingSetpoint) = Math.round(value * 10) as a 4-byte value (assertNumber), and legacy.fz.etop_thermostat
// reads datapoint 2 back as value / 10 (W6-H3 fix 4; before, a ZCL setpoint write the valve does not take). Fix 5:
// every key through z2m's datapoints; the ZCL thermostat converters are gone.
// legacy convertDecimalValueTo4ByteHexArray: Number(v).toString(16).padStart(8, "0"), four 2-character chunks each
// parseInt(chunk, 16) into a Buffer byte — a negative value keeps its "-" inside a chunk ("-14" → 00 00 00 14).
// The fourth chunk is substring(6): every character left, so a value past 8 hex digits keeps its tail there.
bool tz_setpoint_dp(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    if (in.type == ValueType::Float) v = ::zhc::generic::float_as_decimal(in.f);   // 20.05 → 201 as z2m (F4-1)
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else return false;
    const double temp = std::floor(v * 10 + 0.5);   // JS Math.round
    std::uint8_t b[4];
    if (std::fabs(temp) > 9007199254740991.0 || out.size() < 13 || !::zhc::tuya::legacy_dp_value_bytes(temp, b)) return false;
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, 2, static_cast<std::uint8_t>(TuyaDpType::Numeric), 0x00, 0x04,
                              b[0], b[1], b[2], b[3]};
    std::memcpy(out.data(), f, sizeof f);
    out_size = sizeof f;
    return true;
}
// One datapoint in a setData frame: fc, tsn (patched), cmd 0x00, seq 0x0001, dp, type, length, data.
bool put_dp_frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t dp, TuyaDpType type, std::uint8_t v) {
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, dp, static_cast<std::uint8_t>(type), 0x00, 0x01, v};
    if (out.size() < sizeof f) return false;
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
// The house rule on ZHAC's binary exposes (child_lock, away_mode): true / 1 / 1.0 / "1" = the on word.
const char* word_of(const Value& in, const char* on, const char* off) {
    if (in.type == ValueType::Bool) return in.b ? on : off;
    if ((in.type == ValueType::Uint && in.u <= 1) || (in.type == ValueType::Int && (in.i == 0 || in.i == 1)))
        return (in.type == ValueType::Uint ? in.u : static_cast<std::uint64_t>(in.i)) ? on : off;
    if (in.type == ValueType::Float && (in.f == 0.0f || in.f == 1.0f)) return in.f == 1.0f ? on : off;
    if (in.type != ValueType::StringRef || !in.str) return "";
    if (!std::strcmp(in.str, "1")) return on;
    if (!std::strcmp(in.str, "0")) return off;
    return in.str;
}
// z2m-source: v26.139.0 legacy.ts etop_thermostat_system_mode: "off" → DP1 false; "heat" → DP1 true, 500 ms, then DP4
// enum 0 (manual); "auto" → DP1 true, then DP4 enum 2; any other value sends nothing (W6-H3 fix 5).
bool tz_system_mode_dp(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    const bool off = !std::strcmp(in.str, "off"), heat = !std::strcmp(in.str, "heat"), aut = !std::strcmp(in.str, "auto");
    if (!off && !heat && !aut) return false;
    if (ctx.tz_frame == 0) {
        if (!off) ctx.tz_frames_after = 1;
        return put_dp_frame(out, n, 1, TuyaDpType::Bool, off ? 0 : 1);
    }
    if (off || ctx.tz_frame > 1) return false;
    ctx.tz_gap_ms = 500;   // z2m: await utils.sleep(500) between the two datapoints (W6-H4)
    return put_dp_frame(out, n, 4, TuyaDpType::Enum, heat ? 0 : 2);
}
// etop_thermostat_away_mode: "ON" → DP1 true, then DP4 enum 1 (away); "OFF" → DP4 enum 0; anything else nothing.
bool tz_away_mode_dp(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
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
// tuya_thermostat_child_lock: DP7 bool value === "LOCK" (any other value sends false).
bool tz_child_lock_dp(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    return put_dp_frame(out, n, 7, TuyaDpType::Bool, !std::strcmp(word_of(in, "LOCK", "UNLOCK"), "LOCK"));
}
constexpr TzConverter kTzSystemModeDp_D07703L{
    .key = "system_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_system_mode_dp, .user_config = nullptr };
constexpr TzConverter kTzAwayModeDp_D07703L{
    .key = "away_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_away_mode_dp, .user_config = nullptr };
constexpr TzConverter kTzChildLockDp_D07703L{
    .key = "child_lock", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_child_lock_dp, .user_config = nullptr };
// legacy.fz.etop_thermostat (the message's first datapoint only, as firstDpValue): DP1 false → system_mode off; DP7
// child lock; DP2 setpoint / 10; DP3 local temperature / 10; DP4 mode 0 manual (heat, away off) / 1 away (heat,
// away on) / 2 auto, with preset none / away; DP13 error bits (six keys, battery_low = bit 4); DP14 running state.
// Exposed binary keys publish true / false; checked against z2m's converter with fzoracle.js (fix 6).
bool fz_etop_d07703l(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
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
    if (r.dp_id >= 101 && r.dp_id <= 107) return false;   // weekly schedule
    switch (r.dp_id) {
        case 1: if (v == 0) str("system_mode", "off"); return true;
        case 7: return boo("child_lock", v != 0);
        case 2: return tenth("current_heating_setpoint");
        case 3: return tenth("local_temperature");
        case 4:
            if (v > 2) return true;   // z2m logs it, publishes nothing
            str("system_mode", v == 2 ? "auto" : "heat");
            str("preset", v == 1 ? "away" : "none");
            return boo("away_mode", v == 1);
        case 13: {   // etopErrorStatus: bits 0..5, the ON / OFF words z2m publishes; battery_low a Bool
            static constexpr const char* kBits[] = {"high_temperature", "low_temperature", "internal_sensor_error",
                                                    "external_sensor_error", nullptr, "device_offline"};
            for (unsigned b = 0; b < 6; ++b)
                if (kBits[b]) str(kBits[b], (v & (1u << b)) ? "ON" : "OFF");
            return boo("battery_low", (v & (1u << 4)) != 0);
        }
        case 14: return str("running_state", v ? "heat" : "idle");
        default: return true;   // claimed: z2m's converter publishes nothing for it (no dp_N diagnostic key)
    }
}
constexpr FzConverter kFzEtop_D07703L{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_etop_d07703l }, .user_config = nullptr };
constexpr TzConverter kTzSetpointDp_D07703L{
    .key = "current_heating_setpoint", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_setpoint_dp, .user_config = nullptr };
const FzConverter* const kFz_D07703L[] = {
    &kFzEtop_D07703L,
};
const TzConverter* const kTz_D07703L[] = {
    &kTzSetpointDp_D07703L, &kTzSystemModeDp_D07703L, &kTzAwayModeDp_D07703L, &kTzChildLockDp_D07703L,
};
constexpr const char* kModels_D07703L[] = { "losfena", "TS0601" };
constexpr const char* kManus_D07703L[] = { "_TZE200_wlosfena" };
}  // namespace


// --- auto-generated by emit_expose_bindings.py ---
// z2m immax.ts 07703L exposes (W6-H3 fix 5): battery_low, child_lock, away_mode, climate (setpoint 5..35 / 0.5,
// local temperature, system_mode off / heat / auto, running_state idle / heat).
constexpr const char* kSystemModes_D07703L[] = {"off", "heat", "auto"};
constexpr const char* kRunning_D07703L[] = {"idle", "heat"};
constexpr Expose kAutoExposes[] = {
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"away_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSystemModes_D07703L, sizeof(kSystemModes_D07703L) / sizeof(kSystemModes_D07703L[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kRunning_D07703L, sizeof(kRunning_D07703L) / sizeof(kRunning_D07703L[0])},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_dae2f7da3bcf;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_D07703L[] = { {"losfena", nullptr} };
extern const PreparedDefinition kDef_D07703L{
    .zigbee_models=kModels_D07703L, .zigbee_models_count=sizeof(kModels_D07703L)/sizeof(kModels_D07703L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_D07703L, .manufacturer_names_count=sizeof(kManus_D07703L)/sizeof(kManus_D07703L[0]),
    .model="07703L", .vendor="Immax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07703L, .from_zigbee_count=sizeof(kFz_D07703L)/sizeof(kFz_D07703L[0]),
    .to_zigbee=kTz_D07703L, .to_zigbee_count=sizeof(kTz_D07703L)/sizeof(kTz_D07703L[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDef_D07703L, .fingerprints_count=sizeof(kAnyManu_kDef_D07703L)/sizeof(kAnyManu_kDef_D07703L[0]),
};


}  // namespace zhc::devices::immax
