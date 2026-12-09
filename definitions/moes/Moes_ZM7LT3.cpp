// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes ZM7LT3 three-phase energy meter with CT clamps (TS0601 _TZE284_cf4b5ktf / _TZE28C1000000_cf4b5ktf).
// z2m: tuyaBase({dp: true, queryOnConfigure: true, queryIntervalSeconds: 60}) + Zosung transmit cluster.
//   DP1 energy, DP2 produced_energy, DP51 combined_energy, DP49 ac_frequency, DP53 power_factor (all / 100);
//   DP9 power, DP47 power_reactive, DP48 power_apparent (raw).
//   DP6 / 7 / 8 phase L1 / L2 / L3 (moesThreePhaseData): 18 bytes, [0] 0x02, [1] 0x0F, voltage u16 BE / 10,
//   current u24 / 1000, power u24, reactive u24, apparent u24, power factor u8 / 100, [17] sign flags (bit 0
//   current, bit 1 power, bit 2 reactive power negative); any other shape publishes nothing.
//   DP10 alarm_status (moesMeterAlarmStatus): 0 "normal", else the set alarms joined by ", " (over_current_alarm
//   bit 0, over_voltage_alarm bit 2, under_voltage_alarm bit 3, unknown_fault_bits_0x<rest>).
//   DP17 alarm settings: 4-byte records [id, enabled, value u16 BE] -> over_current_threshold (id 1),
//   over_voltage_threshold (id 3), under_voltage_threshold (id 4), plus alarm_settings_raw (upper-case hex).
//   A threshold write (integer within 1..63 A / 230..300 V / 90..190 V) rewrites its record in the last
//   alarm_settings_raw the hub holds and sends DP17 back — refused until a DP17 report has been seen, as z2m.
//   clear_energy "press" -> DP20 true; refresh_measurements "press" -> DP44 enum 1.
// Deferred: the segmented 0xED00 transport (moesMeterSegments: the meter can push its datapoints in
//   chunks that z2m reassembles, answering each chunk — the library has no reassembly for this meter, as
//   for ZM6LT1); the 60 s datapoint query (queryIntervalSeconds — no periodic query in the hub); the
//   mcuVersionRequest tuyaBase sends at configure.
// z2m-source: moes.ts #ZM7LT3
#include <cstdio>
#include <cstring>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::moes {
namespace {
namespace t = ::zhc::tuya;

struct PhaseKeys { const char* v; const char* i; const char* p; const char* q; const char* s; const char* pf; };
constexpr PhaseKeys kL1{ "voltage_l1", "current_l1", "power_l1", "power_reactive_l1", "power_apparent_l1", "power_factor_l1" };
constexpr PhaseKeys kL2{ "voltage_l2", "current_l2", "power_l2", "power_reactive_l2", "power_apparent_l2", "power_factor_l2" };
constexpr PhaseKeys kL3{ "voltage_l3", "current_l3", "power_l3", "power_reactive_l3", "power_apparent_l3", "power_factor_l3" };

void put_num(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f; out.put(key, v);
}
std::uint32_t u24(const std::uint8_t* b) { return (std::uint32_t(b[0]) << 16) | (std::uint32_t(b[1]) << 8) | b[2]; }

bool expand_phase(const t::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* k = static_cast<const PhaseKeys*>(e.expand_cfg);
    if (!k || raw.type != ValueType::BytesRef || raw.bytes.size() != 18) return false;
    const std::uint8_t* b = raw.bytes.data();
    if (b[0] != 0x02 || b[1] != 0x0F) return false;
    const std::uint8_t flags = b[17];
    put_num(out, k->v, static_cast<float>((std::uint32_t(b[2]) << 8) | b[3]) / 10.0f);
    put_num(out, k->i, static_cast<float>(u24(b + 4)) / 1000.0f * ((flags & 0x01) ? -1.0f : 1.0f));
    put_num(out, k->p, static_cast<float>(u24(b + 7)) * ((flags & 0x02) ? -1.0f : 1.0f));
    put_num(out, k->q, static_cast<float>(u24(b + 10)) * ((flags & 0x04) ? -1.0f : 1.0f));
    put_num(out, k->s, static_cast<float>(u24(b + 13)));
    put_num(out, k->pf, static_cast<float>(b[16]) / 100.0f);
    return true;
}

bool expand_alarm_status(const t::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t n = 0;
    if (raw.type == ValueType::Uint) n = static_cast<std::int64_t>(raw.u);
    else if (raw.type == ValueType::Int) n = raw.i;
    else return false;
    if (n < 0) return false;
    const std::uint32_t bits = static_cast<std::uint32_t>(n);
    char buf[128];
    std::size_t off = 0;
    auto add = [&](const char* s) {
        const int w = std::snprintf(buf + off, sizeof(buf) - off, "%s%s", off ? ", " : "", s);
        if (w > 0 && off + static_cast<std::size_t>(w) < sizeof(buf)) off += static_cast<std::size_t>(w);
    };
    if (bits == 0) add("normal");
    if (bits & 0x01) add("over_current_alarm");
    if (bits & 0x04) add("over_voltage_alarm");
    if (bits & 0x08) add("under_voltage_alarm");
    if (const std::uint32_t unknown = bits & ~0x0Du) {
        char u[40];
        std::snprintf(u, sizeof(u), "unknown_fault_bits_0x%x", static_cast<unsigned>(unknown));
        add(u);
    }
    const char* s = ctx.alloc_str(buf, off);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

struct Threshold { const char* key; std::uint8_t id; std::uint16_t min, max; };
constexpr Threshold kThresholds[] = {
    {"over_current_threshold", 1, 1, 63}, {"over_voltage_threshold", 3, 230, 300}, {"under_voltage_threshold", 4, 90, 190} };

bool expand_alarm_settings(const t::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    const auto b = raw.bytes;
    char hex[2 * 32 + 1];
    if (b.size() > 32) return false;
    for (std::size_t i = 0; i < b.size(); ++i) std::snprintf(hex + 2 * i, 3, "%02X", b[i]);
    const char* s = ctx.alloc_str(hex, 2 * b.size());
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put("alarm_settings_raw", v);
    if (b.empty() || b.size() % 4 != 0) return true;
    for (std::size_t o = 0; o < b.size(); o += 4) {
        for (const Threshold& th : kThresholds) {
            if (th.id != b[o]) continue;
            Value n{}; n.type = ValueType::Uint; n.u = (std::uint32_t(b[o + 2]) << 8) | b[o + 3];
            out.put(th.key, n);
        }
    }
    return true;
}

struct cfg {
    static constexpr t::TuyaDpMapEntry e[] = {
        t::dp::numeric(1, "energy", 100),
        t::dp::numeric(2, "produced_energy", 100),
        t::dp::numeric(9, "power"),
        t::dp::numeric(47, "power_reactive"),
        t::dp::numeric(48, "power_apparent"),
        t::dp::numeric(49, "ac_frequency", 100),
        t::dp::numeric(51, "combined_energy", 100),
        t::dp::numeric(53, "power_factor", 100),
        { 6, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_phase, &kL1 },
        { 7, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_phase, &kL2 },
        { 8, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_phase, &kL3 },
        { 10, "alarm_status", TuyaDpType::Bitmap, 1, nullptr, 0, 0, 0.0f, &expand_alarm_status, nullptr },
        { 17, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_alarm_settings, nullptr },
    };
    static constexpr t::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = t::factory::TuyaRw<cfg>;

std::size_t put_dp(std::span<std::uint8_t> out, std::uint8_t dp, TuyaDpType type, const std::uint8_t* v, std::size_t n) {
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = 0x00; out[4] = 0x01;   // setData, sequence 1
    out[5] = dp; out[6] = static_cast<std::uint8_t>(type); out[7] = 0; out[8] = static_cast<std::uint8_t>(n);
    std::memcpy(out.data() + 9, v, n);
    return 9 + n;
}
bool is_press(const Value& in) { return in.type == ValueType::StringRef && in.str && std::strcmp(in.str, "press") == 0; }

bool tz_press(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
              RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (!is_press(input) || out.size() < 10) return false;
    const std::uint8_t one = 1;
    if (key == "clear_energy") out_size = put_dp(out, 20, TuyaDpType::Bool, &one, 1);
    else if (key == "refresh_measurements") out_size = put_dp(out, 44, TuyaDpType::Enum, &one, 1);
    return out_size != 0;
}

bool tz_threshold(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const Threshold* th = nullptr;
    for (const Threshold& x : kThresholds) if (key == x.key) th = &x;
    if (!th) return false;
    std::int64_t v = 0;
    if (input.type == ValueType::Uint) v = static_cast<std::int64_t>(input.u);
    else if (input.type == ValueType::Int) v = input.i;
    else if (input.type == ValueType::Float && input.f == static_cast<float>(static_cast<std::int64_t>(input.f)))
        v = static_cast<std::int64_t>(input.f);
    else return false;
    if (v < th->min || v > th->max) return false;
    // The records as the meter last reported them (z2m meta.state.alarm_settings_raw).
    char hex[2 * 32 + 1] = {};
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, "alarm_settings_raw", hex, sizeof(hex))) return false;
    const std::size_t len = std::strlen(hex);
    if (len == 0 || len % 8 != 0 || len / 2 > 32 || out.size() < 9 + len / 2) return false;
    std::uint8_t rec[32];
    for (std::size_t i = 0; i < len / 2; ++i) {
        unsigned b = 0;
        if (std::sscanf(hex + 2 * i, "%2x", &b) != 1) return false;
        rec[i] = static_cast<std::uint8_t>(b);
    }
    int count = 0;
    for (std::size_t o = 0; o < len / 2; o += 4) {
        if (rec[o] != th->id) continue;
        rec[o + 2] = static_cast<std::uint8_t>(v >> 8);
        rec[o + 3] = static_cast<std::uint8_t>(v);
        ++count;
    }
    if (count != 1) return false;
    out_size = put_dp(out, 17, TuyaDpType::Raw, rec, len / 2);
    return true;
}
constexpr TzConverter tz_of(const char* key, ToZigbeeFn fn) {
    return TzConverter{ .key = key, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                        .fn = fn, .user_config = nullptr };
}
constexpr TzConverter kTzClear = tz_of("clear_energy", tz_press);
constexpr TzConverter kTzRefresh = tz_of("refresh_measurements", tz_press);
constexpr TzConverter kTzOverCurrent = tz_of("over_current_threshold", tz_threshold);
constexpr TzConverter kTzOverVoltage = tz_of("over_voltage_threshold", tz_threshold);
constexpr TzConverter kTzUnderVoltage = tz_of("under_voltage_threshold", tz_threshold);
const TzConverter* const kTz[] = { &kTzClear, &kTzRefresh, &kTzOverCurrent, &kTzOverVoltage, &kTzUnderVoltage };

constexpr const char* kPress[] = { "press" };
#define PHASE(n) \
    {"voltage_l" #n, ExposeType::Numeric, Access::State, "V", "Phase L" #n " voltage", nullptr, 0}, \
    {"current_l" #n, ExposeType::Numeric, Access::State, "A", "Phase L" #n " current", nullptr, 0}, \
    {"power_l" #n, ExposeType::Numeric, Access::State, "W", "Phase L" #n " active power", nullptr, 0}, \
    {"power_reactive_l" #n, ExposeType::Numeric, Access::State, "var", "Phase L" #n " reactive power", nullptr, 0}, \
    {"power_apparent_l" #n, ExposeType::Numeric, Access::State, "VA", "Phase L" #n " apparent power", nullptr, 0}, \
    {"power_factor_l" #n, ExposeType::Numeric, Access::State, nullptr, "Phase L" #n " power factor (0 to 1)", nullptr, 0}
constexpr Expose kExp[] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Total forward active energy", nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", "Total reverse active energy", nullptr, 0},
    {"combined_energy", ExposeType::Numeric, Access::State, "kWh", "Combined active energy", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Total active power", nullptr, 0},
    {"power_reactive", ExposeType::Numeric, Access::State, "VAR", "Total reactive power", nullptr, 0},
    {"power_apparent", ExposeType::Numeric, Access::State, "VA", "Total apparent power", nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", "Mains frequency", nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, nullptr, "Total power factor", nullptr, 0},
    PHASE(1), PHASE(2), PHASE(3),
    {"alarm_status", ExposeType::String, Access::State, nullptr, "Active alarm conditions", nullptr, 0},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Overcurrent alarm threshold", nullptr, 0,
     ExposeCategory::Config, 1, 63, 1},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Overvoltage alarm threshold", nullptr, 0,
     ExposeCategory::Config, 230, 300, 1},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Undervoltage alarm threshold", nullptr, 0,
     ExposeCategory::Config, 90, 190, 1},
    {"clear_energy", ExposeType::Enum, Access::Set, nullptr, "Clear accumulated energy", kPress, 1,
     ExposeCategory::Config},
    {"refresh_measurements", ExposeType::Enum, Access::Set, nullptr, "Trigger fast measurement updates", kPress, 1,
     ExposeCategory::Config},
};
#undef PHASE
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE284_cf4b5ktf", "_TZE28C1000000_cf4b5ktf" };
}  // namespace

extern const PreparedDefinition kDef_ZM7LT3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZM7LT3", .vendor="Moes",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::moes
