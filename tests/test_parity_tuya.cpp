// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Tuya z2m parity round (2026-12-11). One section per task (void tN_<name>()), appended in task order; main() at the
// end runs them all. Wire bytes and expected values come from zigbee-herdsman-converters v26.139.0 (devices/tuya.ts,
// lib/tuya.ts) and the findings in zhac-tools/parity/tuya_2026_12_11/, never from the code under test. Devices are
// resolved by fingerprint (model id, manufacturer name), never by a generated model string: Task 32 renames those.
//
// Task 1: ACMELEC AE-720K (TS0601 / _TZE284_mul9abs3, tuya.ts:25956, tz acmelec_ae720k_state_double_on :1067): the
// `state` writer takes a Bool, the number 1 and the words ON / on as ON (two frames, 220 ms apart) and Bool false,
// 0, OFF / off as OFF (one frame); a value it does not know stays OFF, as in z2m (anything but "on" is DP1 false).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string>
#include <vector>
#include "zhc/devices/adeo_registry.hpp"
#include "zhc/devices/adurosmart_registry.hpp"
#include "zhc/devices/aurora_lighting_registry.hpp"
#include "zhc/devices/bitron_registry.hpp"
#include "zhc/devices/bosch_registry.hpp"
#include "zhc/devices/candeo_registry.hpp"
#include "zhc/devices/develco_registry.hpp"
#include "zhc/devices/efekta_registry.hpp"
#include "zhc/devices/ewelink_registry.hpp"
#include "zhc/devices/feibit_registry.hpp"
#include "zhc/devices/gledopto_registry.hpp"
#include "zhc/devices/heiman_registry.hpp"
#include "zhc/devices/hive_registry.hpp"
#include "zhc/devices/ikea_registry.hpp"
#include "zhc/devices/iluminize_registry.hpp"
#include "zhc/devices/immax_registry.hpp"
#include "zhc/devices/innr_registry.hpp"
#include "zhc/devices/ledvance_registry.hpp"
#include "zhc/devices/legrand_registry.hpp"
#include "zhc/devices/lincukoo_registry.hpp"
#include "zhc/devices/lumi_registry.hpp"
#include "zhc/devices/moes_registry.hpp"
#include "zhc/devices/muller_licht_registry.hpp"
#include "zhc/devices/namron_registry.hpp"
#include "zhc/devices/nue_3a_registry.hpp"
#include "zhc/devices/orvibo_registry.hpp"
#include "zhc/devices/osram_registry.hpp"
#include "zhc/devices/owon_registry.hpp"
#include "zhc/devices/paulmann_registry.hpp"
#include "zhc/devices/philips_registry.hpp"
#include "zhc/devices/qa_registry.hpp"
#include "zhc/devices/robb_registry.hpp"
#include "zhc/devices/saswell_registry.hpp"
#include "zhc/devices/schneider_registry.hpp"
#include "zhc/devices/sengled_registry.hpp"
#include "zhc/devices/shelly_registry.hpp"
#include "zhc/devices/shinasystem_registry.hpp"
#include "zhc/devices/sinope_registry.hpp"
#include "zhc/devices/slacky_diy_registry.hpp"
#include "zhc/devices/smartthings_registry.hpp"
#include "zhc/devices/sonoff_registry.hpp"
#include "zhc/devices/sunricher_registry.hpp"
#include "zhc/devices/sylvania_registry.hpp"
#include "zhc/devices/third_reality_registry.hpp"
#include "zhc/devices/tier_e_registries.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/devices/yale_registry.hpp"
#include "zhc/devices/yokis_registry.hpp"
#include "zhc/devices/zemismart_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "zhc/zcl/tuya_dp.hpp"
#include "definitions/tuya/_shared.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}
[[maybe_unused]] bool approx(double a, double b, double eps = 0.0006) { return std::fabs(a - b) <= eps; }

using Bytes = std::vector<std::uint8_t>;

// The registries in zhc_adapter.cpp's order: vendor registries, tier E last (as test_parity_sls_w4.cpp).
const std::vector<const PreparedDefinition*>& registries() {
    static std::vector<const PreparedDefinition*> reg;
    if (!reg.empty()) return reg;
    auto add = [&](const PreparedDefinition* const* r, std::size_t n) { reg.insert(reg.end(), r, r + n); };
    add(devices::lumi::kLumiRegistry, devices::lumi::kLumiRegistryCount);
    add(devices::tuya::kTuyaRegistry, devices::tuya::kTuyaRegistryCount);
    add(devices::moes::kMoesRegistry, devices::moes::kMoesRegistryCount);
    add(devices::philips::kPhilipsRegistry, devices::philips::kPhilipsRegistryCount);
    add(devices::sonoff::kSonoffRegistry, devices::sonoff::kSonoffRegistryCount);
    add(devices::heiman::kHeimanRegistry, devices::heiman::kHeimanRegistryCount);
    add(devices::saswell::kSaswellRegistry, devices::saswell::kSaswellRegistryCount);
    add(devices::efekta::kEfektaRegistry, devices::efekta::kEfektaRegistryCount);
    add(devices::schneider::kSchneiderRegistry, devices::schneider::kSchneiderRegistryCount);
    add(devices::ikea::kIkeaRegistry, devices::ikea::kIkeaRegistryCount);
    add(devices::innr::kInnrRegistry, devices::innr::kInnrRegistryCount);
    add(devices::gledopto::kGledoptoRegistry, devices::gledopto::kGledoptoRegistryCount);
    add(devices::sunricher::kSunricherRegistry, devices::sunricher::kSunricherRegistryCount);
    add(devices::namron::kNamronRegistry, devices::namron::kNamronRegistryCount);
    add(devices::ledvance::kLedvanceRegistry, devices::ledvance::kLedvanceRegistryCount);
    add(devices::osram::kOsramRegistry, devices::osram::kOsramRegistryCount);
    add(devices::adeo::kAdeoRegistry, devices::adeo::kAdeoRegistryCount);
    add(devices::legrand::kLegrandRegistry, devices::legrand::kLegrandRegistryCount);
    add(devices::shinasystem::kShinasystemRegistry, devices::shinasystem::kShinasystemRegistryCount);
    add(devices::third_reality::kThirdRealityRegistry, devices::third_reality::kThirdRealityRegistryCount);
    add(devices::robb::kRobbRegistry, devices::robb::kRobbRegistryCount);
    add(devices::paulmann::kPaulmannRegistry, devices::paulmann::kPaulmannRegistryCount);
    add(devices::orvibo::kOrviboRegistry, devices::orvibo::kOrviboRegistryCount);
    add(devices::slacky_diy::kSlackyDiyRegistry, devices::slacky_diy::kSlackyDiyRegistryCount);
    add(devices::nue_3a::kNue3aRegistry, devices::nue_3a::kNue3aRegistryCount);
    add(devices::muller_licht::kMullerLichtRegistry, devices::muller_licht::kMullerLichtRegistryCount);
    add(devices::develco::kDevelcoRegistry, devices::develco::kDevelcoRegistryCount);
    add(devices::iluminize::kIluminizeRegistry, devices::iluminize::kIluminizeRegistryCount);
    add(devices::hive::kHiveRegistry, devices::hive::kHiveRegistryCount);
    add(devices::feibit::kFeibitRegistry, devices::feibit::kFeibitRegistryCount);
    add(devices::yale::kYaleRegistry, devices::yale::kYaleRegistryCount);
    add(devices::sengled::kSengledRegistry, devices::sengled::kSengledRegistryCount);
    add(devices::smartthings::kSmartthingsRegistry, devices::smartthings::kSmartthingsRegistryCount);
    add(devices::yokis::kYokisRegistry, devices::yokis::kYokisRegistryCount);
    add(devices::zemismart::kZemismartRegistry, devices::zemismart::kZemismartRegistryCount);
    add(devices::ewelink::kEwelinkRegistry, devices::ewelink::kEwelinkRegistryCount);
    add(devices::candeo::kCandeoRegistry, devices::candeo::kCandeoRegistryCount);
    add(devices::sylvania::kSylvaniaRegistry, devices::sylvania::kSylvaniaRegistryCount);
    add(devices::sinope::kSinopeRegistry, devices::sinope::kSinopeRegistryCount);
    add(devices::qa::kQaRegistry, devices::qa::kQaRegistryCount);
    add(devices::lincukoo::kLincukooRegistry, devices::lincukoo::kLincukooRegistryCount);
    add(devices::bitron::kBitronRegistry, devices::bitron::kBitronRegistryCount);
    add(devices::aurora_lighting::kAuroraLightingRegistry, devices::aurora_lighting::kAuroraLightingRegistryCount);
    add(devices::immax::kImmaxRegistry, devices::immax::kImmaxRegistryCount);
    add(devices::bosch::kBoschRegistry, devices::bosch::kBoschRegistryCount);
    add(devices::shelly::kShellyRegistry, devices::shelly::kShellyRegistryCount);
    add(devices::owon::kOwonRegistry, devices::owon::kOwonRegistryCount);
    add(devices::adurosmart::kAdurosmartRegistry, devices::adurosmart::kAdurosmartRegistryCount);
    for (std::size_t i = 0; i < devices::tier_e::kTierERegistriesCount; ++i)
        add(devices::tier_e::kTierERegistries[i].reg, devices::tier_e::kTierERegistries[i].count);
    return reg;
}
std::span<const PreparedDefinition* const> all() { return {registries().data(), registries().size()}; }

[[maybe_unused]] const PreparedDefinition* resolve(const char* zm, const char* manu, std::span<const DeviceEndpoint> eps = {}) {
    return find_definition(zm, manu, all(), eps);
}
[[maybe_unused]] bool is(const PreparedDefinition* d, const char* model) { return d && d->model && std::strcmp(d->model, model) == 0; }
[[maybe_unused]] const PreparedDefinition* named(const char* model) {
    for (const PreparedDefinition* d : registries())
        if (is(d, model)) return d;
    return nullptr;
}
[[maybe_unused]] const Expose* find_expose(const PreparedDefinition& d, const char* key) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (d.exposes[i].name && std::strcmp(d.exposes[i].name, key) == 0) return &d.exposes[i];
    return nullptr;
}

// ── Value builders ──────────────────────────────────────────────────
[[maybe_unused]] constexpr Value str(const char* s)    { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
[[maybe_unused]] constexpr Value bval(bool b)          { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
[[maybe_unused]] constexpr Value uval(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
[[maybe_unused]] constexpr Value ival(std::int64_t n)  { Value v{}; v.type = ValueType::Int; v.i = n; return v; }
[[maybe_unused]] constexpr Value real(float f)         { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// ── Writes ──────────────────────────────────────────────────────────
// One write: the converter's cluster and frame (the hub patches the TSN, byte 1 of a ZCL frame, afterwards).
struct Enc { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; };
[[maybe_unused]] Enc encode(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx) {
    Enc e{};
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
// Several frames per write (RuntimeContext::tz_frame): frame 0 is the main one, 1..before go first, then after.
// `gap` = the wait before this frame (ms).
struct Enc3 { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; std::uint8_t before = 0, after = 0; std::uint16_t gap = 0; };
[[maybe_unused]] Enc3 encode_n(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx, std::uint8_t frame_no) {
    Enc3 e{};
    std::uint8_t buf[96] = {};
    ctx.tz_frame = frame_no;
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    ctx.tz_frame = 0;
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back; e.before = r.frames_before; e.after = r.frames_after; e.gap = r.gap_ms;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
void print_frame(const Bytes& f) { for (std::uint8_t b : f) std::printf(" %02X", b); std::printf("\n"); }
[[maybe_unused]] bool bytes_are(const Enc& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) { std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)"); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
[[maybe_unused]] bool bytes_are(const Enc3& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) { std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)"); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
// A Tuya setData frame (0xEF00 command 0x00): the header the hub writes `01 00 00 00 01`, then the datapoint record
// {dp, type, len_hi, len_lo, data...}.
[[maybe_unused]] Bytes tuya_frame(std::initializer_list<std::uint8_t> dps) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01};
    f.insert(f.end(), dps.begin(), dps.end());
    return f;
}

// ── Decodes ─────────────────────────────────────────────────────────
// A Tuya dataReport (0xEF00 command 0x02, sequence 0x0001) carrying one datapoint.
[[maybe_unused]] DispatchResult tuya_report(const PreparedDefinition& d, std::uint8_t dp, std::uint8_t type,
                                            std::vector<std::uint8_t> data, RuntimeContext& ctx) {
    const TuyaDpRecord rec{dp, type, std::span<const std::uint8_t>(data.data(), data.size())};
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    msg.transaction_sequence = 0x0001;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), d, raw, ctx);
}
// A ZCL frame (header and payload as sent) through decode + dispatch.
[[maybe_unused]] DispatchResult zcl(const PreparedDefinition& d, std::uint16_t cluster, const Bytes& frame, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 200;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
[[maybe_unused]] bool has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }
[[maybe_unused]] bool b_is(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
[[maybe_unused]] double f_of(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    if (!v) return -1e18;
    if (v->type == ValueType::Float) return v->f;
    if (v->type == ValueType::Int)   return static_cast<double>(v->i);
    if (v->type == ValueType::Uint)  return static_cast<double>(v->u);
    return -1e18;
}
[[maybe_unused]] bool i_of(const DispatchResult& r, const char* key, std::int64_t want) {
    const Value* v = r.merged.find(key);
    return v && ((v->type == ValueType::Int && v->i == want) ||
                 (v->type == ValueType::Uint && static_cast<std::int64_t>(v->u) == want));
}
[[maybe_unused]] bool s_is(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}

// ── Configure: what the hub sends while it configures a device ──────
struct Sent { std::uint8_t ep; std::uint16_t cluster; std::uint8_t cmd; Bytes payload; std::uint16_t manu; };
struct Rec { std::vector<Sent> reads, cmds, binds; };
Rec* g_rec = nullptr;
bool rec_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t manu) {
    if (g_rec) g_rec->reads.push_back({ep, cl, 0, Bytes(ids, ids + 2 * n), manu});
    return true;
}
bool rec_cmd(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p, std::uint8_t n,
             std::uint8_t, std::uint16_t manu, std::uint8_t) {
    if (g_rec) g_rec->cmds.push_back({ep, cl, cmd, Bytes(p, p + n), manu});
    return true;
}
bool rec_bind(std::uint16_t, std::uint8_t ep, std::uint16_t cl) {
    if (g_rec) g_rec->binds.push_back({ep, cl, 0, {}, 0});
    return true;
}
[[maybe_unused]] RuntimeContext& rec_ctx(Rec& r) {
    RuntimeContext& ctx = test_ctx();
    g_rec = &r;
    ctx.configure_read = rec_read;
    ctx.configure_cmd  = rec_cmd;
    ctx.configure_bind = rec_bind;
    return ctx;
}

// ── Task 1: ACMELEC AE-720K state writer ────────────────────────────
// z2m tuya.ts:1067-1084 (acmelec_ae720k_state_double_on): "on" (case-folded) -> DP1 true, sleep 220 ms, DP1 true again;
// anything else -> DP1 false, once. z2m only ever receives the words; the hub's web UI sends a Bool.
void t1_ae720k_state() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_mul9abs3");
    if (!d) { check(false, "t1_ae720k_state: TS0601/_TZE284_mul9abs3 resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    const Bytes on  = tuya_frame({1, 0x01, 0x00, 0x01, 0x01});
    const Bytes off = tuya_frame({1, 0x01, 0x00, 0x01, 0x00});

    struct On { const char* what; Value v; };
    const On ons[] = {{"Bool true", bval(true)}, {"Int 1", ival(1)}, {"Uint 1", uval(1)}, {"Str ON", str("ON")}, {"Str on", str("on")}};
    for (const On& c : ons) {
        char what[120];
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> DP1 true", c.what);
        const Enc3 e0 = encode_n(*d, "state", c.v, ctx, 0);
        bytes_are(e0, on, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> one more frame after the first", c.what);
        check(e0.ok && e0.before == 0 && e0.after == 1, what);
        const Enc3 e1 = encode_n(*d, "state", c.v, ctx, 1);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> the second frame repeats DP1 true", c.what);
        bytes_are(e1, on, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> 220 ms before the second frame", c.what);
        check(e1.ok && e1.gap == 220, what);
    }
    // z2m: `String(value).toLowerCase() === "on"`, anything else -> DP1 false (tuya.ts:1070-1075): a word or number the
    // writer does not read as on stays off.
    const On offs[] = {{"Bool false", bval(false)}, {"Int 0", ival(0)}, {"Uint 0", uval(0)}, {"Str OFF", str("OFF")},
                       {"Str off", str("off")}, {"Str maybe", str("maybe")}, {"Uint 2", uval(2)}};
    for (const On& c : offs) {
        char what[120];
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> DP1 false, once", c.what);
        const Enc3 e0 = encode_n(*d, "state", c.v, ctx, 0);
        bytes_are(e0, off, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> no second frame", c.what);
        check(e0.ok && e0.after == 0, what);
    }

    // value_as_bool, the reader the writer uses: Bool, 0 / 1, the words in any case; anything else is not read.
    struct Word { Value v; bool read; bool want; };
    const Word words[] = {
        {bval(true), true, true}, {bval(false), true, false}, {uval(1), true, true}, {uval(0), true, false},
        {ival(1), true, true}, {ival(0), true, false}, {uval(2), false, false}, {ival(-1), false, false},
        {str("ON"), true, true}, {str("on"), true, true}, {str("On"), true, true}, {str("OFF"), true, false},
        {str("off"), true, false}, {str("true"), true, true}, {str("false"), true, false}, {str("1"), true, true},
        {str("0"), true, false}, {str("maybe"), false, false}, {str(""), false, false}, {real(1.0f), false, false}};
    for (std::size_t i = 0; i < sizeof words / sizeof words[0]; ++i) {
        const Word& w = words[i];
        bool out = !w.want;   // a refused value must leave this alone
        const bool got = tuya::value_as_bool(w.v, out);
        char what[96];
        std::snprintf(what, sizeof what, "t1_ae720k_state: value_as_bool row %zu (Bool, 0 / 1, the on / off words)", i);
        check(got == w.read && (w.read ? out == w.want : out == !w.want), what);
    }
}

}  // namespace

int main() {
    t1_ae720k_state();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_tuya_tests: all checks passed\n");
    return 0;
}
