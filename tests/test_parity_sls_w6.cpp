// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 6. One section per task (w6_t1_* … w6_t7_*).
// W6-T1, the library mechanisms: 32 keys per frame with a loud overflow, the suffix arena checked against the
// registry, one message with several keys (RuntimeContext::tz_message / tz_take), one write with several frames
// (tz_frame), read-back with a manufacturer code, endpoint-layout fingerprints, any-manufacturer model ids,
// zcl_attr_fz precision, generic identify, store slot reset, cluster labels — and the definitions that use them.
// Wire bytes from z2m v26.139.0 (lib/philips.ts, lib/tuya.ts led_control, lib/lumi.ts
// lumi_switch_power_outage_memory, lib/modernExtend.ts identify / numeric precision, src/index.ts
// isFingerprintMatch, devices/gledopto.ts / tuya.ts ZC-W1 fingerprints).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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
#include "definitions/philips/hue_effects.hpp"
#include "zhc/cluster_names.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "zhc/zcl/decoder.hpp"
#include "zhc/zcl/foundation.hpp"
#include "test_ctx.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/text_attrs.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/poll.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/zcl/tuya_dp.hpp"

using namespace zhc;

// Task 32: the definition a shared z2m model name must still land on (w6_t1_any_manufacturer).
namespace zhc::devices::tuya { extern const PreparedDefinition kDefTZE200_cover; }

// A byte list a table row can hold at compile time. The rows used to carry std::vector<std::uint8_t>, so every row of
// a table was a run-time constructor call plus its cleanup: one function with thousands of them took the compiler
// more than 7 GB under ASan + UBSan (-fsanitize=null / alignment checks on each call, growing with the square of the
// rows in the function). A Bytes row is constant data; a list longer than the capacity fails to compile.
struct Bytes {
    static constexpr std::size_t kCap = 96;
    std::uint8_t b[kCap]{};
    std::size_t  n = 0;
    constexpr Bytes() = default;
    constexpr Bytes(std::initializer_list<std::uint8_t> l) {
        if (l.size() > kCap) throw "Bytes: list longer than kCap";   // not a constant expression: a compile error
        for (std::uint8_t x : l) b[n++] = x;
    }
    constexpr std::size_t size() const { return n; }
    constexpr bool empty() const { return n == 0; }
    constexpr const std::uint8_t* data() const { return b; }
    constexpr const std::uint8_t* begin() const { return b; }
    constexpr const std::uint8_t* end() const { return b + n; }
    constexpr std::uint8_t operator[](std::size_t i) const { return b[i]; }
    operator std::vector<std::uint8_t>() const { return std::vector<std::uint8_t>(b, b + n); }
    bool operator==(const std::vector<std::uint8_t>& v) const { return v.size() == n && std::equal(v.begin(), v.end(), b); }
};

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}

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

const PreparedDefinition* resolve(const char* zm, const char* manu, std::span<const DeviceEndpoint> eps = {}) {
    return find_definition(zm, manu, all(), eps);
}
bool is(const PreparedDefinition* d, const char* model) { return d && d->model && std::strcmp(d->model, model) == 0; }
// The first registered definition with this `.model`. A generated name `<model id>_<manufacturer>` (what the generator called a
// definition before Task 32 gave them z2m's names, e.g. TS0601__TZE284_mul9abs3) is the definition registered for that fingerprint.
const PreparedDefinition* named(const char* model) {
    for (const PreparedDefinition* d : registries())
        if (is(d, model)) return d;
    if (const char* sep = std::strstr(model, "__")) return resolve(std::string(model, sep).c_str(), sep + 1);
    return nullptr;
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (d.exposes[i].name && std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}

// constexpr: the row tables below are built from these, and a table of run-time constructor calls costs the
// compiler the square of its rows per function under ASan + UBSan (see Bytes).
constexpr Value str(const char* s)   { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
constexpr Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
constexpr Value real(float f)        { Value v{}; v.type = ValueType::Float; v.f = f; return v; }
constexpr Value yes()                { Value v{}; v.type = ValueType::Bool; v.b = true; return v; }
constexpr Value no()                 { Value v{}; v.type = ValueType::Bool; v.b = false; return v; }

// One write frame: tz_frame `frame` of `key`, with the message `msg` (the hub's per-endpoint key list).
struct Encoded { TzDispatchResult r{}; std::vector<std::uint8_t> bytes; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v, RuntimeContext& ctx,
               std::uint8_t frame = 0) {
    Encoded e{};
    std::uint8_t buf[64] = {};
    ctx.tz_frame = frame;
    e.r = dispatch_to_zigbee(def, key, v, ctx, std::span<std::uint8_t>(buf, sizeof buf));
    if (e.r.ok) e.bytes.assign(buf, buf + e.r.frame_size);
    return e;
}
bool bytes_are(const Encoded& e, std::initializer_list<std::uint8_t> want, const char* what) {
    // byte 1 (or 3 with a manufacturer code) is the TSN the sender patches: compared as written (0).
    const bool ok = e.r.ok && e.bytes.size() == want.size() && std::equal(want.begin(), want.end(), e.bytes.begin());
    if (!ok) {
        std::printf("  %s: got ok=%d cluster %04X:", what, int(e.r.ok), e.r.cluster_id);
        for (auto b : e.bytes) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}
bool bytes_are(const Encoded& e, const std::vector<std::uint8_t>& want, const char* what) {
    const bool ok = e.r.ok && e.bytes == want;
    if (!ok) {
        std::printf("  %s: got ok=%d cluster %04X:", what, int(e.r.ok), e.r.cluster_id);
        for (auto b : e.bytes) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}

// A ZCL frame through decode + dispatch.
DispatchResult dispatch_zcl(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep,
                            const std::vector<std::uint8_t>& zcl, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 200;
    raw.data = std::span<const std::uint8_t>(zcl.data(), zcl.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, def, raw, ctx);
}
std::vector<std::uint8_t> report(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> v) {
    std::vector<std::uint8_t> f = {0x18, 0x01, 0x0A, static_cast<std::uint8_t>(attr), static_cast<std::uint8_t>(attr >> 8), type};
    f.insert(f.end(), v.begin(), v.end());
    return f;
}
std::vector<std::uint8_t> report_float(std::uint16_t attr, float x) {
    std::uint8_t b[4];
    std::memcpy(b, &x, 4);
    return report(attr, 0x39, {b[0], b[1], b[2], b[3]});
}
bool r_float(const DispatchResult& r, const char* key, double want) {
    const Value* v = r.merged.find(key);
    const bool ok = v && v->type == ValueType::Float && std::fabs(v->f - want) < 1e-4;
    if (!ok) std::printf("  %s: got %s %f\n", key, v ? "value" : "nothing", v && v->type == ValueType::Float ? v->f : 0.0);
    return ok;
}

// ── 24-key cap → 32, loud overflow ──────────────────────────────────
// Synthetic converters: one emits `n_keys` distinct keys, one emits "late" (and records that it ran).
constexpr const char* kManyKeys[] = {
    "k00", "k01", "k02", "k03", "k04", "k05", "k06", "k07", "k08", "k09", "k10", "k11", "k12", "k13",
    "k14", "k15", "k16", "k17", "k18", "k19", "k20", "k21", "k22", "k23", "k24", "k25", "k26", "k27",
    "k28", "k29", "k30", "k31", "k32", "k33", "k34", "k35", "k36", "k37", "k38", "k39"};
bool g_late_ran = false;
bool fz_many(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    for (const char* k : kManyKeys) out.put(k, num(1));
    return true;
}
bool fz_late(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    g_late_ran = true;
    out.put("late", num(2));
    return true;
}
// 32 keys of 20 characters for the arena check.
constexpr const char* kLongKeys[] = {
    "aaaaaaaaaaaaaaaaaa00", "aaaaaaaaaaaaaaaaaa01", "aaaaaaaaaaaaaaaaaa02", "aaaaaaaaaaaaaaaaaa03",
    "aaaaaaaaaaaaaaaaaa04", "aaaaaaaaaaaaaaaaaa05", "aaaaaaaaaaaaaaaaaa06", "aaaaaaaaaaaaaaaaaa07",
    "aaaaaaaaaaaaaaaaaa08", "aaaaaaaaaaaaaaaaaa09", "aaaaaaaaaaaaaaaaaa10", "aaaaaaaaaaaaaaaaaa11",
    "aaaaaaaaaaaaaaaaaa12", "aaaaaaaaaaaaaaaaaa13", "aaaaaaaaaaaaaaaaaa14", "aaaaaaaaaaaaaaaaaa15",
    "aaaaaaaaaaaaaaaaaa16", "aaaaaaaaaaaaaaaaaa17", "aaaaaaaaaaaaaaaaaa18", "aaaaaaaaaaaaaaaaaa19",
    "aaaaaaaaaaaaaaaaaa20", "aaaaaaaaaaaaaaaaaa21", "aaaaaaaaaaaaaaaaaa22", "aaaaaaaaaaaaaaaaaa23",
    "aaaaaaaaaaaaaaaaaa24", "aaaaaaaaaaaaaaaaaa25", "aaaaaaaaaaaaaaaaaa26", "aaaaaaaaaaaaaaaaaa27",
    "aaaaaaaaaaaaaaaaaa28", "aaaaaaaaaaaaaaaaaa29", "aaaaaaaaaaaaaaaaaa30", "aaaaaaaaaaaaaaaaaa31"};
bool fz_long(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    for (const char* k : kLongKeys) out.put(k, num(1));
    return true;
}
constexpr FzConverter any_fz(FromZigbeeFn fn) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = nullptr,
                       .type_mask = type_bit(MessageType::AttributeReport), .command_id = WILDCARD_CMD_ID,
                       .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
                       .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fn},
                       .user_config = nullptr};
}
constexpr FzConverter kFzMany = any_fz(&fz_many);
constexpr FzConverter kFzLate = any_fz(&fz_late);
constexpr FzConverter kFzLong = any_fz(&fz_long);
const FzConverter* const kFzOverflow[] = {&kFzMany, &kFzLate};
const FzConverter* const kFzArena[] = {&kFzLong};
constexpr EndpointLabel kLongLabel[] = {{"labellabellabellabel1234", 1}};   // 24 characters
std::string g_log;
void log_to(const char* m) { g_log = m; }

void w6_t1_overflow() {
    static_assert(ZHC_FIXED_PAYLOAD_CAP == 32, "W6-T1: 32 keys per frame");
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> p{};
    for (const char* k : kManyKeys) p.put(k, num(1));
    check(p.count == 32 && p.dropped == 8, "w6_t1: a full FixedPayload counts the keys it refused");

    PreparedDefinition def{};
    def.model = "overflow"; def.vendor = "test";
    def.from_zigbee = kFzOverflow; def.from_zigbee_count = 2;
    RuntimeContext& ctx = test_ctx();
    ctx.log = &log_to;
    g_late_ran = false; g_log.clear();
    const DispatchResult r = dispatch_zcl(def, 0x0006, 1, report(0x0000, 0x10, {1}), ctx);
    check(r.any_matched && r.merged.count == 32, "w6_t1: 32 keys kept");
    check(g_late_ran, "w6_t1: a full result does not stop the later converters (no silent break)");
    check(r.dropped_keys == 9, "w6_t1: the 8 keys the converter could not hold + the late one are counted");
    check(g_log.find("9 keys dropped") != std::string::npos, "w6_t1: the overflow is logged through ctx.log");

    PreparedDefinition lab{};
    lab.model = "arena"; lab.vendor = "test";
    lab.from_zigbee = kFzArena; lab.from_zigbee_count = 1;
    lab.endpoint_map = kLongLabel; lab.endpoint_map_count = 1;
    RuntimeContext& c2 = test_ctx();
    const DispatchResult a = dispatch_zcl(lab, 0x0006, 1, report(0x0000, 0x10, {1}), c2);
    // 20 + 1 + 24 + 1 = 46 bytes per key: 11 fit the 512-byte arena, 21 stay unsuffixed.
    check(a.unsuffixed_keys == 21, "w6_t1: keys the suffix arena could not hold are counted");
}

// Registry: a Tuya frame of up to 16 datapoints (the hub's parse limit) of any datapoint map fits 32 keys.
void w6_t1_registry_tuya_frames() {
    std::size_t worst = 0, defs = 0;
    const char* worst_model = "-";
    std::uint8_t scratch[16][32];
    for (const PreparedDefinition* d : registries()) {
        if (!d) continue;
        std::vector<std::uint8_t> ids;
        std::vector<std::uint8_t> types;
        for (std::uint8_t i = 0; i < d->from_zigbee_count; ++i) {
            const FzConverter* c = d->from_zigbee[i];
            if (!c || c->family != FrameFamily::TuyaDp || c->fn.tuya_fn != &tuya::fz_tuya_datapoints) continue;
            const auto* map = static_cast<const tuya::TuyaDatapointMap*>(c->user_config);
            for (std::uint8_t j = 0; map && j < map->count; ++j) {
                const auto& e = map->entries[j];
                if (std::find(ids.begin(), ids.end(), e.dp_id) != ids.end()) continue;
                ids.push_back(e.dp_id);
                types.push_back(static_cast<std::uint8_t>(e.type));
            }
        }
        if (ids.empty()) continue;
        ++defs;
        for (std::size_t from = 0; from < ids.size(); from += 16) {
            TuyaDpRecord recs[16];
            std::size_t n = 0;
            for (std::size_t k = from; k < ids.size() && n < 16; ++k, ++n) {
                std::uint8_t* b = scratch[n];
                std::size_t len = 1;
                std::memset(b, 0, sizeof scratch[n]);
                switch (types[k]) {
                    case 0x01: b[0] = 1; break;                       // bool
                    case 0x02: len = 4; b[3] = 1; break;              // value
                    case 0x04: case 0x05: b[0] = 1; break;            // enum / bitmap
                    case 0x03: len = 3; b[0] = 'a'; b[1] = 'b'; b[2] = 'c'; break;
                    default: len = 32; break;                         // raw: room for packed records
                }
                recs[n] = TuyaDpRecord{ids[k], types[k], std::span<const std::uint8_t>(b, len)};
            }
            DecodedMessage msg{};
            msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
            msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
            InboundApsFrame raw{};
            raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
            const DispatchResult r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs, n), *d, raw, test_ctx());
            if (r.dropped_keys) {
                std::printf("  %s: %u keys dropped from a %zu-datapoint frame\n", d->model, unsigned(r.dropped_keys), n);
                check(false, "w6_t1: a 16-datapoint frame fits the key cap");
            }
            if (r.merged.count > worst) { worst = r.merged.count; worst_model = d->model; }
        }
    }
    std::printf("  w6_t1: %zu datapoint-map definitions, most keys from one 16-datapoint frame: %zu (%s)\n", defs,
                worst, worst_model);
}

// Registry: every per-endpoint key set (the exposes a label suffixes) fits the arena with room to spare.
void w6_t1_registry_arena() {
    constexpr std::size_t kReserve = 64;   // alloc_str texts of the same frame
    std::size_t worst = 0;
    const char* worst_model = "-";
    for (const PreparedDefinition* d : registries()) {
        if (!d || !d->endpoint_map) continue;
        for (std::uint8_t l = 0; l < d->endpoint_map_count; ++l) {
            const char* label = d->endpoint_map[l].label;
            if (!label) continue;
            const std::size_t ll = std::strlen(label);
            std::vector<std::size_t> lens;
            for (std::size_t i = 0; i < d->exposes_count; ++i) {
                const char* n = d->exposes[i].name;
                if (!n) continue;
                const std::size_t nl = std::strlen(n);
                if (nl <= ll + 1 || n[nl - ll - 1] != '_' || std::strcmp(n + nl - ll, label) != 0) continue;
                bool skip = false;   // published as named, never suffixed
                for (std::uint8_t s = 0; s < d->endpoint_skip_keys_count; ++s)
                    skip = skip || std::strcmp(d->endpoint_skip_keys[s], n) == 0;
                if (!skip) lens.push_back(nl + 1);
            }
            std::sort(lens.rbegin(), lens.rend());
            std::size_t sum = 0;
            for (std::size_t i = 0; i < lens.size() && i < ZHC_FIXED_PAYLOAD_CAP; ++i) sum += lens[i];
            if (sum > worst) { worst = sum; worst_model = d->model; }
        }
    }
    std::printf("  w6_t1: largest per-endpoint key set %zu bytes (%s), arena %d\n", worst, worst_model,
                ZHC_EP_SCRATCH_CAP);
    check(worst + kReserve <= ZHC_EP_SCRATCH_CAP, "w6_t1: the registry's per-endpoint keys fit the suffix arena");
}

void w6_t1_store_and_types() {
    RuntimeStore<4> store{};
    store.devices[2].scratch[0] = 7;
    store.devices[2].counter = 9;
    store.devices[1].scratch[0] = 5;
    store.reset(2);
    store.reset(99);   // out of range: nothing
    check(store.devices[2].scratch[0] == 0 && store.devices[2].counter == 0, "w6_t1: a reused slot starts zeroed");
    check(store.devices[1].scratch[0] == 5, "w6_t1: reset touches its slot only");

    Expose e{};
    e.enum_count = 300;
    check(e.enum_count == 300, "w6_t1: Expose::enum_count holds more than 255 values");
    static_assert(sizeof(void*) != 8 || sizeof(Expose) == 48, "enum_count 16-bit takes padding: no growth (48 packed, W6-S)");
    static_assert(sizeof(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>) == sizeof(std::array<KeyValue, 32>) + alignof(KeyValue),
                  "FixedPayload::dropped sits in padding");

    TzReadBack rb{};
    rb.manu_code = 0x100B;
    check(rb.manu_code == 0x100B, "w6_t1: a read-back carries a manufacturer code");
}

// ── generic identify ────────────────────────────────────────────────
void w6_t1_identify() {
    PreparedDefinition def{};
    const TzConverter* const tz[] = {&generic::kTzIdentify, &generic::kTzEffect};
    def.to_zigbee = tz; def.to_zigbee_count = 2;
    RuntimeContext& ctx = test_ctx();
    const Encoded e = encode(def, "identify", str("identify"), ctx);
    check(e.r.cluster_id == 0x0003, "w6_t1: identify goes to genIdentify");
    bytes_are(e, {0x11, 0x00, 0x00, 0x03, 0x00}, "w6_t1: identify {identifytime 3} (z2m identify_timeout default)");
    check(std::strcmp(generic::kExposeIdentify.name, "identify") == 0 &&
              generic::kExposeIdentify.type == ExposeType::Enum && generic::kExposeIdentify.access == Access::Set &&
              generic::kExposeIdentify.enum_count == 1 &&
              std::strcmp(generic::kExposeIdentify.enum_values[0], "identify") == 0 &&
              generic::kExposeIdentify.category == ExposeCategory::Config,
          "w6_t1: identify expose = z2m e.enum('identify', SET, ['identify']) config");
}

// ── zcl_attr_fz precision ───────────────────────────────────────────
void w6_t1_precision() {
    if (const PreparedDefinition* d = named("Rem4 Heater")) {   // scale 100, precision 1: 21.55 → 21.6
        const DispatchResult r = dispatch_zcl(*d, 0x0201, 1, report(0x0001, 0x29, {0x6B, 0x08}), test_ctx());
        check(r_float(r, "outdoor_temperature", 21.6), "w6_t1: Rem4 Heater outdoor_temperature precision 1");
    } else check(false, "Rem4 Heater registered");
    if (const PreparedDefinition* d = named("AirCube")) {        // precision 0: 42.7 → 43
        const DispatchResult r = dispatch_zcl(*d, 0x000D, 1, report_float(0x0055, 42.7f), test_ctx());
        check(r_float(r, "brightness", 43.0), "w6_t1: AirCube brightness precision 0");
    } else check(false, "AirCube registered");
    if (const PreparedDefinition* d = named("Sensor Unit T1 Z")) {   // precision 1: 1.25 → Math.round(12.5) = 13
        const DispatchResult r = dispatch_zcl(*d, 0x000D, 1, report_float(0x0055, 1.25f), test_ctx());
        check(r_float(r, "temperature_offset", 1.3), "w6_t1: Sensor Unit T1 Z temperature_offset precision 1");
    } else check(false, "Sensor Unit T1 Z registered");
}

// ── cluster labels ──────────────────────────────────────────────────
void w6_t1_labels() {
    check(std::strcmp(cluster_id_to_name(0xE001), "manuSpecificTuya3") == 0, "w6_t1: 0xE001 = manuSpecificTuya3");
    check(std::strcmp(cluster_id_to_name(0xE002), "manuSpecificTuya2") == 0, "w6_t1: 0xE002 = manuSpecificTuya2");
    check(tuya::kFzTuyaSwitchType.cluster && std::strcmp(tuya::kFzTuyaSwitchType.cluster, "manuSpecificTuya3") == 0,
          "w6_t1: the 0xE001 switch_type decoder is bound to manuSpecificTuya3");
    // Sinopé 0xFF01 without a manufacturer code: the id table says Lumi's, the Sinopé decoder still takes it.
    if (const PreparedDefinition* d = resolve("OTH3600-GA-ZB", nullptr)) {
        const DispatchResult r = dispatch_zcl(*d, 0xFF01, 1, report(0x0002, 0x30, {0x01}), test_ctx());
        check(r.merged.find("keypad_lockout") != nullptr, "w6_t1: Sinopé 0xFF01 frame without maker code decodes");
    } else check(false, "OTH3600-GA-ZB registered");
}

// ── Hue: read-back with manufacturer code, several keys, several frames ──
const char* g_kept_effect = nullptr;
bool kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (std::strcmp(key, "effect") != 0 || !g_kept_effect || std::strlen(g_kept_effect) + 1 > cap) return false;
    std::strcpy(out, g_kept_effect);
    return true;
}
const PreparedDefinition* hue_light() {
    for (const PreparedDefinition* d : registries())
        for (std::uint8_t i = 0; d && i < d->to_zigbee_count; ++i)
            if (d->to_zigbee[i] == &devices::philips::kTzGradient) return d;
    return nullptr;
}
void w6_t1_hue() {
    const PreparedDefinition* hue = hue_light();
    check(hue != nullptr, "a Hue gradient light");
    if (!hue) return;
    // effect + effect_speed in one message: one frame {onOff, effectType candle, effectSpeed 0.5 → 127}, then
    // the state read 1 s later with Signify's code.
    {
        RuntimeContext& ctx = test_ctx();
        const KeyValue msg[] = {{"effect", str("candle")}, {"effect_speed", real(0.5f)}};
        ctx.tz_message = msg; ctx.tz_message_count = 2;
        const Encoded e = encode(*hue, "effect", str("candle"), ctx);
        bytes_are(e, {0x05, 0x0B, 0x10, 0x00, 0x00, 0xA1, 0x00, 0x01, 0x01, 0x7F},
                  "w6_t1: Hue effect + effect_speed in one multiColor frame");
        check(e.r.consumed == 0x2, "w6_t1: effect_speed consumed by the effect frame");
        check(e.r.read_back.count == 1 && e.r.read_back.cluster[0] == 0xFC03 && e.r.read_back.attr[0] == 0x0002 &&
                  e.r.read_back.delay_ms == 1000 && e.r.read_back.manu_code == 0x100B,
              "w6_t1: Hue effect asks for the 0xFC03 state read 1 s later with code 0x100B");
    }
    // gradient + gradient_style: one frame with the style (mirrored = 0x04), whichever key comes first.
    {
        const char* grad = "[\"#ff0000\",\"#0000ff\"]";
        const KeyValue msg[] = {{"gradient", str(grad)}, {"gradient_style", str("mirrored")}};
        RuntimeContext& c1 = test_ctx();
        c1.tz_message = msg; c1.tz_message_count = 2;
        const Encoded a = encode(*hue, "gradient", str(grad), c1);
        RuntimeContext& c2 = test_ctx();
        c2.tz_message = msg; c2.tz_message_count = 2;
        const Encoded b = encode(*hue, "gradient_style", str("mirrored"), c2);
        check(a.r.ok && a.bytes.size() > 11 && a.bytes[11] == 0x04, "w6_t1: gradient frame carries the message's style");
        check(a.r.consumed == 0x2 && b.r.consumed == 0x1, "w6_t1: the sibling key is consumed");
        check(a.bytes == b.bytes, "w6_t1: gradient_style with gradient in the message sends the same frame");
    }
    // gradient_scale + gradient_offset: {gradientParams: {scale 2, offset 1}} = 40 00 10 08.
    {
        const KeyValue msg[] = {{"gradient_scale", num(2)}, {"gradient_offset", num(1)}};
        RuntimeContext& ctx = test_ctx();
        ctx.tz_message = msg; ctx.tz_message_count = 2;
        bytes_are(encode(*hue, "gradient_scale", num(2), ctx), {0x05, 0x0B, 0x10, 0x00, 0x00, 0x40, 0x00, 0x10, 0x08},
                  "w6_t1: gradient_scale + gradient_offset in one frame");
    }
    // stop_effect while a Hue effect runs: main = Hue stop, after = identify stop (z2m: Hue stop, then identify).
    {
        g_kept_effect = "candle";
        RuntimeContext& ctx = test_ctx();
        ctx.state_text = &kept;
        const Encoded m = encode(*hue, "effect", str("stop_effect"), ctx, 0);
        bytes_are(m, {0x05, 0x0B, 0x10, 0x00, 0x00, 0x20, 0x00, 0x00}, "w6_t1: stop_effect main frame = Hue stop");
        check(m.r.frames_before == 0 && m.r.frames_after == 1, "w6_t1: identify stop goes after the Hue stop");
        const Encoded x = encode(*hue, "effect", str("stop_effect"), ctx, 1);
        check(x.r.cluster_id == 0x0003, "w6_t1: the extra frame goes to genIdentify");
        bytes_are(x, {0x11, 0x00, 0x40, 0xFF, 0x00}, "w6_t1: extra frame = identify stop_effect");
    }
    // finish_effect with nothing kept (an effect ZHAC did not start may be a Hue one — W4 tail, W6-T7c2): main =
    // Hue stop, after = identify finish; with an identify effect kept: main = identify finish, before = Hue stop.
    {
        g_kept_effect = nullptr;
        RuntimeContext& ctx = test_ctx();
        ctx.state_text = &kept;
        const Encoded m = encode(*hue, "effect", str("finish_effect"), ctx, 0);
        bytes_are(m, {0x05, 0x0B, 0x10, 0x00, 0x00, 0x20, 0x00, 0x00}, "w6_t1: finish_effect, nothing kept: main frame = Hue stop");
        check(m.r.frames_before == 0 && m.r.frames_after == 1, "w6_t1: nothing kept: the identify finish goes after it");
        const Encoded x = encode(*hue, "effect", str("finish_effect"), ctx, 1);
        check(x.r.cluster_id == 0x0003, "w6_t1: nothing kept: extra frame on genIdentify");
        bytes_are(x, {0x11, 0x00, 0x40, 0xFE, 0x00}, "w6_t1: nothing kept: extra frame = identify finish");
        g_kept_effect = "breathe";
        RuntimeContext& c2 = test_ctx();
        c2.state_text = &kept;
        const Encoded i = encode(*hue, "effect", str("finish_effect"), c2, 0);
        check(i.r.cluster_id == 0x0003 && i.r.frames_before == 1 && i.r.frames_after == 0,
              "w6_t1: breathe kept: main frame = identify finish, the Hue stop before it");
        g_kept_effect = nullptr;
    }
}

// ── Tuya led_control: tuyaRgbMode before, moveToLevel after ─────────
void w6_t1_led_control() {
    const PreparedDefinition* d = resolve("TS0505B", "_TZ3210_iystcadi");
    check(is(d, "14149505L/14149506L_2"), "Lidl light bar resolves");
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    const Encoded m = encode(*d, "color_temp", num(300), ctx, 0);
    bytes_are(m, {0x11, 0x00, 0x0A, 0x2C, 0x01, 0x00, 0x00, 0x00, 0x00}, "w6_t1: led_control color_temp main = moveToColorTemp");
    check(m.r.frames_before == 1 && m.r.frames_after == 1, "w6_t1: color_temp: one frame before, one after");
    bytes_are(encode(*d, "color_temp", num(300), ctx, 1), {0x11, 0x00, 0xF0, 0x00}, "w6_t1: tuyaRgbMode {enable 0} first");
    const Encoded a = encode(*d, "color_temp", num(300), ctx, 2);
    check(a.r.cluster_id == 0x0008, "w6_t1: trailing moveToLevel on genLevelCtrl");
    bytes_are(a, {0x11, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00, 0x00}, "w6_t1: trailing moveToLevel {kept brightness, else 100}");

    RuntimeContext& c2 = test_ctx();
    const Encoded hs = encode(*d, "color_hs", str("0,100"), c2, 0);
    check(hs.r.ok && hs.r.frames_before == 1 && hs.r.frames_after == 0, "w6_t1: colour: tuyaRgbMode before");
    bytes_are(encode(*d, "color_hs", str("0,100"), c2, 1), {0x11, 0x00, 0xF0, 0x01}, "w6_t1: tuyaRgbMode {enable 1}");

    // brightness with color_temp in the message: z2m's second branch, one set for both keys.
    RuntimeContext& c3 = test_ctx();
    const KeyValue msg[] = {{"brightness", num(50)}, {"color_temp", num(300)}};
    c3.tz_message = msg; c3.tz_message_count = 2;
    const Encoded b = encode(*d, "brightness", num(50), c3, 0);
    bytes_are(b, {0x11, 0x00, 0x0A, 0x2C, 0x01, 0x00, 0x00, 0x00, 0x00}, "w6_t1: brightness + color_temp main = moveToColorTemp");
    check(b.r.consumed == 0x2 && b.r.frames_after == 1, "w6_t1: color_temp consumed, moveToLevel after");
    bytes_are(encode(*d, "brightness", num(50), c3, 2), {0x11, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x00},
              "w6_t1: trailing moveToLevel carries the brightness given");
}

// ── Lumi power_outage_memory: two genBasic 0xFFF0 writes ────────────
void w6_t1_lumi_pom() {
    const char* const models[] = {"QBCZ11LM", "QBKG11LM", "LLKZMK11LM", "ZNCZ02LM"};
    for (const char* m : models) {
        const PreparedDefinition* d = named(m);
        check(d && find_expose(*d, "power_outage_memory"), "w6_t1: power_outage_memory exposed");
        if (!d) continue;
        RuntimeContext& ctx = test_ctx();
        const Encoded a = encode(*d, "power_outage_memory", yes(), ctx, 0);
        bytes_are(a, {0x14, 0x5F, 0x11, 0x00, 0x02, 0xF0, 0xFF, 0x41, 0x09, 0xAA, 0x80, 0x05, 0xD1, 0x47, 0x07, 0x01,
                      0x10, 0x01}, "w6_t1: POM first write");
        check(a.r.frames_after == 1, "w6_t1: POM second write after");
        bytes_are(encode(*d, "power_outage_memory", yes(), ctx, 1),
                  {0x14, 0x5F, 0x11, 0x00, 0x02, 0xF0, 0xFF, 0x41, 0x07, 0xAA, 0x80, 0x03, 0xD3, 0x07, 0x08, 0x01},
                  "w6_t1: POM second write");
        RuntimeContext& c2 = test_ctx();
        const Value off = str("OFF");
        encode(*d, "power_outage_memory", off, c2, 0);   // the main frame first: the extra one comes from its converter
        const Encoded f = encode(*d, "power_outage_memory", off, c2, 1);
        check(f.bytes.size() == 16 && f.bytes[14] == 0x0A, "w6_t1: POM off second write 0a");
    }
}

// ── endpoint-layout fingerprints ────────────────────────────────────
constexpr std::uint16_t kIn6[] = {0, 3, 4, 5, 6, 8};
constexpr std::uint16_t kIn7[] = {0, 3, 4, 5, 6, 8, 768};
constexpr std::uint16_t kIn8[] = {0, 3, 4, 5, 6, 8, 768, 4096};
constexpr std::uint16_t kTl[]  = {4096};
constexpr std::uint16_t kOta[] = {25};
constexpr std::uint16_t kGp[]  = {33};
constexpr std::uint16_t kZcw[] = {1029, 1026, 32, 1, 3, 0};   // ZC-W1's, in another order
DeviceEndpoint ep(std::uint8_t id, std::uint16_t prof, std::uint16_t dev, std::span<const std::uint16_t> in,
                  std::span<const std::uint16_t> out = {}) {
    return DeviceEndpoint{id, prof, dev, in, out};
}
void w6_t1_layouts() {
    const DeviceEndpoint a[] = {ep(11, 49246, 528, kIn7), ep(13, 49246, 528, kTl, kTl)};
    const DeviceEndpoint b[] = {ep(11, 49246, 528, kIn7), ep(12, 260, 258, kIn7), ep(13, 49246, 57694, kTl, kTl)};
    const DeviceEndpoint c[] = {ep(11, 260, 269, kIn8, kOta), ep(242, 41440, 97, {}, kGp)};
    const DeviceEndpoint w15[] = {ep(11, 49246, 528, kIn7), ep(13, 49246, 57694, kTl, kTl), ep(15, 49246, 256, kIn7)};
    const DeviceEndpoint w10[] = {ep(10, 260, 256, kIn6), ep(11, 260, 528, kIn7), ep(13, 49246, 57694, kTl, kTl)};
    const DeviceEndpoint c15[] = {ep(11, 49246, 528, kIn7), ep(13, 49246, 57694, kTl, kTl), ep(15, 49246, 544, kIn7)};
    const DeviceEndpoint c4[] = {ep(11, 49246, 528, kIn7), ep(12, 260, 258, kIn7), ep(13, 49246, 57694, kTl, kTl),
                                 ep(15, 49246, 256, kIn7)};
    const DeviceEndpoint odd[] = {ep(11, 49246, 528, kIn7)};
    check(is(resolve("GL-C-007", "GLEDOPTO", a), "GL-C-007-1ID"), "w6_t1: GL-C-007 layout 11+13 → GL-C-007-1ID");
    check(is(resolve("GL-C-007", "GLEDOPTO", b), "GL-C-007-1ID"), "w6_t1: GL-C-007 layout 11+12+13 → GL-C-007-1ID");
    check(is(resolve("GL-C-007", "GLEDOPTO", c), "GL-C-007-1ID"), "w6_t1: GL-C-007 layout 11+242 → GL-C-007-1ID");
    check(is(resolve("GL-C-007", "GLEDOPTO", w15), "GL-C-007-2ID"), "w6_t1: GL-C-007 layout 11+13+15 → GL-C-007-2ID");
    check(is(resolve("GL-C-009", "GLEDOPTO", w15), "GL-C-007-2ID"), "w6_t1: GL-C-009 layout 11+13+15 → GL-C-007-2ID");
    check(is(resolve("GLEDOPTO", "GLEDOPTO", w10), "GL-C-007-2ID"), "w6_t1: GLEDOPTO layout 10+11+13 → GL-C-007-2ID");
    check(is(resolve("GL-C-007", "GLEDOPTO", c15), "GL-C-008-2ID"), "w6_t1: GL-C-007 EP15 dev 544 → GL-C-008-2ID");
    check(is(resolve("GL-C-007", "GLEDOPTO", c4), "GL-C-008-2ID"), "w6_t1: GL-C-007 11+12+13+15 → GL-C-008-2ID");
    check(resolve("GL-C-007", "GLEDOPTO") == nullptr, "w6_t1: GL-C-007 without endpoints: nothing (R14 kept)");
    check(resolve("GL-C-007", "GLEDOPTO", odd) == nullptr, "w6_t1: GL-C-007 with another layout: nothing");
    check(is(resolve("GL-C-009", "GLEDOPTO", odd), "GL-C-009"), "w6_t1: GL-C-009 of another layout → GL-C-009");
    check(is(resolve("GL-C-009", "GLEDOPTO"), "GL-C-009"), "w6_t1: GL-C-009 without endpoints → GL-C-009 (as before)");

    const DeviceEndpoint zc[] = {ep(1, 260, 770, kZcw, kOta)};
    const DeviceEndpoint motion[] = {ep(1, 260, 1026, kIn6, kOta)};
    check(is(resolve("TS0202", "Zbeacon", zc), "ZC-W1"), "w6_t1: Zbeacon TS0202 of ZC-W1's layout → ZC-W1");
    check(is(resolve("TS0203", "Zbeacon", zc), "ZC-W1"), "w6_t1: Zbeacon TS0203 of ZC-W1's layout → ZC-W1");
    check(is(resolve("TS0202", "Zbeacon"), "ZC-W1"), "w6_t1: Zbeacon TS0202 without endpoints → ZC-W1 (as before)");
    const PreparedDefinition* m = resolve("TS0202", "Zbeacon", motion);
    check(m && !is(m, "ZC-W1"), "w6_t1: Zbeacon TS0202 of another layout falls through (z2m: TS0202)");
    if (m) std::printf("  w6_t1: Zbeacon TS0202 motion layout → %s\n", m->model);

    // GL-C-008-2ID endpoint map: a report from endpoint 15 is the cct light.
    if (const PreparedDefinition* d = named("GL-C-008-2ID")) {
        const DispatchResult r = dispatch_zcl(*d, 0x0006, 15, report(0x0000, 0x10, {1}), test_ctx());
        check(r.merged.find("state_cct") != nullptr, "w6_t1: GL-C-008-2ID endpoint 15 = cct");
        check(find_expose(*d, "color_temp_cct") && find_expose(*d, "state_rgb"), "w6_t1: GL-C-008-2ID rgb / cct exposes");
    }
    if (const PreparedDefinition* d = named("GL-C-007-2ID")) {
        const DispatchResult r = dispatch_zcl(*d, 0x0006, 11, report(0x0000, 0x10, {1}), test_ctx());
        check(r.merged.find("state_rgb") != nullptr, "w6_t1: GL-C-007-2ID endpoint 11 = rgb");
        check(find_expose(*d, "brightness_white") != nullptr, "w6_t1: GL-C-007-2ID white light exposed");
    }
}

// ── any-manufacturer model ids (the 39 twin definitions are gone) ──
void w6_t1_any_manufacturer() {
    check(is(resolve("HS206Z", "SomeOtherCo"), "HS206Z"), "w6_t1: HS206Z with any manufacturer");
    check(is(resolve("CO_V15", nullptr), "HS1CA-M"), "w6_t1: CO_V15 without a manufacturer → HS1CA-M");
    check(is(resolve("ZG-204ZK", "HOBEIAN"), "ZG-204ZK"), "w6_t1: ZG-204ZK + HOBEIAN");
    check(is(resolve("owvfni3", "_TZE200_zzzzzzzz"), "TS0601_cover_1"), "w6_t1: owvfni3 any manufacturer → TS0601_cover_1");
    // `TS0601_cover_1` is z2m's name of 51 definitions now (it was `TS0601_cover`, 4 definitions): the old-module id lands on the definition of _TZE200_cowvfni3.
    check(resolve("owvfni3", "_TZE200_zzzzzzzz") == &devices::tuya::kDefTZE200_cover, "w6_t1: owvfni3 any manufacturer → the TS0601_cover_1 definition of _TZE200_cowvfni3");
    // No twin left: a manufacturer-gated definition followed by an ungated one with the same model and converters
    // (fingerprint-split siblings, both gated, are fine).
    const auto gated = [](const PreparedDefinition* d) { return d->manufacturer_name_prefix || d->manufacturer_names_count; };
    const auto& reg = registries();
    for (std::size_t i = 1; i < reg.size(); ++i) {
        const PreparedDefinition* x = reg[i - 1];
        const PreparedDefinition* y = reg[i];
        if (x && y && x->model && y->model && std::strcmp(x->model, y->model) == 0 && x->from_zigbee == y->from_zigbee &&
            x->exposes == y->exposes && x->to_zigbee == y->to_zigbee && gated(x) && !gated(y)) {
            std::printf("  twin left: %s\n", y->model);
            check(false, "w6_t1: no ungated twin definitions");
        }
    }
}

// ══ W6-T3 — generic class sweep ═════════════════════════════════════

// A cluster-specific client→server command frame (z2m command_* converters).
std::vector<std::uint8_t> cmd(std::uint8_t id, std::initializer_list<std::uint8_t> payload) {
    std::vector<std::uint8_t> f = {0x01, 0x07, id};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
bool r_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    const bool ok = v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
    if (!ok) std::printf("  %s: got %s\n", key, v && v->type == ValueType::StringRef && v->str ? v->str : "nothing");
    return ok;
}
bool r_uint(const DispatchResult& r, const char* key, std::uint64_t want) {
    const Value* v = r.merged.find(key);
    const bool ok = v && v->type == ValueType::Uint && v->u == want;
    if (!ok) std::printf("  %s: got %s %llu\n", key, v ? "value" : "nothing",
                         v && v->type == ValueType::Uint ? static_cast<unsigned long long>(v->u) : 0ull);
    return ok;
}
bool has_fz(const PreparedDefinition& d, const FzConverter* c) {
    for (std::size_t i = 0; i < d.from_zigbee_count; ++i)
        if (d.from_zigbee[i] == c) return true;
    return false;
}

// genLevelCtrl WithOnOff variants (z2m command_move_to_level / command_move / command_step / command_stop take
// both types); 0x00/0x04 publish action_level + action_transition_time; move/step mode != 1 is "up".
void w6_t3_level_commands() {
    namespace g = ::zhc::generic;
    const FzConverter* const plain[] = {&g::kFzCommandMoveToLevel, &g::kFzCommandMove, &g::kFzCommandStep,
                                        &g::kFzCommandStop};
    const FzConverter* const with[] = {&g::kFzCommandMoveToLevelWithOnOff, &g::kFzCommandMoveWithOnOff,
                                       &g::kFzCommandStepWithOnOff, &g::kFzCommandStopWithOnOff};
    // Models whose z2m definition takes only the plain command (a vendor-local converter, or a ZHAC extra kept
    // from the port): no twin there (W6-T3 review M-1). Index into plain[] / with[].
    struct Exempt { const char* model; std::size_t idx; };
    static constexpr Exempt kExempt[] = {
        {"99099", 1}, {"99099", 3}, {"InstaRemote", 1}, {"SBBT-104CUS", 2}, {"ZB-3008", 2}, {"ZB-3009", 2},
    };
    auto exempt = [&](const PreparedDefinition* d, std::size_t i) {
        for (const Exempt& e : kExempt)
            if (e.idx == i && is(d, e.model)) return true;
        return false;
    };
    int missing = 0;
    for (const PreparedDefinition* d : registries())
        for (std::size_t i = 0; d && i < 4; ++i) {
            if (exempt(d, i)) {
                if (has_fz(*d, with[i])) {
                    std::printf("  WithOnOff twin z2m does not decode: %s #%zu\n", d->model, i);
                    check(false, "w6_t3: no WithOnOff twin where z2m has none");
                }
                continue;
            }
            if (has_fz(*d, plain[i]) && !has_fz(*d, with[i])) {
                if (missing++ < 10) std::printf("  no WithOnOff twin: %s #%zu\n", d->model, i);
            }
        }
    if (missing) std::printf("  %d definitions miss a WithOnOff level decoder\n", missing);
    check(missing == 0, "w6_t3: every plain level-command decoder has its WithOnOff twin");

    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* zs = named("ZS230002");
    const PreparedDefinition* robb = named("ZS232000178");
    const PreparedDefinition* av = named("AV2010/23");
    check(zs && robb && av, "w6_t3: level-command defs present");
    if (!zs || !robb || !av) return;
    auto r = dispatch_zcl(*zs, 0x0008, 1, cmd(0x04, {0x80, 0x0A, 0x00}), ctx);
    check(r_str(r, "action", "brightness_move_to_level"), "w6_t3: ZS230002 0x04 action");
    check(r_uint(r, "action_level", 128), "w6_t3: ZS230002 0x04 action_level 128");
    check(r_float(r, "action_transition_time", 1.0), "w6_t3: ZS230002 0x04 action_transition_time 1");
    check(!r.merged.find("level"), "w6_t3: moveToLevel no longer publishes bare level");
    r = dispatch_zcl(*zs, 0x0008, 1, cmd(0x00, {0x10, 0x05, 0x00}), ctx);
    check(r_uint(r, "action_level", 16) && r_float(r, "action_transition_time", 0.5), "w6_t3: ZS230002 0x00 level 16, 0.5 s");
    r = dispatch_zcl(*robb, 0x0008, 1, cmd(0x05, {0x01, 0x32}), ctx);
    check(r_str(r, "action", "brightness_move_down") && r_uint(r, "action_rate", 50), "w6_t3: ZS232000178 0x05 move down rate 50");
    r = dispatch_zcl(*robb, 0x0008, 1, cmd(0x01, {0x02, 0x10}), ctx);
    check(r_str(r, "action", "brightness_move_up"), "w6_t3: reserved move mode 2 → up (z2m)");
    r = dispatch_zcl(*robb, 0x0008, 1, cmd(0x07, {}), ctx);
    check(r_str(r, "action", "brightness_stop"), "w6_t3: ZS232000178 0x07 stop");
    r = dispatch_zcl(*av, 0x0008, 1, cmd(0x06, {0x01, 0x20, 0x14, 0x00}), ctx);
    check(r_str(r, "action", "brightness_step_down") && r_uint(r, "action_step_size", 32) &&
              r_float(r, "action_transition_time", 2.0), "w6_t3: AV2010/23 0x06 step down 32, 2 s");
    r = dispatch_zcl(*av, 0x0008, 1, cmd(0x02, {0x03, 0x20, 0x00, 0x00}), ctx);
    check(r_str(r, "action", "brightness_step_up"), "w6_t3: reserved step mode 3 → up (z2m)");
}

// z2m fz.battery: batteryPercentageRemaining / 2, precisionRound 2 → 151 = 75.5.
void w6_t3_battery() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* robb = named("ZS232000178");
    if (!robb) return;
    auto r = dispatch_zcl(*robb, 0x0001, 1, report(0x0021, 0x20, {151}), ctx);
    check(r_float(r, "battery", 75.5), "w6_t3: battery 151 → 75.5");
    r = dispatch_zcl(*robb, 0x0001, 1, report(0x0021, 0x20, {150}), ctx);
    check(r_uint(r, "battery", 75), "w6_t3: battery 150 → 75");
    r = dispatch_zcl(*robb, 0x0001, 1, report(0x0021, 0x20, {255}), ctx);
    check(!r.merged.find("battery"), "w6_t3: battery 255 invalid");
}

bool r_num(const DispatchResult& r, const char* key, double want) {
    const Value* v = r.merged.find(key);
    double got = 0;
    bool ok = v != nullptr;
    if (v && v->type == ValueType::Float) got = v->f;
    else if (v && v->type == ValueType::Uint) got = static_cast<double>(v->u);
    else if (v && v->type == ValueType::Int) got = static_cast<double>(v->i);
    else ok = false;
    ok = ok && std::fabs(got - want) < 1e-3;
    if (!ok) std::printf("  %s: got %s %f (want %f)\n", key, v ? "value" : "nothing", got, want);
    return ok;
}
bool exposes_all(const PreparedDefinition& d, std::initializer_list<const char*> names, const char* what) {
    bool ok = true;
    for (const char* n : names)
        if (!find_expose(d, n)) { std::printf("  %s: no expose %s\n", what, n); ok = false; }
    check(ok, what);
    return ok;
}

// TS0121_plug / TS011F_plug_3: z2m electricityMeasurementPoll + the pairs z2m's configure saves.
void w6_t3_meter_polls() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* p121 = resolve("TS0121", "_TZ3000_8nkb7mof");
    const PreparedDefinition* p3 = resolve("TS011F", "_TZ3000_2uollq9d");
    check(p121 && p121->meter_poll == kMeterPollElectrical, "w6_t3: TS0121 polls haElectricalMeasurement");
    check(is(p3, "TS011F_plug_3") && (p3->meter_poll & kMeterPollElectrical) && (p3->meter_poll & kMeterPollMetering),
          "w6_t3: TS011F_plug_3 polls electrical + metering");
    if (!p121 || !p3) return;
    exposes_all(*p121, {"power", "current", "voltage", "energy"}, "w6_t3: TS0121 meter exposes");
    exposes_all(*p3, {"power", "current", "voltage", "energy"}, "w6_t3: TS011F_plug_3 meter exposes");
    for (const PreparedDefinition* d : {p121, p3}) {
        auto r = dispatch_zcl(*d, 0x0B04, 1, report(0x050B, 0x29, {0x7B, 0x00}), ctx);   // activePower 123
        check(r_num(r, "power", 123), "w6_t3: plug power 123 W (divisor 1)");
        r = dispatch_zcl(*d, 0x0B04, 1, report(0x0508, 0x21, {0xDC, 0x05}), ctx);        // rmsCurrent 1500
        check(r_num(r, "current", 1.5), "w6_t3: plug current 1500 → 1.5 A (divisor 1000)");
        r = dispatch_zcl(*d, 0x0702, 1, report(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}), ctx);   // 12345
        check(r_num(r, "energy", 123.45), "w6_t3: plug energy 12345 → 123.45 kWh (divisor 100)");
    }
    bool binds_meter = false;
    for (std::size_t i = 0; i < p3->bindings_count; ++i)
        binds_meter |= p3->bindings[i].cluster_id == 0x0B04 || p3->bindings[i].cluster_id == 0x0702;
    check(!binds_meter, "w6_t3: TS011F_plug_3 binds no meter cluster (z2m: poll only)");
}

// z2m configure reads (the hub supplement did them before C5D): a Read step on the cluster naming the attribute.
bool reads(const PreparedDefinition& d, std::uint16_t cluster, std::uint16_t attr) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cluster || !s.payload) continue;
        for (std::size_t k = 0; k + 1 < s.payload_len; k += 2)
            if ((s.payload[k] | (s.payload[k + 1] << 8)) == attr) return true;
    }
    return false;
}
bool binds(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].cluster_id == cluster) return true;
    return false;
}
void w6_t3_configure_reads() {
    struct Row { const char* model; std::uint16_t cluster; std::uint16_t attr; };
    static constexpr Row kRows[] = {
        {"AY-204Z", 0x0001, 0x0021}, {"TS1101__TZ3000_7ysdnebc", 0x0006, 0x0000},
        {"TS1002__TZ3000_etufnltx", 0x0001, 0x0021}, {"TS0601__TZ3000_kkerjand", 0x0001, 0x0021},
        {"TS0049__TZ3000_kz1anoi8", 0x0001, 0x0021}, {"TS0049__TZ3000_kz1anoi8", 0x0006, 0x0000},
        {"TS0207__TZ3210_p68kms0l", 0x0001, 0x0021}, {"TS0207__TZ3210_tgvtvdoc", 0x0001, 0x0021},
        {"TS0049__TZ3290_ixd9mvv4", 0x0001, 0x0021}, {"TS0049__TZ3290_ixd9mvv4", 0x0006, 0x0000},
        {"TS0601__TZE200_juzago6i", 0x0001, 0x0021}, {"TS0501B_dimmer", 0x0006, 0x0000},
        {"TS004F__TZ3000_egvb1p2g", 0x0006, 0x8004}, {"TS004F__TZ3000_egvb1p2g", 0x0001, 0x0020},
        {"TS004F__TZ3000_ja5osu5g", 0x0001, 0x0021}, {"TS004F__TZ3000_kaflzta4", 0x0001, 0x0021},
        {"TS004F__TZ3000_kjfzuycl", 0x0001, 0x0021}, {"TS004F__TZ3000_lrfvzq1e", 0x0001, 0x0021},
        {"SNZB-01-KF", 0x0001, 0x0020}, {"SNZB-03", 0x0001, 0x0021}, {"SNZB-04", 0x0001, 0x0020},
        {"SNZB-04P", 0x0001, 0x0021}, {"4512793", 0x0001, 0x0021}, {"SBBT-102C", 0x0001, 0x0021},
        {"SBBT-104CUS", 0x0001, 0x0021}, {"SBRC-005B-B", 0x0001, 0x0021}, {"BN-600087", 0x0001, 0x0021},
        {"IRB-4-1-00", 0x0405, 0x0000}, {"IRB-4-1-00", 0x0201, 0x001C}, {"IRB-4-1-00", 0x0202, 0x0000},
    };
    for (const Row& r : kRows) {
        const PreparedDefinition* d = named(r.model);
        if (!d || !reads(*d, r.cluster, r.attr)) {
            std::printf("  %s: no configure read %04X/%04X\n", r.model, r.cluster, r.attr);
            check(false, "w6_t3: z2m configure read");
        }
    }
}

// Binds z2m does not make are gone (ruling ledger 113); the hub's supplement still stays off each cluster
// because the definition decodes it or exposes its key (zhac_adapter_fallback.cpp base_handles_cluster).
void w6_t3_bind_cleanup() {
    struct Row { const char* model; std::uint16_t cluster; const char* key; };
    static constexpr Row kRows[] = {
        {"ZB-SW05", 0x0006, "state"}, {"GLSK3ZB-1713", 0x0006, "state"},
        {"HA-ZM12/24-4K", 0x0006, "state"}, {"HA-ZM12/24-4K", 0x0008, "brightness"},
        {"HA-ZM12mw2-4K", 0x0006, "state"}, {"HA-ZM12mw2-4K", 0x0008, "brightness"},
        {"TS130F_dual", 0x0102, nullptr}, {"RL804QZB", 0x0006, "state"}, {"R30W3Z", 0x0006, "state"},
        {"QARZ1DC", 0x0006, "state"}, {"QARZDC1LR", 0x0006, "state"}, {"QARZ2LR", 0x0006, "state"},
        {"QARZ3LR", 0x0006, "state"}, {"QARZ4LR", 0x0006, "state"}, {"QAT42Z1", 0x0006, "state"},
        {"QAT42Z2", 0x0006, "state"}, {"046677585235", 0x0006, "state"}, {"046677585235", 0x0008, "brightness"},
        {"046677585235", 0x0300, "color_x"}, {"SM309-S-2CH", 0x0006, "state"},
        {"SM309-S-2CH", 0x0008, "brightness"}, {"ZG-305Z", 0x0006, "state"}, {"KES-606US-L4", 0x0006, "state"},
        {"ZMO-606-P2", 0x0006, "state"}, {"YNDX_00537", 0xFC03, nullptr},
        {"YNDX_00530", 0xFC03, nullptr}, {"YNDX_00531", 0xFC03, nullptr}, {"YNDX_00538", 0xFC03, nullptr},
        {"YNDX_00532", 0xFC03, nullptr},
    };
    for (const Row& r : kRows) {
        const PreparedDefinition* d = named(r.model);
        if (!d) { std::printf("  %s: not registered\n", r.model); check(false, "w6_t3: bind cleanup def"); continue; }
        if (binds(*d, r.cluster)) {
            std::printf("  %s still binds %04X\n", r.model, r.cluster);
            check(false, "w6_t3: non-z2m bind removed");
        }
        if (!r.key) continue;
        bool handled = false;
        const char* name = cluster_id_to_name(r.cluster);
        for (std::size_t i = 0; i < d->from_zigbee_count; ++i)
            handled |= d->from_zigbee[i]->cluster && name && std::strcmp(d->from_zigbee[i]->cluster, name) == 0;
        for (std::size_t i = 0; i < d->exposes_count; ++i)
            handled |= d->exposes[i].name && std::strncmp(d->exposes[i].name, r.key, std::strlen(r.key)) == 0;
        if (!handled) std::printf("  %s: hub would supplement %04X\n", r.model, r.cluster);
        check(handled, "w6_t3: cluster still handled by the definition (no hub supplement)");
    }
    const PreparedDefinition* s2 = named("S2");
    check(s2 && binds(*s2, 0x0702) && !binds(*s2, 0x0006), "w6_t3: Ubisys S2 keeps seMetering on 5 only");
    // Fix round 1 I-1: the ssIasZone binds stay until the hub enrols IAS zones at interview as herdsman does (C11).
    const PreparedDefinition* lpc = named("LPC-V1");
    check(lpc && binds(*lpc, 0x0500) && lpc->bindings_count == 5 && lpc->bindings_optional_count == 1,
          "w6_t3: LPC-V1 keeps its optional ssIasZone bind (Safety)");
    const PreparedDefinition* usb = named("ZigUSB_C6");
    check(usb && binds(*usb, 0x0500), "w6_t3: ZigUSB_C6 keeps its ssIasZone bind");
    const PreparedDefinition* p3 = resolve("TS011F", "_TZ3000_2uollq9d");
    check(is(p3, "TS011F_plug_3") && p3->bindings_count == 0, "w6_t3: TS011F_plug_3 binds nothing (z2m)");
}

// Tuya inchingSwitch: manuSpecificTuya4 (0xE000) setInchingSwitch 0xFB, payload = ASCII of base64([state, hi, lo])
// per endpoint (z2m valueConverter.inchingSwitch.to + Buffer.from of that string).
void w6_t3_inching() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* fzb = resolve("TS0001", "_TZ3000_65ajyxua");
    const PreparedDefinition* nfzb2 = resolve("TS0002", "_TZ3210_5ksufhqi");
    const PreparedDefinition* sm2 = resolve("TS0003", "_TZ3000_4o16jdca");
    check(is(fzb, "FZB-1") && is(nfzb2, "NFZB-2") && is(sm2, "TS0003_switch_module_2"), "w6_t3: inching defs resolve");
    if (!fzb || !nfzb2 || !sm2) return;
    exposes_all(*fzb, {"inching_control_1", "inching_time_1"}, "w6_t3: FZB-1 inching exposes");
    exposes_all(*nfzb2, {"inching_control_1", "inching_time_1", "inching_control_2", "inching_time_2"},
                "w6_t3: NFZB-2 inching exposes");
    for (const char* m : {"TS0002", "TYZGTH4CH-D1RF", "NFZB-03"}) {
        const PreparedDefinition* d = named(m);
        check(d && find_expose(*d, "inching_control_1"), "w6_t3: inching expose on TS0002 / TYZGTH4CH-D1RF / NFZB-03");
    }
    check(!find_expose(*sm2, "inching_control_1"), "w6_t3: TS0003_switch_module_2 inching exposes only for mzcp0of6 (deferred)");

    auto e = encode(*fzb, "inching_control_set", str("{\"inching_control_1\":\"ENABLE\",\"inching_time_1\":10}"), ctx);
    bytes_are(e, {0x01, 0x00, 0xFB, 'A', 'Q', 'A', 'K'}, "w6_t3: FZB-1 inching object → AQAK");
    check(e.r.cluster_id == 0xE000, "w6_t3: inching on manuSpecificTuya4 0xE000");
    e = encode(*nfzb2, "inching_control_set",
               str("{\"inching_control_2\":\"ENABLE\",\"inching_time_2\":300,\"inching_control_1\":\"DISABLE\"}"), ctx);
    bytes_are(e, {0x01, 0x00, 0xFB, 'A', 'w', 'E', 's'}, "w6_t3: NFZB-2 gang 2 only (gang 1 lacks its time) → AwEs");
    // Flat features: the sibling from the same message.
    const KeyValue msg[] = {{"inching_control_1", str("ENABLE")}, {"inching_time_1", num(5)}};
    ctx.tz_message = msg; ctx.tz_message_count = 2; ctx.tz_consumed = 0;
    e = encode(*nfzb2, "inching_control_1", str("ENABLE"), ctx);
    bytes_are(e, {0x01, 0x00, 0xFB, 'A', 'Q', 'A', 'F'}, "w6_t3: flat inching_control_1 + inching_time_1 → AQAF");
    check(e.r.consumed & 2u, "w6_t3: inching_time_1 consumed");
    ctx.tz_message = nullptr; ctx.tz_message_count = 0; ctx.tz_consumed = 0;
    e = encode(*nfzb2, "inching_time_2", num(7), ctx);
    check(!e.r.ok, "w6_t3: flat inching_time_2 without its control is refused");
    e = encode(*nfzb2, "inching_control_set", str("{\"inching_control_1\":\"ENABLE\",\"inching_time_1\":70000}"), ctx);
    check(!e.r.ok, "w6_t3: inching time above 65535 refused");
}

// gated() wrappers gone where they only repeated the dispatcher's cluster match: a manufacturer-specific frame of
// the converter's own cluster (the decoder leaves it unnamed) reaches it, as z2m decodes it (D1 M-3, ledger 256).
void w6_t3_gated() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* hzc = named("T000R_ZG");
    const PreparedDefinition* rep = named("RS-T03AZG");
    check(hzc && rep, "w6_t3: gated defs present");
    if (!hzc || !rep) return;
    // manufacturer-specific report (FC 0x1C, code 0x1234): hvacThermostat 0x8001 bool true → frost.
    auto r = dispatch_zcl(*hzc, 0x0201, 1, {0x1C, 0x34, 0x12, 0x01, 0x0A, 0x01, 0x80, 0x10, 0x01}, ctx);
    const Value* v = r.merged.find("frost");
    check(v && ((v->type == ValueType::Bool && v->b) || (v->type == ValueType::StringRef && v->str)),
          "w6_t3: T000R_ZG manufacturer-specific hvacThermostat frame decodes frost");
    r = dispatch_zcl(*rep, 0x0006, 1, {0x1C, 0x34, 0x12, 0x01, 0x0A, 0x00, 0x00, 0x10, 0x01}, ctx);
    check(r.merged.find("state") != nullptr, "w6_t3: RS-T03AZG manufacturer-specific genOnOff frame decodes state");
}

// Trust ZYCT-202: z2m matches its 17-NUL model id; the hub renders the control bytes as '?' (W6-T2).
void w6_t3_zyct202() {
    check(is(resolve("?????????????????", nullptr), "ZYCT-202"), "w6_t3: 17 x '?' model id → ZYCT-202");
    check(is(resolve("?????????????????", "????????????????"), "ZYCT-202"), "w6_t3: with a NUL manufacturer too");
    check(is(resolve("ZLL-NonColorController", nullptr), "ZYCT-202"), "w6_t3: ZLL-NonColorController still ZYCT-202");
}

// Electrical extras the D2 decoders already publish, now exposed as z2m (ac_frequency, power_factor, apparent
// power, phases B/C, produced energy, tiers).
void w6_t3_meter_extras() {
    struct Row { const char* model; std::initializer_list<const char*> keys; };
    const Row rows[] = {
        {"064882", {"power_apparent"}}, {"067775/741811", {"power_apparent"}}, {"412015", {"power_apparent"}},
        {"412175", {"power_phase_b", "power_phase_c", "power_apparent", "power_apparent_phase_b", "power_apparent_phase_c"}},
        {"PMM-300Z2", {"produced_energy"}}, {"PMM-300Z3", {"produced_energy"}},
        {"3RSP02028BZ", {"ac_frequency", "power_factor"}}, {"3RSPE01044BZ", {"ac_frequency", "power_factor"}},
        {"TS0001_power-SlD", {"ac_frequency"}}, {"TS011F_plug-SlD", {"ac_frequency"}},
        {"ElectricityMeter-ABC-DIY", {"power_phase_b", "voltage_phase_c", "current_phase_b", "energy_tier_4"}},
        {"Electricity Meter TLSR8258", {"energy_tier_1", "energy_tier_2", "energy_tier_3", "energy_tier_4"}},
        {"SMRZB-143", {"ac_frequency"}}, {"SPLZB-131", {"ac_frequency"}}, {"SPLZB-132", {"ac_frequency"}},
        {"SPLZB-134", {"ac_frequency"}}, {"SPLZB-137", {"ac_frequency"}}, {"SPLZB-141", {"ac_frequency"}},
        {"ZHEMI101", {"produced_energy"}},
        {"Mercury_3ph_Counter", {"power_phase_b", "power_phase_c", "voltage_phase_b", "current_phase_c"}},
        {"EMIZB-151", {"produced_energy", "energy_tier_1", "energy_tier_2", "power_phase_b", "voltage_phase_c"}},
        {"SEM-4-1-00", {"ac_frequency", "power_factor", "power_apparent", "produced_energy"}},
    };
    for (const Row& r : rows) {
        const PreparedDefinition* d = named(r.model);
        if (!d) { std::printf("  %s not registered\n", r.model); check(false, "w6_t3: meter extras def"); continue; }
        exposes_all(*d, r.keys, "w6_t3: meter extras exposed");
    }
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* spl = named("SPLZB-131");
    const PreparedDefinition* emi = named("EMIZB-151");
    const PreparedDefinition* sem = named("SEM-4-1-00");
    if (!spl || !emi || !sem) return;
    auto r = dispatch_zcl(*spl, 0x0B04, 2, report(0x0300, 0x21, {50, 0}), ctx);
    check(r_num(r, "ac_frequency", 50), "w6_t3: SPLZB-131 acFrequency 50 Hz");
    r = dispatch_zcl(*emi, 0x0B04, 2, report(0x090B, 0x29, {100, 0}), ctx);
    check(r_num(r, "power_phase_b", 100), "w6_t3: EMIZB-151 activePowerPhB 100 W");
    r = dispatch_zcl(*sem, 0x0B04, 1, report(0x0510, 0x28, {90}), ctx);
    check(r_num(r, "power_factor", 0.9), "w6_t3: SEM-4-1-00 powerFactor 90 → 0.9");
}

// ── W6-T3b: m.electricityMeter / reporting.ts meter configure as z2m runs it (parity_sls_w6_meter.inc) ──
#include "parity_sls_w6_meter.inc"

bool meter_cluster(std::uint16_t c) { return c == 0x0702 || c == 0x0B04; }
std::string joined(std::vector<std::string> v, bool dedupe = true) {
    std::sort(v.begin(), v.end());
    if (dedupe) v.erase(std::unique(v.begin(), v.end()), v.end());   // a doubled row / bind must show
    std::string s;
    for (const std::string& t : v) s += (s.empty() ? "" : " ") + t;
    return s;
}
// The divisor attribute of the pair a multiplier / divisor id belongs to (0 = not a pair attribute).
std::uint16_t pair_divisor(std::uint16_t cl, std::uint16_t a) {
    if (cl == 0x0702) return (a == 0x0301 || a == 0x0302) ? 0x0302 : 0;
    if ((a >= 0x0600 && a <= 0x0605) || (a >= 0x0200 && a <= 0x0205)) return (a & 1) ? a : a + 1;
    return (a == 0x0400 || a == 0x0401) ? 0x0401 : 0;
}
std::string meter_rows(const PreparedDefinition& d) {
    std::vector<std::string> v;
    char b[96];
    for (std::size_t i = 0; i < d.reports_count; ++i) {
        const ReportingSpec& r = d.reports[i];
        if (!meter_cluster(r.cluster_id)) continue;
        std::snprintf(b, sizeof b, "%u:%04x:%04x:%02x:%u:%u:%u:%c", r.endpoint, r.cluster_id, r.attr_id, r.attr_type,
                      r.min_interval, r.max_interval, (unsigned)r.reportable_change,
                      (r.flags & kReportFlagMeterChange) ? 'S' : 'F');
        v.emplace_back(b);
    }
    return joined(v, false);
}
std::string meter_reads(const PreparedDefinition& d) {
    std::vector<std::string> v;
    char b[32];
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || !meter_cluster(s.cluster_id) || is_poll_step(s) || !s.payload || s.manu_code)
            continue;   // a manufacturer-specific read (Develco interfaceMode 0x0302) is not a pair read
        const unsigned ep = (s.endpoint == 0 && !(s.flags & kStepFlagEveryEndpoint)) ? 1u : s.endpoint;
        for (std::size_t k = 0; k + 1 < s.payload_len; k += 2) {
            const std::uint16_t a = static_cast<std::uint16_t>(s.payload[k] | (s.payload[k + 1] << 8));
            if (const std::uint16_t p = pair_divisor(s.cluster_id, a)) {
                std::snprintf(b, sizeof b, "%u:%04x:%04x", ep, s.cluster_id, p);
                v.emplace_back(b);
            }
        }
    }
    return joined(v);
}
std::string meter_binds(const PreparedDefinition& d) {
    std::vector<std::string> v;
    char b[16];
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (meter_cluster(d.bindings[i].cluster_id)) {
            std::snprintf(b, sizeof b, "%u:%04x", d.bindings[i].endpoint, d.bindings[i].cluster_id);
            v.emplace_back(b);
        }
    return joined(v, false);
}
std::string meter_pins(const PreparedDefinition& d) {
    std::vector<std::string> v;
    char b[40];
    for (std::size_t i = 0; i < d.from_zigbee_count; ++i) {
        const FzConverter* f = d.from_zigbee[i];
        if (!f || f->family != FrameFamily::Zcl || !f->user_config) continue;
        if (f->fn.zcl_fn != &generic::fz_metering && f->fn.zcl_fn != &generic::fz_electrical_measurement &&
            f->fn.zcl_fn != &generic::fz_electrical_totals)
            continue;
        const auto* mp = static_cast<const generic::MeterPins*>(f->user_config);
        for (std::size_t k = 0; k < mp->count; ++k) {
            std::snprintf(b, sizeof b, "%04x:%u:%u", mp->pins[k].divisor_attr, (unsigned)mp->pins[k].multiplier,
                          (unsigned)mp->pins[k].divisor);
            v.emplace_back(b);
        }
    }
    return joined(v);
}
bool same(const std::string& got, const char* want, const char* model, const char* what) {
    if (got == want) return true;
    std::printf("  %s %s\n    want: %s\n    got:  %s\n", model, what, want, got.c_str());
    return false;
}
void w6_t3b_meter_configure() {
    for (const MeterCase& c : kMeterCases) {
        const PreparedDefinition* d = resolve(c.zm, c.manu);
        if (!is(d, c.model)) {
            std::printf("  %s/%s -> %s, want %s\n", c.zm, c.manu ? c.manu : "-", d && d->model ? d->model : "-", c.model);
            check(false, "w6_t3b: probe resolves");
            continue;
        }
        check(same(meter_rows(*d), c.rows, c.model, "reports"), "w6_t3b: meter reporting = z2m");
        check(same(meter_reads(*d), c.reads, c.model, "pair reads"), "w6_t3b: multiplier/divisor reads = z2m");
        check(same(meter_binds(*d), c.binds, c.model, "binds"), "w6_t3b: meter binds = z2m");
        if (std::strcmp(c.pins, "*") != 0)
            check(same(meter_pins(*d), c.pins, c.model, "pins"), "w6_t3b: pinned pairs = z2m saved pairs");
        std::string keys = c.keys;
        for (std::size_t p = 0; p < keys.size();) {
            std::size_t e = keys.find(' ', p);
            if (e == std::string::npos) e = keys.size();
            const std::string k = keys.substr(p, e - p);
            if (!k.empty() && !find_expose(*d, k.c_str())) {
                std::printf("  %s: no expose %s\n", c.model, k.c_str());
                check(false, "w6_t3b: meter expose = z2m");
            }
            p = e + 1;
        }
        // A report of each pinned reading decodes to z2m's raw x multiplier / divisor.
        std::string dec = c.decode;
        for (std::size_t p = 0; p < dec.size();) {
            std::size_t e = dec.find(' ', p);
            if (e == std::string::npos) e = dec.size();
            unsigned ep = 0, cl = 0, attr = 0, type = 0;
            unsigned long long raw = 0;
            char key[40] = {};
            double want = 0;
            if (std::sscanf(dec.substr(p, e - p).c_str(), "%u:%x:%x:%x:%llu:%39[^:]:%lf", &ep, &cl, &attr, &type, &raw,
                            key, &want) == 7) {
                const std::size_t n = type == 0x25 ? 6 : 2;
                std::vector<std::uint8_t> zcl = {0x18, 0x01, 0x0A, static_cast<std::uint8_t>(attr & 0xFF),
                                                 static_cast<std::uint8_t>(attr >> 8), static_cast<std::uint8_t>(type)};
                for (std::size_t b = 0; b < n; ++b) zcl.push_back(static_cast<std::uint8_t>(raw >> (8 * b)));
                RuntimeContext& dctx = test_ctx();
                auto r = dispatch_zcl(*d, static_cast<std::uint16_t>(cl), static_cast<std::uint8_t>(ep), zcl, dctx);
                // z2m publishes raw x factor; the generic decoders round to 2 decimals (D2), the vendor ones may not.
                const Value* v = r.merged.find(key);
                const double got = !v ? -1e30 : v->type == ValueType::Float ? v->f
                                 : v->type == ValueType::Uint ? static_cast<double>(v->u)
                                 : v->type == ValueType::Int ? static_cast<double>(v->i) : -1e30;
                if (std::fabs(got - want) > 0.0051 + std::fabs(want) * 1e-6) {
                    std::printf("  %s: %04X/%04X raw %llu → %s %g, want %g\n", c.model, cl, attr, raw, key, got, want);
                    check(false, "w6_t3b: pinned decode = z2m");
                }
            }
            p = e + 1;
        }
    }
    // m.electricityMeter is cluster "both": fz.electrical_measurement decodes haElectricalMeasurement, factor
    // multiplier / divisor when both are known, else 1 (fromZigbee.ts electrical_measurement).
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* th = named("TH1123ZB");
    const PreparedDefinition* bsp = named("BSP-FZ2");
    if (!th || !bsp) { check(false, "w6_t3b: TH1123ZB / BSP-FZ2 registered"); return; }
    auto r = dispatch_zcl(*th, 0x0B04, 1, report(0x0505, 0x21, {0xF0, 0x00}), ctx);
    check(r_num(r, "voltage", 240), "w6_t3b: TH1123ZB rmsVoltage 240 → voltage 240 (no pair: factor 1)");
    r = dispatch_zcl(*bsp, 0x0B04, 1, report(0x050B, 0x29, {0x2C, 0x01}), ctx);
    check(r_num(r, "power", 300), "w6_t3b: BSP-FZ2 activePower 300 → power 300 W");
    // Pinned pairs (z2m electricityMeter({current: {divisor: 1000}, energy: {divisor: 100}, …}) saves them): the
    // decoders scale by the pin whatever the device answers.
    const PreparedDefinition* innr = named("SP 120");
    const PreparedDefinition* esw = named("SZ-ESW01");
    if (!innr || !esw) { check(false, "w6_t3b: SP 120 / SZ-ESW01 registered"); return; }
    r = dispatch_zcl(*innr, 0x0B04, 1, report(0x0508, 0x21, {0xDC, 0x05}), ctx);
    check(r_num(r, "current", 1.5), "w6_t3b: SP 120 rmsCurrent 1500 / 1000 → 1.5 A");
    r = dispatch_zcl(*innr, 0x0702, 1, report(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}), ctx);
    check(r_num(r, "energy", 123.45), "w6_t3b: SP 120 currentSummDelivered 12345 / 100 → 123.45 kWh");
    r = dispatch_zcl(*esw, 0x0702, 1, report(0x0000, 0x25, {0xA0, 0x25, 0x26, 0, 0, 0}), ctx);
    check(r_num(r, "energy", 2.5), "w6_t3b: SZ-ESW01 currentSummDelivered 2500000 / 1000000 → 2.5 kWh");
}

// ══ W6-T2 phase B — z2m light_onoff_brightness: state and brightness in one message ══
// The generic state writer takes brightness / brightness_percent, the brightness writer takes state (W6-T1
// multi-key): ON + level = one moveToLevelWithOnOff; OFF (+ any level) = Off (moveToLevelWithOnOff 0 with a
// transition or level 0); a level alone as before.
const PreparedDefinition* generic_light() {
    for (const PreparedDefinition* d : registries()) {
        if (!d || d->endpoint_map_count) continue;
        bool st = false, br = false;
        for (std::size_t i = 0; i < d->to_zigbee_count; ++i) {
            st |= d->to_zigbee[i] == &generic::kTzOnOff;
            br |= d->to_zigbee[i] == &generic::kTzBrightness;
        }
        if (st && br) return d;
    }
    return nullptr;
}
// The shadow the light writers read (state_text): nullptr = no hook / not kept.
const char* g_shadow_state = nullptr;
const char* g_shadow_brightness = nullptr;
bool shadow_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = std::strcmp(key, "state") == 0 ? g_shadow_state
                  : std::strcmp(key, "brightness") == 0 ? g_shadow_brightness : nullptr;
    if (!v || std::strlen(v) + 1 > cap) return false;
    std::strcpy(out, v);
    return true;
}
Encoded with_msg(const PreparedDefinition& d, const char* key, std::initializer_list<KeyValue> msg,
                 std::uint16_t transition_ds = kTransitionUnset, std::uint8_t frame = 0,
                 const char* shadow_state = nullptr) {
    RuntimeContext& ctx = test_ctx();
    static std::vector<KeyValue> buf;
    buf.assign(msg.begin(), msg.end());
    const std::size_t n = buf.size();
    ctx.tz_message = buf.data(); ctx.tz_message_count = static_cast<std::uint8_t>(n); ctx.tz_consumed = 0;
    ctx.transition_ds = transition_ds;
    g_shadow_state = shadow_state;
    ctx.state_text = shadow_state ? &shadow_text : nullptr;
    const Value* v = nullptr;
    for (std::size_t i = 0; i < n; ++i) if (std::strcmp(buf[i].key, key) == 0) v = &buf[i].value;
    Encoded e{};
    if (v && frame) (void)encode(d, key, *v, ctx, 0);   // extra frames come after the main one on the same ctx
    if (v) e = encode(d, key, *v, ctx, frame);
    else check(false, "w6_t2b: with_msg key in the message");
    ctx.tz_message = nullptr; ctx.tz_message_count = 0; ctx.tz_consumed = 0; ctx.transition_ds = kTransitionUnset;
    ctx.state_text = nullptr; ctx.tz_frame = 0; g_shadow_state = nullptr;
    return e;
}
const PreparedDefinition* light_with(const TzConverter* level, bool multi) {
    for (const PreparedDefinition* d : registries()) {
        if (!d || (d->endpoint_map_count != 0) != multi) continue;
        bool st = false, br = false;
        for (std::size_t i = 0; i < d->to_zigbee_count; ++i) {
            if (d->to_zigbee[i] && d->to_zigbee[i]->key && std::strcmp(d->to_zigbee[i]->key, "state") == 0 && !st)
                st = d->to_zigbee[i] == &generic::kTzOnOff;
            if (d->to_zigbee[i] && d->to_zigbee[i]->key && std::strcmp(d->to_zigbee[i]->key, "brightness") == 0 && !br)
                br = d->to_zigbee[i] == level;
        }
        if (st && br) return d;
    }
    return nullptr;
}
void w6_t2b_light_onoff_brightness() {
    const PreparedDefinition* l = generic_light();
    check(l != nullptr, "w6_t2b: a generic single-endpoint light");
    if (!l) return;
    std::printf("  w6_t2b: generic light %s\n", l->model);
    // ON + brightness: one moveToLevelWithOnOff, whichever key's converter runs.
    auto e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness", num(100)}});
    bytes_are(e, {0x11, 0x00, 0x04, 100, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {ON, 100} from state → moveToLevelWithOnOff 100");
    check(e.r.cluster_id == 0x0008 && (e.r.consumed & 2u), "w6_t2b: ON + brightness on genLevelCtrl, brightness consumed");
    e = with_msg(*l, "brightness", {{"state", str("ON")}, {"brightness", num(100)}});
    bytes_are(e, {0x11, 0x00, 0x04, 100, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {ON, 100} from brightness → same frame");
    check(e.r.cluster_id == 0x0008 && (e.r.consumed & 1u), "w6_t2b: state consumed by brightness");
    // OFF + brightness: Off only (z2m), from either converter.
    e = with_msg(*l, "brightness", {{"brightness", num(100)}, {"state", str("OFF")}});
    bytes_are(e, {0x11, 0x00, 0x00}, "w6_t2b: {OFF, 100} from brightness → Off");
    check(e.r.cluster_id == 0x0006 && (e.r.consumed & 2u), "w6_t2b: Off on genOnOff, state consumed");
    e = with_msg(*l, "state", {{"state", str("OFF")}, {"brightness", num(100)}});
    bytes_are(e, {0x11, 0x00, 0x00}, "w6_t2b: {OFF, 100} from state → Off");
    check(e.r.cluster_id == 0x0006 && (e.r.consumed & 2u), "w6_t2b: brightness consumed by OFF");
    // brightness alone: as before.
    e = with_msg(*l, "brightness", {{"brightness", num(100)}});
    bytes_are(e, {0x11, 0x00, 0x04, 100, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {100} → moveToLevelWithOnOff 100");
    // with a transition: in the one frame.
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness", num(100)}}, 20);
    bytes_are(e, {0x11, 0x00, 0x04, 100, 20, 0x00, 0x00, 0x00}, "w6_t2b: {ON, 100, transition 2} → one frame, 2 s");
    // ON + brightness 0 → level 1 (z2m); brightness_percent 50 → 128 (mapNumberRange, rounded).
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness", num(0)}});
    bytes_are(e, {0x11, 0x00, 0x04, 1, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {ON, 0} → level 1");
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness_percent", num(50)}});
    bytes_are(e, {0x11, 0x00, 0x04, 128, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {ON, 50 %} → level 128");
    // Tuya DP dimmer: separate state / brightness datapoints, each sent (z2m) — nothing taken.
    const PreparedDefinition* tdim = nullptr;
    for (const PreparedDefinition* d : registries()) {
        for (std::size_t i = 0; d && !tdim && i < d->to_zigbee_count; ++i) {
            const TzConverter* c = d->to_zigbee[i];
            if (!c || c->fn != &tuya::tz_tuya_datapoints || !c->user_config) continue;
            const auto* map = static_cast<const tuya::TuyaDatapointMap*>(c->user_config);
            bool st = false, br = false;
            for (std::size_t k = 0; k < map->count; ++k) {
                st |= map->entries[k].out_key && std::strcmp(map->entries[k].out_key, "state") == 0;
                br |= map->entries[k].out_key && std::strcmp(map->entries[k].out_key, "brightness") == 0;
            }
            if (st && br) tdim = d;
        }
        if (tdim) break;
    }
    check(tdim != nullptr, "w6_t2b: a Tuya DP dimmer with state + brightness writers");
    if (tdim) {
        std::printf("  w6_t2b: Tuya DP dimmer %s\n", tdim->model);
        e = with_msg(*tdim, "state", {{"state", str("ON")}, {"brightness", num(100)}});
        check(e.r.ok && e.r.consumed == 0 && e.r.cluster_id == 0xEF00, "w6_t2b: Tuya DP dimmer state frame takes no sibling");
        e = with_msg(*tdim, "brightness", {{"state", str("ON")}, {"brightness", num(100)}});
        check(e.r.ok && e.r.consumed == 0 && e.r.cluster_id == 0xEF00, "w6_t2b: Tuya DP dimmer brightness frame takes no sibling");
    }
}

// ══ W6-T4 — device-class settings ═══════════════════════════════════

bool has_report(const PreparedDefinition& d, std::uint16_t cluster, std::uint16_t attr) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].cluster_id == cluster && d.reports[i].attr_id == attr) return true;
    return false;
}
bool access_is(const PreparedDefinition& d, const char* name, Access a) {
    const Expose* e = find_expose(d, name);
    return e && e->access == a;
}

// Door locks: yale.ts lockExtend / m.lock — fz.lock, lock events, tz.pincode_lock, auto relock, sound volume.
void w6_t4_locks() {
    RuntimeContext& ctx = test_ctx();
    // Every Yale lockExtend / m.lock definition: z2m's exposes and writers.
    for (const char* m : {"YRD426NRSC", "YRL256 TS", "YRD226HA2619", "YRD256HA20BP", "YAYRD256HA2619", "YRD652HA20BP",
                          "YMF30", "YMF40/YDM4109+/YDF40", "YRD210-HA-605", "YRL-220L", "YRD226/246 TSDB",
                          "YRD220/YRD221", "YRD246HA20BP", "YRM476", "YRD216-HA2-619", "YRL226L TS", "YRL226 TS",
                          "YRD410-BLE", "YRD420-BLE", "YMC420-W", "YDM60", "SOLIS01", "YRD430-BLE", "YRD450-BLE", "LIA",
                          "YDD-D4F0-TSDB", "YDF40", "YMF40A RL", "YMI70A"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: Yale %s lock exposes", m);
        if (!d) { check(false, what); continue; }
        exposes_all(*d, {"state", "lock_state", "battery", "user", "user_type", "user_enabled", "pin_code", "action",
                         "action_source_name", "action_user", "auto_relock_time", "sound_volume"}, what);
        std::snprintf(what, sizeof what, "w6_t4: Yale %s access", m);
        check(access_is(*d, "auto_relock_time", Access::StateSet) && access_is(*d, "sound_volume", Access::StateSet) &&
              access_is(*d, "user", Access::Set) && access_is(*d, "action_user", Access::State), what);
        std::snprintf(what, sizeof what, "w6_t4: Yale %s writes auto_relock_time", m);
        check(encode(*d, "auto_relock_time", num(30), ctx).r.ok, what);
        std::snprintf(what, sizeof what, "w6_t4: Yale %s reports battery", m);
        check(has_report(*d, 0x0001, 0x0021), what);
    }
    const PreparedDefinition* y = named("YRD226/246 TSDB");
    if (!y) return;
    check(find_expose(*y, "battery_low") && has_report(*y, 0x0101, 0x0000), "w6_t4: lockExtend battery_low + lockState report");
    check(!has_report(*named("YAYRD256HA2619"), 0x0101, 0x0000), "w6_t4: YAYRD256HA2619 lockExtend({}, false) — no lockState report");
    // fz.lock: state + lock_state, auto relock, sound volume, door state.
    auto r = dispatch_zcl(*y, 0x0101, 1, report(0x0000, 0x30, {0x01}), ctx);
    check(r_str(r, "state", "LOCK") && r_str(r, "lock_state", "locked"), "w6_t4: lockState 1 → LOCK / locked");
    r = dispatch_zcl(*y, 0x0101, 1, report(0x0000, 0x30, {0x02}), ctx);
    check(r_str(r, "state", "UNLOCK") && r_str(r, "lock_state", "unlocked"), "w6_t4: lockState 2 → UNLOCK / unlocked");
    r = dispatch_zcl(*y, 0x0101, 1, report(0x0023, 0x23, {0x1E, 0, 0, 0}), ctx);
    check(r_uint(r, "auto_relock_time", 30), "w6_t4: autoRelockTime 30");
    r = dispatch_zcl(*y, 0x0101, 1, report(0x0024, 0x20, {0x02}), ctx);
    check(r_str(r, "sound_volume", "high_volume"), "w6_t4: soundVolume 2 → high_volume");
    r = dispatch_zcl(*y, 0x0101, 1, report(0x0003, 0x30, {0x01}), ctx);
    check(r_str(r, "door_state", "closed"), "w6_t4: doorState 1 → closed");
    // fz.lock_operation_event: src 4 fingerprint, code 15, user 3.
    std::vector<std::uint8_t> ev = {0x09, 0x05, 0x20, 0x04, 0x0F, 0x03, 0x00, 0x00, 0, 0, 0, 0, 0x00};
    r = dispatch_zcl(*y, 0x0101, 1, ev, ctx);
    check(r_str(r, "action", "non_access_user_operational_event") && r_str(r, "action_source_name", "fingerprint") &&
          r_uint(r, "action_user", 3), "w6_t4: operation event → action / fingerprint / user 3");
    // dontDividePercentage on YRD210-HA-605: 58 → 58 %.
    r = dispatch_zcl(*named("YRD210-HA-605"), 0x0001, 1, report(0x0021, 0x20, {58}), ctx);
    check(r_uint(r, "battery", 58), "w6_t4: YRD210-HA-605 battery not divided");
    // Writers.
    bytes_are(encode(*y, "auto_relock_time", num(30), ctx), {0x10, 0x00, 0x02, 0x23, 0x00, 0x23, 0x1E, 0, 0, 0},
              "w6_t4: auto_relock_time 30 → closuresDoorLock 0x0023 u32");
    bytes_are(encode(*y, "sound_volume", str("low_volume"), ctx), {0x10, 0x00, 0x02, 0x24, 0x00, 0x20, 0x01},
              "w6_t4: sound_volume low_volume → 0x0024 uint8 1 (z2m constants.lockSoundVolume, W6-H3)");
    bytes_are(encode(*y, "pin_code",
                     str("{\"user\":3,\"user_type\":\"master\",\"user_enabled\":false,\"pin_code\":1234}"), ctx),
              {0x01, 0x00, 0x05, 0x03, 0x00, 0x03, 0x03, 0x04, '1', '2', '3', '4'},
              "w6_t4: pin_code object → setPinCode user 3 disabled master \"1234\"");
    bytes_are(encode(*y, "pin_code", str("{\"user\":3,\"pin_code\":null}"), ctx), {0x01, 0x00, 0x07, 0x03, 0x00},
              "w6_t4: pin_code null → clearPinCode user 3");
    bytes_are(encode(*y, "pin_code", str("{\"user\":7,\"pin_code\":42}"), ctx),
              {0x01, 0x00, 0x05, 0x07, 0x00, 0x01, 0x00, 0x02, '4', '2'}, "w6_t4: pin_code defaults unrestricted / enabled");
    auto e = with_msg(*y, "user", {{"user", num(5)}, {"pin_code", num(4321)}});
    bytes_are(e, {0x01, 0x00, 0x05, 0x05, 0x00, 0x01, 0x00, 0x04, '4', '3', '2', '1'}, "w6_t4: flat user + pin_code → one setPinCode");
    check(e.r.consumed & 2u, "w6_t4: pin_code consumed by user");
    check(!with_msg(*y, "user", {{"user", num(5)}}).r.ok, "w6_t4: flat user without pin_code refused");
    bytes_are(encode(*y, "pin_code", str("2:99"), ctx), {0x01, 0x00, 0x05, 0x02, 0x00, 0x01, 0x00, 0x02, '9', '9'},
              "w6_t4: legacy user:pin text kept");
    // Other lock definitions on the generic converters.
    for (const char* m : {"9GED18000-009", "9GED21500-005", "HC-SLM-1"}) {
        const PreparedDefinition* d = named(m);
        check(d && find_expose(*d, "auto_relock_time") && find_expose(*d, "sound_volume") &&
              encode(*d, "sound_volume", str("silent_mode"), ctx).r.ok && encode(*d, "auto_relock_time", num(0), ctx).r.ok,
              "w6_t4: Weiser / Heimgard auto_relock_time + sound_volume");
    }
    for (const char* m : {"Nimly", "easyCodeTouch_v1"})
        check(named(m) && access_is(*named(m), "auto_relock_time", Access::State), "w6_t4: Onesti auto_relock_time (state)");
    const PreparedDefinition* dlm = named("DLM-300Z");
    check(dlm && exposes_all(*dlm, {"state", "lock_state", "door_state", "action", "action_source_name", "action_user",
                                     "user", "pin_code"}, "w6_t4: DLM-300Z exposes") &&
          has_report(*dlm, 0x0101, 0x0003), "w6_t4: DLM-300Z exposes + doorState report");
    if (dlm) {
        r = dispatch_zcl(*dlm, 0x0101, 1, report(0x0003, 0x30, {0x00}), ctx);
        check(r_str(r, "door_state", "open"), "w6_t4: DLM-300Z doorState 0 → open");
        bytes_are(encode(*dlm, "pin_code", str("{\"user\":1,\"pin_code\":1234}"), ctx),
                  {0x01, 0x00, 0x05, 0x01, 0x00, 0x01, 0x00, 0x04, '1', '2', '3', '4'}, "w6_t4: DLM-300Z pin_code");
    }
}

// IAS WD sirens: z2m's warning object per converter (tz.warning vs m.iasWarning, reversePayload), squawk object,
// max_duration. Frames from z2m's own convertSet (scratchpad probe_tz.js): stop → m.iasWarning info 0 / 0 s,
// tz.warning info 5 / 10 s (reversed 80); {burglar, high, strobe false, 5 s, strobe low, duty 5} → 18 (reversed 129),
// duty 50, strobe level 0; squawk {disarmed, low, strobe} → 17.
void w6_t4_ias_wd() {
    RuntimeContext& ctx = test_ctx();
    const char* kStop = "{\"mode\":\"stop\"}";
    const char* kFull = "{\"mode\":\"burglar\",\"level\":\"high\",\"strobe\":false,\"duration\":5,"
                        "\"strobe_level\":\"low\",\"strobe_duty_cycle\":5}";
    struct Row { const char* model; std::uint8_t stop_info, stop_dur, full_info; bool expose; };
    const Row rows[] = {
        {"LDSENK06", 0, 0, 18, true}, {"FB56-DOS06HM1.1", 0, 0, 18, true}, {"SIRZB-112", 0, 0, 18, true},
        {"SRHMP-I1", 0, 0, 18, true}, {"PSE03-V1.1.0", 0, 0, 18, true}, {"ZR1-EN", 0, 0, 18, true},
        {"SR-ZG9050B-WS", 0, 0, 18, true}, {"SR-ZG9060A-GS", 0, 0, 18, true}, {"SR-ZG9060B-CS", 0, 0, 18, true},
        {"SR-ZG9070A-SS", 0, 0, 18, true}, {"TS0224", 0, 0, 18, true}, {"81868", 0, 0, 18, true},
        {"SRAC-23B-ZBSR", 0, 0, 18, true}, {"HS-720ES-ZB", 0, 0, 18, true}, {"HS2WD-E", 0, 0, 18, true},
        {"HS2WD-EF", 0, 0, 18, true}, {"SMSZB-120", 0, 0, 129, true}, {"HESZB-120", 0, 0, 129, true},
        {"SIRZB-110", 0, 0, 129, true}, {"SIRZB-111", 0, 0, 129, true},
        {"LDSENK07", 5, 10, 18, true}, {"AV2010/24", 5, 10, 18, true}, {"AV2010/29", 5, 10, 18, true},
        {"SZ-SRN12N", 5, 10, 18, true}, {"R7051", 5, 10, 18, true}, {"SA100", 5, 10, 18, true},
        {"SD-8SCZBS", 5, 10, 18, true}, {"HT-INS-2", 5, 10, 18, true}, {"LH-09521", 5, 10, 18, true},
        {"AV2010/24A", 80, 10, 129, true}, {"AV2010/29A", 80, 10, 129, true},
        {"HS1SA-E-PLUS", 5, 10, 18, false},   // z2m sends tz.warning but exposes no warning
    };
    for (const Row& w : rows) {
        const PreparedDefinition* d = named(w.model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s warning expose", w.model);
        if (!d) { check(false, what); continue; }
        if (w.expose) check(access_is(*d, "warning", Access::Set), what);
        std::snprintf(what, sizeof what, "w6_t4: %s warning stop", w.model);
        bytes_are(encode(*d, "warning", str(kStop), ctx), {0x11, 0x00, 0x00, w.stop_info, w.stop_dur, 0x00, 0x00, 0x01}, what);
        std::snprintf(what, sizeof what, "w6_t4: %s warning object", w.model);
        bytes_are(encode(*d, "warning", str(kFull), ctx), {0x11, 0x00, 0x00, w.full_info, 0x05, 0x00, 50, 0x00}, what);
    }
    for (const char* m : {"AV2010/29A", "SRAC-23B-ZBSR", "SIRZB-110", "SIRZB-111"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s squawk object", m);
        if (!d) { check(false, what); continue; }
        check(find_expose(*d, "squawk") != nullptr, what);
        bytes_are(encode(*d, "squawk", str("{\"state\":\"system_is_disarmed\",\"level\":\"low\",\"strobe\":true}"), ctx),
                  {0x01, 0x00, 0x01, 17}, what);   // herdsman cluster.ts ssIasWd: startWarning 0x00, squawk 0x01
    }
    for (const char* m : {"PSE03-V1.1.0", "HS2WD-E", "HS2WD-EF", "TS0224", "SRAC-23B-ZBSR", "SMSZB-120", "HESZB-120",
                          "SIRZB-110", "SIRZB-111"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s max_duration", m);
        check(d && access_is(*d, "max_duration", Access::StateSet), what);
        if (d) bytes_are(encode(*d, "max_duration", num(600), ctx), {0x10, 0x00, 0x02, 0x00, 0x00, 0x21, 0x58, 0x02}, what);
    }
    const Expose* md = named("SIRZB-110") ? find_expose(*named("SIRZB-110"), "max_duration") : nullptr;
    check(md && md->value_max == 900, "w6_t4: SIRZB-110 max_duration 0–900");
    auto r = dispatch_zcl(*named("SIRZB-110"), 0x0502, 1, report(0x0000, 0x21, {0x58, 0x02}), ctx);
    check(r_uint(r, "max_duration", 600), "w6_t4: SIRZB-110 maxDuration report → max_duration");
    check(!encode(*named("SIRZB-110"), "warning", str("{\"mode\":\"siren\"}"), ctx).r.ok, "w6_t4: unknown warning mode refused");
}

// lightingBallastCfg (0x0301): z2m fz.lighting_ballast_configuration / Schneider wiser decoder + tz.ballast_config
// (minLevel 0x0010 / maxLevel 0x0011 / powerOnLevel 0x0012 uint8, no manufacturer code — z2m convertSet).
void w6_t4_ballast() {
    RuntimeContext& ctx = test_ctx();
    struct Row { const char* model; int min_lo, min_hi; bool power_on; bool wiser; };
    const Row rows[] = {
        {"CCT5010-0001", 1, 254, false, true}, {"CCT5010-0003", 1, 254, false, true},
        {"MEG5116-0300/MEG5171-0000", 1, 254, false, true}, {"MEG5126-0300/MEG5171-0000", 1, 254, false, true},
        {"WDE002334", 1, 254, false, true}, {"WDE002960", 1, 254, false, true},
        {"41EPBDWCLMZ/354PBDMBTZ", 1, 254, false, false}, {"NH3516A", 1, 254, false, false},
        {"NH3527A", 1, 254, false, false}, {"NHMOTION/UNIDIM/1", 1, 254, false, false},
        {"WDE002386", 1, 254, false, false}, {"067771", 1, 254, false, false}, {"067797", 1, 254, false, false},
        {"199182", 1, 254, false, false}, {"WNAL50/WNRL50", 1, 254, false, false},
        {"4411C/L4411C/N4411C/NT4411C", 1, 254, false, false}, {"D1", 1, 254, false, false},
        {"YNDX_00530", 1, 254, false, false}, {"DG3HL-1BW", 1, 254, true, false},
        {"mTouch_Dim", 1, 99, true, false}, {"CTM_MBD_Dim", 10, 97, true, false},
    };
    for (const Row& b : rows) {
        const PreparedDefinition* d = named(b.model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s ballast exposes", b.model);
        if (!d) { check(false, what); continue; }
        const Expose* mn = find_expose(*d, "ballast_minimum_level");
        check(mn && mn->access == Access::StateSet && mn->value_min == b.min_lo && mn->value_max == b.min_hi &&
              find_expose(*d, "ballast_maximum_level") && (!b.power_on || find_expose(*d, "ballast_power_on_level")) &&
              (!b.wiser || find_expose(*d, "dimmer_mode")), what);
        std::snprintf(what, sizeof what, "w6_t4: %s ballast_minimum_level write", b.model);
        bytes_are(encode(*d, "ballast_minimum_level", num(20), ctx), {0x10, 0x00, 0x02, 0x10, 0x00, 0x20, 20}, what);
        std::snprintf(what, sizeof what, "w6_t4: %s ballast_maximum_level write", b.model);
        bytes_are(encode(*d, "ballast_maximum_level", num(90), ctx), {0x10, 0x00, 0x02, 0x11, 0x00, 0x20, 90}, what);
        if (b.power_on) {
            std::snprintf(what, sizeof what, "w6_t4: %s ballast_power_on_level write", b.model);
            bytes_are(encode(*d, "ballast_power_on_level", num(50), ctx), {0x10, 0x00, 0x02, 0x12, 0x00, 0x20, 50}, what);
        }
        std::snprintf(what, sizeof what, "w6_t4: %s minLevel report", b.model);
        auto r = dispatch_zcl(*d, 0x0301, 1,
                              report(0x0010, 0x20, {0x0A}), ctx);
        check(r_uint(r, "ballast_minimum_level", 10), what);
    }
}

// Thermostats on z2m's generic fz.thermostat (62 definitions — z2m's own fromZigbee carries fz.thermostat): z2m
// names / access per the oracle, a writer for every settable one, decoder = kFzThermostatZ2m(Unmapped).
// Table generated from the oracle (z2m expose access & 3) for the class props each definition lacked. Deviations:
// CCTFR6400 pi_heating_demand (z2m stores it host-side) left out; MEG5779 pi_heating_demand state-only (z2m exposes
// it settable with no writer); Bosch BTH-RA / RM / RM230Z (own Bosch bundle) deferred.
Value therm_sample(const char* p) {
    if (!std::strcmp(p, "system_mode")) return str("heat");
    if (!std::strcmp(p, "control_sequence_of_operation")) return str("heating_only");
    if (!std::strcmp(p, "programming_operation_mode")) return str("setpoint");
    if (!std::strcmp(p, "keypad_lockout")) return str("unlock");
    if (!std::strcmp(p, "temperature_display_mode")) return str("celsius");
    if (!std::strcmp(p, "local_temperature_calibration")) return real(1.5f);
    return real(21.5f);
}
void w6_t4_thermostats() {
    RuntimeContext& ctx = test_ctx();
    struct Row { const char* model; const char* props; };
    const Row rows[] = {
        {"U86KWF-ZPSJ", "occupied_heating_setpoint:3 running_state:1 local_temperature_calibration:3 pi_heating_demand:1"},
        {"CCTFR6100Z3", "occupied_heating_setpoint:3 running_state:1 pi_heating_demand:1"},
        {"CCTFR6400", "keypad_lockout:3 occupied_heating_setpoint:2"},
        {"CCTFR6700", "occupied_heating_setpoint:3 pi_heating_demand:1"},
        {"MEG5779", "occupied_heating_setpoint:3 unoccupied_heating_setpoint:3 occupied_cooling_setpoint:3 unoccupied_cooling_setpoint:3 running_state:1 pi_heating_demand:1 max_heat_setpoint_limit:3 min_heat_setpoint_limit:3 max_cool_setpoint_limit:3 min_cool_setpoint_limit:3 temperature_display_mode:3"},
        {"WV704R0A0902", "occupied_heating_setpoint:3 running_state:1"},
        {"EKO07259", "occupied_heating_setpoint:3 running_state:1 pi_heating_demand:1 control_sequence_of_operation:1 max_heat_setpoint_limit:3 min_heat_setpoint_limit:3 temperature_display_mode:3"},
        {"WDE002497", "occupied_heating_setpoint:3 running_state:1 pi_heating_demand:1 control_sequence_of_operation:1 max_heat_setpoint_limit:3 min_heat_setpoint_limit:3 temperature_display_mode:3"},
        {"SR-ZG9092A", "outdoor_temperature:1 occupied_heating_setpoint:3 unoccupied_heating_setpoint:3 local_temperature_calibration:3 running_state:1"},
        {"SR-ZG9093TRV", "local_temperature_calibration:3 running_state:1 temperature_display_mode:3"},
        {"SR-ZG9095B", "outdoor_temperature:1 occupied_heating_setpoint:3 unoccupied_heating_setpoint:3 occupied_cooling_setpoint:3 unoccupied_cooling_setpoint:3 local_temperature_calibration:3 running_state:1 control_sequence_of_operation:1"},
        {"4512737/4512738", "outdoor_temperature:1 occupied_heating_setpoint:3 local_temperature_calibration:3 running_state:1"},
        {"4512776/4512777", "occupied_heating_setpoint:3 local_temperature_calibration:3 running_state:1"},
        {"540139X", "occupied_heating_setpoint:3 local_temperature_calibration:3 running_state:1"},
        {"HQM-300Z", "occupied_heating_setpoint:3"},
        {"TCM-300Z", "occupied_heating_setpoint:3 occupied_cooling_setpoint:3 keypad_lockout:3"},
        {"OTR1", "occupied_heating_setpoint:3"},
        {"SLR1", "occupied_heating_setpoint:3"},
        {"SLR1b", "occupied_heating_setpoint:3"},
        {"SLR1c", "occupied_heating_setpoint:3"},
        {"SLR1d", "occupied_heating_setpoint:3"},
        {"SSS401ZB-T", "occupied_heating_setpoint:3 occupied_cooling_setpoint:3"},
        {"OTH3600-GA-ZB", "occupied_heating_setpoint:3"},
        {"AV2010/32", ""},
        {"AC201", "occupied_heating_setpoint:3 occupied_cooling_setpoint:3"},
        {"AC221", "occupied_heating_setpoint:3 occupied_cooling_setpoint:3"},
        {"PCT504", "running_mode:1 occupied_heating_setpoint:3 unoccupied_heating_setpoint:3 occupied_cooling_setpoint:3 unoccupied_cooling_setpoint:3 programming_operation_mode:3 max_heat_setpoint_limit:3 min_heat_setpoint_limit:3 max_cool_setpoint_limit:3 min_cool_setpoint_limit:3"},
        {"PCT512", "occupied_heating_setpoint:3"},
        {"AZAI6ZBEMHI", "occupied_heating_setpoint:3 occupied_cooling_setpoint:3"},
        {"GW003-AS-IN-TE-FC", "occupied_heating_setpoint:3"},
        {"100042838900", "occupied_heating_setpoint:3"},
        {"100052992400", "occupied_heating_setpoint:3"},
        {"100052994200", "occupied_heating_setpoint:3"},
        {"100040070400", "occupied_heating_setpoint:3"},
        {"100050072300", "occupied_heating_setpoint:3"},
        {"100050768800", "occupied_heating_setpoint:3"},
        {"3157100", "occupied_heating_setpoint:3 running_state:1 occupied_cooling_setpoint:3 local_temperature_calibration:3"},
        {"mTouch_One", "occupied_heating_setpoint:3 running_state:1"},
        {"1TST-EU", "occupied_heating_setpoint:3"},
        {"T000R_ZG", "occupied_heating_setpoint:3"},
        {"E-Ctrl", "occupied_heating_setpoint:3"},
        {"TRV602WZ", "occupied_heating_setpoint:3"},
        {"RC-2000WH", "occupied_heating_setpoint:3"},
        {"KN-Z-WH1-B04", "occupied_heating_setpoint:3"},
        {"MFTWIFI", "occupied_heating_setpoint:3"},
        {"Mill-gen-4", "occupied_heating_setpoint:3"},
        {"FRZ1", "occupied_heating_setpoint:3"},
        {"IRB-4-1-00", "local_temperature_calibration:3 occupied_heating_setpoint:3 occupied_cooling_setpoint:3"},
        {"TRV-4-1-00", "local_temperature_calibration:3 occupied_heating_setpoint:3 unoccupied_heating_setpoint:3"},
        {"170-01", "min_cool_setpoint_limit:3 max_cool_setpoint_limit:3 min_heat_setpoint_limit:3 max_heat_setpoint_limit:3 keypad_lockout:3"},
        {"Yali Parada Plus", "occupied_heating_setpoint:3"},
        {"FC600", "occupied_heating_setpoint:3 running_mode:1 running_state:1 local_temperature_calibration:3 keypad_lockout:3"},
        {"RDZ101ZB", "occupied_heating_setpoint:3"},
        {"300-9715V10", "occupied_heating_setpoint:3"},
        {"H1", "occupied_heating_setpoint:3 unoccupied_heating_setpoint:3"},
        {"02973.B", "occupied_heating_setpoint:3"},
        {"YNDX-00518", "local_temperature_calibration:3 occupied_heating_setpoint:3"},
        {"Zen-01-W", "occupied_heating_setpoint:3"},
        {"Rem4 Heater", "occupied_heating_setpoint:3 control_sequence_of_operation:1"},
    };
    for (const Row& t : rows) {
        const PreparedDefinition* d = named(t.model);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4: thermostat %s resolves", t.model);
        if (!d) { check(false, what); continue; }
        std::string list = t.props;
        for (std::size_t pos = 0; pos < list.size();) {
            std::size_t sp = list.find(' ', pos);
            if (sp == std::string::npos) sp = list.size();
            const std::string item = list.substr(pos, sp - pos);
            pos = sp + 1;
            if (item.empty()) continue;
            const std::string prop = item.substr(0, item.find(':'));
            const int a = item.back() - '0';
            const Access want = a == 3 ? Access::StateSet : a == 2 ? Access::Set : Access::State;
            std::snprintf(what, sizeof what, "w6_t4: %s %s access %d", t.model, prop.c_str(), a);
            check(access_is(*d, prop.c_str(), want), what);
            if (a & 2) {
                std::snprintf(what, sizeof what, "w6_t4: %s writes %s", t.model, prop.c_str());
                // plugwise 170-01's keypad_lockout words are no_lockout / level_1 / level_2 (z2m, W6-H3)
                const bool plugwise = !std::strcmp(t.model, "170-01") && prop == "keypad_lockout";
                check(encode(*d, prop.c_str(), plugwise ? str("no_lockout") : therm_sample(prop.c_str()), ctx).r.ok, what);
            }
        }
        if (list.find("occupied_heating_setpoint") != std::string::npos) {
            std::snprintf(what, sizeof what, "w6_t4: %s occupiedHeatingSetpoint 2150 → 21.5", t.model);
            auto r = dispatch_zcl(*d, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
            check(r_float(r, "occupied_heating_setpoint", 21.5), what);
        }
        if (list.find("running_state") != std::string::npos) {
            std::snprintf(what, sizeof what, "w6_t4: %s runningState 1 → heat", t.model);
            auto r = dispatch_zcl(*d, 0x0201, 1, report(0x0029, 0x19, {0x01, 0x00}), ctx);
            check(r_str(r, "running_state", "heat"), what);
        }
    }
    // Frames (z2m convertSet via probe_tz.js): cooling setpoint 22.3 → 2250, control sequence, programming mode,
    // system mode fan_only (z2m's full lookup).
    const PreparedDefinition* meg = named("MEG5779");
    if (meg) {
        bytes_are(encode(*meg, "occupied_cooling_setpoint", real(22.3f), ctx),
                  {0x10, 0x00, 0x02, 0x11, 0x00, 0x29, 0xCA, 0x08}, "w6_t4: occupied_cooling_setpoint 22.3 → 2250");
        bytes_are(encode(*meg, "unoccupied_cooling_setpoint", real(26.26f), ctx),
                  {0x10, 0x00, 0x02, 0x13, 0x00, 0x29, 0x5A, 0x0A}, "w6_t4: unoccupied_cooling_setpoint 26.26 → 2650");
        auto r = dispatch_zcl(*meg, 0x0201, 1, report(0x0008, 0x20, {0xFF}), ctx);
        check(r_uint(r, "pi_heating_demand", 100), "w6_t4: piHeatingDemand 255 → 100 (mapped)");
    }
    const PreparedDefinition* eko = named("EKO07259");
    if (eko) {
        auto c = dispatch_zcl(*eko, 0x0201, 1, report(0x001B, 0x30, {0x02}), ctx);
        check(r_str(c, "control_sequence_of_operation", "heating_only"), "w6_t4: ctrlSeqeOfOper 2 → heating_only");
        auto r = dispatch_zcl(*eko, 0x0201, 1, report(0x0008, 0x20, {50}), ctx);
        check(r_uint(r, "pi_heating_demand", 50), "w6_t4: EKO07259 dontMapPIHeatingDemand 50 → 50");
    }
    const PreparedDefinition* pct = named("PCT504");
    if (pct) {
        bytes_are(encode(*pct, "programming_operation_mode", str("schedule"), ctx),
                  {0x10, 0x00, 0x02, 0x25, 0x00, 0x18, 0x01}, "w6_t4: programming_operation_mode schedule → 0x0025 1");
        auto r = dispatch_zcl(*pct, 0x0201, 1, report(0x001E, 0x30, {0x03}), ctx);
        check(r_str(r, "running_mode", "cool"), "w6_t4: runningMode 3 → cool");
    }
}

// Listed items: TS0601_dimmer _TZE200_yinkbgft writers (ruling), TS0002_basic bare countdown (ledger 245),
// TS0601_switch_6_gang countdown_l1–l6 (DPs 7–12), cover state ON/OFF (C3 m-1), Tuya light extras.
void w6_t4_listed() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* dim = resolve("TS0601", "_TZE200_yinkbgft");
    check(is(dim, "TS0601_dimmer"), "w6_t4: _TZE200_yinkbgft resolves");
    if (dim) {
        auto e = encode(*dim, "state", str("ON"), ctx);
        check(e.r.ok && e.r.cluster_id == 0xEF00 && e.bytes.size() > 9 && e.bytes[5] == 1 && e.bytes[9] == 1,
              "w6_t4: yinkbgft state ON → DP 1 true");
        e = encode(*dim, "brightness", num(128), ctx);
        check(e.r.ok && e.r.cluster_id == 0xEF00 && e.bytes.size() > 5 && e.bytes[5] == 2, "w6_t4: yinkbgft brightness → DP 2");
        check(!find_expose(*dim, "color_temp"), "w6_t4: yinkbgft no color_temp (no datapoint)");
    }
    for (const char* manu : {"_TZ3000_hznzbl0x", "_TZ3210_6smingw0", "_TZ3210_jqg2a5yn"}) {
        const PreparedDefinition* d = resolve("TS0002", manu);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: TS0002_basic %s bare countdown", manu);
        check(d && find_expose(*d, "countdown") && !find_expose(*d, "countdown_l1") && !find_expose(*d, "countdown_l2"), what);
        if (d) {
            auto e = encode(*d, "countdown", num(60), ctx);
            check(e.r.ok && e.r.cluster_id == 0x0006 && e.bytes.size() > 2 && e.bytes[2] == 0x42, "w6_t4: countdown → onWithTimedOff");
        }
    }
    // Fix round 1 M-1: SYZB-6W (_TZE284_tdhnhhiy) is z2m nova_digital.ts SYZB-6W (DPs 1–6, 14, 16): no countdowns.
    check(named("SYZB-6W") && !find_expose(*named("SYZB-6W"), "countdown_l1"), "w6_t4: SYZB-6W has no countdown_l1 (z2m)");
    for (const char* m : {"_TZE284_znkkcauq"}) {   // z2m TS0601_switch_6_gang (Task 32: twelve definitions carry that name now; this is the one with DP 7-12)
        const PreparedDefinition* d = resolve("TS0601", m);
        check(d && exposes_all(*d, {"countdown_l1", "countdown_l2", "countdown_l3", "countdown_l4", "countdown_l5",
                                    "countdown_l6"}, "w6_t4: 6-gang countdown exposes"), "w6_t4: 6-gang countdown_l1–l6");
        if (d) {
            auto e = encode(*d, "countdown_l3", num(100), ctx);
            check(e.r.ok && e.bytes.size() > 6 && e.bytes[5] == 9 && e.bytes[6] == 0x02, "w6_t4: countdown_l3 → DP 9 value");
        }
    }
    {
        const PreparedDefinition* cov = nullptr;
        for (const PreparedDefinition* d : registries()) {
            for (std::size_t i = 0; d && i < d->to_zigbee_count; ++i)
                if (d->to_zigbee[i] == &generic::kTzCoverState) cov = d;
            if (cov) break;
        }
        check(cov != nullptr, "w6_t4: a definition with kTzCoverState");
        if (cov) {
            auto e = encode(*cov, "state", str("ON"), ctx);
            check(e.r.ok && e.bytes.size() == 3 && e.bytes[2] == 0x00, "w6_t4: cover state ON → upOpen");
            e = encode(*cov, "state", str("off"), ctx);
            check(e.r.ok && e.bytes.size() == 3 && e.bytes[2] == 0x01, "w6_t4: cover state off → downClose");
        }
    }
    struct L { const char* model; bool cpob; };
    const L lights[] = {
        {"TS0501A", false}, {"TS0501B", false}, {"TS0502A", false}, {"TS0502B", false}, {"TS0503A", true},
        {"TS0503B", true}, {"TS0504A", true}, {"TS0504B", true}, {"CK-BL702-AL-01", true}, {"TS0501B_dimmer", false},
        {"TS0501B_dimmer_2", false}, {"07743L", true}, {"AJ_RGBCCT_CTRL", true}, {"ED-10041", false},
        {"ED-10042", false}, {"QS-Zigbee-D02-TRIAC-2C-LN", false}, {"QS-Zigbee-D02-TRIAC-LN", false},
        {"SMD4109W-RGB-ZB", true}, {"FUT038Z", true}, {"DL41-03-10-R-ZB", true}, {"WZ5_rgb_1", true},
        {"YSR-MINI-01_dimmer", false}, {"YSR-MINI-01_wwcw", false}, {"404062", true},
    };
    for (const L& l : lights) {
        const PreparedDefinition* d = named(l.model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s do_not_disturb", l.model);
        if (!d) { check(false, what); continue; }
        check(access_is(*d, "do_not_disturb", Access::StateSet), what);
        bytes_are(encode(*d, "do_not_disturb", yes(), ctx), {0x11, 0x00, 0xFA, 0x01}, what);
        if (l.cpob) {
            std::snprintf(what, sizeof what, "w6_t4: %s color_power_on_behavior", l.model);
            check(access_is(*d, "color_power_on_behavior", Access::StateSet), what);
            auto e = encode(*d, "color_power_on_behavior", str("previous"), ctx);
            check(e.r.ok && e.r.cluster_id == 0x0300 && e.bytes.size() > 4 && e.bytes[2] == 0xF9 && e.bytes[3] == 0x00 &&
                  e.bytes[4] == 0x01, what);
        }
    }
}

// Remotes / buttons whose converters already publish `action` (the audit finds the key in their decoders) but that
// did not expose it: z2m's action enum (oracle values, count per model from z2m's own exposes). Yale locks: batch A
// (w6_t4_locks); AwoX EBF_RGB_Zm / Eglo 300686 (shared expose arrays) deferred.
void w6_t4_actions() {
    struct A { const char* model; std::size_t values; };
    const A rows[] = {
        {"WXKG04LM", 15},
        {"RDM005", 9},
        {"S520530W", 3},
        {"W564100", 9},
        {"E1841", 2},
        {"E2201", 5},
        {"ICTC-G-1", 4},
        {"SR-ZG9030A-MW", 9},
        {"SR-ZG9030F-PS", 3},
        {"4512701", 5},
        {"4512702", 7},
        {"4512728", 5},
        {"SIN-4-1-20_EQU", 3},
        {"067766", 1},
        {"WNRR15/WNRR20", 1},
        {"DLM-300Z", 16},
        {"3RSB02015Z", 3},
        {"3RTHS0324Z", 3},
        {"T40W4Z", 5},
        {"CZB01", 3},
        {"EPIR_Zm", 9},
        {"901471", 28},
    };
    for (const A& a : rows) {
        const PreparedDefinition* d = named(a.model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s action expose (%zu values)", a.model, a.values);
        const Expose* e = d ? find_expose(*d, "action") : nullptr;
        check(e && e->type == ExposeType::Enum && e->access == Access::State && e->enum_count == a.values, what);
    }
    // Fix round 1 (I-1): each kept remote decodes a command frame z2m turns into `action`, and the word is one of the
    // exposed values. The library's generic command decoders = z2m's command_* converters (cluster/command per
    // model from z2m's own fromZigbee). Definitions whose z2m action comes from vendor converters: expose reverted.
    struct F { const char* model; std::uint16_t cluster; std::uint8_t cmd; Bytes payload; };
    const F frames[] = {
        {"RDM005", 0x0006, 0x01, {}},  // kFzCommandOn
        {"S520530W", 0x0006, 0x01, {}},  // kFzCommandOn
        {"W564100", 0x0006, 0x01, {}},  // kFzCommandOn
        {"E1841", 0x0006, 0x01, {}},  // kFzCommandOn
        {"E2201", 0x0006, 0x01, {}},  // kFzCommandOn
        {"ICTC-G-1", 0x0008, 0x00, {0x80, 0x0A, 0x00}},  // kFzCommandMoveToLevel
        {"SR-ZG9030A-MW", 0x0006, 0x01, {}},  // kFzCommandOn
        {"SR-ZG9030F-PS", 0x0006, 0x01, {}},  // kFzCommandOn
        {"4512701", 0x0006, 0x01, {}},  // kFzCommandOn
        {"4512702", 0x0006, 0x01, {}},  // kFzCommandOn
        {"4512728", 0x0006, 0x01, {}},  // kFzCommandOn
        {"SIN-4-1-20_EQU", 0x0006, 0x01, {}},  // kFzCommandOn
        {"3RSB02015Z", 0x0102, 0x00, {}},  // kFzCommandCoverOpen
        {"3RTHS0324Z", 0x0006, 0x01, {}},  // kFzCommandOn
        {"CZB01", 0x0006, 0x01, {}},  // kFzCommandOn
        {"EPIR_Zm", 0x0006, 0x01, {}},  // kFzCommandOn
    };
    RuntimeContext& ctx = test_ctx();
    for (const F& f : frames) {
        const PreparedDefinition* d = named(f.model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4: %s decodes action (cluster %04X cmd %02X)", f.model, f.cluster, f.cmd);
        if (!d) { check(false, what); continue; }
        std::vector<std::uint8_t> frame = {0x01, 0x07, f.cmd};
        frame.insert(frame.end(), f.payload.begin(), f.payload.end());
        auto r = dispatch_zcl(*d, f.cluster, 1, frame, ctx);
        const Value* a = r.merged.find("action");
        const Expose* e = find_expose(*d, "action");
        bool in = false;
        for (std::size_t i = 0; a && a->type == ValueType::StringRef && e && i < e->enum_count; ++i)
            in = in || std::strcmp(e->enum_values[i], a->str) == 0;
        if (!in) std::printf("  %s: action %s\n", f.model, a && a->type == ValueType::StringRef ? a->str : "none");
        check(in, what);
    }
}

// W6-T3b fix round 1: Lytko L101Ze meters decode (z2m electricityMeter, cluster "both", endpointNames 3 / 4);
// Candeo C-ZB-RD1P-DPM / REM publish the meter keys bare as z2m (no deviceEndpoints there).
void w6_t3b_fix1() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* dlm = named("L101Ze-DLM");
    const PreparedDefinition* slm = named("L101Ze-SLM");
    const PreparedDefinition* dpm = named("C-ZB-RD1P-DPM");
    const PreparedDefinition* rem = named("C-ZB-RD1P-REM");
    if (!dlm || !slm || !dpm || !rem) { check(false, "w6_t3b fix1: defs registered"); return; }
    check(r_num(dispatch_zcl(*dlm, 0x0B04, 3, report(0x0508, 0x21, {0x96, 0x00}), ctx), "current_3", 150),
          "w6_t3b fix1: L101Ze-DLM rmsCurrent EP3 → current_3");
    check(r_num(dispatch_zcl(*dlm, 0x0702, 4, report(0x0000, 0x25, {0x10, 0, 0, 0, 0, 0}), ctx), "energy_4", 16),
          "w6_t3b fix1: L101Ze-DLM currentSummDelivered EP4 → energy_4");
    // W6-T5b: the SLM keys carry _3 as z2m (endpointNames ["3"] under deviceEndpoints).
    check(r_num(dispatch_zcl(*slm, 0x0B04, 3, report(0x0508, 0x21, {0x96, 0x00}), ctx), "current_3", 150),
          "w6_t3b fix1: L101Ze-SLM rmsCurrent EP3 → current_3");
    for (const char* k : {"current_3", "current_4", "energy_3", "energy_4", "power_apparent_3", "power_apparent_4"})
        check(find_expose(*dlm, k) != nullptr, "w6_t3b fix1: L101Ze-DLM meter exposes");
    for (const char* k : {"current_3", "energy_3", "power_apparent_3"})
        check(find_expose(*slm, k) != nullptr, "w6_t3b fix1: L101Ze-SLM meter exposes");
    check(r_num(dispatch_zcl(*dpm, 0x0B04, 1, report(0x050B, 0x29, {0x2C, 0x01}), ctx), "power", 300),
          "w6_t3b fix1: C-ZB-RD1P-DPM activePower → power (not power_l1)");
    check(r_num(dispatch_zcl(*rem, 0x0702, 1, report(0x0000, 0x25, {0x10, 0, 0, 0, 0, 0}), ctx), "energy", 16),
          "w6_t3b fix1: C-ZB-RD1P-REM energy → energy (not energy_l1)");
    check(named("S4SW-001P16EU") == nullptr, "w6_t3b fix1: no separate S4SW-001P16EU (z2m white label of S4SW-001P8EU)");
}
// W6-T2 phase B fix round 1 (review w6_t2b-review.md I2 + M2-M4, M7 rows).
void w6_t2b_fix1() {
    const PreparedDefinition* l = generic_light();
    if (!l) return;
    Encoded e{};
    // I2: moveToLevel lights (z2m moveToLevelWithOnOffDisable).
    const PreparedDefinition* mtl = light_with(&generic::kTzBrightnessMoveToLevel, false);
    check(mtl != nullptr, "w6_t2b: a moveToLevel light");
    if (mtl) {
        std::printf("  w6_t2b: moveToLevel light %s\n", mtl->model);
        e = with_msg(*mtl, "state", {{"state", str("ON")}, {"brightness", num(30)}}, kTransitionUnset, 0, "OFF");
        bytes_are(e, {0x11, 0x00, 0x00, 30, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: moveToLevel {ON, 30} while off → moveToLevel 30 first");
        check(e.r.cluster_id == 0x0008 && e.r.frames_after == 1 && e.r.frames_before == 0 && (e.r.consumed & 2u),
              "w6_t2b: moveToLevel light: On goes after the level");
        e = with_msg(*mtl, "state", {{"state", str("ON")}, {"brightness", num(30)}}, kTransitionUnset, 1, "OFF");
        bytes_are(e, {0x11, 0x00, 0x01}, "w6_t2b: moveToLevel light extra frame = On");
        check(e.r.cluster_id == 0x0006, "w6_t2b: the On on genOnOff");
        e = with_msg(*mtl, "brightness", {{"state", str("ON")}, {"brightness", num(30)}}, kTransitionUnset, 0, "OFF");
        bytes_are(e, {0x11, 0x00, 0x00, 30, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: same from the brightness converter");
        check(e.r.frames_after == 1 && (e.r.consumed & 1u), "w6_t2b: ... with the On after, state consumed");
        e = with_msg(*mtl, "state", {{"state", str("ON")}, {"brightness", num(30)}}, kTransitionUnset, 0, "ON");
        bytes_are(e, {0x11, 0x00, 0x00, 30, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: moveToLevel {ON, 30} while on → moveToLevel only");
        check(e.r.frames_after == 0, "w6_t2b: no On when already on");
        e = with_msg(*mtl, "state", {{"state", str("ON")}, {"brightness", num(30)}});
        check(e.r.frames_after == 0 && e.r.cluster_id == 0x0008, "w6_t2b: unknown shadow → moveToLevel only (z2m)");
        e = with_msg(*mtl, "brightness", {{"brightness", num(30)}, {"state", str("OFF")}}, kTransitionUnset, 0, "ON");
        bytes_are(e, {0x11, 0x00, 0x00}, "w6_t2b: moveToLevel {OFF, 30} → Off only");
        check(e.r.cluster_id == 0x0006 && e.r.frames_after == 0, "w6_t2b: Off on genOnOff, nothing after");
        e = with_msg(*mtl, "state", {{"state", str("OFF")}, {"brightness", num(30)}}, 20, 0, "ON");
        bytes_are(e, {0x11, 0x00, 0x00}, "w6_t2b: moveToLevel {OFF, 30, transition} → Off (z2m: no fade here)");
    }
    // Short form (omitOptionalLevelAndColorParams) and turnsOffAtBrightness1.
    if (const PreparedDefinition* sh = light_with(&generic::kTzBrightnessShort, false)) {
        e = with_msg(*sh, "state", {{"state", str("ON")}, {"brightness", num(100)}});
        bytes_are(e, {0x11, 0x00, 0x04, 100, 0x00, 0x00}, "w6_t2b: short form {ON, 100} → 3-byte payload");
    } else check(false, "w6_t2b: a short-form light");
    if (const PreparedDefinition* t1 = light_with(&generic::kTzBrightnessTurnsOffAt1, false)) {
        e = with_msg(*t1, "state", {{"state", str("ON")}, {"brightness", num(1)}});
        bytes_are(e, {0x11, 0x00, 0x04, 2, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: turnsOffAt1 {ON, 1} → 2 (state side)");
        e = with_msg(*t1, "brightness", {{"state", str("ON")}, {"brightness", num(0)}});
        bytes_are(e, {0x11, 0x00, 0x04, 2, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: turnsOffAt1 {ON, 0} → 2 (brightness side)");
    } else check(false, "w6_t2b: a turnsOffAtBrightness1 light");
    // OFF + 0 → moveToLevelWithOnOff 0; OFF + N + transition → the fade frame on genLevelCtrl.
    e = with_msg(*l, "state", {{"state", str("OFF")}, {"brightness", num(0)}});
    bytes_are(e, {0x11, 0x00, 0x04, 0, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {OFF, 0} → moveToLevelWithOnOff 0");
    e = with_msg(*l, "brightness", {{"brightness", num(100)}, {"state", str("OFF")}}, 15);
    bytes_are(e, {0x11, 0x00, 0x04, 0, 15, 0x00, 0x00, 0x00}, "w6_t2b: {OFF, 100, 1.5 s} → fade to 0");
    check(e.r.cluster_id == 0x0008, "w6_t2b: fade on genLevelCtrl");
    // TOGGLE: shadow on → Toggle; unknown → level frame (z2m toggles unknown to on).
    e = with_msg(*l, "state", {{"state", str("TOGGLE")}, {"brightness", num(80)}}, kTransitionUnset, 0, "ON");
    bytes_are(e, {0x11, 0x00, 0x02}, "w6_t2b: {TOGGLE, 80} on a lit light → Toggle");
    e = with_msg(*l, "state", {{"state", str("TOGGLE")}, {"brightness", num(80)}});
    bytes_are(e, {0x11, 0x00, 0x04, 80, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: {TOGGLE, 80} unknown → moveToLevelWithOnOff 80");
    // brightness_percent bounds, and brightness wins over brightness_percent (both consumed).
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness_percent", num(100)}});
    bytes_are(e, {0x11, 0x00, 0x04, 254, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: 100 % → 254");
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness_percent", num(0)}});
    bytes_are(e, {0x11, 0x00, 0x04, 1, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: 0 % with ON → 1");
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness_percent", num(101)}});
    check(!e.r.ok, "w6_t2b: 101 % refused");
    e = with_msg(*l, "state", {{"state", str("ON")}, {"brightness", num(10)}, {"brightness_percent", num(50)}});
    bytes_are(e, {0x11, 0x00, 0x04, 10, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: brightness wins over brightness_percent");
    check((e.r.consumed & 6u) == 6u, "w6_t2b: both level keys consumed");
    // A multi-endpoint light combines per endpoint group too.
    if (const PreparedDefinition* ml = light_with(&generic::kTzBrightness, true)) {
        std::printf("  w6_t2b: multi-endpoint light %s\n", ml->model);
        e = with_msg(*ml, "state", {{"state", str("ON")}, {"brightness", num(60)}});
        bytes_are(e, {0x11, 0x00, 0x04, 60, 0x00, 0x00, 0x00, 0x00}, "w6_t2b: multi-endpoint {ON, 60} → one frame");
    } else check(false, "w6_t2b: a multi-endpoint generic light");
}

// W6-T4 fix round 1: I-2 setpoint keys decode, I-4 Develco default endpoints, I-5 system_mode enums, M-2 Lux word,
// M-4 lock frames with the empty PIN, M-5 strobe duty cycle 0–10.
void w6_t4_fix1() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* av = named("AV2010/32");
    check(av && find_expose(*av, "occupied_heating_setpoint") && !find_expose(*av, "current_heating_setpoint"),
          "w6_t4 fix: AV2010/32 exposes occupied_heating_setpoint (z2m)");
    if (av) {
        auto r = dispatch_zcl(*av, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
        check(r_float(r, "occupied_heating_setpoint", 21.5), "w6_t4 fix: AV2010/32 0x0012 → occupied_heating_setpoint");
        bytes_are(encode(*av, "occupied_heating_setpoint", real(21.3f), ctx), {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x66, 0x08},
                  "w6_t4 fix: AV2010/32 occupied_heating_setpoint 21.3 → 2150");
    }
    const PreparedDefinition* sr = named("SR-ZG9093TRV");
    check(sr && find_expose(*sr, "current_heating_setpoint"), "w6_t4 fix: SR-ZG9093TRV exposes current_heating_setpoint (z2m)");
    if (sr) {
        auto r = dispatch_zcl(*sr, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
        check(r_float(r, "current_heating_setpoint", 21.5), "w6_t4 fix: SR-ZG9093TRV 0x0012 → current_heating_setpoint");
    }
    for (const char* m : {"SIRZB-110", "SIRZB-111"})
        check(named(m) && named(m)->default_endpoint == 43, "w6_t4 fix: SIRZB-110/111 default endpoint 43 (z2m)");
    for (const char* m : {"SMSZB-120", "HESZB-120"})
        check(named(m) && named(m)->default_endpoint == 35, "w6_t4 fix: SMSZB-120/HESZB-120 default endpoint 35 (z2m)");
    // system_mode: Enum with z2m's values (count) and access, decoded as a word.
    struct M { const char* model; std::size_t values; int a; };
    const M modes[] = {
        {"U86KWF-ZPSJ", 3, 3},
        {"AV2010/32", 2, 3},
        {"CCTFR6700", 3, 3},
        {"MEG5779", 3, 3},
        {"EKO07259", 2, 3},
        {"WDE002497", 2, 3},
        {"SR-ZG9092A", 3, 3},
        {"SR-ZG9093TRV", 4, 3},
        {"SR-ZG9095B", 5, 3},
        {"4512737/4512738", 4, 3},
        {"4512776/4512777", 3, 3},
        {"540139X", 2, 3},
        {"HQM-300Z", 3, 3},
        {"TCM-300Z", 3, 3},
        {"OTR1", 3, 3},
        {"SLR1", 3, 3},
        {"SLR1b", 3, 3},
        {"SLR1c", 3, 3},
        {"SLR1d", 3, 3},
        {"SSS401ZB-T", 6, 3},
        {"OTH3600-GA-ZB", 2, 3},
        {"AC201", 6, 3},
        {"AC221", 6, 3},
        {"PCT504", 5, 3},
        {"PCT512", 2, 3},
        {"AZAI6ZBEMHI", 6, 3},
        {"GW003-AS-IN-TE-FC", 6, 3},
        {"100042838900", 2, 3},
        {"100052992400", 2, 3},
        {"100052994200", 2, 3},
        {"100040070400", 2, 3},
        {"100050072300", 2, 3},
        {"100050768800", 2, 3},
        {"3157100", 4, 3},
        {"mTouch_One", 2, 3},
        {"1TST-EU", 3, 3},
        {"T000R_ZG", 2, 3},
        {"E-Ctrl", 2, 3},
        {"TRV602WZ", 2, 3},
        {"RC-2000WH", 4, 3},
        {"KN-Z-WH1-B04", 3, 3},
        {"MFTWIFI", 2, 3},
        {"Mill-gen-4", 2, 3},
        {"FRZ1", 2, 3},
        {"IRB-4-1-00", 6, 3},
        {"TRV-4-1-00", 3, 3},
        {"170-01", 4, 3},
        {"Yali Parada Plus", 2, 3},
        {"FC600", 4, 3},
        {"RDZ101ZB", 2, 3},
        {"300-9715V10", 3, 3},
        {"H1", 2, 3},
        {"02973.B", 3, 3},
        {"Zen-01-W", 5, 3},
        {"Rem4 Heater", 2, 3},
    };
    for (const M& m : modes) {
        const PreparedDefinition* d = named(m.model);
        const Expose* e = d ? find_expose(*d, "system_mode") : nullptr;
        char what[96];
        std::snprintf(what, sizeof what, "w6_t4 fix: %s system_mode enum %zu values", m.model, m.values);
        check(e && e->type == ExposeType::Enum && e->enum_count == m.values &&
                  e->access == (m.a == 3 ? Access::StateSet : Access::State), what);
        if (d) {
            auto r = dispatch_zcl(*d, 0x0201, 1, report(0x001C, 0x30, {0x04}), ctx);
            std::snprintf(what, sizeof what, "w6_t4 fix: %s systemMode 4 → heat", m.model);
            check(r_str(r, "system_mode", "heat"), what);
            if (m.a == 3) {
                std::snprintf(what, sizeof what, "w6_t4 fix: %s writes system_mode heat", m.model);
                if (std::strcmp(m.model, "mTouch_One") == 0)   // z2m ctm: "heat" = ctmOperationMode (1058) UINT8 3 (W6-H3)
                    bytes_are(encode(*d, "system_mode", str("heat"), ctx), {0x10, 0x00, 0x02, 0x22, 0x04, 0x20, 0x03}, what);
                else
                    bytes_are(encode(*d, "system_mode", str("heat"), ctx), {0x10, 0x00, 0x02, 0x1C, 0x00, 0x30, 0x04}, what);
            }
        }
    }
    for (const char* m : {"1TST-EU", "FRZ1", "Yali Parada Plus", "T000R_ZG"}) {
        const PreparedDefinition* d = named(m);
        if (!d) { check(false, "w6_t4 fix: old-decoder defs resolve"); continue; }
        auto r = dispatch_zcl(*d, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
        check(r.merged.find("current_heating_setpoint") == nullptr && r_float(r, "occupied_heating_setpoint", 21.5),
              "w6_t4 fix: no unexposed current_heating_setpoint beside occupied_heating_setpoint");
    }
    // Every already-exposed thermostat key of the batch-D definitions still decodes (I-2 class of bug).
    for (const PreparedDefinition* d : registries()) {
        if (!d || (!find_expose(*d, "occupied_heating_setpoint") && !find_expose(*d, "current_heating_setpoint"))) continue;
        bool z2m = false;
        for (std::size_t i = 0; i < d->from_zigbee_count; ++i)
            z2m = z2m || d->from_zigbee[i] == &generic::kFzThermostatZ2m || d->from_zigbee[i] == &generic::kFzThermostatZ2mUnmapped;
        if (!z2m) continue;
        auto r = dispatch_zcl(*d, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
        const char* key = find_expose(*d, "occupied_heating_setpoint") ? "occupied_heating_setpoint" : "current_heating_setpoint";
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4 fix: %s exposed %s decodes", d->model, key);
        check(r_float(r, key, 21.5), what);
    }
    const PreparedDefinition* lux = named("KN-Z-WH1-B04");
    if (lux) {
        auto r = dispatch_zcl(*lux, 0x0201, 1, report(0x001C, 0x30, {0x04}), ctx);
        check(r_str(r, "system_mode", "heat"), "w6_t4 fix: Lux system_mode stays z2m's word");
    }
    const PreparedDefinition* y = named("YRD226/246 TSDB");
    if (y) bytes_are(encode(*y, "state", str("LOCK"), ctx), {0x11, 0x00, 0x00, 0x00}, "w6_t4 fix: lockDoor with z2m's empty PIN");
    const PreparedDefinition* sir = named("SIRZB-110");
    if (sir) check(!encode(*sir, "warning", str("{\"mode\":\"fire\",\"strobe_duty_cycle\":11}"), ctx).r.ok,
                   "w6_t4 fix: strobe_duty_cycle above 10 refused");
}

// ── W6-T4 fix round 2 (re-review of fix round 1) ──────────────────────
// SR-ZG9093TRV away mode (z2m sunricher.extend.thermostatCurrentHeatingSetpoint): the device's kept
// away_or_boost_mode, as the hub keeps it (ctx.state_text).
bool sr_state_away(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (std::strcmp(key, "away_or_boost_mode") != 0 || cap < 5) return false;
    std::memcpy(out, "away", 5);
    return true;
}
void w6_t4_fix2() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* av = named("AV2010/32");
    if (av) bytes_are(encode(*av, "system_mode", str("off"), ctx), {0x10, 0x00, 0x02, 0x1C, 0x00, 0x30, 0x00},
                      "w6_t4 fix2: AV2010/32 system_mode off → 0x001C 0 (z2m tz.thermostat_system_mode)");
    const PreparedDefinition* sr = named("SR-ZG9093TRV");
    check(sr != nullptr, "w6_t4 fix2: SR-ZG9093TRV registered");
    if (sr) {
        // 0x2002 awayOrBoostMode 1 + both setpoints: the unoccupied one (0x0014) is the current setpoint.
        auto r = dispatch_zcl(*sr, 0x0201, 1,
                              {0x18, 0x01, 0x0A, 0x12, 0x00, 0x29, 0x66, 0x08, 0x14, 0x00, 0x29, 0x08, 0x07,
                               0x02, 0x20, 0x30, 0x01}, ctx);
        check(r_float(r, "current_heating_setpoint", 18.0), "w6_t4 fix2: SR-ZG9093TRV away → 0x0014 is current_heating_setpoint");
        check(r_str(r, "away_or_boost_mode", "away"), "w6_t4 fix2: SR-ZG9093TRV 0x2002 → away_or_boost_mode");
        // 0x0014 alone while the kept mode is away.
        RuntimeContext& c2 = test_ctx();
        c2.state_text = sr_state_away;
        auto r2 = dispatch_zcl(*sr, 0x0201, 1, report(0x0014, 0x29, {0x08, 0x07}), c2);
        check(r_float(r2, "current_heating_setpoint", 18.0), "w6_t4 fix2: SR-ZG9093TRV kept away + 0x0014 → current_heating_setpoint");
        RuntimeContext& c3 = test_ctx();
        c3.state_text = sr_state_away;
        bytes_are(encode(*sr, "current_heating_setpoint", real(21.3f), c3), {0x10, 0x00, 0x02, 0x14, 0x00, 0x29, 0x66, 0x08},
                  "w6_t4 fix2: SR-ZG9093TRV away writes unoccupiedHeatingSetpoint 0x0014 (21.5)");
        bytes_are(encode(*sr, "current_heating_setpoint", real(21.3f), ctx), {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x66, 0x08},
                  "w6_t4 fix2: SR-ZG9093TRV not away writes occupiedHeatingSetpoint 0x0012 (21.5)");
    }
    // The 53 remotes whose W6-T4 batch F `action` expose was reverted in fix round 1 (no decoder behind it) stay
    // without one until W6-T7 wires their decoders.
    const char* const reverted[] = {
        // W6-T7a: the other 48 decode action now (w6_t7a_actions checks them); left: Green Power (no hub sink)
        // and BHI-US (needs the confirmButtonPressed answer).
        "BHI-US",
        "600087L",
        "8718696743133",
    };
    for (const char* m : reverted) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4 fix2: %s (reverted remote) has no action expose", m);
        check(d && !find_expose(*d, "action"), what);
    }
}

// ══ W6-T4b — the remaining device-class settings ═══════════════════

// One z2m single-attribute setting per row (child lock, calibration, LED / occupancy, switch settings): z2m's write
// frame for the first sample value (zhac-tools parity/sls_2026_12_07/w6t4b/probe_set.js runs the model's own convertSet) and the report of the
// same raw value decoded back to z2m's key / word. Columns: model, prop, access (z2m & 3), cluster, write frame, report
// frame, decoded kind (S word, N number, B bool "1" / "0"), expected, written value. One row per z2m value (every
// enum word, both binary values, numeric min / max). Access bit 4: the report decodes under
// another key (checked by the caller).
struct SetRow {
    const char* model; const char* prop; int access; std::uint16_t cluster;
    Bytes write; Bytes report; char kind; const char* expect; Value value;
};
void check_settings(std::span<const SetRow> rows, const char* tag) {
    RuntimeContext& ctx = test_ctx();
    for (const SetRow& s : rows) {
        const PreparedDefinition* d = named(s.model);
        char what[160];
        std::snprintf(what, sizeof what, "%s: %s %s expose access %d", tag, s.model, s.prop, s.access);
        if (!d) { check(false, what); continue; }
        const int a = s.access & 3;
        check(access_is(*d, s.prop, a == 3 ? Access::StateSet : a == 2 ? Access::Set : Access::State), what);
        if (s.access & 2) {
            std::snprintf(what, sizeof what, "%s: %s %s write", tag, s.model, s.prop);
            Encoded e = encode(*d, s.prop, s.value, ctx);
            const bool ok = e.r.ok && e.r.cluster_id == s.cluster && e.bytes == s.write;
            if (!ok) { std::printf("  %s: got", what); for (auto b : e.bytes) std::printf(" %02X", b); std::printf("\n"); }
            check(ok, what);
        }
        if ((s.access & 1) && !(s.access & 4)) {   // 4: decoded under another key, checked by the caller
            std::snprintf(what, sizeof what, "%s: %s %s decode", tag, s.model, s.prop);
            auto r = dispatch_zcl(*d, s.cluster, 1, s.report, ctx);
            const bool ok = s.kind == 'S' ? r_str(r, s.prop, s.expect)
                          : s.kind == 'B' ? (r.merged.find(s.prop) && r.merged.find(s.prop)->type == ValueType::Bool &&
                                             r.merged.find(s.prop)->b == (s.expect[0] == '1'))
                                          : r_num(r, s.prop, std::atof(s.expect));
            check(ok, what);
        }
    }
}
void w6_t4b_attr_settings() {
    static constexpr SetRow rows[] = {
        {"5715", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"5715", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"5715", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"5717", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"5717", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"5717", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"199182", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"199182", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"199182", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"199182", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"4512758", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"4512758", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"98425033", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"98425033", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"98425033", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"ZG-301Z", "switch_type", 3, 0xE001, {0x10, 0x00, 0x02, 0x30, 0xD0, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x30, 0xD0, 0x30, 0x00}, 'S', "toggle", str("toggle")},
        {"ZG-301Z", "switch_type", 3, 0xE001, {0x10, 0x00, 0x02, 0x30, 0xD0, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x30, 0xD0, 0x30, 0x01}, 'S', "state", str("state")},
        {"ZG-301Z", "switch_type", 3, 0xE001, {0x10, 0x00, 0x02, 0x30, 0xD0, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x30, 0xD0, 0x30, 0x02}, 'S', "momentary", str("momentary")},
        {"SPZ01", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x20, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x00, 0x20, 0x20, 0x01}, 'B', "1", yes()},
        {"SPZ01", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x20, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x00, 0x20, 0x20, 0x00}, 'B', "0", no()},
        {"067771", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067771", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"067771", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067771", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"067775/741811", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067775/741811", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"067775/741811", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067775/741811", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"WNAL10/WNRL10", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNAL10/WNRL10", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"WNAL10/WNRL10", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNAL10/WNRL10", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"WNAL50/WNRL50", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNAL50/WNRL50", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"WNAL50/WNRL50", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNAL50/WNRL50", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"067797", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067797", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"067797", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"067797", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        // Fix round 2 (N-1): the older shared-decoder defs publish Bool too; the writers keep z2m's words.
        {"067772", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", str("ON")},
        {"067772", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", str("OFF")},
        {"067776A", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", str("OFF")},
        {"067776A", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNP10", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"WNP10", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", str("OFF")},
        {"067797", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", str("ON")},
        {"4512737/4512738", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"4512737/4512738", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"4512737/4512738", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0xE2}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0xE2}, 'N', "-3", real(-3.0f)},
        {"4512737/4512738", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0x1E}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0x1E}, 'N', "3", real(3.0f)},
        {"540139X", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"540139X", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"4512776/4512777", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"4512776/4512777", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"9290012607", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x00}, 'S', "low", str("low")},
        {"9290012607", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x01}, 'S', "medium", str("medium")},
        {"9290012607", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x02}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x02}, 'S', "high", str("high")},
        {"9290012607", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"9290012607", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"9290012607", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"9290012607", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"9290012607", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFF, 0xFF}, 'N', "65535", real(65534.0f)},
        {"9290019758", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x00}, 'S', "low", str("low")},
        {"9290019758", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x01}, 'S', "medium", str("medium")},
        {"9290019758", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x02}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x02}, 'S', "high", str("high")},
        {"9290019758", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"9290019758", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"9290019758", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"9290019758", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"9290019758", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFF, 0xFF}, 'N', "65535", real(65534.0f)},
        {"9290030675", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x00}, 'S', "low", str("low")},
        {"9290030675", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x01}, 'S', "medium", str("medium")},
        {"9290030675", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x02}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x02}, 'S', "high", str("high")},
        {"9290030675", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x03}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x03}, 'S', "very_high", str("very_high")},
        {"9290030675", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x04}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x04}, 'S', "max", str("max")},
        {"9290030675", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"9290030675", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"9290030675", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"9290030675", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"9290030675", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFF, 0xFF}, 'N', "65535", real(65534.0f)},
        {"9290030674", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x00}, 'S', "low", str("low")},
        {"9290030674", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x01}, 'S', "medium", str("medium")},
        {"9290030674", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x02}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x02}, 'S', "high", str("high")},
        {"9290030674", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x03}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x03}, 'S', "very_high", str("very_high")},
        {"9290030674", "motion_sensitivity", 3, 0x0406, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x30, 0x00, 0x20, 0x04}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x30, 0x00, 0x20, 0x04}, 'S', "max", str("max")},
        {"9290030674", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x01}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"9290030674", "led_indication", 3, 0x0000, {0x14, 0x0B, 0x10, 0x00, 0x02, 0x33, 0x00, 0x10, 0x00}, {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x33, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"9290030674", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"9290030674", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"9290030674", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFF, 0xFF}, 'N', "65535", real(65534.0f)},
        {"QADZ1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x01}, 'S', "toggle", str("toggle")},
        {"QADZ1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x02}, 'S', "state", str("state")},
        {"QADZ1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x00}, 'S', "momentary", str("momentary")},
        {"SM308-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SM308-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SM308-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SM309-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SM309-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SM309-S", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SM323_v2", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SM323_v2", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SM323_v2", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"WDE002386", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x02}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x02}, 'S', "reverse_with_load", str("reverse_with_load")},
        {"WDE002386", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x00}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x00}, 'S', "consistent_with_load", str("consistent_with_load")},
        {"WDE002386", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x03}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x03}, 'S', "always_off", str("always_off")},
        {"WDE002386", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x01}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x01}, 'S', "always_on", str("always_on")},
        {"WDE002386", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x04}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x04}, 'S', "flash_on_click", str("flash_on_click")},
        {"MEG5116-0300/MEG5171-0000", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x02}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x02}, 'S', "reverse_with_load", str("reverse_with_load")},
        {"MEG5116-0300/MEG5171-0000", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x00}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x00}, 'S', "consistent_with_load", str("consistent_with_load")},
        {"MEG5116-0300/MEG5171-0000", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x03}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x03}, 'S', "always_off", str("always_off")},
        {"MEG5116-0300/MEG5171-0000", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x01}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x01}, 'S', "always_on", str("always_on")},
        {"MEG5116-0300/MEG5171-0000", "indicator_mode", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x04}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x04}, 'S', "flash_on_click", str("flash_on_click")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'S', "light", str("light")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0xFE}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0xFE}, 'S', "light_opposite", str("light_opposite")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'S', "dimmer", str("dimmer")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0xFD}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0xFD}, 'S', "dimmer_opposite", str("dimmer_opposite")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x02}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x02}, 'S', "standard_shutter", str("standard_shutter")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0xFC}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0xFC}, 'S', "standard_shutter_opposite", str("standard_shutter_opposite")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x03}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x03}, 'S', "schneider_shutter", str("schneider_shutter")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0xFB}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0xFB}, 'S', "schneider_shutter_opposite", str("schneider_shutter_opposite")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x04}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x04}, 'S', "scene", str("scene")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x05}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x05}, 'S', "toggle_light", str("toggle_light")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x06}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x06}, 'S', "toggle_dimmer", str("toggle_dimmer")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x07}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x07}, 'S', "alternate_light", str("alternate_light")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x08}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x08}, 'S', "alternate_dimmer", str("alternate_dimmer")},
        {"MEG5116-0300/MEG5171-0000", "switch_actions", 3, 0xFF17, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x7F}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x7F}, 'S', "not_used", str("not_used")},
        {"NH3526", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"NH3526", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"NH3526", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFE, 0xFF}, 'N', "65534", real(65534.0f)},
        {"NH3526", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x32}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x32}, 'S', "Low", str("Low")},
        {"NH3526", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x4B}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x4B}, 'S', "Medium", str("Medium")},
        {"NH3526", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x64}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x64}, 'S', "High", str("High")},
        {"EKO07259", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"EKO07259", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"WDE002497", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"WDE002497", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"NH3527A", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"NH3527A", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"NH3527A", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFE, 0xFF}, 'N', "65534", real(65534.0f)},
        {"NH3527A", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x32}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x32}, 'S', "Low", str("Low")},
        {"NH3527A", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x4B}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x4B}, 'S', "Medium", str("Medium")},
        {"NH3527A", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x64}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x64}, 'S', "High", str("High")},
        {"NHMOTION/UNIDIM/1", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"NHMOTION/UNIDIM/1", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"NHMOTION/UNIDIM/1", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0xFE, 0xFF}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0xFE, 0xFF}, 'N', "65534", real(65534.0f)},
        {"NHMOTION/UNIDIM/1", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x32}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x32}, 'S', "Low", str("Low")},
        {"NHMOTION/UNIDIM/1", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x4B}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x4B}, 'S', "Medium", str("Medium")},
        {"NHMOTION/UNIDIM/1", "occupancy_sensitivity", 3, 0x0406, {0x14, 0x5E, 0x10, 0x00, 0x02, 0x03, 0xE0, 0x20, 0x64}, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x03, 0xE0, 0x20, 0x64}, 'S', "High", str("High")},
        {"DMS-300ZB", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x00, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x00, 0x00}, 'N', "0", real(0.0f)},
        {"DMS-300ZB", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x01, 0x00}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x01, 0x00}, 'N', "1", real(1.0f)},
        {"DMS-300ZB", "occupancy_timeout", 3, 0x0406, {0x10, 0x00, 0x02, 0x10, 0x00, 0x21, 0x10, 0x0E}, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x21, 0x10, 0x0E}, 'N', "3600", real(3600.0f)},
        {"HP6000ZB", "display_led", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x65, 0x02, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x65, 0x02, 0x30, 0x01}, 'B', "1", yes()},
        {"HP6000ZB", "display_led", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x65, 0x02, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x65, 0x02, 0x30, 0x00}, 'B', "0", no()},
        {"SW2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"SW2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"SW2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"SW2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"SW2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"SW2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"DM2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"DM2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"DM2500ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"DM2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"DM2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"DM2500ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"DM2550ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"DM2550ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"DM2550ZB", "led_intensity_on", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x52, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x52, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"DM2550ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x00}, 'N', "0", real(0.0f)},
        {"DM2550ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x01}, 'N', "1", real(1.0f)},
        {"DM2550ZB", "led_intensity_off", 3, 0xFF01, {0x14, 0x9C, 0x11, 0x00, 0x02, 0x53, 0x00, 0x20, 0x64}, {0x18, 0x01, 0x0A, 0x53, 0x00, 0x20, 0x64}, 'N', "100", real(100.0f)},
        {"S-ZB-PDM1-R251", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"S-ZB-PDM1-R251", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"S-ZB-PDM1-R251", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG9041A-R", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SR-ZG9041A-R", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SR-ZG9041A-R", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG9093TRV", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"SR-ZG9093TRV", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"SR-ZG2835RAC-UK", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SR-ZG2835RAC-UK", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SR-ZG2835RAC-UK", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG2835PAC-AU", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SR-ZG2835PAC-AU", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SR-ZG2835PAC-AU", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG9101SAC-HP-CLN", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SR-ZG9101SAC-HP-CLN", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SR-ZG9101SAC-HP-CLN", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"ZG9101SAC-HP-Switch", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"ZG9101SAC-HP-Switch", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"ZG9101SAC-HP-Switch", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"ZG9101SAC-HP-Switch-B", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"ZG9101SAC-HP-Switch-B", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"ZG9101SAC-HP-Switch-B", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"HK-SL-DIM-AU-R-A", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"HK-SL-DIM-AU-R-A", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"HK-SL-DIM-AU-R-A", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG9040A/ZG9041A-D", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SR-ZG9040A/ZG9041A-D", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SR-ZG9040A/ZG9041A-D", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SRP-ZG9105-CC", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x00}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x00}, 'S', "push_button", str("push_button")},
        {"SRP-ZG9105-CC", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x01}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x01}, 'S', "normal_on_off", str("normal_on_off")},
        {"SRP-ZG9105-CC", "external_switch_type", 3, 0x0000, {0x14, 0x24, 0x12, 0x00, 0x02, 0x03, 0x88, 0x20, 0x02}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x03, 0x88, 0x20, 0x02}, 'S', "three_way", str("three_way")},
        {"SR-ZG9092A", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "1", yes()},
        {"SR-ZG9092A", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "0", no()},
        {"SR-ZG9092A", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0xE2}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0xE2}, 'N', "-3", real(-3.0f)},
        {"SR-ZG9092A", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0x1E}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0x1E}, 'N', "3", real(3.0f)},
        {"SR-ZG9095B", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "1", yes()},
        {"SR-ZG9095B", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "0", no()},
        {"SR-ZG9095B", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0xE7}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0xE7}, 'N', "-2.5", real(-2.5f)},
        {"SR-ZG9095B", "floor_sensor_calibration", 3, 0x0201, {0x14, 0x24, 0x12, 0x00, 0x02, 0x05, 0x10, 0x28, 0x19}, {0x1C, 0x24, 0x12, 0x01, 0x0A, 0x05, 0x10, 0x28, 0x19}, 'N', "2.5", real(2.5f)},
        {"TS110E_1gang_1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x01}, 'S', "toggle", str("toggle")},
        {"TS110E_1gang_1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x02}, 'S', "state", str("state")},
        {"TS110E_1gang_1", "switch_type", 3, 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0xFC, 0x20, 0x00}, 'S', "momentary", str("momentary")},
        {"YNDX-00518", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x01}, 'B', "1", yes()},
        {"YNDX-00518", "child_lock", 3, 0x0204, {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x30, 0x00}, 'B', "0", no()},
        {"YNDX-00518", "auto_calibration", 3, 0xFC03, {0x14, 0x2F, 0x13, 0x00, 0x02, 0x0F, 0x00, 0x10, 0x01}, {0x1C, 0x2F, 0x13, 0x01, 0x0A, 0x0F, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"YNDX-00518", "auto_calibration", 3, 0xFC03, {0x14, 0x2F, 0x13, 0x00, 0x02, 0x0F, 0x00, 0x10, 0x00}, {0x1C, 0x2F, 0x13, 0x01, 0x0A, 0x0F, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"K4003C/L4003C/N4003C/NT4003C", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"K4003C/L4003C/N4003C/NT4003C", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"K4003C/L4003C/N4003C/NT4003C", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"K4003C/L4003C/N4003C/NT4003C", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"4411C/L4411C/N4411C/NT4411C", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"4411C/L4411C/N4411C/NT4411C", "led_in_dark", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x01, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x01, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"4411C/L4411C/N4411C/NT4411C", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x01}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x01}, 'B', "1", yes()},
        {"4411C/L4411C/N4411C/NT4411C", "led_if_on", 3, 0xFC01, {0x14, 0x21, 0x10, 0x00, 0x02, 0x02, 0x00, 0x10, 0x00}, {0x1C, 0x21, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x10, 0x00}, 'B', "0", no()},
        {"ZG-101ZD", "operation_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x04, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x04, 0x80, 0x30, 0x00}, 'S', "command", str("command")},
        {"ZG-101ZD", "operation_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x04, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x04, 0x80, 0x30, 0x01}, 'S', "event", str("event")},
        {"JZ-ZB-001", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"JZ-ZB-001", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"JZ-ZB-001", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"XF-EU-S100-1-M", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"XF-EU-S100-1-M", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"XF-EU-S100-1-M", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"WK34-EU", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"WK34-EU", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"WK34-EU", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"QS-Zigbee-C01", "switch_type", 3, 0x0102, {0x10, 0x00, 0x02, 0x00, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x30, 0x00}, 'S', "momentary", str("momentary")},
        {"QS-Zigbee-C01", "switch_type", 3, 0x0102, {0x10, 0x00, 0x02, 0x00, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x30, 0x01}, 'S', "toggle", str("toggle")},
        {"X701A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"X701A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "off/on", str("off/on")},
        {"X701A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "on/off", str("on/off")},
        {"X701A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x03}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x03}, 'S', "on", str("on")},
        {"QS-Zigbee-C03", "switch_type", 3, 0x0102, {0x10, 0x00, 0x02, 0x00, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x30, 0x00}, 'S', "momentary", str("momentary")},
        {"QS-Zigbee-C03", "switch_type", 3, 0x0102, {0x10, 0x00, 0x02, 0x00, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x30, 0x01}, 'S', "toggle", str("toggle")},
        {"SPP04G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"SPP04G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"SPP04G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"SPP02G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"SPP02G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"SPP02G", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"SPP02GIP", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"SPP02GIP", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"SPP02GIP", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"SPPUSB02", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"SPPUSB02", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"SPPUSB02", "power_outage_memory", 7, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"ZS-EUB_1gang", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"ZS-EUB_1gang", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "normal", str("normal")},
        {"ZS-EUB_1gang", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "inverted", str("inverted")},
        {"TS004F", "operation_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x04, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x04, 0x80, 0x30, 0x00}, 'S', "command", str("command")},
        {"TS004F", "operation_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x04, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x04, 0x80, 0x30, 0x01}, 'S', "event", str("event")},
        {"TS0111_valve", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"TS0111_valve", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "off/on", str("off/on")},
        {"TS0111_valve", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "on/off", str("on/off")},
        {"TS0111_valve", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x03}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x03}, 'S', "on", str("on")},
        {"TS011F_plug_3", "child_lock", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x80, 0x10, 0x01}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x10, 0x01}, 'B', "1", yes()},
        {"TS011F_plug_3", "child_lock", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x80, 0x10, 0x00}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x10, 0x00}, 'B', "0", no()},
        {"TS011F_plug_3", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"TS011F_plug_3", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "off/on", str("off/on")},
        {"TS011F_plug_3", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "on/off", str("on/off")},
        {"TS011F_plug_3", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x03}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x03}, 'S', "on", str("on")},
        {"TS011F_plug_3", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x01}, 'S', "on", str("on")},
        {"TS011F_plug_3", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"TS011F_plug_3", "power_outage_memory", 3, 0x0006, {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, 'S', "restore", str("restore")},
        {"TS0012", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"TS0012", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "normal", str("normal")},
        {"TS0012", "backlight_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "inverted", str("inverted")},
        {"ZMO-606-20A", "child_lock", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x80, 0x10, 0x01}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x10, 0x01}, 'B', "1", yes()},
        {"ZMO-606-20A", "child_lock", 3, 0x0006, {0x10, 0x00, 0x02, 0x00, 0x80, 0x10, 0x00}, {0x18, 0x01, 0x0A, 0x00, 0x80, 0x10, 0x00}, 'B', "0", no()},
        {"ZMO-606-20A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x00}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x00}, 'S', "off", str("off")},
        {"ZMO-606-20A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x01}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x01}, 'S', "off/on", str("off/on")},
        {"ZMO-606-20A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x02}, 'S', "on/off", str("on/off")},
        {"ZMO-606-20A", "indicator_mode", 3, 0x0006, {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x03}, {0x18, 0x01, 0x0A, 0x01, 0x80, 0x30, 0x03}, 'S', "on", str("on")},

    };
    check_settings(rows, "w6_t4b");
    // Mercator SPP0x (multiEndpoint left / right): z2m tuyaFz.power_outage_memory postfixes the endpoint name, so a
    // report from endpoint 1 is `power_outage_memory_left` (the bare expose is written on the default endpoint).
    for (const char* m : {"SPP04G", "SPP02G", "SPP02GIP", "SPPUSB02"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4b: %s 0x8002 from ep 1 → power_outage_memory_left (z2m postfix)", m);
        check(d && r_str(dispatch_zcl(*d, 0x0006, 1, {0x18, 0x01, 0x0A, 0x02, 0x80, 0x30, 0x02}, test_ctx()),
                         "power_outage_memory_left", "restore"), what);
    }
}

// ── W6-T5: vendor bundles A (DIY firmwares) ─────────────────────────
// Tables from z2m v26.139.0 itself (scratch probes run each model's own extends): per attribute the write frame z2m's
// convertSet sends for a sample value and what its fromZigbee publishes for a sample raw report from the endpoint the
// expose names; per model the oracle exposes (name:type:access) and the configure z2m runs (B bind, R report with
// min / max, D read). Columns of T5Row: zigbee model, model, property, tz key, access (1 decode, 2 write), cluster,
// source endpoint, write frame, report frame, kind (S word, N number, B bool), expected, written value.
struct T5Row {
    const char* zm; const char* model; const char* prop; const char* key; int access; std::uint16_t cluster;
    std::uint8_t ep; Bytes write; Bytes report; char kind; const char* expect;
    Value value;
};
struct T5Model { const char* zm; const char* model; const char* exposes; const char* configure; };

bool t5_num(const DispatchResult& r, const char* key, double want) {
    const Value* v = r.merged.find(key);
    double got = 0;
    bool ok = v != nullptr;
    if (v && v->type == ValueType::Float) got = v->f;
    else if (v && v->type == ValueType::Uint) got = static_cast<double>(v->u);
    else if (v && v->type == ValueType::Int) got = static_cast<double>(v->i);
    else ok = false;
    ok = ok && std::fabs(got - want) <= 1e-3 + 1e-6 * std::fabs(want);   // float32 on the wire / in Value
    if (!ok) std::printf("  %s: got %s %f (want %f)\n", key, v ? "value" : "nothing", got, want);
    return ok;
}

// "modelID|manufacturer" for a definition matched by fingerprint (W6-T6a: Danfoss Icon "0x0200|Danfoss").
const PreparedDefinition* resolve_zm(const char* zm) {
    const char* bar = std::strchr(zm, '|');
    if (!bar) return resolve(zm, nullptr);
    const std::string id(zm, bar);
    return resolve(id.c_str(), bar[1] ? bar + 1 : nullptr);
}

void check_t5_rows(std::span<const T5Row> rows, const char* tag) {
    RuntimeContext& ctx = test_ctx();
    for (const T5Row& s : rows) {
        const PreparedDefinition* d = resolve_zm(s.zm);
        char what[200];
        std::snprintf(what, sizeof what, "%s: %s resolves to its own definition", tag, s.model);
        if (!is(d, s.model)) { check(false, what); continue; }
        if ((s.access & 2) && !s.write.empty()) {
            std::snprintf(what, sizeof what, "%s: %s %s write", tag, s.model, s.prop);
            Encoded e = encode(*d, s.key, s.value, ctx);
            const bool ok = e.r.ok && e.r.cluster_id == s.cluster && e.bytes == s.write;
            if (!ok) { std::printf("  %s: got ok=%d %04X", what, int(e.r.ok), e.r.cluster_id); for (auto b : e.bytes) std::printf(" %02X", b); std::printf("\n"); }
            check(ok, what);
        }
        if (s.access & 1) {
            std::snprintf(what, sizeof what, "%s: %s %s decode from ep %u", tag, s.model, s.prop, s.ep);
            ctx.ep_scratch_used = 0;   // the hub decodes each frame with a fresh context (suffix arena empty)
            auto r = dispatch_zcl(*d, s.cluster, s.ep, s.report, ctx);
            const Value* v = r.merged.find(s.prop);
            const bool ok = s.kind == 'S' ? r_str(r, s.prop, s.expect)
                          : s.kind == 'B' ? (v && v->type == ValueType::Bool && v->b == (s.expect[0] == '1'))
                                          : t5_num(r, s.prop, std::atof(s.expect));
            check(ok, what);
        }
    }
}

// Every oracle expose (identify excepted: the hub adds it from the descriptors) with z2m's type and access, and the
// configure: each cluster z2m binds, each attribute it reports (min / max) or reads at configure.
void check_t5_models(std::span<const T5Model> models, const char* tag) {
    for (const T5Model& m : models) {
        const PreparedDefinition* d = resolve_zm(m.zm);
        char what[200];
        std::snprintf(what, sizeof what, "%s: %s resolves to its own definition", tag, m.model);
        if (!is(d, m.model)) { check(false, what); continue; }
        std::string all = m.exposes;
        for (std::size_t p = 0; p < all.size();) {
            std::size_t q = all.find(',', p);
            if (q == std::string::npos) q = all.size();
            const std::string item = all.substr(p, q - p);
            p = q + 1;
            const std::size_t c1 = item.rfind(':', item.size() - 3);
            const std::string name = item.substr(0, c1);
            const char t = item[c1 + 1];
            const int a = item.back() - '0';
            const Expose* e = find_expose(*d, name.c_str());
            const ExposeType want_t = t == 'n' ? ExposeType::Numeric : t == 'e' ? ExposeType::Enum
                                    : t == 'b' ? ExposeType::Binary : ExposeType::String;
            const Access want_a = a == 3 ? Access::StateSet : a == 2 ? Access::Set : Access::State;
            std::snprintf(what, sizeof what, "%s: %s expose %s (%c, access %d)", tag, m.model, name.c_str(), t, a);
            check(e && e->type == want_t && e->access == want_a, what);
        }
        std::string cf = m.configure;
        for (std::size_t p = 0; p < cf.size();) {
            std::size_t q = cf.find(',', p);
            if (q == std::string::npos) q = cf.size();
            const std::string item = cf.substr(p, q - p);
            p = q + 1;
            unsigned c = 0, at = 0, mn = 0, mx = 0;
            bool ok = false;
            if (item[0] == 'B' && std::sscanf(item.c_str() + 1, "%x", &c) == 1) {
                ok = binds(*d, static_cast<std::uint16_t>(c));
            } else if (item[0] == 'R' && std::sscanf(item.c_str() + 1, "%x.%x.%u.%u", &c, &at, &mn, &mx) == 4) {
                for (std::size_t i = 0; i < d->reports_count; ++i) {
                    const ReportingSpec& r = d->reports[i];
                    ok |= r.cluster_id == c && r.attr_id == at && r.min_interval == mn && r.max_interval == mx;
                }
            } else if (item[0] == 'D' && std::sscanf(item.c_str() + 1, "%x.%x", &c, &at) == 2) {
                ok = reads(*d, static_cast<std::uint16_t>(c), static_cast<std::uint16_t>(at));
            }
            std::snprintf(what, sizeof what, "%s: %s configure %s", tag, m.model, item.c_str());
            check(ok, what);
        }
    }
}

void w6_t5_efekta() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t5_efekta_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t5_efekta_models.inc"
    };
    check_t5_models(models, "w6_t5 efekta");
    check_t5_rows(rows, "w6_t5 efekta");
}

// Batch B: AsteroID Sensor Units (float32 offset writes), Bacchus Flower_Sensor_v2 / v4 / Water level meter, Pushok
// POK002_POK007, SlackyDiy CO2 sensors R01 / R02 and TS0201-z-SlD — all extends of the supported kinds.
void w6_t5_batch_b() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t5_b_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t5_b_models.inc"
    };
    check_t5_models(models, "w6_t5 b");
    check_t5_rows(rows, "w6_t5 b");
}

// ── W6-T5b: DIY firmwares the W6-T5 batches did not reach ───────────
// Tables from z2m v26.139.0 run per model (w6t5b/run.js: the model's own toZigbee convertSet for a sample value of
// every writable expose, its own fromZigbee for a sample report of every attribute its configure / writes touch, with
// custom clusters resolved as herdsman does) and the oracle exposes + z2m's configure.
// Lytko: legacy L101Z-* (fz.thermostat + fzLocal, keys _l1.._l4) and L101Ze-* (lytkoExtend + m.thermostat on 3 / 4).
void w6_t5b_lytko() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t5b_lytko_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t5b_lytko_models.inc"
    };
    check_t5_models(models, "w6_t5b lytko");
    check_t5_rows(rows, "w6_t5b lytko");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* slm = named("L101Ze-SLM");
    const PreparedDefinition* sln = named("L101Ze-SLN");
    if (!slm || !sln) { check(false, "w6_t5b lytko: defs registered"); return; }
    // electricityMeter configures (and z2m decodes) endpoint 1 too: its keys carry _1, not the bare names (ledger).
    ctx.ep_scratch_used = 0;
    auto r1 = dispatch_zcl(*slm, 0x0B04, 1, report(0x0508, 0x21, {0x96, 0x00}), ctx);
    check(r1.merged.find("current_1") && !r1.merged.find("current") && !r1.merged.find("current_3"),
          "w6_t5b lytko: L101Ze-SLM rmsCurrent EP1 → current_1 (z2m postfix), not current / current_3");
    // lytkoSensor is a custom attribute with code 0x7777: herdsman resolves it only from a frame carrying the code.
    ctx.ep_scratch_used = 0;
    check(!dispatch_zcl(*sln, 0x0201, 3, {0x18, 0x01, 0x0A, 0x00, 0xFF, 0x30, 0x01}, ctx).merged.find("sensor_type_3"),
          "w6_t5b lytko: L101Ze-SLN 0xFF00 without the 0x7777 code → no sensor_type_3");
    // m.numeric endpointNames ["3"]: occupiedSetback from endpoint 1 is dropped.
    ctx.ep_scratch_used = 0;
    auto r2 = dispatch_zcl(*sln, 0x0201, 1, {0x18, 0x01, 0x0A, 0x34, 0x00, 0x20, 0x12}, ctx);
    check(!r2.merged.find("occupied_setback_1") && !r2.merged.find("occupied_setback"),
          "w6_t5b lytko: L101Ze-SLN occupiedSetback from EP1 dropped (endpointNames 3)");
}

// Batch B: Diyruz, CustomDevicesDiy, Pushok, Bacchus Mercury, Sprut Bed.box, Easyiot ZB-LTH01 — every definition whose
// exposes all map to a library converter or to an attribute row inferred from z2m's own converters (w6t5b/gen_full.py).
void w6_t5b_batch_b() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t5b_b_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t5b_b_models.inc"
    };
    check_t5_models(models, "w6_t5b b");
    check_t5_rows(rows, "w6_t5b b");
}

// ── W6-T4b fix round 1 ───────────────────────────────────────────────
void w6_t4b_fix1() {
    RuntimeContext& ctx = test_ctx();
    // C-1: Aqara curtain automatic_calibration is z2m's multi-step procedure (lumi.ts) — a lone 0x0407 = 0 only
    // erased the limits. Not exposed, not written until W6-T6.
    for (const char* m : {"ZNCLDJ01LM", "C200"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4b fix1: %s has no automatic_calibration expose / writer", m);
        check(d && !find_expose(*d, "automatic_calibration") && !encode(*d, "automatic_calibration", str("calibrate"), ctx).r.ok,
              what);
    }
    // I-2: Sinope LED intensities 0..100 only (z2m sinope.ts), with the 0x119C code.
    for (const char* m : {"SW2500ZB", "DM2500ZB", "DM2550ZB"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4b fix1: %s led_intensity_on 101 / -1 refused", m);
        check(d && !encode(*d, "led_intensity_on", real(101.0f), ctx).r.ok && !encode(*d, "led_intensity_off", real(-1.0f), ctx).r.ok,
              what);
    }
    // M-2: floor_sensor_calibration ×10 INT8 — W6-H2 (H7 = z2m): z2m refuses only what INT8 cannot hold (13 °C =
    // 130; no wrap to -126); ±3.1 beyond the expose range goes out (herdsman run: 0x1F / 0xE1).
    struct F { const char* model; float over; };
    for (const F& f : {F{"4512737/4512738", 3.1f}, F{"SR-ZG9092A", 3.1f}, F{"SR-ZG9095B", 2.6f}}) {
        const PreparedDefinition* d = named(f.model);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t4b fix1: %s floor_sensor_calibration ±%.1f written, 13 refused", f.model, f.over);
        check(d && encode(*d, "floor_sensor_calibration", real(f.over), ctx).r.ok &&
                  encode(*d, "floor_sensor_calibration", real(-f.over), ctx).r.ok &&
                  !encode(*d, "floor_sensor_calibration", real(13.0f), ctx).r.ok, what);
    }
    // Squawk shorthand (W6-T4 fix round 1, Cleverio SA100): Bool / state word, strobe on, level very_high.
    const PreparedDefinition* sa = named("SA100");
    if (sa) {
        bytes_are(encode(*sa, "squawk", yes(), ctx), {0x01, 0x00, 0x01, 0xD0}, "w6_t4b fix1: SA100 squawk true → armed");
        bytes_are(encode(*sa, "squawk", str("system_is_disarmed"), ctx), {0x01, 0x00, 0x01, 0xD1},
                  "w6_t4b fix1: SA100 squawk system_is_disarmed");
    }
}

// ── W6-T6a: commercial HVAC vendors ─────────────────────────────────
// Tables from z2m v26.139.0 run per model (w6t5b/run.js; t6a/gen_tests.py): every single-frame convertSet sample of
// every writable expose, one word and one number sample of every decoded attribute from the endpoint z2m names, the
// oracle exposes and z2m's configure.
// Danfoss Icon / Icon2: fz.thermostat + fzLocal danfoss_thermostat / icon_floor_sensor / icon_regulator /
// icon_battery per room endpoint (keys _l1.._l16 / _1.._232), custom attributes only with the 0x1246 code.
void w6_t6a_danfoss() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a_danfoss_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a_danfoss_models.inc"
    };
    check_t5_models(models, "w6_t6a danfoss");
    check_t5_rows(rows, "w6_t6a danfoss");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* icon = resolve_zm("0x8020|Danfoss");
    const PreparedDefinition* icon2 = resolve_zm("0x8040|Danfoss");
    if (!is(icon, "Icon") || !is(icon2, "Icon2")) { check(false, "w6_t6a danfoss: Icon / Icon2 resolve"); return; }
    // danfoss_icon_battery: z2m postfixes battery with the room endpoint (the generic battery key is device-wide).
    ctx.ep_scratch_used = 0;
    auto b = dispatch_zcl(*icon, 0x0001, 3, report(0x0021, 0x20, {0x97}), ctx);
    check(t5_num(b, "battery_l3", 75.5) && !b.merged.find("battery") && !b.merged.find("battery_l3_l3"),
          "w6_t6a danfoss: Icon battery from ep 3 → battery_l3 = 75.5 (z2m pct / 2)");
    ctx.ep_scratch_used = 0;
    check(t5_num(dispatch_zcl(*icon2, 0x0001, 15, report(0x0021, 0x20, {0xC8}), ctx), "battery_15", 100),
          "w6_t6a danfoss: Icon2 battery from ep 15 → battery_15");
    // Custom attributes need the 0x1246 code (herdsman names danfossRoomStatusCode only then).
    ctx.ep_scratch_used = 0;
    check(!dispatch_zcl(*icon, 0x0201, 1, report(0x4100, 0x19, {0x00, 0x00}), ctx).merged.find("room_status_code_l1"),
          "w6_t6a danfoss: room_status_code without the Danfoss code → not decoded");
    // danfossOutputStatus: 1 active / heat, anything else inactive / idle.
    ctx.ep_scratch_used = 0;
    auto o = dispatch_zcl(*icon2, 0x0201, 4, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x10, 0x41, 0x30, 0x02}, ctx);
    check(r_str(o, "output_status_4", "inactive") && r_str(o, "running_state_4", "idle"),
          "w6_t6a danfoss: output_status 2 → inactive / idle");
    // floor setpoints: z2m rounds to half a degree (19.3 → 1950) with the Danfoss code.
    bytes_are(encode(*icon, "floor_min_setpoint", real(19.3f), ctx), {0x14, 0x46, 0x12, 0x00, 0x02, 0x21, 0x41, 0x29, 0x9E, 0x07},
              "w6_t6a danfoss: floor_min_setpoint 19.3 → 1950");
}

// Danfoss Ally 014G2461 (+ Hive UK7004240, Popp 701721): danfossExtend.* as z2m.
void w6_t6a_danfoss_ally() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a_ally_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a_ally_models.inc"
    };
    check_t5_models(models, "w6_t6a ally");
    check_t5_rows(rows, "w6_t6a ally");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TRV001", nullptr);
    if (!is(d, "014G2461")) { check(false, "w6_t6a ally: TRV001 resolves to 014G2461"); return; }
    // danfossSetpointCommand 0x40 (code 0x1246): aggressive (type 1) sent twice, scheduled (type 0) once;
    // setpoint Math.round(v * 2) * 50.
    Encoded a0 = encode(*d, "occupied_heating_setpoint", real(21.3f), ctx, 0);
    bytes_are(a0, {0x05, 0x46, 0x12, 0x00, 0x40, 0x01, 0x66, 0x08}, "w6_t6a ally: occupied_heating_setpoint 21.3 → 2150, type 1");
    check(a0.r.frames_after == 1, "w6_t6a ally: occupied_heating_setpoint sends the command a second time");
    bytes_are(encode(*d, "occupied_heating_setpoint", real(21.3f), ctx, 1), {0x05, 0x46, 0x12, 0x00, 0x40, 0x01, 0x66, 0x08},
              "w6_t6a ally: occupied_heating_setpoint second frame");
    Encoded s0 = encode(*d, "occupied_heating_setpoint_scheduled", num(20), ctx, 0);
    bytes_are(s0, {0x05, 0x46, 0x12, 0x00, 0x40, 0x00, 0xD0, 0x07}, "w6_t6a ally: occupied_heating_setpoint_scheduled 20, type 0");
    check(s0.r.frames_after == 0, "w6_t6a ally: scheduled setpoint sent once");
    // trigger_time 'HH:MM' ↔ minutes since midnight, 'undefined' = 65535.
    bytes_are(encode(*d, "trigger_time", str("14:30"), ctx), {0x14, 0x46, 0x12, 0x00, 0x02, 0x11, 0x40, 0x21, 0x66, 0x03},
              "w6_t6a ally: trigger_time 14:30 → 870");
    bytes_are(encode(*d, "trigger_time", str("undefined"), ctx), {0x14, 0x46, 0x12, 0x00, 0x02, 0x11, 0x40, 0x21, 0xFF, 0xFF},
              "w6_t6a ally: trigger_time undefined → 65535");
    check(!encode(*d, "trigger_time", str("abc"), ctx).r.ok, "w6_t6a ally: trigger_time abc refused");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*d, 0x0201, 1, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x11, 0x40, 0x21, 0xFF, 0xFF}, ctx), "trigger_time", "undefined"),
          "w6_t6a ally: trigger_time 65535 → undefined");
    // A uint64 trigger time (wider than the u16 attribute) is printed whole, never read past the text buffer.
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*d, 0x0201, 1, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x11, 0x40, 0x27,
                                              0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F}, ctx),
                "trigger_time", "153722867280912930:07"),
          "w6_t6a ally: trigger_time uint64 max → whole text");
    // schedule_<day>: setWeeklySchedule (day bit, mode 1 heat) / getWeeklyScheduleRsp → text per day.
    bytes_are(encode(*d, "schedule_monday", str("06:00/21 22:00/17.5"), ctx),
              {0x01, 0x00, 0x01, 0x02, 0x02, 0x01, 0x68, 0x01, 0x34, 0x08, 0x28, 0x05, 0xD6, 0x06},
              "w6_t6a ally: schedule_monday setWeeklySchedule");
    check(!encode(*d, "schedule_monday", str("6/21"), ctx).r.ok, "w6_t6a ally: schedule transition 6/21 refused");
    ctx.ep_scratch_used = 0;
    auto sch = dispatch_zcl(*d, 0x0201, 1, {0x19, 0x01, 0x00, 0x02, 0x41, 0x01, 0x68, 0x01, 0x34, 0x08, 0x28, 0x05, 0xD6, 0x06}, ctx);
    check(r_str(sch, "schedule_sunday", "06:00/21 22:00/17.5") && r_str(sch, "schedule_saturday", "06:00/21 22:00/17.5") &&
              !sch.merged.find("schedule_monday"),
          "w6_t6a ally: getWeeklyScheduleRsp sunday + saturday");
    // system_status_code: danfossAllySystemStatusCode bits joined, 'ok' for none.
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*d, 0x0B05, 1, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x00, 0x40, 0x19, 0x09, 0x20}, ctx), "system_status_code",
                "top_pcb_sensor_error,unknown_hw_error,low_battery"),
          "w6_t6a ally: system_status_code bits 0, 3, 13");
    // running_state from danfossHeatRequired; viewing_direction decodes as z2m (raw === true never holds → normal).
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*d, 0x0201, 1, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x31, 0x40, 0x10, 0x01}, ctx), "running_state", "heat"),
          "w6_t6a ally: heat_required 1 → running_state heat");
    ctx.ep_scratch_used = 0;
    const auto vr = dispatch_zcl(*d, 0x0204, 1, {0x1C, 0x46, 0x12, 0x01, 0x0A, 0x00, 0x40, 0x30, 0x01}, ctx);
    const Value* vd = vr.merged.find("viewing_direction");   // vr outlives vd: a pointer into a temporary result dangles
    check(vd && vd->type == ValueType::Bool && !vd->b, "w6_t6a ally: viewing_direction raw 1 → normal (z2m)");
    bytes_are(encode(*d, "thermostat_orientation", yes(), ctx), {0x14, 0x46, 0x12, 0x00, 0x02, 0x14, 0x40, 0x10, 0x01},
              "w6_t6a ally: thermostat_orientation true → vertical");
    // configure: getWeeklySchedule (all days, heat) and the time sync callback.
    bool cmd = false, cb = false;
    for (std::size_t i = 0; i < d->config_steps_count; ++i) {
        const ConfigStep& s = d->config_steps[i];
        // z2m's {disableResponse: true} only skips the await: the frame keeps its default response (fix 1).
        cmd |= s.op == ConfigStepOp::Cmd && s.cluster_id == 0x0201 && s.cmd_id == 0x02 && s.payload_len == 2 &&
               s.payload[0] == 0x7F && s.payload[1] == 0x01 && !(s.flags & ::zhc::kStepFlagDisableDefaultResponse);
        cb |= s.op == ConfigStepOp::Callback;
    }
    check(cmd && cb && d->on_event, "w6_t6a ally: configure getWeeklySchedule + time sync, time sync on announce");
}

// SONOFF TRVZB: fz.thermostat + customSonoffTrvzb (0xFC11) extends, sonoffExtend.weeklySchedule.
void w6_t6a_trvzb() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a_trvzb_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a_trvzb_models.inc"
    };
    check_t5_models(models, "w6_t6a trvzb");
    check_t5_rows(rows, "w6_t6a trvzb");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TRVZB", nullptr);
    if (!is(d, "TRVZB")) { check(false, "w6_t6a trvzb: resolves"); return; }
    for (const char* day : {"weekly_schedule_sunday", "weekly_schedule_saturday"}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6a trvzb: %s exposed (text, state + set)", day);
        const Expose* e = find_expose(*d, day);
        check(e && e->type == ExposeType::String && e->access == Access::StateSet, what);
    }
    // setWeeklySchedule: transitions sorted, day bit, mode heat; first transition must be 00:00, ≤ 6, 4..35 in .5.
    bytes_are(encode(*d, "weekly_schedule_monday", str("10:00/25 00:00/20.5"), ctx),
              {0x01, 0x00, 0x01, 0x02, 0x02, 0x01, 0x00, 0x00, 0x02, 0x08, 0x58, 0x02, 0xC4, 0x09},
              "w6_t6a trvzb: weekly_schedule_monday sorted transitions");
    check(!encode(*d, "weekly_schedule_monday", str("04:00/20 10:00/25"), ctx).r.ok, "w6_t6a trvzb: first transition not 00:00 refused");
    check(!encode(*d, "weekly_schedule_monday", str("00:00/20.3"), ctx).r.ok, "w6_t6a trvzb: 20.3 refused (.5 steps)");
    check(!encode(*d, "weekly_schedule_monday", str("00:00/36"), ctx).r.ok, "w6_t6a trvzb: 36 refused (4..35)");
    // getWeeklyScheduleRsp → the first day of the bitmap, transitions sorted.
    ctx.ep_scratch_used = 0;
    auto r = dispatch_zcl(*d, 0x0201, 1, {0x19, 0x01, 0x00, 0x02, 0x41, 0x01, 0x58, 0x02, 0xC4, 0x09, 0x00, 0x00, 0x02, 0x08}, ctx);
    check(r_str(r, "weekly_schedule_sunday", "00:00/20.5 10:00/25") && !r.merged.find("weekly_schedule_saturday"),
          "w6_t6a trvzb: getWeeklyScheduleRsp sunday (first day) sorted");
    // temperatureSensorSelect 3 (sensor back) → remote_temperature; temporaryModeTemp 0 not published.
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*d, 0xFC11, 1, report(0x600E, 0x20, {0x03}), ctx), "temperature_sensor_select", "remote_temperature"),
          "w6_t6a trvzb: temperature_sensor_select 3 → remote_temperature");
    ctx.ep_scratch_used = 0;
    check(!dispatch_zcl(*d, 0xFC11, 1, report(0x6016, 0x29, {0x00, 0x00}), ctx).merged.find("timer_mode_target_temp"),
          "w6_t6a trvzb: timer_mode_target_temp raw 0 not published");
    // the genTime read is answered by the definition (m.customTimeResponse 1970_UTC).
    check(answers_read(*d, 0x000A), "w6_t6a trvzb: answers genTime reads itself");
}

// Bosch BTH-RA / BTH-RM / BTH-RM230Z: m.thermostat + boschThermostatExtend (code 0x1209).
bool bosch_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = std::strcmp(key, "valve_adapt_status") == 0 ? "ready_to_calibrate"
                  : std::strcmp(key, "system_mode") == 0 ? "off" : nullptr;
    if (!v) return false;
    std::snprintf(out, cap, "%s", v);
    return true;
}
void w6_t6a_bosch() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a_bosch_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a_bosch_models.inc"
    };
    check_t5_models(models, "w6_t6a bosch");
    check_t5_rows(rows, "w6_t6a bosch");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* ra = resolve("RBSH-TRV0-ZB-EU", nullptr);
    const PreparedDefinition* rm230 = named("BTH-RM230Z");
    if (!is(ra, "BTH-RA") || !rm230) { check(false, "w6_t6a bosch: resolve"); return; }
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*ra, 0x0201, 1, {0x1C, 0x09, 0x12, 0x01, 0x0A, 0x00, 0x50, 0x18, 0x05}, ctx), "error_state", "E01 - E03"),
          "w6_t6a bosch: errorState 5 → E01 - E03");
    // errorState is BITMAP8 (z2m's cluster): a frame carrying a wider type is read as its 8 bits, never past the text.
    const char* kAll8 = "E01 - E02 - E03 - E04 - E05 - E06 - E07 - E08";
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*ra, 0x0201, 1, {0x1C, 0x09, 0x12, 0x01, 0x0A, 0x00, 0x50, 0x1B, 0xFF, 0xFF, 0xFF, 0xFF}, ctx),
                "error_state", kAll8), "w6_t6a bosch: errorState bitmap32 0xFFFFFFFF → 8 bits");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*ra, 0x0201, 1, {0x1C, 0x09, 0x12, 0x01, 0x0A, 0x00, 0x50, 0x2B, 0xFF, 0xFF, 0xFF, 0xFF}, ctx),
                "error_state", kAll8), "w6_t6a bosch: errorState int32 -1 → 8 bits");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*ra, 0x0201, 1, {0x1C, 0x09, 0x12, 0x01, 0x0A, 0x00, 0x50, 0x27,
                                               0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, ctx),
                "error_state", kAll8), "w6_t6a bosch: errorState uint64 all ones → 8 bits");
    // display_brightness: m.numeric scale 0.1 is Math.round (z2m: 45 → 5, 54 → 5, 55 → 6, 56 → 6, 95 → 10).
    for (const auto& b : {std::pair<int, int>{45, 5}, {54, 5}, {55, 6}, {56, 6}, {95, 10}}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6a fix1 bosch: display_brightness %d → %d", b.first, b.second);
        bytes_are(encode(*ra, "display_brightness", num(static_cast<std::uint64_t>(b.first)), ctx),
                  {0x14, 0x09, 0x12, 0x00, 0x02, 0x3B, 0x40, 0x30, static_cast<std::uint8_t>(b.second)}, what);
    }
    ctx.ep_scratch_used = 0;
    check(!dispatch_zcl(*ra, 0x0201, 1, {0x18, 0x01, 0x0A, 0x07, 0x40, 0x30, 0x01}, ctx).merged.find("operating_mode"),
          "w6_t6a bosch: operatingMode without the Bosch code → not decoded");
    ctx.ep_scratch_used = 0;
    const auto led_res = dispatch_zcl(*rm230, 0x0201, 1, {0x1C, 0x09, 0x12, 0x01, 0x0A, 0x23, 0x40, 0x30, 0x07}, ctx);   // kept alive: led points into it
    const Value* led = led_res.merged.find("humidity_alarm_led");
    check(led && led->type == ValueType::Bool && led->b, "w6_t6a bosch: humidityAlarmLed 7 → ON");
    // valve_adapt_process: calibrateValve only while the kept status allows it; boost ON refused unless system_mode heat.
    check(!encode(*ra, "valve_adapt_process", str("adapt"), ctx).r.ok, "w6_t6a bosch: valve_adapt_process refused without status");
    check(encode(*ra, "boost_heating", str("ON"), ctx).r.ok, "w6_t6a bosch: boost ON with no kept system_mode");
    auto* saved = ctx.state_text;
    ctx.state_text = bosch_kept;
    bytes_are(encode(*ra, "valve_adapt_process", str("adapt"), ctx), {0x05, 0x09, 0x12, 0x00, 0x41},
              "w6_t6a bosch: valve_adapt_process → calibrateValve when ready_to_calibrate");
    check(!encode(*ra, "boost_heating", str("ON"), ctx).r.ok, "w6_t6a bosch: boost ON refused while system_mode off");
    check(encode(*ra, "boost_heating", str("OFF"), ctx).r.ok, "w6_t6a bosch: boost OFF always allowed");
    ctx.state_text = saved;
    check(encode(*rm230, "state", str("ON"), ctx).r.ok, "w6_t6a bosch: BTH-RM230Z relay state writable");
}

// Eurotronic SPZB0001 / COZB0001 / CoZB_dha: z2m's local_temperature_calibration (tz.thermostat_local_temperature_
// calibration, int8 0.1 °C) and fz.thermostat's system_mode word.
// Fix 1: the writes z2m sends (rows from z2m v26.139.0 through the w6t6arev checker, herdsman frames): system_mode /
// child_lock / mirror_display through hostFlags 0x4008 UINT24 (code 0x1037) with the other two bits from the kept
// state, current_heating_setpoint to 0x4003 (code 0x1037) and occupied_heating_setpoint to 0x0012, both half-degree.
struct EurRow { const char* key; const char* s; float f; const char* mirror; const char* lock; const char* mode;
                std::vector<std::uint8_t> bytes; };
const EurRow* g_eur_row = nullptr;
bool eur_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = !g_eur_row ? nullptr
                  : std::strcmp(key, "mirror_display") == 0 ? g_eur_row->mirror
                  : std::strcmp(key, "child_lock") == 0 ? g_eur_row->lock
                  : std::strcmp(key, "system_mode") == 0 ? g_eur_row->mode : nullptr;
    if (!v) return false;
    std::snprintf(out, cap, "%s", v);
    return true;
}
void w6_t6a_eurotronic() {
    RuntimeContext& ctx = test_ctx();
    static const EurRow kRows[] = {
        {"system_mode", "off", 0, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x21, 0x00, 0x00}},
        {"system_mode", "auto", 0, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x11, 0x00, 0x00}},
        {"system_mode", "heat", 0, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x05, 0x00, 0x00}},
        {"system_mode", "off", 0, "ON", "LOCK", nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0xA3, 0x00, 0x00}},
        {"system_mode", "heat", 0, "ON", nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x07, 0x00, 0x00}},
        {"child_lock", "LOCK", 0, "ON", nullptr, "heat", {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x87, 0x00, 0x00}},
        {"child_lock", "UNLOCK", 0, nullptr, nullptr, "off", {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x21, 0x00, 0x00}},
        {"mirror_display", "ON", 0, nullptr, "LOCK", "off", {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0xA3, 0x00, 0x00}},
        {"mirror_display", "OFF", 0, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x11, 0x00, 0x00}},
        {"current_heating_setpoint", nullptr, 21.3f, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x03, 0x40, 0x29, 0x66, 0x08}},
        {"current_heating_setpoint", nullptr, 21.26f, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x03, 0x40, 0x29, 0x66, 0x08}},
        {"current_heating_setpoint", nullptr, 5.0f, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x03, 0x40, 0x29, 0xF4, 0x01}},
        {"current_heating_setpoint", nullptr, 21.249f, nullptr, nullptr, nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x03, 0x40, 0x29, 0x66, 0x08}},
        {"occupied_heating_setpoint", nullptr, 21.3f, nullptr, nullptr, nullptr, {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x66, 0x08}},
        {"occupied_heating_setpoint", nullptr, 21.26f, nullptr, nullptr, nullptr, {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x66, 0x08}},
        {"occupied_heating_setpoint", nullptr, 21.75f, nullptr, nullptr, nullptr, {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x98, 0x08}},
    };
    for (const char* m : {"SPZB0001", "COZB0001", "CoZB_dha"}) {
        const PreparedDefinition* d = named(m);
        char what[160];
        std::snprintf(what, sizeof what, "w6_t6a eurotronic: %s registered", m);
        if (!d) { check(false, what); continue; }
        auto* saved = ctx.state_text;
        ctx.state_text = eur_kept;
        for (const EurRow& r : kRows) {
            g_eur_row = &r;
            std::snprintf(what, sizeof what, "w6_t6a eurotronic fix1: %s %s %s%g (kept %s/%s/%s)", m, r.key, r.s ? r.s : "",
                          r.s ? 0.0 : double(r.f), r.mirror ? r.mirror : "-", r.lock ? r.lock : "-", r.mode ? r.mode : "-");
            bytes_are(encode(*d, r.key, r.s ? str(r.s) : real(r.f), ctx), r.bytes, what);
        }
        g_eur_row = nullptr;
        ctx.state_text = saved;
        std::snprintf(what, sizeof what, "w6_t6a eurotronic fix1: %s child_lock 1 (rule =1) → LOCK bit", m);
        bytes_are(encode(*d, "child_lock", num(1), ctx), {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x91, 0x00, 0x00}, what);
        // Fix 2 (E-1): after the hub's own toggle (SPA Bool, rule =1) the shadow keeps "1" / "true", not "LOCK" / "ON";
        // the next hostFlags write must keep those bits (z2m keeps its own "LOCK" / "ON" in meta.state).
        static const EurRow kHubRows[] = {
            {"system_mode", "heat", 0, "1", "1", nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x87, 0x00, 0x00}},
            {"system_mode", "off", 0, "true", "true", nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0xA3, 0x00, 0x00}},
            {"system_mode", "auto", 0, "0", "false", nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x11, 0x00, 0x00}},
            {"system_mode", "heat", 0, "OFF", "UNLOCK", nullptr, {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x05, 0x00, 0x00}},
            {"mirror_display", "ON", 0, nullptr, "1", "heat", {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x87, 0x00, 0x00}},
            {"child_lock", "UNLOCK", 0, "true", nullptr, "off", {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x23, 0x00, 0x00}},
        };
        ctx.state_text = eur_kept;
        for (const EurRow& r : kHubRows) {
            g_eur_row = &r;
            std::snprintf(what, sizeof what, "w6_t6a eurotronic fix2: %s %s %s with kept mirror %s / lock %s", m, r.key, r.s,
                          r.mirror ? r.mirror : "-", r.lock ? r.lock : "-");
            bytes_are(encode(*d, r.key, str(r.s), ctx), r.bytes, what);
        }
        // Lock with a Bool (SPA toggle), the shadow then holds "1": a system_mode write keeps the lock bit.
        static const EurRow kLocked{"child_lock", nullptr, 0, nullptr, "1", nullptr, {}};
        g_eur_row = nullptr;
        std::snprintf(what, sizeof what, "w6_t6a eurotronic fix2: %s child_lock Bool true → LOCK bit", m);
        bytes_are(encode(*d, "child_lock", yes(), ctx), {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x91, 0x00, 0x00}, what);
        g_eur_row = &kLocked;
        std::snprintf(what, sizeof what, "w6_t6a eurotronic fix2: %s locked by Bool, then system_mode heat keeps the bit", m);
        bytes_are(encode(*d, "system_mode", str("heat"), ctx), {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x85, 0x00, 0x00}, what);
        static const EurRow kMirrored{"mirror_display", nullptr, 0, "1", nullptr, nullptr, {}};
        g_eur_row = &kMirrored;
        std::snprintf(what, sizeof what, "w6_t6a eurotronic fix2: %s mirrored by Bool, then system_mode off keeps the bit", m);
        bytes_are(encode(*d, "system_mode", str("off"), ctx), {0x14, 0x37, 0x10, 0x00, 0x02, 0x08, 0x40, 0x22, 0x23, 0x00, 0x00}, what);
        g_eur_row = nullptr;
        ctx.state_text = saved;
        // Fix 2: z2m's configure reporting (eurotronic.ts), hostFlags with code 0x1037 so a change on the valve
        // corrects the kept bits.
        {
            struct { std::uint16_t c, a; std::uint8_t t; std::uint16_t mn, mx; std::uint32_t ch; std::uint16_t mfr; } kWant[] = {
                {0x0201, 0x0000, 0x29, 0, 3600, 10, 0}, {0x0201, 0x0008, 0x20, 0, 3600, 10, 0},
                {0x0201, 0x0012, 0x29, 0, 3600, 10, 0}, {0x0201, 0x0014, 0x29, 0, 3600, 10, 0},
                {0x0201, 0x4003, 0x29, 0, 3600, 25, 0x1037}, {0x0201, 0x4008, 0x22, 0, 3600, 1, 0x1037},
                {0x0001, 0x0021, 0x20, 3600, 65000, 1, 0}};
            bool all = d->reports_count == sizeof(kWant) / sizeof(kWant[0]);
            for (const auto& w : kWant) {
                bool hit = false;
                for (std::size_t i = 0; i < d->reports_count; ++i) {
                    const ReportingSpec& r = d->reports[i];
                    hit |= r.endpoint == 1 && r.cluster_id == w.c && r.attr_id == w.a && r.attr_type == w.t &&
                           r.min_interval == w.mn && r.max_interval == w.mx && r.reportable_change == w.ch &&
                           r.manufacturer_code == w.mfr;
                }
                all &= hit;
            }
            bool read = false;
            for (std::size_t i = 0; i < d->config_steps_count; ++i) {
                const ConfigStep& s = d->config_steps[i];
                read |= s.op == ConfigStepOp::Read && s.cluster_id == 0x0001 && s.payload_len == 2 && s.payload[0] == 0x21 &&
                        s.payload[1] == 0x00;
            }
            std::snprintf(what, sizeof what, "w6_t6a eurotronic fix2: %s reporting + battery read = z2m's configure", m);
            check(all && read, what);
        }
        const Expose* e = find_expose(*d, "local_temperature_calibration");
        std::snprintf(what, sizeof what, "w6_t6a eurotronic: %s local_temperature_calibration exposed (n, 3)", m);
        check(e && e->type == ExposeType::Numeric && e->access == Access::StateSet, what);
        std::snprintf(what, sizeof what, "w6_t6a eurotronic: %s calibration -2.5 → int8 -25", m);
        bytes_are(encode(*d, "local_temperature_calibration", real(-2.5f), ctx), {0x10, 0x00, 0x02, 0x10, 0x00, 0x28, 0xE7}, what);
        ctx.ep_scratch_used = 0;
        auto r = dispatch_zcl(*d, 0x0201, 1, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x28, 0xF4, 0x1C, 0x00, 0x30, 0x04}, ctx);
        std::snprintf(what, sizeof what, "w6_t6a eurotronic: %s decodes calibration -1.2 and system_mode heat", m);
        check(r_float(r, "local_temperature_calibration", -1.2) && r_str(r, "system_mode", "heat"), what);
    }
}

// W6-T6a2 Sinope thermostats: fzLocal.thermostat / fzLocal.sinope / tzLocal (manuSpecificSinope 0xFF01, code 0x119C).
void w6_t6a2_sinope() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a2_sinope_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a2_sinope_models.inc"
    };
    check_t5_models(models, "w6_t6a2 sinope");
    check_t5_rows(rows, "w6_t6a2 sinope");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* th = resolve("TH1123ZB", nullptr);
    const PreparedDefinition* g2 = resolve("TH1123ZB-G2", nullptr);
    const PreparedDefinition* fl = resolve("TH1400ZB", nullptr);
    const PreparedDefinition* hp = resolve("HP6000ZB-HS", nullptr);
    const PreparedDefinition* rm = resolve("RM3500ZB", nullptr);
    // Fix 1 (M-2): sinope.ts types auxConnectedLoad UINT16 with max 0xff — z2m refuses above 255, so the hub does too.
    if (fl) {
        bytes_are(encode(*fl, "aux_connected_load", num(255), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x18, 0x01, 0x21, 0xFF, 0x00},
                  "w6_t6a2 fix1 sinope: TH1400ZB aux_connected_load 255 sent");
        check(!encode(*fl, "aux_connected_load", num(256), ctx).r.ok && !encode(*fl, "aux_connected_load", num(10000), ctx).r.ok &&
                  !encode(*fl, "aux_connected_load", num(20000), ctx).r.ok,
              "w6_t6a2 fix1 sinope: TH1400ZB aux_connected_load 256 / 10000 / 20000 refused (herdsman max 0xff)");
    }
    if (!is(th, "TH1123ZB") || !is(g2, "TH1123ZB-G2") || !is(fl, "TH1400ZB") || !is(hp, "HP6000ZB") || !is(rm, "RM3500ZB")) {
        check(false, "w6_t6a2 sinope: resolve");
        return;
    }
    // Frames without the Sinope code decode by id (herdsman names the custom cluster's attributes either way).
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*th, 0xFF01, 1, report(0x0114, 0x30, {0x01}), ctx), "time_format", "12h"),
          "w6_t6a2 sinope: timeFormatToDisplay 0x0114 without the code → 12h");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*th, 0x0201, 1, report(0x0401, 0x21, {0x0F, 0x00}), ctx), "main_cycle_output", "15_sec"),
          "w6_t6a2 sinope: main_cycle_output 15 → 15_sec");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*fl, 0x0201, 1, report(0x0404, 0x21, {0xFF, 0xFF}), ctx), "aux_cycle_output", "off"),
          "w6_t6a2 sinope: aux_cycle_output 65535 → off");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*th, 0x0201, 1, report(0x0402, 0x30, {0x01}), ctx), "backlight_auto_dim", "sensing"),
          "w6_t6a2 sinope: backlight 1 → sensing");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*g2, 0x0201, 1, report(0x0402, 0x30, {0x01}), ctx), "backlight_auto_dim", "off"),
          "w6_t6a2 sinope: G2 backlight 1 → off (sinopeAlternateBacklightAutoDim)");
    bytes_are(encode(*g2, "backlight_auto_dim", str("sensing"), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x02, 0x04, 0x30, 0x02},
              "w6_t6a2 sinope: G2 backlight sensing → 2");
    // G2: m.electricityMeter({energy: {divisor: 1000}}) — the forced pair, not the device's (the run's mock answers 1).
    ctx.ep_scratch_used = 0;
    check(t5_num(dispatch_zcl(*g2, 0x0702, 1, report(0x0000, 0x25, {0x87, 0xD6, 0x12, 0x00, 0x00, 0x00}), ctx), "energy", 1234.57),
          "w6_t6a2 sinope: G2 energy 1234567 / 1000 → 1234.57");
    // pi_heating_demand as sent, running_state heat from 10.
    ctx.ep_scratch_used = 0;
    auto pi = dispatch_zcl(*th, 0x0201, 1, report(0x0008, 0x20, {0x09}), ctx);
    check(t5_num(pi, "pi_heating_demand", 9) && r_str(pi, "running_state", "idle"), "w6_t6a2 sinope: demand 9 → idle");
    // fz.ignore_temperature_report: msTemperatureMeasurement taken, nothing published.
    ctx.ep_scratch_used = 0;
    auto tm = dispatch_zcl(*th, 0x0402, 1, report(0x0000, 0x29, {0x34, 0x08}), ctx);
    check(tm.any_matched && !tm.merged.find("temperature"), "w6_t6a2 sinope: temperature report ignored");
    // Floor limits: "off" = -32768 both ways; outside z2m's range nothing is sent.
    bytes_are(encode(*fl, "floor_max_heat_setpoint", str("off"), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x0A, 0x01, 0x29, 0x00, 0x80},
              "w6_t6a2 sinope: floor_max_heat_setpoint off → -32768");
    check(!encode(*fl, "floor_max_heat_setpoint", num(37), ctx).r.ok, "w6_t6a2 sinope: floor_max_heat_setpoint 37 refused");
    check(!encode(*fl, "floor_min_heat_setpoint", real(34.5f), ctx).r.ok, "w6_t6a2 sinope: floor_min_heat_setpoint 34.5 refused");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*fl, 0xFF01, 1, report(0x0108, 0x29, {0x00, 0x80}), ctx), "ambiant_max_heat_setpoint", "off"),
          "w6_t6a2 sinope: ambiant_max_heat_setpoint -32768 → off");
    // herdsman cuts value * 100 toward zero (node: 33.3 * 100 = 3329.9999999999995 → 3329).
    bytes_are(encode(*fl, "ambiant_max_heat_setpoint", real(33.3f), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x08, 0x01, 0x29, 0x01, 0x0D},
              "w6_t6a2 sinope: ambiant_max_heat_setpoint 33.3 → 3329 (z2m value * 100)");
    check(!encode(*th, "thermostat_outdoor_temperature", num(100), ctx).r.ok, "w6_t6a2 sinope: outdoor temperature 100 refused");
    check(!encode(*th, "outdoor_temperature_timeout", num(20), ctx).r.ok, "w6_t6a2 sinope: outdoor timeout 20 refused");
    bytes_are(encode(*th, "enable_outdoor_temperature", str("on"), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x11, 0x00, 0x21, 0x30, 0x2A},
              "w6_t6a2 sinope: enable_outdoor_temperature on → timeout 10800");
    bytes_are(encode(*th, "eco_mode", real(-12.8f), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x71, 0x00, 0x28, 0x80},
              "w6_t6a2 sinope: eco_mode disabled preset -12.8 → -128");
    bytes_are(encode(*fl, "pump_protection", str("OFF"), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x28, 0x01, 0x20, 0xFF},
              "w6_t6a2 sinope: pump_protection OFF → 255");
    // G2 configure: currentTimeToDisplay (hub clock) + secondScreenBehavior 0.
    bool cb = false, wr = false;
    for (std::size_t i = 0; i < g2->config_steps_count; ++i) {
        const ConfigStep& s = g2->config_steps[i];
        cb |= s.op == ConfigStepOp::Callback;
        wr |= s.op == ConfigStepOp::Write && s.cluster_id == 0xFF01 && s.attr_id == 0x0012 && s.manu_code == 0x119C;
    }
    check(cb && wr && g2->config_callbacks_count == 1, "w6_t6a2 sinope: G2 configure writes time + second screen auto");
    // HP6000ZB: its own converters (z2m sinope.ts #HP6000ZB).
    ctx.ep_scratch_used = 0;
    const auto sw_res = dispatch_zcl(*hp, 0xFF01, 1, report(0x0262, 0x30, {0x02}), ctx);   // kept alive: sw points into it
    const Value* sw = sw_res.merged.find("swing_mode");
    check(sw && sw->type == ValueType::Bool && !sw->b, "w6_t6a2 sinope: HP6000ZB swing_mode 2 → OFF (=== 1)");
    ctx.ep_scratch_used = 0;
    const auto led_res = dispatch_zcl(*hp, 0xFF01, 1, report(0x0265, 0x30, {0x01}), ctx);   // kept alive: led points into it
    const Value* led = led_res.merged.find("display_led");
    check(led && led->type == ValueType::Bool && led->b, "w6_t6a2 sinope: HP6000ZB display_led 1 → ON");
    ctx.ep_scratch_used = 0;
    check(r_str(dispatch_zcl(*hp, 0x0201, 1, report(0x001C, 0x30, {0x06}), ctx), "system_mode", "fan_only"),
          "w6_t6a2 sinope: HP6000ZB systemMode 6 → fan_only (its own lookup)");
    ctx.ep_scratch_used = 0;
    check(!dispatch_zcl(*hp, 0x0201, 1, report(0x001C, 0x30, {0x07}), ctx).merged.find("system_mode"),
          "w6_t6a2 sinope: HP6000ZB systemMode 7 → nothing");
    ctx.ep_scratch_used = 0;
    check(t5_num(dispatch_zcl(*hp, 0x0201, 1, report(0x0011, 0x29, {0x6A, 0x09}), ctx), "occupied_heating_setpoint", 24.1),
          "w6_t6a2 sinope: HP6000ZB cooling setpoint 2410 → occupied_heating_setpoint 24.1");
    ctx.ep_scratch_used = 0;
    auto fan = dispatch_zcl(*hp, 0x0202, 1, report(0x0000, 0x30, {0x05}), ctx);
    check(r_str(fan, "fan_mode", "auto") && r_str(fan, "fan_state", "ON"), "w6_t6a2 sinope: HP6000ZB fan 5 → auto / ON");
    bytes_are(encode(*hp, "occupied_heating_setpoint", real(21.5f), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x2B, 0x01, 0x29, 0x66, 0x08},
              "w6_t6a2 sinope: HP6000ZB setpoint 21.5 → currentSetpoint 2150");
    // Fix 1 (M-10): RM3500ZB reports as z2m's configure — temperature 60/60/0, zoneStatus 1/3600/1, onOff 0/65000/1.
    {
        bool t = false, z = false, o = false;
        for (std::size_t i = 0; i < rm->reports_count; ++i) {
            const ReportingSpec& r = rm->reports[i];
            t |= r.cluster_id == 0x0402 && r.attr_id == 0x0000 && r.attr_type == 0x29 && r.min_interval == 60 &&
                 r.max_interval == 60 && r.reportable_change == 0;
            z |= r.cluster_id == 0x0500 && r.attr_id == 0x0002 && r.attr_type == 0x19 && r.min_interval == 1 &&
                 r.max_interval == 3600 && r.reportable_change == 1;
            o |= r.cluster_id == 0x0006 && r.attr_id == 0x0000 && r.attr_type == 0x10 && r.min_interval == 0 &&
                 r.max_interval == 65000 && r.reportable_change == 1;
        }
        check(t && z && o, "w6_t6a2 fix1 sinope: RM3500ZB reports temperature / zoneStatus / onOff as z2m");
    }
    // RM3500ZB low_water_temp_protection (tzLocal / fzLocal.sinope drConfigWaterTempMin).
    const Expose* lw = find_expose(*rm, "low_water_temp_protection");
    check(lw && lw->type == ExposeType::Numeric && lw->access == Access::StateSet, "w6_t6a2 sinope: RM3500ZB low_water_temp_protection");
    bytes_are(encode(*rm, "low_water_temp_protection", num(45), ctx), {0x14, 0x9C, 0x11, 0x00, 0x02, 0x76, 0x00, 0x20, 0x2D},
              "w6_t6a2 sinope: RM3500ZB low_water_temp_protection 45");
    ctx.ep_scratch_used = 0;
    check(t5_num(dispatch_zcl(*rm, 0xFF01, 1, report(0x0076, 0x20, {0x2D}), ctx), "low_water_temp_protection", 45),
          "w6_t6a2 sinope: RM3500ZB drConfigWaterTempMin 45 decodes");
}

// W6-T6a2 Moes BHT-002 `program` / ZHT-002 `programming_mode` (z2m composites as JSON text) and the 12-bit calibration.
constexpr const char* kBhtProgram =
    "{\"weekdays_p1_hour\":6,\"weekdays_p1_minute\":0,\"weekdays_p1_temperature\":20,\"weekdays_p2_hour\":7,\"weekdays_p2_minute\":5,\"weekdays_p2_temperature\":20.5,\"weekdays_p3_hour\":8,\"weekdays_p3_minute\":10,\"weekdays_p3_temperature\":21,\"weekdays_p4_hour\":9,\"weekdays_p4_minute\":15,\"weekdays_p4_temperature\":21.5,\"saturday_p1_hour\":10,\"saturday_p1_minute\":20,\"saturday_p1_temperature\":22,\"saturday_p2_hour\":11,\"saturday_p2_minute\":25,\"saturday_p2_temperature\":22.5,\"saturday_p3_hour\":12,\"saturday_p3_minute\":30,\"saturday_p3_temperature\":23,\"saturday_p4_hour\":13,\"saturday_p4_minute\":35,\"saturday_p4_temperature\":23.5,\"sunday_p1_hour\":14,\"sunday_p1_minute\":40,\"sunday_p1_temperature\":24,\"sunday_p2_hour\":15,\"sunday_p2_minute\":45,\"sunday_p2_temperature\":24.5,\"sunday_p3_hour\":16,\"sunday_p3_minute\":50,\"sunday_p3_temperature\":25,\"sunday_p4_hour\":17,\"sunday_p4_minute\":55,\"sunday_p4_temperature\":25.5}";
bool moes_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = std::strcmp(key, "program") == 0 ? kBhtProgram
                  : std::strcmp(key, "programming_mode") == 0
                        ? "{\"type\":\"Buffer\",\"data\":[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47]}"
                        : nullptr;
    if (!v || std::strlen(v) + 1 > cap) return false;
    std::snprintf(out, cap, "%s", v);
    return true;
}
DispatchResult tuya_dp(const PreparedDefinition& d, std::uint8_t dp, std::uint8_t type, std::vector<std::uint8_t> data,
                       RuntimeContext* c = nullptr) {
    const TuyaDpRecord rec{dp, type, std::span<const std::uint8_t>(data.data(), data.size())};
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    static std::uint8_t tsn = 0;
    msg.transaction_sequence = ++tsn;   // a fresh TSN per frame: z2m drops a repeated one (W6-H2)
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), d, raw, c ? *c : test_ctx());
}
void w6_t6a2_moes() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* bht = resolve("TS0601", "_TZE200_aoclfnxz");
    const PreparedDefinition* zht = resolve("TS0601", "_TZE204_xalsoe3m");
    if (!is(bht, "BHT-002") || !is(zht, "ZHT-002")) { check(false, "w6_t6a2 moes: resolve"); return; }
    const Expose* pe = find_expose(*bht, "program");
    check(pe && pe->type == ExposeType::String && pe->access == Access::StateSet, "w6_t6a2 moes: BHT-002 program (composite, JSON text)");
    const Expose* ze = find_expose(*zht, "programming_mode");
    check(ze && ze->type == ExposeType::String && ze->access == Access::StateSet, "w6_t6a2 moes: ZHT-002 programming_mode");
    // legacy.fz.moes_thermostat DP101 → program {weekdays_p1_hour, …, temperature = byte / 2}.
    std::vector<std::uint8_t> sched = {0x06, 0x00, 0x28, 0x07, 0x05, 0x29, 0x08, 0x0A, 0x2A, 0x09, 0x0F, 0x2B, 0x0A, 0x14, 0x2C, 0x0B, 0x19, 0x2D,
                                       0x0C, 0x1E, 0x2E, 0x0D, 0x23, 0x2F, 0x0E, 0x28, 0x30, 0x0F, 0x2D, 0x31, 0x10, 0x32, 0x32, 0x11, 0x37, 0x33};
    const std::string want = std::string(1, '\x1D') + kBhtProgram;
    check(r_str(tuya_dp(*bht, 101, 0x00, sched), "program", want.c_str()), "w6_t6a2 moes: BHT-002 DP101 → program object");
    // moes_thermostat_program_schedule: merged into the kept program (z2m refuses without one), 36 bytes raw DP101.
    check(!encode(*bht, "program", str("{\"weekdays_p1_hour\":7}"), ctx).r.ok, "w6_t6a2 moes: BHT-002 program refused without a kept program");
    auto* saved = ctx.state_text;
    ctx.state_text = moes_kept;
    bytes_are(encode(*bht, "program", str("{\"weekdays_p1_hour\":7,\"sunday_p4_temperature\":22.5,\"saturday_p2_minute\":59.7}"), ctx),
              {0x01, 0x00, 0x00, 0x00, 0x01, 0x65, 0x00, 0x00, 0x24,
               0x07, 0x00, 0x28, 0x07, 0x05, 0x29, 0x08, 0x0A, 0x2A, 0x09, 0x0F, 0x2B, 0x0A, 0x14, 0x2C, 0x0B, 0x3B, 0x2D,
               0x0C, 0x1E, 0x2E, 0x0D, 0x23, 0x2F, 0x0E, 0x28, 0x30, 0x0F, 0x2D, 0x31, 0x10, 0x32, 0x32, 0x11, 0x37, 0x2D},
              "w6_t6a2 moes: BHT-002 program merge → DP101 (floor hours / minutes, round(t * 2))");
    // ZHT-002 programming_mode (zht002ProgrammingModeConverter): merged into the kept value, 48 bytes, missing = 0.
    std::vector<std::uint8_t> zf = {0x01, 0x00, 0x00, 0x00, 0x01, 0x44, 0x00, 0x00, 0x30, 0x07};
    for (int i = 1; i < 48; ++i) zf.push_back(static_cast<std::uint8_t>(i));
    Encoded zk = encode(*zht, "programming_mode", str("{\"0\":7}"), ctx);
    check(zk.r.ok && zk.bytes == zf, "w6_t6a2 moes: ZHT-002 {0: 7} merged into the kept buffer (node: [7,1,2,…,47])");
    ctx.state_text = saved;
    std::vector<std::uint8_t> z0(48, 0);
    z0[0] = 6; z0[1] = 30; z0[3] = 21;
    std::vector<std::uint8_t> zw = {0x01, 0x00, 0x00, 0x00, 0x01, 0x44, 0x00, 0x00, 0x30};
    zw.insert(zw.end(), z0.begin(), z0.end());
    Encoded ze0 = encode(*zht, "programming_mode", str("{\"0\":6,\"1\":30,\"3\":21}"), ctx);
    check(ze0.r.ok && ze0.bytes == zw, "w6_t6a2 moes: ZHT-002 programming_mode without a kept value (node: [6,30,0,21,0…])");
    check(r_str(tuya_dp(*zht, 68, 0x00, {6, 0, 0, 40, 8, 30, 0, 42}), "programming_mode",
                "\x1D{\"type\":\"Buffer\",\"data\":[6,0,0,40,8,30,0,42]}"),
          "w6_t6a2 moes: ZHT-002 DP68 → the Buffer as z2m publishes it");
    // localTemperatureCalibration: -3 ↔ 4093 (node: DP19 [0,0,15,253]).
    bytes_are(encode(*zht, "local_temperature_calibration", real(-3.0f), ctx),
              {0x01, 0x00, 0x00, 0x00, 0x01, 0x13, 0x02, 0x00, 0x04, 0x00, 0x00, 0x0F, 0xFD}, "w6_t6a2 moes: ZHT-002 calibration -3 → 4093");
    check(t5_num(tuya_dp(*zht, 19, 0x02, {0x00, 0x00, 0x0F, 0xFD}), "local_temperature_calibration", -3),
          "w6_t6a2 moes: ZHT-002 calibration 4093 → -3");
}

// W6-T6a2 Lidl 368308_2010: legacy zs_thermostat (frames from z2m's own convertSet / convert, node).
bool lidl_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = std::strcmp(key, "tuesday_temp_1") == 0 ? "19" : std::strcmp(key, "tuesday_hour_1") == 0 ? "07"
                  : std::strcmp(key, "tuesday_minute_1") == 0 ? "15" : std::strcmp(key, "away_preset_month") == 0 ? "5"
                  : std::strcmp(key, "away_preset_day") == 0 ? "31" : std::strcmp(key, "current_heating_setpoint") == 0 ? "20.5"
                  : nullptr;
    if (!v) return false;
    std::snprintf(out, cap, "%s", v);
    return true;
}
std::vector<std::uint8_t> tuya_frame(std::initializer_list<std::uint8_t> dps) {
    std::vector<std::uint8_t> f = {0x01, 0x00, 0x00, 0x00, 0x01};
    f.insert(f.end(), dps.begin(), dps.end());
    return f;
}
void w6_t6a2_lidl() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_chyvmhay");
    const PreparedDefinition* d2 = resolve("TS0601", "_TZE200_uiyqstza");
    if (!is(d, "368308_2010") || !is(d2, "368308_2010")) { check(false, "w6_t6a2 lidl: both fingerprints resolve to 368308_2010"); return; }
    check(d->exposes_count == 219, "w6_t6a2 lidl: 219 exposes (oracle)");
    for (const char* k : {"monday", "sunday", "away_setting"}) {
        const Expose* e = find_expose(*d, k);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6a2 lidl: %s composite (object, set)", k);
        check(e && e->type == ExposeType::String && e->access == Access::StateSet, what);
    }
    const Expose* h = find_expose(*d, "friday_hour_8");
    check(h && h->type == ExposeType::Enum && h->access == Access::StateSet && h->enum_count == 25, "w6_t6a2 lidl: friday_hour_8 enum 00..24");
    bytes_are(encode(*d, "child_lock", str("LOCK"), ctx), tuya_frame({40, 0x01, 0x00, 0x01, 0x01}), "w6_t6a2 lidl: child_lock LOCK → DP40 true");
    bytes_are(encode(*d, "current_heating_setpoint", real(15.0f), ctx), tuya_frame({16, 0x02, 0x00, 0x04, 0, 0, 0, 30}),
              "w6_t6a2 lidl: setpoint 15 → DP16 30");
    bytes_are(encode(*d, "current_heating_setpoint", real(0.2f), ctx), tuya_frame({16, 0x02, 0x00, 0x04, 0, 0, 0, 1}),
              "w6_t6a2 lidl: setpoint 0.2 → 1 (clamped)");
    bytes_are(encode(*d, "current_heating_setpoint", real(31.0f), ctx), tuya_frame({16, 0x02, 0x00, 0x04, 0, 0, 0, 59}),
              "w6_t6a2 lidl: setpoint 31 → 59 (clamped)");
    bytes_are(encode(*d, "current_heating_setpoint_auto", real(29.5f), ctx), tuya_frame({105, 0x02, 0x00, 0x04, 0, 0, 0, 59}),
              "w6_t6a2 lidl: auto setpoint 29.5 → DP105 59");
    bytes_are(encode(*d, "comfort_temperature", num(15), ctx), tuya_frame({101, 0x02, 0x00, 0x04, 0, 0, 0, 30}), "w6_t6a2 lidl: comfort 15 → 30");
    bytes_are(encode(*d, "eco_temperature", num(35), ctx), tuya_frame({102, 0x02, 0x00, 0x04, 0, 0, 0, 70}), "w6_t6a2 lidl: eco 35 → 70");
    bytes_are(encode(*d, "detectwindow_temperature", real(-10.0f), ctx), tuya_frame({116, 0x02, 0x00, 0x04, 0, 0, 0, 1}),
              "w6_t6a2 lidl: window temperature -10 → 1");
    bytes_are(encode(*d, "detectwindow_timeminute", num(500), ctx), tuya_frame({117, 0x02, 0x00, 0x04, 0, 0, 1, 244}),
              "w6_t6a2 lidl: window time 500");
    bytes_are(encode(*d, "local_temperature_calibration", real(-12.5f), ctx), tuya_frame({104, 0x02, 0x00, 0x04, 0xFF, 0xFF, 0xFF, 0x83}),
              "w6_t6a2 lidl: calibration -12.5 → -125 + 2^32");
    bytes_are(encode(*d, "binary_two", str("ON"), ctx), tuya_frame({107, 0x01, 0x00, 0x01, 0x01}), "w6_t6a2 lidl: binary_two ON");
    bytes_are(encode(*d, "system_mode", str("off"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 1, 16, 0x02, 0x00, 0x04, 0, 0, 0, 0}),
              "w6_t6a2 lidl: system_mode off → mode manual + setpoint 0");
    bytes_are(encode(*d, "system_mode", str("auto"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 0}), "w6_t6a2 lidl: system_mode auto → mode 0");
    bytes_are(encode(*d, "system_mode", str("heat"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 1, 16, 0x02, 0x00, 0x04, 0, 0, 0, 43}),
              "w6_t6a2 lidl: system_mode heat, no kept setpoint → 43");
    bytes_are(encode(*d, "preset", str("boost"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 1, 16, 0x02, 0x00, 0x04, 0, 0, 0, 60}),
              "w6_t6a2 lidl: preset boost → manual + 60");
    bytes_are(encode(*d, "preset", str("holiday"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 2}), "w6_t6a2 lidl: preset holiday → 2");
    check(!encode(*d, "preset", str("party"), ctx).r.ok, "w6_t6a2 lidl: unknown preset refused");
    bytes_are(encode(*d, "monday", str("{\"monday_temp_1\":20,\"monday_hour_1\":\"06\",\"monday_minute_1\":\"30\"}"), ctx),
              tuya_frame({109, 0x00, 0x00, 18, 1, 40, 26, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34}),
              "w6_t6a2 lidl: monday schedule (node: [1,40,26,34,1,…])");
    bytes_are(encode(*d, "away_setting", str("{\"away_preset_year\":24,\"away_preset_days\":300}"), ctx),
              tuya_frame({103, 0x00, 0x00, 8, 24, 1, 1, 0, 0, 34, 1, 44}), "w6_t6a2 lidl: away_setting (node: [24,1,1,0,0,34,1,44])");
    auto* saved = ctx.state_text;
    ctx.state_text = lidl_kept;
    bytes_are(encode(*d, "tuesday", str("{\"tuesday_temp_2\":21.5}"), ctx),
              tuya_frame({110, 0x00, 0x00, 18, 2, 38, 29, 43, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34}),
              "w6_t6a2 lidl: tuesday merged with kept state (node: [2,38,29,43,1,…])");
    bytes_are(encode(*d, "tuesday_temp_2", real(21.5f), ctx),
              tuya_frame({110, 0x00, 0x00, 18, 2, 38, 29, 43, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34}),
              "w6_t6a2 lidl: a composite feature set = the day's composite with that member");
    bytes_are(encode(*d, "away_setting", str("{\"away_preset_temperature\":30}"), ctx),
              tuya_frame({103, 0x00, 0x00, 8, 17, 5, 31, 0, 0, 34, 0, 1}), "w6_t6a2 lidl: away_setting with kept month / day (node)");
    bytes_are(encode(*d, "system_mode", str("heat"), ctx), tuya_frame({2, 0x04, 0x00, 0x01, 1, 16, 0x02, 0x00, 0x04, 0, 0, 0, 41}),
              "w6_t6a2 lidl: system_mode heat with kept setpoint 20.5 → 41");
    ctx.state_text = saved;
    // W6-T6a fix 2: a day schedule write is DP 109+day, Raw, 18 bytes (day + 9 temperatures + 8 times) — a 27-byte
    // frame that fits a 27-byte buffer exactly and is refused by a 26-byte one (never written past).
    {
        std::uint8_t buf[27] = {};
        const TzDispatchResult w = dispatch_to_zigbee(*d, "monday", str("{\"monday_temp_1\":20}"), ctx, std::span<std::uint8_t>(buf, 27));
        check(w.ok && w.frame_size == 27 && buf[5] == 109 && buf[8] == 18 && buf[9] == 1,
              "w6_t6a fix2 lidl: day schedule write = 27-byte frame, DP payload 18 bytes");
        std::uint8_t small[26] = {};
        check(!dispatch_to_zigbee(*d, "monday", str("{\"monday_temp_1\":20}"), ctx, std::span<std::uint8_t>(small, 26)).ok,
              "w6_t6a fix2 lidl: day schedule write refused in a 26-byte buffer");
    }
    // Fix 1 (I-1): heat / manual send the last real setpoint the valve reported — z2m's globalStore keeps dp16 only in
    // 1..59, so boost (60) and off (0) never replace it; with nothing reported, z2m's 43.
    {
        RuntimeStore<1> store{};
        RuntimeContext& kc = test_ctx();
        kc.store = &store; kc.store_get = &RuntimeStore<1>::get; kc.device_index = 0;
        const auto heat_with = [](std::uint8_t sp) { return tuya_frame({2, 0x04, 0x00, 0x01, 1, 16, 0x02, 0x00, 0x04, 0, 0, 0, sp}); };
        bytes_are(encode(*d, "system_mode", str("heat"), kc), heat_with(43), "w6_t6a2 fix1 lidl: fresh device, heat → 43");
        tuya_dp(*d, 16, 0x02, {0, 0, 0, 40}, &kc);
        tuya_dp(*d, 16, 0x02, {0, 0, 0, 60}, &kc);
        bytes_are(encode(*d, "system_mode", str("heat"), kc), heat_with(40), "w6_t6a2 fix1 lidl: 20 °C then boost, heat → 40");
        bytes_are(encode(*d, "preset", str("manual"), kc), heat_with(40), "w6_t6a2 fix1 lidl: 20 °C then boost, manual → 40");
        tuya_dp(*d, 16, 0x02, {0, 0, 0, 0}, &kc);
        bytes_are(encode(*d, "system_mode", str("heat"), kc), heat_with(40), "w6_t6a2 fix1 lidl: 20 °C then off, heat → 40");
        tuya_dp(*d, 16, 0x02, {0, 0, 0, 37}, &kc);
        bytes_are(encode(*d, "preset", str("manual"), kc), heat_with(37), "w6_t6a2 fix1 lidl: 18.5 °C reported, manual → 37");
    }
    // zs_thermostat decode (node): schedule, away, calibration, mode, voltage.
    auto s = tuya_dp(*d, 109, 0x00, {1, 40, 26, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34, 1, 34});
    check(t5_num(s, "monday_temp_1", 20) && r_str(s, "monday_hour_1", "06") && r_str(s, "monday_minute_1", "30") &&
              r_str(s, "monday_minute_8", "15") && t5_num(s, "monday_temp_9", 17),
          "w6_t6a2 lidl: DP109 → monday_* flat keys");
    auto a = tuya_dp(*d, 103, 0x00, {24, 5, 31, 8, 15, 35, 1, 44});
    check(t5_num(a, "away_preset_year", 24) && t5_num(a, "away_preset_day", 31) && t5_num(a, "away_preset_temperature", 17.5) &&
              t5_num(a, "away_preset_days", 300),
          "w6_t6a2 lidl: DP103 → away_preset_*");
    check(t5_num(tuya_dp(*d, 104, 0x02, {0xFF, 0xFF, 0xFF, 0xDD}), "local_temperature_calibration", -3.5),
          "w6_t6a2 lidl: calibration 0xFFFFFFDD → -3.5");
    auto m = tuya_dp(*d, 2, 0x04, {2});
    const Value* am = m.merged.find("away_mode");
    check(r_str(m, "system_mode", "auto") && r_str(m, "preset", "holiday") && am && am->type == ValueType::Bool && am->b,
          "w6_t6a2 lidl: mode 2 → auto / holiday / away");
    check(t5_num(tuya_dp(*d, 35, 0x02, {0, 0, 1, 44}), "voltage", 3000), "w6_t6a2 lidl: battery 300 → 3000 mV");
    auto sp = tuya_dp(*d, 16, 0x02, {0, 0, 0, 60});
    check(t5_num(sp, "current_heating_setpoint", 30) && r_str(sp, "preset", "boost") && r_str(sp, "system_mode", "heat"),
          "w6_t6a2 lidl: setpoint 60 → boost");
}

// W6-T6a2 Onokom AC adapters: 11 base models + their OK-AC-H-…-A twins (z2m: separate definitions), onokomExtend
// (m.numeric / m.binary / m.enumLookup on hvacThermostat / hvacFanCtrl, code 0x4703), generated by w6t5b/gen_full.py.
void w6_t6a2_onokom() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a2_onokom_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a2_onokom_models.inc"
    };
    check_t5_models(models, "w6_t6a2 onokom");
    check_t5_rows(rows, "w6_t6a2 onokom");
    const PreparedDefinition* a = resolve("OK-AC-H-AUX-1-ZB-S-A", nullptr);
    check(is(a, "OK-AC-H-AUX-1-ZB-S-A") && !find_expose(*a, "external_air_temperature"),
          "w6_t6a2 onokom: the -A twin is its own definition, without the external sensor");
}

// W6-T6a2 Hive SLR2 / SLR2b / SLR2c: fz.thermostat / tz.thermostat_* on the heat (5) and water (6) endpoints.
void w6_t6a2_hive() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6a2_hive_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6a2_hive_models.inc"
    };
    check_t5_models(models, "w6_t6a2 hive");
    check_t5_rows(rows, "w6_t6a2 hive");
    // Fix 1 (M-2): herdsman's tempSetpointHoldDuration max 1440 — z2m refuses above it, so the hub does too.
    RuntimeContext& ctx = test_ctx();
    for (const char* m : {"SLR2", "SLR2b", "SLR2c"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t6a2 fix1 hive: %s hold_duration 1440 sent, 1441 / 32768 / 65535 refused", m);
        if (!d) { check(false, what); continue; }
        check(encode(*d, "temperature_setpoint_hold_duration", num(1440), ctx).bytes ==
                      std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x24, 0x00, 0x21, 0xA0, 0x05} &&
                  !encode(*d, "temperature_setpoint_hold_duration", num(1441), ctx).r.ok &&
                  !encode(*d, "temperature_setpoint_hold_duration", num(32768), ctx).r.ok &&
                  !encode(*d, "temperature_setpoint_hold_duration", num(65535), ctx).r.ok, what);
    }
    // UT-A01E: m.thermostat's hold duration (herdsman max 1440); WT-A03E writes by attribute ID (0..65535, lumi.ts).
    const PreparedDefinition* ut = named("UT-A01E");
    const PreparedDefinition* wt = named("WT-A03E");
    check(ut && wt && !encode(*ut, "temperature_setpoint_hold_duration", num(1441), ctx).r.ok &&
              encode(*ut, "temperature_setpoint_hold_duration", num(1440), ctx).r.ok &&
              encode(*wt, "temperature_setpoint_hold_duration", num(65535), ctx).r.ok &&
              !encode(*wt, "temperature_setpoint_hold_duration", num(65536), ctx).r.ok,
          "w6_t6a2 fix1: UT-A01E hold_duration max 1440, WT-A03E 0..65535 (z2m)");
    // W6-T6a fix 2 (N-2): lumi.ts holdDurationConverter writes with writeUndiv (0x03) and throws on a non-integer.
    if (wt) {
        bytes_are(encode(*wt, "temperature_setpoint_hold_duration", num(30), ctx), {0x10, 0x00, 0x03, 0x24, 0x00, 0x21, 0x1E, 0x00},
                  "w6_t6a fix2: WT-A03E hold_duration 30 → writeUndiv 0x03");
        check(!encode(*wt, "temperature_setpoint_hold_duration", real(30.5f), ctx).r.ok,
              "w6_t6a fix2: WT-A03E hold_duration 30.5 refused (z2m: integer only)");
    }
}

}  // namespace

// Fix round (W6-T5 I1 / I2 / M2): a negative lookup value on a signed attribute decodes (MODKAM -4 dBm, z2m
// getFromLookup on the INT8 the device reports); an INT8 write outside -128..127 is refused as herdsman's writeInt8
// throws (EFEKTA_PST_V1 reading_interval, expose 10..300 as z2m); a float32 write with scale 10 goes out as
// Math.round(v * 10) (Bacchus tank_height, modernExtend numeric convertSet).
void w6_fix_t5() {
    static constexpr T5Row rows[] = {
        {"MODKAM_Flower", "MODKAM_Flower", "tx_radio_power", "tx_radio_power", 3, 0x0001, 1, {0x10, 0x00, 0x02, 0x36, 0x02, 0x28, 0xFC}, {0x18, 0x01, 0x0A, 0x36, 0x02, 0x28, 0xFC}, 'S', "-4dbm", str("-4dbm")},
        {"MODKAM_Flower", "MODKAM_Flower", "tx_radio_power", "tx_radio_power", 3, 0x0001, 1, {0x10, 0x00, 0x02, 0x36, 0x02, 0x28, 0x04}, {0x18, 0x01, 0x0A, 0x36, 0x02, 0x28, 0x04}, 'S', "4dbm", str("4dbm")},
        {"EFEKTA_PST_V1", "EFEKTA_PST_V1", "reading_interval", "reading_interval", 3, 0x0001, 1, {0x10, 0x00, 0x02, 0x01, 0x02, 0x28, 0x7F}, {0x18, 0x01, 0x0A, 0x01, 0x02, 0x28, 0x7F}, 'N', "127", num(127)},
        {"EFEKTA_PST_V1", "EFEKTA_PST_V1", "reading_interval", "reading_interval", 3, 0x0001, 1, {0x10, 0x00, 0x02, 0x01, 0x02, 0x28, 0x0A}, {0x18, 0x01, 0x0A, 0x01, 0x02, 0x28, 0x0A}, 'N', "10", num(10)},
        {"Bacchus Water level meter", "Bacchus Water level meter", "tank_height", "tank_height", 3, 0x000C, 1, {0x10, 0x00, 0x02, 0x05, 0xF0, 0x39, 0x00, 0x00, 0x60, 0x41}, {0x18, 0x01, 0x0A, 0x05, 0xF0, 0x39, 0x00, 0x00, 0x60, 0x41}, 'N', "1.4", real(1.37f)},
        {"Bacchus Water level meter", "Bacchus Water level meter", "tank_height", "tank_height", 3, 0x000C, 1, {0x10, 0x00, 0x02, 0x05, 0xF0, 0x39, 0x00, 0x00, 0x61, 0x44}, {0x18, 0x01, 0x0A, 0x05, 0xF0, 0x39, 0x00, 0x00, 0x61, 0x44}, 'N', "90", real(89.995f)},
    };
    check_t5_rows(rows, "w6 fix t5");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* pst = resolve("EFEKTA_PST_V1", nullptr);
    if (!is(pst, "EFEKTA_PST_V1")) { check(false, "w6 fix t5: EFEKTA_PST_V1 resolves"); return; }
    for (std::uint64_t n : {128u, 200u, 300u}) {
        char what[120];
        std::snprintf(what, sizeof what, "w6 fix t5: EFEKTA_PST_V1 reading_interval %llu refused (INT8, herdsman throws)",
                      static_cast<unsigned long long>(n));
        check(!encode(*pst, "reading_interval", num(n), ctx).r.ok, what);
    }
    Value neg{}; neg.type = ValueType::Int; neg.i = -129;
    check(!encode(*pst, "reading_interval", neg, ctx).r.ok, "w6 fix t5: EFEKTA_PST_V1 reading_interval -129 refused");
    check(!encode(*pst, "reading_interval", real(127.6f), ctx).r.ok,
          "w6 fix t5: EFEKTA_PST_V1 reading_interval 127.6 refused (rounds to 128)");
}

// Fix round (W6-T5b I1 / I2 / I3): Mercury counters scale V / A / W by the device's multiplier / divisor pairs
// (fz.electrical_measurement); FreePads bind genMultistateInput on every button endpoint (optional rows, z2m
// configure dump); Zintercom UINT8 times are refused above 255 as herdsman's writeUInt8 throws.
void w6_fix_t5b() {
    RuntimeContext& ctx = test_ctx();
    // acVoltage 1/10, acCurrent 1/1000, acPower 1/10 in the frame (herdsman keeps them before the converter runs).
    const std::vector<std::uint8_t> em = {0x18, 0x01, 0x0A,
        0x00, 0x06, 0x21, 0x01, 0x00,  0x01, 0x06, 0x21, 0x0A, 0x00,  0x05, 0x05, 0x21, 0xFD, 0x08,   // 2301 -> 230.1 V
        0x02, 0x06, 0x21, 0x01, 0x00,  0x03, 0x06, 0x21, 0xE8, 0x03,  0x08, 0x05, 0x21, 0xDC, 0x05,   // 1500 -> 1.5 A
        0x04, 0x06, 0x21, 0x01, 0x00,  0x05, 0x06, 0x21, 0x0A, 0x00,  0x0B, 0x05, 0x29, 0xD2, 0x04,   // 1234 -> 123.4 W
        0x05, 0x09, 0x21, 0xFD, 0x08,  0x08, 0x09, 0x21, 0xDC, 0x05,  0x0B, 0x0A, 0x29, 0xD2, 0x04};  // phase B / C
    for (const char* m : {"Mercury_Counter", "Mercury_3ph_Counter"}) {
        const PreparedDefinition* d = resolve(m, nullptr);
        char what[160];
        std::snprintf(what, sizeof what, "w6 fix t5b: %s resolves", m);
        if (!is(d, m)) { check(false, what); continue; }
        ctx.ep_scratch_used = 0;
        auto r = dispatch_zcl(*d, 0x0B04, 1, em, ctx);
        std::snprintf(what, sizeof what, "w6 fix t5b: %s voltage / current / power scaled by the pairs", m);
        check(t5_num(r, "voltage", 230.1) && t5_num(r, "current", 1.5) && t5_num(r, "power", 123.4), what);
        if (std::strcmp(m, "Mercury_3ph_Counter") == 0)
            check(t5_num(r, "voltage_phase_b", 230.1) && t5_num(r, "current_phase_b", 1.5) &&
                      t5_num(r, "power_phase_c", 123.4),
                  "w6 fix t5b: Mercury_3ph_Counter phase B / C scaled by the pairs");
    }
    struct Pad { const char* zm; const char* model; int eps; };
    for (const Pad& p : {Pad{"DIYRuZ_FreePad", "DIYRuZ_FreePad", 20}, Pad{"FreePad_LeTV_8", "FreePad_LeTV_8", 8}}) {
        const PreparedDefinition* d = resolve(p.zm, nullptr);
        char what[160];
        std::snprintf(what, sizeof what, "w6 fix t5b: %s binds genMultistateInput on eps 1..%d, optional", p.model, p.eps);
        bool ok = is(d, p.model);
        int n = 0;
        for (std::size_t i = 0; ok && i < d->bindings_count; ++i) {
            if (d->bindings[i].cluster_id != 0x0012) continue;
            ok &= d->bindings[i].endpoint == n + 1 && i + d->bindings_optional_count >= d->bindings_count;
            ++n;
        }
        check(ok && n == p.eps && binds(*d, 0x0001), what);
    }
    const PreparedDefinition* zi = resolve("DIY_Zintercom", nullptr);
    if (!is(zi, "DIYRuZ_Zintercom")) { check(false, "w6 fix t5b: DIYRuZ_Zintercom resolves"); return; }
    for (const char* k : {"time_ring", "time_talk", "time_open", "time_bell", "time_report"}) {
        char what[160];
        std::snprintf(what, sizeof what, "w6 fix t5b: Zintercom %s 256 / 300 / 600 refused (UINT8, herdsman throws)", k);
        check(!encode(*zi, k, num(256), ctx).r.ok && !encode(*zi, k, num(300), ctx).r.ok &&
                  !encode(*zi, k, num(600), ctx).r.ok, what);
    }
    // M3: integer inputs no wire type holds are refused (were cut: enum8 300 -> 44, uint16 70000 -> 0x1170).
    Value minus1{}; minus1.type = ValueType::Int; minus1.i = -1;
    Value huge{}; huge.type = ValueType::Uint; huge.u = 0x100000005ull;
    struct Over { const char* zm; const char* model; const char* key; Value v; };
    for (const Over& o : {Over{"L101Z-DBN", "L101Z-DBN", "brightness", num(300)},
                          Over{"L101Z-DBN", "L101Z-DBN", "brightness_standby", minus1},
                          Over{"L101Ze-DBN", "L101Ze-DBN", "brigness_Active", num(300)},
                          Over{"L101Ze-DBN", "L101Ze-DBN", "brigness_Standby", minus1},
                          Over{"DIYRuZ_AirSense", "DIYRuZ_AirSense", "threshold1", num(70000)},
                          Over{"DIYRuZ_AirSense", "DIYRuZ_AirSense", "threshold2", num(70000)},
                          Over{"DIYRuZ_AirSense", "DIYRuZ_AirSense", "pressure_offset", huge},
                          Over{"Bed.box", "Bed.box", "head_position", num(70000)},
                          Over{"Bed.box", "Bed.box", "foot_position", num(70000)}}) {
        const PreparedDefinition* d = resolve(o.zm, nullptr);
        char what[160];
        std::snprintf(what, sizeof what, "w6 fix t5b: %s %s outside its wire type refused", o.model, o.key);
        check(is(d, o.model) && !encode(*d, o.key, o.v, ctx).r.ok, what);
    }
    // M4: ACW02-ZB setpoint through tz.thermostat_occupied_heating_setpoint (half degrees): 17.37 -> 1750.
    const PreparedDefinition* acw = resolve("acw02-z", nullptr);
    if (is(acw, "ACW02-ZB")) {
        Encoded e = encode(*acw, "occupied_heating_setpoint", real(17.37f), ctx);
        const std::vector<std::uint8_t> want = {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0xD6, 0x06};
        if (e.bytes != want) { std::printf("  ACW02 got"); for (auto b : e.bytes) std::printf(" %02X", b); std::printf("\n"); }
        check(e.r.ok && e.bytes == want, "w6 fix t5b: ACW02-ZB occupied_heating_setpoint 17.37 -> 1750 (half degrees)");
    } else {
        check(false, "w6 fix t5b: ACW02-ZB resolves");
    }
}

// W6-T6a fix 1 audit: THAH202001 DP2 preset read its 2-entry table as 4 (an over-read past the table on 2 / 3).
void w6_t6a_fix1_audit() {
    const PreparedDefinition* thah = named("THAH202001");
    if (!thah) { check(false, "w6_t6a fix1: THAH202001 registered"); return; }
    test_ctx().ep_scratch_used = 0;
    check(r_str(tuya_dp(*thah, 2, 0x04, {3}), "preset", "holiday"), "w6_t6a fix1: THAH202001 DP2 3 → preset holiday");
    // W6-T5b m3: integer writers refuse what herdsman's writeUInt16LE / writeUInt32LE throw on (no wrapped value).
    RuntimeContext& ctx = test_ctx();
    struct { const char* model; const char* key; std::uint64_t type_max; } kTypeRange[] = {
        {"Mercury_Counter", "measurement_period", 0xFFFF}, {"Mercury_3ph_Counter", "measurement_period", 0xFFFF},
        {"Mercury_Counter", "device_address", 0xFFFFFFFF}, {"Mercury_3ph_Counter", "device_address", 0xFFFFFFFF},
        {"POK006", "stall_time", 0xFFFF}, {"POK009", "tgt_voltage", 0xFFFF}};
    for (const auto& w : kTypeRange) {
        const PreparedDefinition* d = named(w.model);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t6a fix1 (t5b m3): %s %s registered", w.model, w.key);
        if (!d) { check(false, what); continue; }
        Value neg{}; neg.type = ValueType::Int; neg.i = -1;
        std::snprintf(what, sizeof what, "w6_t6a fix1 (t5b m3): %s %s -1 / type max + 1 refused, type max sent", w.model, w.key);
        check(!encode(*d, w.key, neg, ctx).r.ok && !encode(*d, w.key, num(w.type_max + 1), ctx).r.ok &&
              encode(*d, w.key, num(w.type_max), ctx).r.ok, what);
    }
}

// ── W6-T6b: remaining commercial vendor bundles ─────────────────────
// Kept state and host clock for the W6-T6b writers / decoders (the hub's shadow and SNTP).
std::vector<std::pair<std::string, std::string>> g_t6b_kept;
bool t6b_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const auto& [k, v] : g_t6b_kept)
        if (k == key && v.size() + 1 <= cap) { std::memcpy(out, v.c_str(), v.size() + 1); return true; }
    return false;
}
bool t6b_clock_utc1(TimeAttrs& t) {   // 2026-12-08 07:30 local, UTC+1, no DST
    t = TimeAttrs{};
    t.time = 850030200 - 3600;
    t.time_zone = 3600;
    t.local_time = 850030200;
    return true;
}
RuntimeContext& t6b_ctx() {
    RuntimeContext& ctx = test_ctx();
    ctx.state_text = t6b_kept;
    ctx.wall_clock = t6b_clock_utc1;
    ctx.tz_endpoint = 0;
    return ctx;
}
bool r_bool6(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
bool exposes_all(const PreparedDefinition* d, std::initializer_list<std::pair<const char*, Access>> want, const char* tag) {
    bool ok = d != nullptr;
    for (const auto& [name, a] : want) {
        const Expose* e = d ? find_expose(*d, name) : nullptr;
        if (!e || e->access != a) { std::printf("  %s: expose %s missing or access differs\n", tag, name); ok = false; }
    }
    return ok;
}
bool reports_attr(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t at, std::uint16_t mn, std::uint16_t mx) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].cluster_id == cl && d.reports[i].attr_id == at && d.reports[i].min_interval == mn &&
            d.reports[i].max_interval == mx) return true;
    return false;
}

// W6-T6b SONOFF SWV-ZNE / SWV-ZFE (one outlet; ZNE without flow meter) and SWV (cyclic irrigation). Values from
// z2m sonoff.ts (sonoffExtend manualDefaultSettings / irrigationPlanSettingsAndReport / irrigationScheduleStatus with
// hasFlowMeter, no endpointNames; bigEndianNumericFzConvert; cyclicTimed / QuantitativeIrrigation).
void w6_t6b_sonoff() {
    constexpr Access S = Access::State, W = Access::Set, SW = Access::StateSet;
    const PreparedDefinition* zne = resolve("SWV-ZNE", nullptr);
    const PreparedDefinition* zfe = resolve("SWV-ZFE", nullptr);
    const PreparedDefinition* swv = resolve("SWV", nullptr);
    check(is(zne, "SWV-ZNE") && is(resolve("SWV-ZNU", nullptr), "SWV-ZNE") && is(zfe, "SWV-ZFE") &&
          is(resolve("SWV-ZFU", nullptr), "SWV-ZFE") && is(swv, "SWV"), "w6_t6b sonoff: SWV-ZNE / ZNU, SWV-ZFE / ZFU, SWV");
    if (!is(zne, "SWV-ZNE") || !is(zfe, "SWV-ZFE") || !is(swv, "SWV")) return;
    check(exposes_all(zne, {{"battery", S}, {"state", SW}, {"child_lock", SW}, {"irrigation_duration", SW},
              {"irrigation_plan_report", S}, {"irrigation_plan_settings", SW},
              {"irrigation_plan_remove", W}, {"irrigation_schedule_status", S},   // W6-T7c3: objects
              {"rain_delay", W}, {"rain_delay_end_datetime", S}, {"seasonal_watering_adjustment", SW},
              {"real_time_irrigation_duration", S}, {"hour_irrigation_duration", S}}, "SWV-ZNE") &&
          !find_expose(*zne, "irrigation_amount") && !find_expose(*zne, "irrigation_plan_amount") &&
          !find_expose(*zne, "voltage") && !find_expose(*zne, "valve_abnormal_state"),
          "w6_t6b sonoff: SWV-ZNE exposes (no flow-meter fields)");
    check(exposes_all(zfe, {{"valve_abnormal_state", S}, {"irrigation_mode", SW}, {"irrigation_amount", SW},
              {"fail_safe", SW}, {"irrigation_amount_unit", SW}, {"water_flow_unit", SW}, {"irrigation_plan_report", S},
              {"irrigation_schedule_status", S}, {"actual_irrigation_amount", S}, {"valve_alarm_settings", SW},
              {"real_time_irrigation_volume", S}, {"hour_irrigation_volume", S}, {"irrigation_plan_settings", SW}},
              "SWV-ZFE"), "w6_t6b sonoff: SWV-ZFE exposes");
    RuntimeContext& ctx = t6b_ctx();
    g_t6b_kept = {};
    // ZNE manual default: duration mode, interval 10, liter (1), volume 10, fail-safe 10 (z2m's frame).
    bytes_are(encode(*zne, "irrigation_duration", num(360), ctx), {0x10, 0x00, 0x02, 0x1D, 0x50, 0x48, 0x20, 0x0C, 0x00,
              0x00, 0x01, 0x68, 0x01, 0x68, 0x00, 0x0A, 0x01, 0x00, 0x0A, 0x00, 0x0A}, "w6_t6b SWV-ZNE irrigation_duration 360");
    auto rz = dispatch_zcl(*zne, 0xFC11, 1, report(0x501D, 0x48, {0x20, 0x0C, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x1F, 0x00,
                                                                  0x0A, 0x01, 0x00, 0x64, 0x00, 0x0F}), ctx);
    check(t5_num(rz, "irrigation_duration", 31) && !rz.merged.find("irrigation_mode") && !rz.merged.find("fail_safe"),
          "w6_t6b SWV-ZNE manual defaults: irrigation_duration only");
    // bigEndianNumericFzConvert swaps the decoded number: bytes 00 00 00 05 = 0x05000000 -> 5.
    check(t5_num(dispatch_zcl(*zne, 0xFC11, 1, report(0x5006, 0x23, {0x00, 0x00, 0x00, 0x05}), ctx),
                 "real_time_irrigation_duration", 5) &&
          t5_num(dispatch_zcl(*zne, 0xFC11, 1, report(0x501C, 0x23, {0x05, 0x00, 0x00, 0x00}), ctx),
                 "hour_irrigation_duration", 5), "w6_t6b SWV-ZNE real-time duration byte-swapped, hourly as reported");
    // Plan report (command 0x09), mode 1 (capacity) shown as duration without a flow meter, no amounts.
    auto pr = dispatch_zcl(*zne, 0xFC11, 1, {0x19, 0x01, 0x09, 0x02, 0x01, 0x03, 0x41, 0x32, 0xAA, 0x05, 0x00, 0x01, 0x00,
        0x00, 0x5B, 0x68, 0x00, 0x1E, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x0F, 0x6B, 0x17, 0xD5, 0x20}, ctx);
    // W6-T7b4: one irrigation_plan_report object (z2m), no flow-meter fields.
    {
        const Value* v = pr.merged.find("irrigation_plan_report");
        const std::string t = v && v->type == ValueType::StringRef && v->str ? v->str : "";
        check(t.rfind("\x1D{\"plan_index\":2,", 0) == 0 && t.find("\"irrigation_mode\":\"duration\"") != std::string::npos &&
                  t.find("\"start_time\":\"06:30\"") != std::string::npos &&
                  t.find("\"irrigation_total_duration\":30,") != std::string::npos &&
                  t.find("irrigation_amount") == std::string::npos && t.find("fail_safe") == std::string::npos &&
                  !pr.merged.find("irrigation_plan_index") && !pr.merged.find("irrigation_plan_report_1"),
              "w6_t6b SWV-ZNE plan report: one bare object, no amounts");
    }
    // Plan settings: no outlet needed; capacity -> duration, liter / 10 / 10 whatever the object holds.
    const char* full = "{\"plan_index\":3,\"enable_state\":true,\"loop_type_mode\":\"weekdays\","
        "\"loop_type_week_days\":{\"monday\":true,\"friday\":true,\"sunday\":\"yes\"},\"enable_date\":\"2026-12-08\","
        "\"start_time\":\"06:30\",\"irrigation_mode\":\"capacity\",\"irrigation_total_duration\":20,"
        "\"irrigation_duration\":5,\"interval_duration\":\"4\",\"irrigation_amount_unit\":\"us_gallon\","
        "\"irrigation_amount\":300,\"fail_safe\":15,\"create_datetime\":\"2026-12-08T06:00:00+02:00\"}";
    bytes_are(encode(*zne, "irrigation_plan_settings", str(full), ctx), {0x01, 0x00, 0x06, 3, 1, 3, 0x22, 0x32, 0xAA,
              0x05, 0x00, 0, 0x00, 0x00, 0x5B, 0x68, 0x00, 20, 0x00, 5, 0x00, 4, 1, 0x00, 0x0A, 0x00, 0x0A, 0x6B, 0x17,
              0x80, 0xC0}, "w6_t6b SWV-ZNE plan settings (no flow meter)");
    bytes_are(encode(*zne, "irrigation_plan_remove", num(2), ctx), {0x11, 0x00, 0x07, 0x02},
              "w6_t6b SWV-ZNE plan remove without an outlet");
    // Schedule status from endpoint 1, running, mode 1 -> duration, no amounts.
    auto st = dispatch_zcl(*zne, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x15, 0x00, 0x02, 0x03, 0x00, 0x01, 0x32, 0xAA,
        0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x32, 0xAA, 0x6C, 0x20, 0x01, 0x00, 0x64, 0x00, 0x32}), ctx);
    {   // W6-T7c3: one irrigation_schedule_status object (w6_t7c3_swv checks it whole)
        const Value* v = st.merged.find("irrigation_schedule_status");
        const std::string t = v && v->type == ValueType::StringRef && v->str ? v->str : "";
        check(t.find("\"schedule_status\":\"running\"") != std::string::npos &&
                  t.find("\"irrigation_mode\":\"duration\"") != std::string::npos &&
                  t.find("\"start_time\":\"2026-12-08T06:00:00+01:00\"") != std::string::npos &&
                  t.find("expected_irrigation_amount") == std::string::npos && !st.merged.find("actual_irrigation_amount"),
              "w6_t6b SWV-ZNE schedule status");
    }
    check(binds(*zne, 0x0006) && binds(*zne, 0x0001) && binds(*zne, 0x0020) && reports_attr(*zne, 0x0001, 0x0021, 3600, 65000) &&
          reads(*zne, 0x0006, 0x0000) && reads(*zne, 0xFC11, 0x0000) && reads(*zne, 0xFC11, 0x5006) &&
          reads(*zne, 0xFC11, 0x501C), "w6_t6b SWV-ZNE configure (z2m)");
    // ZFE: one-outlet abnormal state, byte-swapped volume, plan report with amounts, irrigation_amount_unit write.
    check(r_str(dispatch_zcl(*zfe, 0xFC11, 1, report(0x500C, 0x20, {0x09}), ctx), "valve_abnormal_state",
                "water_shortage,fail_safe") &&
          !dispatch_zcl(*zfe, 0xFC11, 1, report(0x500C, 0x20, {0x10}), ctx).merged.find("valve_abnormal_state") &&
          t5_num(dispatch_zcl(*zfe, 0xFC11, 1, report(0x5007, 0x23, {0x00, 0x00, 0x01, 0x00}), ctx),
                 "real_time_irrigation_volume", 256), "w6_t6b SWV-ZFE abnormal state / volume (65536 swapped = 256)");
    auto pf = dispatch_zcl(*zfe, 0xFC11, 1, {0x19, 0x01, 0x09, 0x02, 0x01, 0x03, 0x41, 0x32, 0xAA, 0x05, 0x00, 0x01, 0x00,
        0x00, 0x5B, 0x68, 0x00, 0x1E, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x0F, 0x6B, 0x17, 0xD5, 0x20}, ctx);
    {   // W6-T7b4: one irrigation_plan_report object with the flow-meter fields.
        const Value* v = pf.merged.find("irrigation_plan_report");
        const std::string t = v && v->type == ValueType::StringRef && v->str ? v->str : "";
        check(t.find("\"irrigation_mode\":\"capacity\"") != std::string::npos &&
                  t.find("\"irrigation_amount\":100,\"fail_safe\":15") != std::string::npos,
              "w6_t6b SWV-ZFE plan report with amounts");
    }
    g_t6b_kept = {{"irrigation_duration", "10"}, {"irrigation_amount", "0"}, {"fail_safe", "0"},
                  {"irrigation_mode", "duration"}, {"irrigation_amount_unit", "liter"}};
    bytes_are(encode(*zfe, "irrigation_amount_unit", str("us_gallon"), ctx), {0x10, 0x00, 0x02, 0x1D, 0x50, 0x48, 0x20,
              0x0C, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x0A, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00},
              "w6_t6b SWV-ZFE irrigation_amount_unit us_gallon (code 0)");
    bytes_are(encode(*zfe, "irrigation_amount", num(5000), ctx), {0x10, 0x00, 0x02, 0x1D, 0x50, 0x48, 0x20, 0x0C, 0x00,
              0x00, 0x00, 0x0A, 0x00, 0x0A, 0x00, 0x0A, 0x01, 0x13, 0x88, 0x00, 0x00}, "w6_t6b SWV-ZFE irrigation_amount 5000");
    g_t6b_kept = {};
    // SWV: flow / 10, status lookup, auto close (30 = ENABLE), cyclic composites as one object, valve work state.
    check(exposes_all(swv, {{"flow", S}, {"current_device_status", S}, {"auto_close_when_water_shortage", SW},
              {"cyclic_timed_irrigation", SW}, {"cyclic_quantitative_irrigation", SW}, {"real_time_irrigation_duration", S},
              {"irrigation_start_time", S}, {"irrigation_end_time", S}, {"daily_irrigation_volume", S},
              {"valve_work_state", S}}, "SWV"), "w6_t6b sonoff: SWV exposes");
    check(t5_num(dispatch_zcl(*swv, 0x0404, 1, report(0x0000, 0x21, {0x19, 0x00}), ctx), "flow", 2.5) &&
          r_str(dispatch_zcl(*swv, 0xFC11, 1, report(0x500C, 0x20, {0x03}), ctx), "current_device_status",
                "water_shortage & water_leakage") &&
          r_bool6(dispatch_zcl(*swv, 0xFC11, 1, report(0x5011, 0x21, {0x1E, 0x00}), ctx), "auto_close_when_water_shortage", true) &&
          r_bool6(dispatch_zcl(*swv, 0xFC11, 1, report(0x5011, 0x21, {0x0F, 0x00}), ctx), "auto_close_when_water_shortage", false) &&
          r_bool6(dispatch_zcl(*swv, 0xFC11, 1, report(0x5010, 0x10, {0x01}), ctx), "valve_work_state", true) &&
          t5_num(dispatch_zcl(*swv, 0xFC11, 1, report(0x500F, 0x23, {0x64, 0x00, 0x00, 0x00}), ctx), "daily_irrigation_volume", 100),
          "w6_t6b SWV decodes");
    check(r_str(dispatch_zcl(*swv, 0xFC11, 1, report(0x5008, 0x42, {0x0A, 0x01, 0x02, 0x00, 0x00, 0x00, 0xEF, 0x00, 0x00,
                                                                     0x00, 0x64}), ctx), "cyclic_timed_irrigation",
                "\x1D{\"current_count\":1,\"total_number\":2,\"irrigation_duration\":239,\"irrigation_interval\":100}") &&
          r_str(dispatch_zcl(*swv, 0xFC11, 1, report(0x5009, 0x42, {0x0A, 0x00, 0x05, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
                                                                     0x0E, 0x10}), ctx), "cyclic_quantitative_irrigation",
                "\x1D{\"current_count\":0,\"total_number\":5,\"irrigation_capacity\":256,\"irrigation_interval\":3600}"),
          "w6_t6b SWV cyclic composites as one JSON object");
    bytes_are(encode(*swv, "cyclic_timed_irrigation",
                     str("{\"total_number\":3,\"irrigation_duration\":600,\"irrigation_interval\":3600}"), ctx),
              {0x00, 0x00, 0x02, 0x08, 0x50, 0x42, 0x0A, 0x00, 0x03, 0x00, 0x00, 0x02, 0x58, 0x00, 0x00, 0x0E, 0x10},
              "w6_t6b SWV cyclic_timed_irrigation write (CHAR_STR, default response on)");
    bytes_are(encode(*swv, "cyclic_quantitative_irrigation",
                     str("{\"current_count\":9,\"total_number\":2,\"irrigation_capacity\":1000,\"irrigation_interval\":60}"), ctx),
              {0x00, 0x00, 0x02, 0x09, 0x50, 0x42, 0x0A, 0x00, 0x02, 0x00, 0x00, 0x03, 0xE8, 0x00, 0x00, 0x00, 0x3C},
              "w6_t6b SWV cyclic_quantitative_irrigation write");
    bytes_are(encode(*swv, "auto_close_when_water_shortage", str("ENABLE"), ctx), {0x10, 0x00, 0x02, 0x11, 0x50, 0x21, 0x1E, 0x00},
              "w6_t6b SWV auto close ENABLE = 30");
    check(binds(*swv, 0x0404) && reports_attr(*swv, 0x0006, 0x0000, 1, 1800) && reads(*swv, 0xFC11, 0x500C) &&
          reads(*swv, 0xFC11, 0x5011), "w6_t6b SWV configure (z2m)");
}

// W6-T6b Heiman: 7 definitions written from the z2m run (gen_full tables) and hand ports — smoke `test`
// (fz.ias_smoke_alarm_1 zoneStatus bit 8), remotes' action (fz.command_arm / command_emergency), HS2WL temperature,
// HS15A-M m.iasWarning (frames as w6_t4_ias_wd: stop info 0 / 0 s, the burglar object info 18 / 5 s / duty 50).
void w6_t6b_heiman() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_heiman_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_heiman_models.inc"
    };
    check_t5_models(models, "w6_t6b heiman");
    check_t5_rows(rows, "w6_t6b heiman");
    RuntimeContext& ctx = test_ctx();
    constexpr Access S = Access::State;
    for (const char* m : {"HS1SA-E", "HS3SA/HS1SA", "HS2SA-EF-3.0"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6b heiman: %s smoke + test (bit 8), no voltage / tamper expose", m);
        if (!d) { check(false, what); continue; }
        const auto r = dispatch_zcl(*d, 0x0500, 1, {0x19, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x00}, ctx);
        const auto q = dispatch_zcl(*d, 0x0500, 1, {0x19, 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00}, ctx);
        check(exposes_all(d, {{"smoke", S}, {"battery_low", S}, {"battery", S}, {"test", S}}, m) &&
              !find_expose(*d, "voltage") && !find_expose(*d, "tamper") && r_bool6(r, "smoke", true) &&
              r_bool6(r, "test", true) && r_bool6(q, "test", false) && reports_attr(*d, 0x0001, 0x0021, 3600, 65000),
              what);
    }
    for (const char* m : {"HS1RC-N", "HM1RC-2-E", "HS1RC-EM"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6b heiman: %s action from ssIasAce arm / emergency", m);
        if (!d) { check(false, what); continue; }
        check(exposes_all(d, {{"battery", S}, {"action", S}}, m) && !find_expose(*d, "state") &&
              r_str(dispatch_zcl(*d, 0x0501, 1, {0x01, 0x05, 0x00, 0x03, 0x00, 0x00}, ctx), "action", "arm_all_zones") &&
              r_str(dispatch_zcl(*d, 0x0501, 1, {0x01, 0x06, 0x00, 0x00, 0x00, 0x00}, ctx), "action", "disarm") &&
              r_str(dispatch_zcl(*d, 0x0501, 1, {0x01, 0x07, 0x02}, ctx), "action", "emergency"), what);
    }
    const PreparedDefinition* wl = named("HS2WL");
    check(wl && exposes_all(wl, {{"water_leak", S}, {"temperature", S}, {"battery", S}, {"battery_low", S}}, "HS2WL") &&
          !find_expose(*wl, "tamper") &&
          t5_num(dispatch_zcl(*wl, 0x0402, 1, report(0x0000, 0x29, {0xD2, 0x09}), ctx), "temperature", 25.14) &&
          r_bool6(dispatch_zcl(*wl, 0x0500, 1, {0x19, 0x01, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00}, ctx), "water_leak", true) &&
          reports_attr(*wl, 0x0402, 0x0000, 10, 3600), "w6_t6b heiman: HS2WL water leak + temperature");
    const PreparedDefinition* hs15 = named("HS15A-M");
    check(hs15 && exposes_all(hs15, {{"smoke", S}, {"warning", Access::Set}}, "HS15A-M") && !find_expose(*hs15, "voltage"),
          "w6_t6b heiman: HS15A-M warning exposed");
    if (hs15) {
        bytes_are(encode(*hs15, "warning", str("{\"mode\":\"stop\"}"), ctx), {0x11, 0x00, 0x00, 0, 0, 0x00, 0x00, 0x01},
                  "w6_t6b heiman: HS15A-M warning stop");
        bytes_are(encode(*hs15, "warning", str("{\"mode\":\"burglar\",\"level\":\"high\",\"strobe\":false,\"duration\":5,"
                                                "\"strobe_level\":\"low\",\"strobe_duty_cycle\":5}"), ctx),
                  {0x11, 0x00, 0x00, 18, 0x05, 0x00, 50, 0x00}, "w6_t6b heiman: HS15A-M warning object");
    }
}

// W6-T6b Inovelli VZM30 / VZM31 / VZM32 / VZM35: every manuSpecificInovelli (+ MMWave) parameter z2m exposes, rows
// from z2m's run (decode per attribute, write frame per value with code 0x122F), configure reads in z2m's chunks.
void w6_t6b_inovelli() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_inovelli_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_inovelli_models.inc"
    };
    check_t5_models(models, "w6_t6b inovelli");
    check_t5_rows(rows, "w6_t6b inovelli");
    // herdsman refuses a UINT8 parameter above 255; z2m's frames stop at the type.
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = named("VZM31-SN");
    check(d && !encode(*d, "dimmingSpeedUpRemote", num(256), ctx).r.ok && encode(*d, "dimmingSpeedUpRemote", num(255), ctx).r.ok,
          "w6_t6b inovelli: VZM31-SN UINT8 parameter 256 refused, 255 sent");
}

// W6-T6b Yokis: the manuSpecificYokis* settings of 11 definitions from z2m's run (power_failure_mode = z2m's enum,
// ledger 256); command-only exposes (timers, blink, pulse, long-on, press / release, factory reset) not ported.
void w6_t6b_yokis() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_yokis_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_yokis_models.inc"
    };
    check_t5_models(models, "w6_t6b yokis");
    check_t5_rows(rows, "w6_t6b yokis");
}

// W6-T6b Shelly: shellyLightLevel (0xFC21, code 0x1490) on SBHT-103C (from z2m's run) and SBDW-203C (+ thresholds):
// light_level lookup, dark / bright threshold UINT24 writes as z2m, configure bind / reporting / read.
void w6_t6b_shelly() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_shelly_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_shelly_models.inc"
    };
    check_t5_models(models, "w6_t6b shelly");
    check_t5_rows(rows, "w6_t6b shelly");
    RuntimeContext& ctx = test_ctx();
    for (const char* m : {"SBHT-103C", "SBDW-203C"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6b shelly: %s light level + thresholds", m);
        if (!d) { check(false, what); continue; }
        const auto r = dispatch_zcl(*d, 0xFC21, 1, {0x1C, 0x90, 0x14, 0x01, 0x0A, 0x01, 0x00, 0x22, 0xF4, 0x01, 0x00}, ctx);
        check(exposes_all(d, {{"light_level", Access::State}, {"dark_threshold", Access::StateSet},
                              {"bright_threshold", Access::StateSet}}, m) &&
              t5_num(r, "dark_threshold", 500) &&
              r_str(dispatch_zcl(*d, 0xFC21, 1, report(0x0000, 0x20, {0x02}), ctx), "light_level", "bright") &&
              encode(*d, "dark_threshold", num(500), ctx).bytes ==
                  std::vector<std::uint8_t>{0x14, 0x90, 0x14, 0x00, 0x02, 0x01, 0x00, 0x22, 0xF4, 0x01, 0x00} &&
              !encode(*d, "bright_threshold", num(16777216), ctx).r.ok &&
              binds(*d, 0xFC21) && reports_attr(*d, 0xFC21, 0x0000, 60, 900) && reads(*d, 0xFC21, 0x0000), what);
    }
}

// W6-T6b Third Reality: 7 definitions from z2m's run (buttons' multistate action, temperature / humidity / soil,
// 3RSM0347Z calibrations on 3rSoilGen2SpecialCluster, 3RAP0149BZ dirty level).
void w6_t6b_third_reality() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_3r_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_3r_models.inc"
    };
    check_t5_models(models, "w6_t6b third_reality");
    check_t5_rows(rows, "w6_t6b third_reality");
}

// W6-T6b Gewiss GWA1501 / GWA1502: input_1 / input_2 (genBinaryInput presentValue per endpoint) as z2m.
void w6_t6b_gewiss() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_gewiss_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_gewiss_models.inc"
    };
    check_t5_models(models, "w6_t6b gewiss");
    check_t5_rows(rows, "w6_t6b gewiss");
}

// W6-T6b Sber SBDV-00196 / 00197 / 00199 / 00200 / 00202 / 00205: manuSpecificSDevices settings (LED indicator HSB,
// double click, relay modes, protections, thermostat attributes …) from z2m's run.
void w6_t6b_sber() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_sber_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_sber_models.inc"
    };
    check_t5_models(models, "w6_t6b sber");
    check_t5_rows(rows, "w6_t6b sber");
}

// W6-T6b Schneider 41ECSFWMZ-VW fan controller: fz.fan (fan_mode + fan_state), tzLocal.fan_mode ("on" -> low),
// indicator mode / orientation on 0xFC04 (code 0x105E), configure on endpoint 7.
void w6_t6b_schneider_fan() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = named("41ECSFWMZ-VW");
    if (!d) { check(false, "w6_t6b schneider fan: 41ECSFWMZ-VW resolves"); return; }
    const auto med = dispatch_zcl(*d, 0x0202, 7, report(0x0000, 0x30, {0x02}), ctx);
    const auto off = dispatch_zcl(*d, 0x0202, 7, report(0x0000, 0x30, {0x00}), ctx);
    const auto led = dispatch_zcl(*d, 0xFC04, 7, {0x1C, 0x5E, 0x10, 0x01, 0x0A, 0x60, 0x00, 0x20, 0x03, 0x02, 0x00, 0x20, 0x05}, ctx);
    check(exposes_all(d, {{"fan_state", Access::StateSet}, {"fan_mode", Access::StateSet},
                          {"indicator_mode", Access::StateSet}, {"indicator_orientation", Access::StateSet}}, "41ECSFWMZ-VW"),
          "w6_t6b schneider fan: exposes as z2m");
    check(r_str(med, "fan_mode", "medium") && r_bool6(med, "fan_state", true) &&
          r_str(off, "fan_mode", "off") && r_bool6(off, "fan_state", false), "w6_t6b schneider fan: fz.fan");
    check(r_str(led, "indicator_orientation", "vertical_top") && r_str(led, "indicator_mode", "on_with_timeout"),
          "w6_t6b schneider fan: indicator decode (code 0x105E)");
    check(encode(*d, "fan_mode", str("on"), ctx).bytes == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x01} &&
          encode(*d, "fan_mode", str("high"), ctx).bytes == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x03} &&
          encode(*d, "fan_state", str("OFF"), ctx).bytes == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x00} &&
          encode(*d, "fan_state", str("ON"), ctx).bytes == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x01},
          "w6_t6b schneider fan: tzLocal.fan_mode frames");
    check(encode(*d, "indicator_mode", str("on_with_timeout"), ctx).bytes ==
              std::vector<std::uint8_t>{0x14, 0x5E, 0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x05} &&
          encode(*d, "indicator_orientation", str("horizontal_left"), ctx).bytes ==
              std::vector<std::uint8_t>{0x14, 0x5E, 0x10, 0x00, 0x02, 0x60, 0x00, 0x20, 0x02},
          "w6_t6b schneider fan: indicator writes");
    check(binds(*d, 0x0202) && reports_attr(*d, 0x0202, 0x0000, 0, 3600) && reads(*d, 0xFC04, 0x0002) &&
          reads(*d, 0xFC04, 0x0060) && d->default_endpoint == 7, "w6_t6b schneider fan: configure on endpoint 7");
}

// W6-T6b GL-SPI-206P (TS0601 _TZE204_8fffc3kb): do_not_disturb = DP103 onOff, decode + write (z2m gledopto.ts).
void w6_t6b_gl_spi_206p() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_8fffc3kb");
    if (!d) { check(false, "w6_t6b GL-SPI-206P resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    const auto on = encode(*d, "do_not_disturb", yes(), ctx);
    const auto off = encode(*d, "do_not_disturb", no(), ctx);
    check(r_bool6(tuya_dp(*d, 103, 0x01, {0x01}), "do_not_disturb", true) &&
          r_bool6(tuya_dp(*d, 103, 0x01, {0x00}), "do_not_disturb", false) &&
          on.r.ok && on.r.cluster_id == 0xEF00 && on.bytes.size() == 10 && on.bytes[5] == 103 && on.bytes[6] == 0x01 &&
          on.bytes[9] == 1 && off.r.ok && off.bytes.size() == 10 && off.bytes[9] == 0,
          "w6_t6b GL-SPI-206P do_not_disturb DP103");
}

// W6-T6b AwoX EBF_RGB_Zm (m.commandsOnOff) / EGLO 300686 (+ commandsLevelCtrl, commandsColorCtrl): action from
// the remote-style commands the light sends, value listed in the expose; EBF_RGB_Zm binds genOnOff (z2m dump).
void w6_t6b_awox_eglo() {
    RuntimeContext& ctx = test_ctx();
    struct F { const char* model; std::uint16_t cluster; std::uint8_t cmd; Bytes payload; const char* want; };
    const F frames[] = {
        {"EBF_RGB_Zm", 0x0006, 0x01, {}, "on"},
        {"EBF_RGB_Zm", 0x0006, 0x02, {}, "toggle"},
        {"300686", 0x0006, 0x00, {}, "off"},
        {"300686", 0x0008, 0x02, {0x00, 0x20, 0x0A, 0x00}, "brightness_step_up"},
        {"300686", 0x0008, 0x03, {}, "brightness_stop"},
        {"300686", 0x0300, 0x4B, {0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00}, "color_temperature_move_up"},
    };
    for (const F& f : frames) {
        const PreparedDefinition* d = named(f.model);
        char what[112];
        std::snprintf(what, sizeof what, "w6_t6b awox/eglo: %s %04X/%02X -> action %s (exposed)", f.model, f.cluster, f.cmd, f.want);
        if (!d) { check(false, what); continue; }
        std::vector<std::uint8_t> frame = {0x01, 0x07, f.cmd};
        frame.insert(frame.end(), f.payload.begin(), f.payload.end());
        const auto r = dispatch_zcl(*d, f.cluster, 1, frame, ctx);
        const Expose* e = find_expose(*d, "action");
        bool in = false;
        for (std::size_t i = 0; e && i < e->enum_count; ++i) in = in || std::strcmp(e->enum_values[i], f.want) == 0;
        check(in && r_str(r, "action", f.want), what);
    }
    const PreparedDefinition* ebf = named("EBF_RGB_Zm");
    check(ebf && ebf->bindings_count == 1 && binds(*ebf, 0x0006) && find_expose(*ebf, "color_temp_startup"),
          "w6_t6b awox: EBF_RGB_Zm binds genOnOff only (z2m dump), light exposes kept");
}

// W6-T7a class audit (ruling W6-T4b N-1): a Binary expose is published as Bool. Table-driven decoders of a
// registered definition must not map a Binary-exposed key to words: ZCL attribute rows with a lookup and no
// kZclAttrFlagBool, Tuya datapoints of type Enum.
void w6_t7a_binary_audit() {
    int bad = 0;
    for (const PreparedDefinition* d : registries()) {
        if (!d) continue;
        auto binary = [&](const char* key, std::uint8_t ep_hint) {
            (void)ep_hint;
            for (std::size_t i = 0; key && i < d->exposes_count; ++i)
                if (d->exposes[i].name && d->exposes[i].type == ExposeType::Binary && std::strcmp(d->exposes[i].name, key) == 0)
                    return true;
            return false;
        };
        for (std::uint8_t c = 0; c < d->from_zigbee_count; ++c) {
            const FzConverter* f = d->from_zigbee[c];
            if (!f || !f->user_config) continue;
            if (f->family == FrameFamily::Zcl && f->fn.zcl_fn == &generic::fz_zcl_attr_map) {
                const auto* map = static_cast<const generic::ZclAttrMap*>(f->user_config);
                for (std::uint8_t r = 0; r < map->count; ++r) {
                    const auto& row = map->rows[r];
                    if (row.lookup && row.lookup_count && !(row.flags & generic::kZclAttrFlagBool) && binary(row.key, 0)) {
                        std::printf("  binary-string: %s %s (attr 0x%04X lookup)\n", d->model, row.key, row.attr_id);
                        ++bad;
                    }
                }
            } else if (f->family == FrameFamily::TuyaDp && f->fn.tuya_fn == &tuya::fz_tuya_datapoints) {
                const auto* map = static_cast<const tuya::TuyaDatapointMap*>(f->user_config);
                for (std::uint8_t j = 0; j < map->count; ++j) {
                    const auto& e = map->entries[j];
                    // Bool rows fanned to words (kTuyaDpFlagBoolEnum) publish words too (W6-T7c review m-1).
                    const bool words = (e.type == TuyaDpType::Enum && !(e.flags & tuya::kTuyaDpFlagEnumBool)) ||
                                       (e.type == TuyaDpType::Bool && (e.flags & tuya::kTuyaDpFlagBoolEnum));
                    if (words && e.enum_table && binary(e.out_key, 0)) {
                        std::printf("  binary-string: %s %s (dp %u %s)\n", d->model, e.out_key, unsigned(e.dp_id),
                                    e.type == TuyaDpType::Bool ? "bool" : "enum");
                        ++bad;
                    }
                }
            }
        }
    }
    // The 7 whose z2m expose is binary publish Bool now (below). The rest are keys z2m exposes as an enum (or a
    // per-manufacturer Tuya definition the oracle cannot name) that a generated definition declared Binary: the
    // words are right, the expose type was not. W6-T7c turned the z2m enums into Enum exposes (348 -> 87); the rest are
    // keys z2m exposes as binary (need kTuyaDpFlagEnumBool) or does not have. The count must not grow.
    // W6-T7c2 (T7c review m-1): Bool rows fanned to words (kTuyaDpFlagBoolEnum) are counted too: +16 seen (TYST11
    // frost_protection / child_lock / anti_scaling …, Essentials window_open, HS209Z indicator), Futurehome
    // running_state fixed (Enum) -> 102. W6-T7c2 batch 4: the 67 keys z2m exposes as binary publish Bool -> 35 (left:
    // TV02 heating_stop ×13 — z2m TV02SystemMode writes dp 107 bool / dp 2 enum, a composite; NAS-WV03B weather_delay
    // ×10, V04-Z10T / W04-Z10T keys, R7067 / R7049, ZM16B border, ivdc0kwl window CLOSED / OPENED, robot_vac state).
    char what[128];
    std::snprintf(what, sizeof what, "w6_t7a: Binary exposes decoded to words by a table: %d (ratchet 35, W6-T7c2)", bad);
    check(bad <= 35, what);
    // The 7 keys: decode with the DP type z2m's device sends (enum 0x04, R7067 child_lock bool 0x01, window_detection
    // raw 0x00), and every way a boolean arrives for a write (Bool, Int 1 / 0, "1" / "0", the old words) → the
    // datapoint and raw value z2m sends (fix round 1, I-1 / I-2).
    struct Dec { const char* zm; const char* manu; const char* model; std::uint8_t dp, type, raw; const char* key; bool want; };
    const Dec decs[] = {
        {"TS0601", "_TZE200_nhxzhga5", nullptr, 15, 0x04, 0, "window_open", true},     // ME173 OPEN = 0
        {"TS0601", "_TZE200_nhxzhga5", nullptr, 15, 0x04, 1, "window_open", false},
        {"TS130F", "_TZE20C_xbexmf8h", nullptr, 3, 0x04, 0, "calibration", true},      // ON = 0
        {"TS130F", "_TZE20C_xbexmf8h", nullptr, 14, 0x04, 1, "backlight_mode", false},  // OFF = 1
        {"TS0601", "_TZE284_6fk3gewc", nullptr, 102, 0x04, 0, "rf_remote_control", true},  // PCI E ON = 0
        {nullptr, nullptr, "R7067", 30, 0x01, 1, "child_lock", true},                     // value ? LOCK : UNLOCK
        {nullptr, nullptr, "R7067", 30, 0x01, 0, "child_lock", false},
        {nullptr, nullptr, "R7067", 107, 0x00, 1, "window_detection", true},              // value[0] ? OPEN : CLOSED
        {nullptr, nullptr, "R7067", 107, 0x00, 0, "window_detection", false},
        {nullptr, nullptr, "R7049", 20, 0x04, 0, "alarm", true},                          // {0: true, 1: false}
        {nullptr, nullptr, "R7049", 20, 0x04, 1, "alarm", false},
    };
    for (const Dec& r : decs) {
        const PreparedDefinition* d = r.model ? named(r.model) : resolve(r.zm, r.manu);
        std::snprintf(what, sizeof what, "w6_t7a: %s dp %u type %u %u -> %s %s (Bool)", r.model ? r.model : r.manu,
                      unsigned(r.dp), unsigned(r.type), unsigned(r.raw), r.key, r.want ? "true" : "false");
        if (!d) { check(false, what); continue; }
        const DispatchResult res = tuya_dp(*d, r.dp, r.type, {r.raw});
        const Value* v = res.merged.find(r.key);
        check(v && v->type == ValueType::Bool && v->b == r.want, what);
    }
    struct Wr { const char* zm; const char* manu; const char* model; const char* key; std::uint8_t dp, type, on;
                const char* on_word; const char* off_word; };
    const Wr wrs[] = {
        {"TS130F", "_TZE20C_xbexmf8h", nullptr, "calibration", 3, 0x04, 0, "ON", "OFF"},
        {"TS130F", "_TZE20C_xbexmf8h", nullptr, "backlight_mode", 14, 0x04, 0, "ON", "OFF"},
        {"TS0601", "_TZE284_6fk3gewc", nullptr, "rf_remote_control", 102, 0x04, 0, "ON", "OFF"},
        {nullptr, nullptr, "R7067", "child_lock", 30, 0x01, 1, "LOCK", "UNLOCK"},
        {nullptr, nullptr, "R7049", "alarm", 20, 0x04, 0, "true", "false"},
    };
    auto int_v = [](std::int64_t n) { Value v{}; v.type = ValueType::Int; v.i = n; return v; };
    for (const Wr& w : wrs) {
        const PreparedDefinition* d = w.model ? named(w.model) : resolve(w.zm, w.manu);
        if (!d) { check(false, "w6_t7a: write row resolves"); continue; }
        struct In { Value v; bool b; const char* how; };
        const In ins[] = {{yes(), true, "Bool true"}, {no(), false, "Bool false"}, {int_v(1), true, "Int 1"},
                          {int_v(0), false, "Int 0"}, {num(1), true, "Uint 1"}, {num(0), false, "Uint 0"},
                          {str("1"), true, "\"1\""}, {str("0"), false, "\"0\""}, {str(w.on_word), true, w.on_word},
                          {str(w.off_word), false, w.off_word}};
        for (const In& in : ins) {
            // A plain Bool datapoint (R7067 child_lock) takes only z2m's words as text: "1" / "0" stay refused there,
            // as on every Tuya bool DP (test_tuya_dp_onoff_words); numbers and Bool work.
            if (w.type == 0x01 && in.v.type == ValueType::StringRef && (in.v.str[0] == '1' || in.v.str[0] == '0')) continue;
            RuntimeContext& c = test_ctx();
            const Encoded e = encode(*d, w.key, in.v, c);
            const std::uint8_t raw = in.b ? w.on : static_cast<std::uint8_t>(1 - w.on);
            std::snprintf(what, sizeof what, "w6_t7a: %s write %s %s -> dp %u type %u raw %u", w.model ? w.model : w.manu,
                          w.key, in.how, unsigned(w.dp), unsigned(w.type), unsigned(raw));
            check(e.r.ok && e.bytes.size() == 10 && e.bytes[5] == w.dp && e.bytes[6] == w.type && e.bytes[9] == raw, what);
        }
    }
    // Sber SBDV-00199 / 00200: the endpoint-3 cover binds (z2m binds them only in cover mode) are the optional tail.
    for (const char* m : {"SBDV-00199", "SBDV-00200"}) {
        const PreparedDefinition* d = named(m);
        bool ok = d && d->bindings_optional_count == 2 && d->bindings_count >= 2;
        if (ok) {
            const BindingSpec& a = d->bindings[d->bindings_count - 2];
            const BindingSpec& b = d->bindings[d->bindings_count - 1];
            ok = a.endpoint == 3 && a.cluster_id == 0x0102 && b.endpoint == 3 && b.cluster_id == 0xFCCF;
        }
        std::snprintf(what, sizeof what, "w6_t7a fix1: %s endpoint-3 cover binds optional (last 2 rows)", m);
        check(ok, what);
    }
}

// ══ W6-T7a — command actions (remotes) ═════════════════════════════
// Rows from z2m v26.139.0 itself (zhac-tools parity/sls_2026_12_07/w6t7a/gen.js): the model's `action` values, the
// word z2m's fromZigbee publishes for each real command frame (herdsman parses the bytes), the configure binds
// (endpoint 0 in a definition = every endpoint).
struct T7aList { const char* model; std::vector<const char*> values; };
struct T7aFrame { const char* model; std::uint16_t cluster; std::uint8_t ep; Bytes zcl; const char* want; };
struct T7aBind { const char* model; std::uint8_t ep; std::uint16_t cluster; };
// The rows' checks, shared by W6-T7a and W6-T7b (tag names the slice in each message).
void check_action_rows(std::span<const T7aList> lists, std::span<const T7aFrame> frames, std::span<const T7aBind> bind_rows,
                       const char* tag) {
    char what[200];
    for (const T7aList& l : lists) {
        const PreparedDefinition* d = named(l.model);
        const Expose* e = d ? find_expose(*d, "action") : nullptr;
        bool ok = e && e->type == ExposeType::Enum && e->access == Access::State && e->enum_count == l.values.size();
        for (const char* v : l.values) {
            bool in = false;
            for (std::size_t i = 0; ok && i < e->enum_count; ++i) in = in || std::strcmp(e->enum_values[i], v) == 0;
            ok = ok && in;
        }
        std::snprintf(what, sizeof what, "%s: %s action values = z2m's %zu", tag, l.model, l.values.size());
        check(ok, what);
    }
    for (const T7aFrame& f : frames) {
        const PreparedDefinition* d = named(f.model);
        std::snprintf(what, sizeof what, "%s: %s ep %u %04X frame cmd %02X -> action %s", tag, f.model, unsigned(f.ep), f.cluster,
                      f.zcl.size() > 2 ? f.zcl[(f.zcl[0] & 0x04) ? 4 : 2] : 0, f.want ? f.want : "(none)");
        if (!d) { check(false, what); continue; }
        RuntimeContext& ctx = test_ctx();
        DispatchResult r{};
        if (f.cluster == 0xEF00) {   // a Tuya DP frame: the records after the 2-byte sequence, as the hub parses them
            InboundApsFrame raw{};
            raw.cluster_id = f.cluster; raw.src_endpoint = f.ep; raw.dst_endpoint = 1;
            raw.data = std::span<const std::uint8_t>(f.zcl.data(), f.zcl.size());
            DecodedMessage msg{};
            check(decode_frame(raw, {}, msg) && msg.family == FrameFamily::TuyaDp, "w6_t7a: Tuya frame decodes");
            TuyaDpRecord recs[16];
            std::size_t n = 0;
            if (msg.raw_body.size() >= 2)
                parse_tuya_dp_stream(msg.raw_body.subspan(2), std::span<TuyaDpRecord>(recs, 16), n);
            r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs, n), *d, raw, ctx);
        } else {
            r = dispatch_zcl(*d, f.cluster, f.ep, f.zcl, ctx);
        }
        // want nullptr: z2m publishes no action for this frame, so the hub must not either.
        const bool ok = f.want ? r_str(r, "action", f.want) : r.merged.find("action") == nullptr;
        check(ok, what);
    }
    for (const T7aBind& b : bind_rows) {
        const PreparedDefinition* d = named(b.model);
        bool ok = false;
        for (std::size_t i = 0; d && i < d->bindings_count; ++i)
            ok = ok || (d->bindings[i].cluster_id == b.cluster && (d->bindings[i].endpoint == b.ep || d->bindings[i].endpoint == 0));
        std::snprintf(what, sizeof what, "%s: %s binds %04X on ep %u (z2m configure)", tag, b.model, b.cluster, unsigned(b.ep));
        check(ok, what);
    }
}

void w6_t7a_actions() {
    const T7aList lists[] = {
#include "test_parity_sls_w6_t7a_lists.inc"
    };
    const T7aFrame frames[] = {
#include "test_parity_sls_w6_t7a_frames.inc"
    };
    const T7aBind bind_rows[] = {
#include "test_parity_sls_w6_t7a_binds.inc"
    };
    check_action_rows(lists, frames, bind_rows, "w6_t7a");
    char what[200];
    // The new colour decoders' extra keys, as z2m's command_move_to_hue / move_to_saturation / step_hue publish them.
    if (const PreparedDefinition* eg = named("300686")) {
        RuntimeContext& c1 = test_ctx();
        auto r = dispatch_zcl(*eg, 0x0300, 1, {0x01, 0x01, 0x00, 0x40, 0x00, 0x0A, 0x00}, c1);
        check(r_uint(r, "action_hue", 64) && r_str(r, "action_direction", "decrement") && r_float(r, "action_transition_time", 1.0),
              "w6_t7a: move_to_hue -> action_hue 64, decrement, 1 s");
        RuntimeContext& c2 = test_ctx();
        r = dispatch_zcl(*eg, 0x0300, 1, {0x01, 0x02, 0x03, 0x80, 0x0A, 0x00}, c2);
        check(r_uint(r, "action_saturation", 128) && r_uint(r, "action_transition_time", 10),
              "w6_t7a: move_to_saturation -> action_saturation 128, transition 10 (z2m: unscaled)");
        RuntimeContext& c3 = test_ctx();
        r = dispatch_zcl(*eg, 0x0300, 1, {0x01, 0x03, 0x02, 0x01, 0x10, 0x05}, c3);
        check(r_uint(r, "action_step_size", 16) && r_float(r, "action_transition_time", 0.5),
              "w6_t7a: color_hue_step_up -> step 16, 0.5 s");
        RuntimeContext& c4 = test_ctx();
        r = dispatch_zcl(*eg, 0x0300, 1, {0x01, 0x04, 0x44, 0x01, 0x01, 0x00, 0x0A, 0x00, 0x00, 0x00}, c4);
        check(r_str(r, "action", "color_loop_set") && r_str(r, "action_action", "activate_from_color_loop_start_enhanced_hue") &&
              r_str(r, "action_direction", "decrement") && r_uint(r, "action_time", 10),
              "w6_t7a: color_loop_set -> action_action / direction / time (z2m command_color_loop_set)");
    }
    // Sunricher Pro remotes: action_buttons as JSON text of z2m's list (z2m run on the same frames).
    struct Btn { const char* model; Bytes zcl; const char* want; };
    const Btn btns[] = {
        {"SR-ZG9002K16-Pro", {0x01, 0x31, 0x01, 0x01, 0x80, 0x00, 0x02}, "[\"k16\"]"},
        {"SR-ZG9002KR12-Pro", {0x01, 0x32, 0x01, 0x01, 0x04, 0x01, 0x03}, "[\"k1\",\"k9\"]"},
        {"SR-ZG2836D5-Pro", {0x01, 0x32, 0x01, 0x01, 0x00, 0x10, 0x03}, "[\"center\"]"},
        {"SR-ZG2856-Pro", {0x01, 0x31, 0x01, 0x01, 0x00, 0x08, 0x02}, "[\"k4\"]"},
        // worst case: every bit set (16 names) stays bounded and well-formed
        {"SR-ZG9002KR12-Pro", {0x01, 0x33, 0x01, 0x01, 0xFF, 0xFF, 0x01},
         "[\"k1\",\"k2\",\"k3\",\"k4\",\"k5\",\"k6\",\"k7\",\"k8\",\"knob\",\"k10\",\"k9\",\"k10\",\"k13\",\"k14\",\"k11\",\"k12\"]"},
    };
    for (const Btn& b : btns) {
        const PreparedDefinition* d = named(b.model);
        RuntimeContext& c = test_ctx();
        std::snprintf(what, sizeof what, "w6_t7a: %s action_buttons %s", b.model, b.want);
        check(d && r_str(dispatch_zcl(*d, 0xFF03, 1, b.zcl, c), "action_buttons", b.want), what);
    }
    // Candeo C-ZB-SR5BR ring: z2m keeps the last ring event / direction per endpoint (device scratch here).
    if (const PreparedDefinition* cz = named("C-ZB-SR5BR")) {
        RuntimeStore<1> store{};
        struct Ring { std::uint8_t dir, ev, clicks; const char* want; };
        const Ring seq[] = {{1, 2, 1, nullptr}, {1, 1, 1, "started_rotating_right"}, {1, 3, 1, "continued_rotating_right"},
                            {1, 2, 1, "stopped_rotating_right"}, {2, 1, 3, "started_rotating_left"},
                            {2, 3, 1, "continued_rotating_left"}};
        std::uint8_t tsn = 0x40;
        for (const Ring& s : seq) {
            RuntimeContext& c = test_ctx();
            c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
            const auto r = dispatch_zcl(*cz, 0xFF03, 1, {0x01, tsn++, 0x01, 0x03, s.dir, s.ev, s.clicks}, c);
            std::snprintf(what, sizeof what, "w6_t7a: C-ZB-SR5BR ring dir %u ev %u -> %s", unsigned(s.dir), unsigned(s.ev),
                          s.want ? s.want : "(nothing)");
            check(s.want ? r_str(r, "action", s.want) : r.merged.find("action") == nullptr, what);
        }
    }
}

// W6-T6b Lixee ZiPulses: fzZiPulses (multiplier / divisor / unitOfMeasure) + tzSeMetering, energy from fz.metering.
void w6_t6b_lixee() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t6b_lixee_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t6b_lixee_models.inc"
    };
    check_t5_models(models, "w6_t6b lixee");
    check_t5_rows(rows, "w6_t6b lixee");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = named("ZiPulses");
    if (!d) { check(false, "w6_t6b lixee: ZiPulses resolves"); return; }
    check(r_str(dispatch_zcl(*d, 0x0702, 1, report(0x0300, 0x30, {0x0A}), ctx), "unitOfMeasure", "kPA (absolu)") &&
          encode(*d, "unitOfMeasure", str("kPA (absolu)"), ctx).bytes ==
              std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x03, 0x30, 0x09} &&
          encode(*d, "unitOfMeasure", str("m3"), ctx).bytes == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x03, 0x30, 0x01} &&
          find_expose(*d, "energy") && !find_expose(*d, "power") &&
          dispatch_zcl(*d, 0x0702, 1, report(0x0000, 0x25, {0x10, 0, 0, 0, 0, 0}), ctx).merged.find("energy") != nullptr,
          "w6_t6b lixee: ZiPulses unitOfMeasure decode / write (indexOf), energy via fz.metering");
}

// W6-T6b fix round 1: what the regeneration dropped comes back (C-1 MVR500E-UP cover, C-2 MTV300E-UP brightness,
// I-2 Sber cover-mode binds, I-3 Heiman IAS binds) + M-1 / M-2 / M-6.
bool binds_on(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}
void w6_t6b_fix1() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* mvr = named("MVR500E-UP");
    const PreparedDefinition* mtv = named("MTV300E-UP");
    if (!mvr || !mtv) { check(false, "w6_t6b fix1: Yokis defs"); return; }
    const auto pos = encode(*mvr, "position", num(30), ctx);
    const auto open = encode(*mvr, "state", str("OPEN"), ctx);
    check(exposes_all(mvr, {{"state", Access::StateSet}, {"position", Access::StateSet}}, "MVR500E-UP") &&
          pos.r.ok && pos.r.cluster_id == 0x0102 && pos.bytes == std::vector<std::uint8_t>{0x11, 0x00, 0x05, 70} &&
          open.r.ok && open.bytes == std::vector<std::uint8_t>{0x11, 0x00, 0x00} &&
          t5_num(dispatch_zcl(*mvr, 0x0102, 1, report(0x0008, 0x20, {20}), ctx), "position", 80),
          "w6_t6b fix1: MVR500E-UP cover position / state as z2m (C-1)");
    const auto br = encode(*mtv, "brightness", num(128), ctx);
    check(exposes_all(mtv, {{"state", Access::StateSet}, {"brightness", Access::StateSet}}, "MTV300E-UP") &&
          br.r.ok && br.r.cluster_id == 0x0008 && br.bytes.size() >= 4 && br.bytes[2] == 0x04 && br.bytes[3] == 128 &&
          t5_num(dispatch_zcl(*mtv, 0x0008, 1, report(0x0000, 0x20, {0x40}), ctx), "brightness", 64),
          "w6_t6b fix1: MTV300E-UP brightness moveToLevelWithOnOff + decode (C-2)");
    for (const char* m : {"SBDV-00199", "SBDV-00200"}) {
        const PreparedDefinition* d = named(m);
        check(d && binds_on(*d, 3, 0x0102) && binds_on(*d, 3, 0xFCCF), "w6_t6b fix1: Sber cover endpoint 3 binds (I-2)");
    }
    for (const char* m : {"HS1SA-E", "HS3SA/HS1SA", "HS2SA-EF-3.0", "HS2WL", "HS15A-M"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t6b fix1: %s keeps the ssIasZone bind (I-3)", m);
        check(d && binds_on(*d, 1, 0x0500), what);
    }
    const PreparedDefinition* rc = named("HM1RC-2-E");
    const Expose* a = rc ? find_expose(*rc, "action") : nullptr;
    bool day = false;
    for (std::size_t i = 0; a && i < a->enum_count; ++i) day = day || std::strcmp(a->enum_values[i], "arm_day_zones") == 0;
    check(day, "w6_t6b fix1: HM1RC-2-E action lists arm_day_zones (M-1)");
    const PreparedDefinition* sa = named("HS1SA-E");
    check(sa && r_bool6(dispatch_zcl(*sa, 0x0500, 1, report(0x0002, 0x19, {0x01, 0x01}), ctx), "test", true),
          "w6_t6b fix1: HS1SA-E test from the zoneStatus attribute report (M-2)");
    const PreparedDefinition* fan = named("41ECSFWMZ-VW");
    check(fan && encode(*fan, "fan_state", str("medium"), ctx).bytes ==
                     std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x02},
          "w6_t6b fix1: 41ECSFWMZ-VW fan_state takes a mode word (M-6)");
}

// ══ W6-T7b — DIY / commercial leftovers ══════════════════════════════
// Rows from z2m v26.139.0 itself (zhac-tools parity/sls_2026_12_07/w6t7b/gen.js): action lists / words / binds as
// W6-T7a, plus every other key z2m publishes for a frame (value as JSON text; a Binary expose compares as Bool, z2m's
// "ON" / "OFF" words included).
struct T7bKv { const char* model; std::uint16_t cluster; std::uint8_t ep; Bytes zcl; const char* key; const char* want; };
bool kv_matches(const PreparedDefinition& d, const DispatchResult& r, const T7bKv& k) {
    const Value* v = r.merged.find(k.key);
    if (!v) { std::printf("  %s: nothing\n", k.key); return false; }
    std::string w = k.want;
    const Expose* e = find_expose(d, k.key);
    if (e && e->type == ExposeType::Binary && (w == "\"ON\"" || w == "\"OFF\"")) w = w == "\"ON\"" ? "true" : "false";
    if (w == "true" || w == "false") return v->type == ValueType::Bool && v->b == (w == "true");
    if (!w.empty() && w[0] == '"') {
        const std::string t = w.substr(1, w.size() - 2);
        const bool ok = v->type == ValueType::StringRef && v->str && t == v->str;
        if (!ok) std::printf("  %s: got %s\n", k.key, v->type == ValueType::StringRef && v->str ? v->str : "?");
        return ok;
    }
    return r_num(r, k.key, std::strtod(w.c_str(), nullptr));
}
void check_kv_rows(std::span<const T7bKv> rows, const char* tag) {
    char what[256];
    for (const T7bKv& k : rows) {
        const PreparedDefinition* d = named(k.model);
        std::snprintf(what, sizeof what, "%s: %s ep %u %04X -> %s = %s", tag, k.model, unsigned(k.ep), k.cluster, k.key, k.want);
        if (!d) { check(false, what); continue; }
        RuntimeContext& ctx = test_ctx();
        check(kv_matches(*d, dispatch_zcl(*d, k.cluster, k.ep, k.zcl, ctx), k), what);
    }
}
void w6_t7b_rows() {
    const T7aList lists[] = {
#include "test_parity_sls_w6_t7b_lists.inc"
    };
    const T7aFrame frames[] = {
#include "test_parity_sls_w6_t7b_frames.inc"
    };
    const T7aBind bind_rows[] = {
#include "test_parity_sls_w6_t7b_binds.inc"
    };
    const T7bKv kv[] = {
#include "test_parity_sls_w6_t7b_kv.inc"
    };
    check_action_rows(lists, frames, bind_rows, "w6_t7b");
    check_kv_rows(kv, "w6_t7b");
}
// SlackyDiy settings rows (gen_full from z2m's run) and the remotes' / relays' exposes beside `action`.
void w6_t7b_slacky() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t7b_slacky_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t7b_slacky_models.inc"
    };
    check_t5_models(models, "w6_t7b slacky");
    check_t5_rows(rows, "w6_t7b slacky");
}

// Bacchus: settings rows from z2m's run, and the hand writers (binaryWithOnOffCommand, timeHHMM) with z2m's frames.
void w6_t7b_bacchus() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t7b_bacchus_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t7b_bacchus_models.inc"
    };
    check_t5_models(models, "w6_t7b bacchus");
    check_t5_rows(rows, "w6_t7b bacchus");
    const PreparedDefinition* ps = named("Presence_Sensor_v2");
    const PreparedDefinition* ws = named("Water_Station");
    if (!ps || !ws) { check(false, "w6_t7b bacchus: defs registered"); return; }
    RuntimeContext& c1 = test_ctx();
    // z2m str_min_to_time("08:20") = 30000 s, genTime dstStart (uint32).
    check(bytes_are(encode(*ps, "min_time", str("08:20"), c1), {0x10, 0x00, 0x02, 0x03, 0x00, 0x23, 0x30, 0x75, 0x00, 0x00},
                    "min_time"), "w6_t7b bacchus: min_time 08:20 -> dstStart 30000");
    RuntimeContext& c2 = test_ctx();
    check(bytes_are(encode(*ps, "max_time", str("23:59"), c2), {0x10, 0x00, 0x02, 0x04, 0x00, 0x23, 0x44, 0x51, 0x01, 0x00},
                    "max_time"), "w6_t7b bacchus: max_time 23:59 -> dstEnd 86340");
    RuntimeContext& c3 = test_ctx();
    check(!encode(*ps, "min_time", str("8:20"), c3).r.ok, "w6_t7b bacchus: min_time 8:20 refused (z2m: NaN)");
    // binaryWithOnOffCommand: the command (lower-cased word), then onOff read back.
    RuntimeContext& c4 = test_ctx();
    const Encoded on = encode(*ps, "sensor", str("ON"), c4);
    check(bytes_are(on, {0x01, 0x00, 0x01}, "sensor") && on.r.cluster_id == 0x0006 && c4.read_back.count == 1 &&
              c4.read_back.cluster[0] == 0x0006 && c4.read_back.attr[0] == 0x0000,
          "w6_t7b bacchus: sensor ON -> genOnOff on + onOff read-back");
    RuntimeContext& c5 = test_ctx();
    check(bytes_are(encode(*ws, "pump_all", str("toggle"), c5), {0x01, 0x00, 0x02}, "pump_all"),
          "w6_t7b bacchus: pump_all toggle -> genOnOff toggle");
    RuntimeContext& c6 = test_ctx();
    check(bytes_are(encode(*ws, "beeper", yes(), c6), {0x01, 0x00, 0x01}, "beeper"), "w6_t7b bacchus: beeper true -> on");
    RuntimeContext& c7 = test_ctx();
    check(!encode(*ws, "pump_1", str("blink"), c7).r.ok, "w6_t7b bacchus: pump_1 blink refused (z2m validateValue)");
}

// EDFLab: the ZCL timestamp text follows the hub's clock offset (z2m: the process time zone).
void w6_t7b_edflab() {
    const PreparedDefinition* d = named("ZIGBEE_ERL");
    if (!d) { check(false, "w6_t7b edflab: def registered"); return; }
    RuntimeContext& ctx = test_ctx();
    ctx.wall_clock = t6b_clock_utc1;
    // genTime time 818000000 = 2025-12-02 14:13:20 UTC
    const auto r = dispatch_zcl(*d, 0x000A, 1, {0x18, 0x01, 0x0A, 0x00, 0x00, 0xE2, 0x80, 0xB0, 0xC1, 0x30}, ctx);
    check(r_uint(r, "time", 818000000) && r_str(r, "time_text", "2025-12-02 15:13:20"), "w6_t7b edflab: time_text in local time (UTC+1)");
    char buf[24];
    using namespace ::zhc::generic;
    check(format_hour_minute(86399, buf) == 5 && std::strcmp(buf, "23:59") == 0, "w6_t7b: 86399 s -> 23:59");
    check(format_hour_minute(90000, buf) == 5 && std::strcmp(buf, "01:00") == 0, "w6_t7b: 25 h -> 01:00 (day wraps)");
    check(std::strcmp((format_zcl_utc(0xFFFFFFFFull, 0, buf), buf), "not_set") == 0, "w6_t7b: 0xFFFFFFFF -> not_set");
    check(std::strcmp((format_zcl_utc(1, -7200, buf), buf), "1999-12-31 22:00:01") == 0, "w6_t7b: negative offset crosses the year");
    check(std::strcmp((format_hex64(~0ull, buf), buf), "0xffffffffffffffff") == 0, "w6_t7b: hex64 worst case");
    // A label longer than the decoder's buffer is cut, not overflowed (255 bytes; a long string, since a short one's
    // 0xFF length is the non-value since fix round 1).
    std::vector<std::uint8_t> f = {0x18, 0x02, 0x0A, 0x06, 0x01, 0x44, 0xFF, 0x00};
    f.insert(f.end(), 255, 'x');
    RuntimeContext& c2 = test_ctx();
    const auto v_res = dispatch_zcl(*d, 0x070D, 1, f, c2);   // kept alive: v points into it
    const Value* v = v_res.merged.find("current_tariff_label");
    check(v && v->type == ValueType::StringRef && v->str && std::strlen(v->str) == 63, "w6_t7b edflab: 255-byte label cut to 63");
}

// MiCASAGasCounter gas_counter_set: herdsman's frame for a UINT48 write with code 0x8888 (z2m m.numeric SET).
void w6_t7b_micasa() {
    const PreparedDefinition* d = named("MiCASAGasCounter");
    if (!d) { check(false, "w6_t7b micasa: def registered"); return; }
    RuntimeContext& c1 = test_ctx();
    check(bytes_are(encode(*d, "gas_counter_set", num(0x123456789ABCull), c1),
                    {0x14, 0x88, 0x88, 0x00, 0x02, 0x00, 0xF0, 0x25, 0xBC, 0x9A, 0x78, 0x56, 0x34, 0x12}, "gas_counter_set"),
          "w6_t7b micasa: gas_counter_set 0x123456789ABC -> uint48 write, code 0x8888");
    RuntimeContext& c2 = test_ctx();
    check(bytes_are(encode(*d, "gas_counter_set", num(0xFFFFFFFFFFFFull), c2),
                    {0x14, 0x88, 0x88, 0x00, 0x02, 0x00, 0xF0, 0x25, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, "gas max"),
          "w6_t7b micasa: 2^48-1 (z2m valueMax) written");
    RuntimeContext& c3 = test_ctx();
    check(!encode(*d, "gas_counter_set", num(0x1000000000000ull), c3).r.ok, "w6_t7b micasa: 2^48 refused (herdsman: out of uint48)");
    RuntimeContext& c4 = test_ctx();
    check(!encode(*d, "gas_counter_set", real(1.5f), c4).r.ok, "w6_t7b micasa: 1.5 refused (not a whole number)");
    RuntimeContext& c5 = test_ctx();
    check(find_expose(*d, "battery_low") && find_expose(*d, "gas_counter_set") &&
              find_expose(*d, "gas_counter_set")->access == Access::Set &&
              r_bool6(dispatch_zcl(*d, 0x0001, 1, {0x18, 0x01, 0x0A, 0x3E, 0x00, 0x1B, 0x01, 0x00, 0x00, 0x00}, c5), "battery_low", true),
          "w6_t7b micasa: battery_low from batteryAlarmState, gas_counter_set SET-only");
}

// HaloSmartLabs: the room write and the hush / test_cycle commands as z2m sends them (endpoint 4, code 0x1201).
void w6_t7b_halo() {
    const PreparedDefinition* d = named("HALO");
    if (!d) { check(false, "w6_t7b halo: def registered"); return; }
    RuntimeContext& c1 = test_ctx();
    const Encoded room = encode(*d, "room", str("office"), c1);
    check(bytes_are(room, {0x14, 0x01, 0x12, 0x00, 0x02, 0x02, 0x00, 0x30, 0x0D}, "room"), "w6_t7b halo: room office -> 0xFD00 attr 2 = 0x0D");
    RuntimeContext& c2 = test_ctx();
    check(bytes_are(encode(*d, "hush", str("start"), c2), {0x15, 0x01, 0x12, 0x00, 0x01, 0x00}, "hush"),
          "w6_t7b halo: hush start -> haloHush {value 0}");
    RuntimeContext& c3 = test_ctx();
    check(bytes_are(encode(*d, "test_cycle", str("Cancel"), c3), {0x15, 0x01, 0x12, 0x00, 0x00, 0x00}, "test_cycle"),
          "w6_t7b halo: test_cycle Cancel -> haloTest {value 0} (z2m lower-cases)");
    RuntimeContext& c4 = test_ctx();
    check(!encode(*d, "hush", str("pause"), c4).r.ok, "w6_t7b halo: hush pause refused");
    const TzConverter* rt = nullptr;
    for (std::size_t i = 0; i < d->to_zigbee_count; ++i) if (d->to_zigbee[i] && d->to_zigbee[i]->key && std::strcmp(d->to_zigbee[i]->key, "room") == 0) rt = d->to_zigbee[i];
    check(rt && rt->endpoint == 4 && rt->cluster_id == 0xFD00, "w6_t7b halo: room written on endpoint 4");
}

// W6-T7b fix round 1: ZG-101K retransmit dedup (z2m hasAlreadyProcessedMessage): the library's Tuya action slot.
RuntimeStore<4> g_fix1_store{};
std::uint32_t g_fix1_ms = 0;
std::uint32_t fix1_now() { return g_fix1_ms; }
// Returns the result itself: `action` points into it, so the caller reads it before the full expression ends.
DispatchResult zg101k_action(const PreparedDefinition& d, std::uint8_t tsn, std::uint8_t cmd, std::initializer_list<std::uint8_t> body,
                             std::uint32_t at_ms) {
    std::vector<std::uint8_t> f = {0x01, tsn, cmd};
    f.insert(f.end(), body.begin(), body.end());
    RuntimeContext& ctx = test_ctx();
    ctx.device_index = 1;
    ctx.store = &g_fix1_store;
    ctx.store_get = &decltype(g_fix1_store)::get;
    ctx.now_ms = fix1_now;
    g_fix1_ms = at_ms;
    return dispatch_zcl(d, 0x0006, 1, f, ctx);
}
bool action_is(const Value* v, const char* want) { return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0; }
void w6_t7b_fix1_zg101k() {
    const PreparedDefinition* d = named("ZG-101K");
    if (!d) { check(false, "w6_t7b fix1: ZG-101K registered"); return; }
    g_fix1_store = {};
    check(action_is(zg101k_action(*d, 5, 0xFD, {0x00}, 1000).merged.find("action"), "single"), "w6_t7b fix1: ZG-101K tsn 5 single");
    check(!zg101k_action(*d, 5, 0xFD, {0x00}, 1500).merged.find("action"), "w6_t7b fix1: ZG-101K same tsn within 10 s -> nothing");
    check(action_is(zg101k_action(*d, 6, 0xFD, {0x01}, 1600).merged.find("action"), "double"), "w6_t7b fix1: ZG-101K new tsn -> double");
    check(action_is(zg101k_action(*d, 7, 0x01, {}, 1700).merged.find("action"), "on"), "w6_t7b fix1: ZG-101K on");
    check(!zg101k_action(*d, 7, 0x01, {}, 1800).merged.find("action"), "w6_t7b fix1: ZG-101K on retransmit -> nothing");
    check(action_is(zg101k_action(*d, 8, 0x00, {}, 1900).merged.find("action"), "off"), "w6_t7b fix1: ZG-101K off");
    check(action_is(zg101k_action(*d, 9, 0xFC, {0x01}, 2000).merged.find("action"), "rotate_left"), "w6_t7b fix1: ZG-101K rotate_left");
    check(!zg101k_action(*d, 10, 0x02, {}, 2100).merged.find("action"), "w6_t7b fix1: ZG-101K toggle publishes nothing (z2m)");
    check(!zg101k_action(*d, 9, 0xFC, {0x01}, 3000).merged.find("action"), "w6_t7b fix1: ZG-101K same tsn 1 s later -> nothing (z2m 10 s, W6-H)");
    check(action_is(zg101k_action(*d, 9, 0xFC, {0x01}, 12100).merged.find("action"), "rotate_left"), "w6_t7b fix1: ZG-101K same tsn after 10 s -> again");
}

// W6-T7b fix round 1: worst-case frames for the text decoders, the 0xFF string length, Bacchus 1 / 0, HALO co_ppm.
void w6_t7b_fix1() {
    using namespace ::zhc::generic;
    const PreparedDefinition* erl = named("ZIGBEE_ERL");
    const PreparedDefinition* ws = named("Water_Station");
    const PreparedDefinition* ps = named("Presence_Sensor_v2");
    const PreparedDefinition* halo = named("HALO");
    const PreparedDefinition* halop = named("HALO+");
    if (!erl || !ws || !ps || !halo || !halop) { check(false, "w6_t7b fix1: defs registered"); return; }
    // I-1: genTime time typed uint64 / uint48: no number and no text (z2m's type is uint32), no read past buf.
    const std::vector<std::vector<std::uint8_t>> wide = {
        {0x18, 0x01, 0x0A, 0x00, 0x00, 0x27, 0xF0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F},   // INT64_MAX - 15
        {0x18, 0x01, 0x0A, 0x00, 0x00, 0x27, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},   // 2^64 - 1
        {0x18, 0x01, 0x0A, 0x00, 0x00, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},               // 2^40 (uint48)
        {0x18, 0x01, 0x0A, 0x00, 0x00, 0x2F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F},   // INT64_MAX (int64)
    };
    for (const auto& f : wide) {
        RuntimeContext& ctx = test_ctx();
        ctx.wall_clock = t6b_clock_utc1;
        const auto r = dispatch_zcl(*erl, 0x000A, 1, f, ctx);
        check(!r.merged.find("time") && !r.merged.find("time_text"), "w6_t7b fix1: a > 32-bit time publishes nothing");
    }
    char buf[24];
    check(format_zcl_utc(0x7FFFFFFFFFFFFFF0ull, 3600, buf) == 0 && buf[0] == '\0', "w6_t7b fix1: format_zcl_utc refuses > uint32");
    check(format_zcl_utc(0xFFFFFFFEull, 50400, buf) == 19, "w6_t7b fix1: largest uint32 + 14 h formats in 19 bytes");
    // m-7: a cut text ends on a UTF-8 character boundary (62 x + "é" = 64 bytes -> 62 x).
    std::vector<std::uint8_t> u = {0x18, 0x02, 0x0A, 0x06, 0x01, 0x44, 64, 0x00};
    u.insert(u.end(), 62, 'x');
    u.push_back(0xC3); u.push_back(0xA9);
    RuntimeContext& c1 = test_ctx();
    const auto lbl_res = dispatch_zcl(*erl, 0x070D, 1, u, c1);   // kept alive: lbl points into it
    const Value* lbl = lbl_res.merged.find("current_tariff_label");
    check(lbl && lbl->type == ValueType::StringRef && lbl->str && std::strlen(lbl->str) == 62,
          "w6_t7b fix1: a cut label drops the split UTF-8 character");
    // m-5: a 0xFF / 0xFFFF string length is the non-value (herdsman: empty) and the frame goes on.
    Value v{};
    const std::uint8_t ff[] = {0xFF};
    const std::uint8_t ffff[] = {0xFF, 0xFF};
    check(parse_zcl_value(ff, 0x42, v) == 1 && v.type == ValueType::BytesRef && v.bytes.empty(), "w6_t7b fix1: char string 0xFF -> empty, 1 byte");
    check(parse_zcl_value(ffff, 0x44, v) == 2 && v.type == ValueType::BytesRef && v.bytes.empty(), "w6_t7b fix1: long string 0xFFFF -> empty, 2 bytes");
    RuntimeContext& c2 = test_ctx();
    check(r_uint(dispatch_zcl(*erl, 0x070D, 1, {0x18, 0x04, 0x0A, 0x06, 0x01, 0x41, 0xFF, 0x04, 0x01, 0xE2, 0xD0, 0xAF, 0xAB, 0x2E}, c2),
                 "peak_start_time", 783003600),
          "w6_t7b fix1: the attribute after a 0xFF-length label still decodes");
    // I-2: the Bacchus switches take 1 / 0 (HA, rules, Lua) and "1" / "0" / "true" / "false".
    struct In { const PreparedDefinition* d; const char* key; Value v; std::uint8_t cmd; const char* what; };
    Value i1{}; i1.type = ValueType::Int; i1.i = 1;
    Value i0{}; i0.type = ValueType::Int; i0.i = 0;
    const In ins[] = {
        {ws, "pump_1", i1, 1, "pump_1 Int 1 -> on"}, {ws, "pump_2", i0, 0, "pump_2 Int 0 -> off"},
        {ws, "pump_3", num(1), 1, "pump_3 Uint 1 -> on"}, {ws, "pump_all", num(0), 0, "pump_all Uint 0 -> off"},
        {ws, "beeper", str("1"), 1, "beeper \"1\" -> on"}, {ws, "beeper", str("false"), 0, "beeper \"false\" -> off"},
        {ps, "sensor", i1, 1, "sensor Int 1 -> on"}, {ps, "sensor", str("TRUE"), 1, "sensor \"TRUE\" -> on"},
    };
    char what[96];
    for (const In& in : ins) {
        RuntimeContext& ctx = test_ctx();
        std::snprintf(what, sizeof what, "w6_t7b fix1: %s", in.what);
        const Encoded e = encode(*in.d, in.key, in.v, ctx);
        check(bytes_are(e, {0x01, 0x00, in.cmd}, in.what) && ctx.read_back.count == 1, what);
    }
    RuntimeContext& c3 = test_ctx();
    check(!encode(*ws, "pump_1", num(2), c3).r.ok, "w6_t7b fix1: pump_1 Uint 2 refused");
    // m-4: HALO / HALO+ co_ppm reporting as z2m (10 s / 1 h / 1, code 0x1201, endpoint 4).
    for (const PreparedDefinition* d : {halo, halop}) {
        bool ok = false;
        for (std::size_t i = 0; i < d->reports_count; ++i) {
            const ReportingSpec& r = d->reports[i];
            if (r.endpoint == 4 && r.cluster_id == 0xFD02 && r.attr_id == 0x0002 && r.attr_type == 0x29 && r.min_interval == 10 &&
                r.max_interval == 3600 && r.reportable_change == 1 && r.manufacturer_code == 0x1201)
                ok = true;
        }
        check(ok, d == halo ? "w6_t7b fix1: HALO co_ppm reporting" : "w6_t7b fix1: HALO+ co_ppm reporting");
    }
}

// ══ W6-T7b2 — the T7b leftovers ══════════════════════════════════════
// Slacky Smoke / ZG-222ZA: m.iasZoneAlarm as z2m — zoneStatus from the command and the attribute, only the listed
// zoneAttributes (ZG-222ZA: alarm_1 + battery_low, no tamper; Smoke: alarm_1 + tamper + battery_low).
void w6_t7b2_slacky_ias() {
    const PreparedDefinition* wl = named("ZG-222ZA-z-SlD");
    const PreparedDefinition* sm = named("Smoke Sensor TLSR8258");
    if (!wl || !sm) { check(false, "w6_t7b2 slacky: defs registered"); return; }
    RuntimeContext& c1 = test_ctx();
    const auto r1 = dispatch_zcl(*wl, 0x0500, 1, {0x19, 0x01, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00}, c1);
    check(r_bool6(r1, "water_leak", true) && r_bool6(r1, "battery_low", true) && !r1.merged.find("tamper"),
          "w6_t7b2 slacky: ZG-222ZA status change 0x000D -> water_leak, battery_low, no tamper");
    RuntimeContext& c2 = test_ctx();
    const auto r2 = dispatch_zcl(*wl, 0x0500, 1, report(0x0002, 0x19, {0x01, 0x00}), c2);
    check(r_bool6(r2, "water_leak", true) && r_bool6(r2, "battery_low", false), "w6_t7b2 slacky: ZG-222ZA zoneStatus report");
    RuntimeContext& c3 = test_ctx();
    const auto r3 = dispatch_zcl(*sm, 0x0500, 1, report(0x0002, 0x19, {0x05, 0x00}), c3);
    check(r_bool6(r3, "smoke", true) && r_bool6(r3, "tamper", true) && r_bool6(r3, "battery_low", false),
          "w6_t7b2 slacky: Smoke zoneStatus report 0x0005 -> smoke, tamper");
}

// Shelly 1 Mini / 1PM Mini Gen4: input actions and switch_type_sw1 from endpoint 2 (z2m fzLocal one_switch_input_*).
void w6_t7b2_shelly() {
    for (const char* m : {"S4SW-001X8EU", "S4SW-001P8EU"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7b2 shelly: %s", m);
        if (!d) { check(false, what); continue; }
        RuntimeContext& c1 = test_ctx();
        RuntimeContext& c2 = test_ctx();
        RuntimeContext& c3 = test_ctx();
        RuntimeContext& c4 = test_ctx();
        const auto on2 = dispatch_zcl(*d, 0x0006, 2, {0x01, 0x01, 0x01}, c1);
        const auto on1 = dispatch_zcl(*d, 0x0006, 1, {0x01, 0x02, 0x01}, c2);
        const auto sc = dispatch_zcl(*d, 0x0005, 2, {0x01, 0x03, 0x05, 0x00, 0x00, 0x02}, c3);
        const auto st = dispatch_zcl(*d, 0x0007, 2, report(0x0000, 0x30, {0x01}), c4);
        check(exposes_all(d, {{"action", Access::State}, {"switch_type_sw1", Access::StateSet}, {"state", Access::StateSet}}, m) &&
                  r_str(on2, "action", "input_1_on") && !on1.merged.find("action") && r_str(sc, "action", "input_1_double") &&
                  r_str(st, "switch_type_sw1", "momentary") && binds(*d, 0x0005) && reads(*d, 0x0007, 0x0000) &&
                  has_report(*d, 0x0006, 0x0000),
              what);
    }
}

// Pushok POK001 / 012 / 017 / 020: the vendor rows (single floats on genAnalog*, multistate lookups, IAS bits, the
// pok020Thermostat extras), values and write frames from z2m's converters + herdsman's encoding.
void w6_t7b2_pushok() {
    const PreparedDefinition* p1 = named("POK001");
    const PreparedDefinition* p12 = named("POK012");
    const PreparedDefinition* p17 = named("POK017");
    const PreparedDefinition* p20 = named("POK020");
    if (!p1 || !p12 || !p17 || !p20) { check(false, "w6_t7b2 pushok: defs registered"); return; }
    auto rx = [](const PreparedDefinition& d, std::uint16_t cl, const std::vector<std::uint8_t>& f) {
        RuntimeContext& ctx = test_ctx();
        return dispatch_zcl(d, cl, 1, f, ctx);
    };
    auto tx = [](const PreparedDefinition& d, const char* key, const Value& v) {
        RuntimeContext& ctx = test_ctx();
        return encode(d, key, v, ctx);
    };
    // POK001
    check(exposes_all(p1, {{"battery_low", Access::State}, {"end_lag", Access::StateSet}, {"offline_action", Access::StateSet}}, "POK001"),
          "w6_t7b2 pushok: POK001 exposes");
    check(r_str(rx(*p1, 0x000D, report_float(0x0055, 4.0f)), "offline_action", "CLOSE"), "w6_t7b2 pushok: POK001 offline_action 4.0 -> CLOSE");
    const Encoded oa = tx(*p1, "offline_action", str("OPEN"));
    check(bytes_are(oa, {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x00, 0x00, 0xA0, 0x40}, "offline_action") && oa.r.cluster_id == 0x000D,
          "w6_t7b2 pushok: POK001 offline_action OPEN -> genAnalogOutput presentValue 5.0");
    // W6-H2 (H7 = z2m): getFromLookup tries the word as given, lower and upper case — "open" writes OPEN.
    check(bytes_are(tx(*p1, "offline_action", str("open")), {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x00, 0x00, 0xA0, 0x40}, "offline_action"),
          "w6_t7b2 pushok: POK001 offline_action open -> OPEN (z2m tries upper case)");
    check(r_num(rx(*p1, 0x000E, report_float(0x0055, 7.0f)), "end_lag", 7), "w6_t7b2 pushok: POK001 end_lag 7");
    const Encoded el = tx(*p1, "end_lag", num(3));
    check(bytes_are(el, {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x00, 0x00, 0x40, 0x40}, "end_lag") && el.r.cluster_id == 0x000E,
          "w6_t7b2 pushok: POK001 end_lag 3 -> genAnalogValue presentValue 3.0");
    check(tx(*p1, "end_lag", num(16)).r.ok, "w6_t7b2 pushok: POK001 end_lag 16 written (z2m: no valueMax check on a write)");
    check(r_bool6(rx(*p1, 0x0001, {0x18, 0x01, 0x0A, 0x3E, 0x00, 0x1B, 0x01, 0x00, 0x00, 0x00}), "battery_low", true),
          "w6_t7b2 pushok: POK001 battery_low from batteryAlarmState");
    // POK012
    check(r_str(rx(*p12, 0x0012, report(0x0055, 0x21, {0x02, 0x00})), "battery_state", "full"), "w6_t7b2 pushok: POK012 battery_state 2 -> full");
    const auto ias = rx(*p12, 0x0500, report(0x0002, 0x19, {0x80, 0x02}));
    check(r_bool6(ias, "ac_status", true) && r_bool6(ias, "battery_defect", true) && !ias.merged.find("tamper") &&
              !ias.merged.find("battery_low"),
          "w6_t7b2 pushok: POK012 zoneStatus 0x0280 -> ac_status, battery_defect only");
    // POK017
    check(r_str(rx(*p17, 0x0013, report(0x0055, 0x21, {0x03, 0x00})), "thermostat_preset", "level_3") &&
              r_str(rx(*p17, 0x0012, report(0x0055, 0x21, {0x04, 0x00})), "status", "middle"),
          "w6_t7b2 pushok: POK017 thermostat_preset / status decode");
    const Encoded tp = tx(*p17, "thermostat_preset", str("level_9"));
    check(bytes_are(tp, {0x10, 0x00, 0x02, 0x55, 0x00, 0x21, 0x09, 0x00}, "thermostat_preset") && tp.r.cluster_id == 0x0013,
          "w6_t7b2 pushok: POK017 thermostat_preset level_9 -> genMultistateOutput 9");
    // POK020
    check(r_num(rx(*p20, 0x000C, report_float(0x006A, 12.34f)), "rod_zero_position", 12.3) &&
              r_num(rx(*p20, 0x000C, report_float(0x0055, 25.06f)), "rod_length", 25.1) &&
              r_num(rx(*p20, 0x000D, report_float(0x0055, 45.5f)), "rod_position", 45.5) &&
              r_num(rx(*p20, 0x000E, report_float(0x0055, 21.24f)), "external_temperature", 21.2),
          "w6_t7b2 pushok: POK020 rod / external_temperature floats, precision 1");
    const Encoded rp = tx(*p20, "rod_position", real(45.5f));
    check(bytes_are(rp, {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x00, 0x00, 0x36, 0x42}, "rod_position") && rp.r.cluster_id == 0x000D,
          "w6_t7b2 pushok: POK020 rod_position 45.5 -> genAnalogOutput");
    check(tx(*p20, "rod_position", num(101)).r.ok, "w6_t7b2 pushok: POK020 rod_position 101 written (z2m: float, no range)");
    const Encoded et = tx(*p20, "external_temperature", real(-10.5f));
    check(bytes_are(et, {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x00, 0x00, 0x28, 0xC1}, "external_temperature") && et.r.cluster_id == 0x000E,
          "w6_t7b2 pushok: POK020 external_temperature -10.5 -> genAnalogValue");
    check(r_str(rx(*p20, 0x0013, report(0x0055, 0x21, {0x01, 0x00})), "control_preset", "moderate") &&
              bytes_are(tx(*p20, "control_preset", str("aggressive")), {0x10, 0x00, 0x02, 0x55, 0x00, 0x21, 0x02, 0x00}, "control_preset"),
          "w6_t7b2 pushok: POK020 control_preset");
    const auto th = rx(*p20, 0x0201, {0x18, 0x01, 0x0A, 0x1A, 0x00, 0x18, 0x03, 0x1D, 0x00, 0x18, 0x02});
    check(r_str(th, "sensor_source", "external") && r_str(th, "alarm", "calibration_error_p0"),
          "w6_t7b2 pushok: POK020 remoteSensing 3 -> external, alarmMask 2 -> calibration_error_p0");
    check(bytes_are(tx(*p20, "sensor_source", str("external")), {0x10, 0x00, 0x02, 0x1A, 0x00, 0x18, 0x01}, "sensor_source"),
          "w6_t7b2 pushok: POK020 sensor_source external -> remoteSensing 1");
}

// CustomDevicesDiy MULTI- / QUAD-ZIG-SW (button actions, battery formula, switch_type per button), FanBee speed,
// m5NanoC6 colour.
void w6_t7b2_custom_diy() {
    for (const char* m : {"MULTI-ZIG-SW", "QUAD-ZIG-SW"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7b2 custom_diy: %s", m);
        if (!d) { check(false, what); continue; }
        RuntimeContext& c1 = test_ctx();
        RuntimeContext& c2 = test_ctx();
        RuntimeContext& c3 = test_ctx();
        RuntimeContext& c4 = test_ctx();
        const auto act = dispatch_zcl(*d, 0x0012, 3, report(0x0055, 0x21, {0x02, 0x00}), c1);
        const auto rel = dispatch_zcl(*d, 0x0012, 5, report(0x0055, 0x21, {0x00, 0x00}), c2);
        const auto st = dispatch_zcl(*d, 0x0007, 4, report(0x0000, 0x30, {0x02}), c3);
        const auto bat = dispatch_zcl(*d, 0x0001, 1, report(0x0020, 0x20, {26}), c4);
        RuntimeContext& c5 = test_ctx();
        const Encoded w = encode(*d, "switch_type_1", str("multi-click"), c5);
        RuntimeContext& c6 = test_ctx();
        check(exposes_all(d, {{"switch_type_1_button_1", Access::StateSet}, {"switch_type_4_button_4", Access::StateSet},
                              {"action", Access::State}, {"battery", Access::State}, {"voltage", Access::State}}, m) &&
                  r_str(act, "action", "button_2_double") && r_str(rel, "action", "button_4_release") &&
                  r_str(st, "switch_type_3_button_3", "multi-click") && r_num(bat, "voltage", 2600) && r_num(bat, "battery", 50) &&
                  bytes_are(w, {0x10, 0x00, 0x02, 0x00, 0x00, 0x30, 0x02}, "switch_type_1") && w.r.cluster_id == 0x0007 &&
                  !encode(*d, "switch_type_2", str("toggle"), c6).r.ok,
              what);
    }
    const PreparedDefinition* fan = named("FanBee");
    const PreparedDefinition* m5 = named("m5NanoC6");
    if (!fan || !m5) { check(false, "w6_t7b2 custom_diy: FanBee / m5NanoC6 registered"); return; }
    RuntimeContext& c1 = test_ctx();
    RuntimeContext& c2 = test_ctx();
    RuntimeContext& c3 = test_ctx();
    const Encoded sp = encode(*fan, "speed", num(128), c2);
    check(exposes_all(fan, {{"speed", Access::StateSet}}, "FanBee") && !find_expose(*fan, "fan_mode") &&
              r_num(dispatch_zcl(*fan, 0x0008, 1, report(0x0000, 0x20, {0x80}), c1), "speed", 128) &&
              bytes_are(sp, {0x01, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00}, "speed") && sp.r.cluster_id == 0x0008 &&
              !encode(*fan, "speed", num(256), c3).r.ok,
          "w6_t7b2 custom_diy: FanBee speed = genLevelCtrl currentLevel / moveToLevel");
    RuntimeContext& c4 = test_ctx();
    const auto col = dispatch_zcl(*m5, 0x0300, 1, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x20, 0x7F, 0x01, 0x00, 0x20, 0xFE}, c4);
    RuntimeContext& c5 = test_ctx();
    check(exposes_all(m5, {{"hue", Access::StateSet}, {"saturation", Access::StateSet}, {"color_x", Access::StateSet},
                           {"effect", Access::Set}}, "m5NanoC6") &&
              col.merged.find("hue") != nullptr && col.merged.find("saturation") != nullptr &&
              encode(*m5, "effect", str("colorloop"), c5).r.ok,
          "w6_t7b2 custom_diy: m5NanoC6 colour decode + effect");
}

// Sber SBDV-00202 / 00205: bitmap16 attributes split into z2m's Bool keys (code 0x152F frames).
void w6_t7b2_sber() {
    const PreparedDefinition* s2 = named("SBDV-00202");
    const PreparedDefinition* s5 = named("SBDV-00205");
    if (!s2 || !s5) { check(false, "w6_t7b2 sber: defs registered"); return; }
    RuntimeContext& c1 = test_ctx();
    RuntimeContext& c2 = test_ctx();
    RuntimeContext& c3 = test_ctx();
    const auto e2 = dispatch_zcl(*s2, 0xFCCF, 1, {0x1C, 0x2F, 0x15, 0x01, 0x0A, 0x01, 0x30, 0x19, 0x05, 0x00}, c1);
    check(r_bool6(e2, "emergency_overvoltage", true) && r_bool6(e2, "emergency_undervoltage", false) &&
              r_bool6(e2, "emergency_overcurrent", true) && r_bool6(e2, "emergency_overheat", false),
          "w6_t7b2 sber: SBDV-00202 emergencyShutoffState 0x0005");
    const auto e5 = dispatch_zcl(*s5, 0xFCCF, 1, {0x1C, 0x2F, 0x15, 0x01, 0x0A, 0x01, 0x30, 0x19, 0x14, 0x00}, c2);
    check(r_bool6(e5, "emergency_overcurrent", true) && r_bool6(e5, "emergency_overheat", false) &&
              r_bool6(e5, "emergency_no_load", true) && !e5.merged.find("emergency_overvoltage"),
          "w6_t7b2 sber: SBDV-00205 emergencyShutoffState 0x0014 (v2 bits only)");
    const auto t5 = dispatch_zcl(*s5, 0x0201, 1,
                                 {0x1C, 0x2F, 0x15, 0x01, 0x0A, 0x02, 0x41, 0x19, 0x06, 0x00, 0x03, 0x41, 0x19, 0x0A, 0x00}, c3);
    check(r_bool6(t5, "sensor_error_remote_disconnected", false) && r_bool6(t5, "sensor_error_local_disconnected", true) &&
              r_bool6(t5, "sensor_error_short_circuit", true) && r_bool6(t5, "status_heat_inefficient", false) &&
              r_bool6(t5, "status_antifrost", true) && r_bool6(t5, "status_invalid_time", true),
          "w6_t7b2 sber: SBDV-00205 sensor error 0x0006 / event status 0x000A");
    check(exposes_all(s5, {{"emergency_no_load", Access::State}, {"status_invalid_time", Access::State}}, "SBDV-00205") &&
              exposes_all(s2, {{"emergency_overvoltage", Access::State}}, "SBDV-00202"),
          "w6_t7b2 sber: flag exposes");
    RuntimeContext& c4 = test_ctx();
    RuntimeContext& c5 = test_ctx();
    check(r_str(dispatch_zcl(*s5, 0x0204, 1, report(0x0001, 0x30, {0x01}), c4), "keypad_lockout", "lock1") &&
              bytes_are(encode(*s5, "keypad_lockout", str("lock1"), c5), {0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, "keypad_lockout"),
          "w6_t7b2 sber: SBDV-00205 keypad_lockout (hvacUserInterfaceCfg keypadLockout)");
}

// SlackyDiy TS0001_power energy_reset: energyResetExtend's custom seMetering command 0x80, no payload.
void w6_t7b2_energy_reset() {
    const PreparedDefinition* d = named("TS0001_power-SlD");
    if (!d) { check(false, "w6_t7b2 energy_reset: def registered"); return; }
    RuntimeContext& c1 = test_ctx();
    RuntimeContext& c2 = test_ctx();
    const Encoded e = encode(*d, "energy_reset", str("reset"), c1);
    check(access_is(*d, "energy_reset", Access::Set) && bytes_are(e, {0x01, 0x00, 0x80}, "energy_reset") && e.r.cluster_id == 0x0702 &&
              !encode(*d, "energy_reset", str("now"), c2).r.ok,
          "w6_t7b2 energy_reset: TS0001_power reset -> seMetering 0x80");
}

// MiCASAGasCounter gas: fz.gas_metering = currentSummDelivered x multiplier / divisor (2 decimals) as `gas`.
void w6_t7b2_micasa_gas() {
    const PreparedDefinition* d = named("MiCASAGasCounter");
    if (!d) { check(false, "w6_t7b2 micasa: def registered"); return; }
    RuntimeContext& c1 = test_ctx();
    // multiplier 1 (0x0301 uint24), divisor 1000 (0x0302 uint24), currentSummDelivered 123456 (uint48)
    const auto r = dispatch_zcl(*d, 0x0702, 1, {0x18, 0x01, 0x0A, 0x01, 0x03, 0x22, 0x01, 0x00, 0x00, 0x02, 0x03, 0x22, 0xE8, 0x03, 0x00,
                                               0x00, 0x00, 0x25, 0x40, 0xE2, 0x01, 0x00, 0x00, 0x00}, c1);
    check(access_is(*d, "gas", Access::State) && r_num(r, "gas", 123.46) && !r.merged.find("energy"),
          "w6_t7b2 micasa: currentSummDelivered 123456 / 1000 -> gas 123.46, no energy");
}

// W6-T7c batch 1: keys z2m exposes as an enum that a generated definition declared Binary (w6t7a audit class
// z2m:enum) → Enum with z2m's values and access. Rows from z2m's run (w6t7c/binenum.py).
struct T7cEnum { const char* zm; const char* manu; const char* model; const char* key; int access; const char* values; };
void w6_t7c_binary_enums() {
    const T7cEnum rows[] = {
#include "test_parity_sls_w6_t7c_enums.inc"
    };
    for (const T7cEnum& r : rows) {
        const PreparedDefinition* d = resolve(r.zm, r.manu);
        char what[200];
        std::snprintf(what, sizeof what, "w6_t7c enums: %s/%s %s enum [%s] access %d", r.model, r.manu, r.key, r.values, r.access);
        const Expose* e = is(d, r.model) ? find_expose(*d, r.key) : nullptr;
        std::string got;
        for (std::size_t i = 0; e && i < e->enum_count; ++i) got += (i ? "|" : "") + std::string(e->enum_values[i]);
        const Access want_a = r.access == 3 ? Access::StateSet : r.access == 2 ? Access::Set : Access::State;
        check(e && e->type == ExposeType::Enum && e->access == want_a && got == r.values, what);
    }
    // Decoder words z2m publishes (tuya.valueConverterBasic.lookup): CZF02 dp 2 {button: 0, switch: 1};
    // tubularMotorDirection dp 5 {normal: 0, reversed: 1}.
    const PreparedDefinition* czf = resolve("TS0601", "_TZE284_gw05grph");
    check(czf && r_str(tuya_dp(*czf, 2, 0x04, {0x01}), "mode", "switch"), "w6_t7c enums: CZF02 dp 2 = 1 -> mode switch");
    const PreparedDefinition* zm = resolve("TS0601", "_TZE200_1vxgqfba");
    check(zm && r_str(tuya_dp(*zm, 5, 0x04, {0x01}), "motor_direction", "reversed"), "w6_t7c enums: ZM25R1 dp 5 = 1 -> reversed");
    // Lincukoo vibration sensor dp 3: tvc.batteryState {low: 0, medium: 1, high: 2}.
    const PreparedDefinition* vib = resolve("TS0601", "_TZE284_aghfucwi");
    check(vib && r_str(tuya_dp(*vib, 3, 0x04, {0x01}), "battery_state", "medium"), "w6_t7c enums: V04-Z10T dp 3 = 1 -> medium");
}

// W6-T7b2 fix round 1 (w6_t7b2-review.md m-1 / m-2 / m-3), done in W6-T7c.
void w6_t7c_t7b2_fix1() {
    // m-1: emergencyShutoffState has no per-attribute manufacturerCode in sber.ts; herdsman resolves it with the
    // 0x152F code, another code or none.
    const PreparedDefinition* s2 = named("SBDV-00202");
    const PreparedDefinition* s5 = named("SBDV-00205");
    if (!s2 || !s5) { check(false, "w6_t7c t7b2 m-1: Sber defs"); return; }
    const std::vector<std::vector<std::uint8_t>> heads = { {0x1C, 0x2F, 0x15, 0x01}, {0x1C, 0x34, 0x12, 0x01}, {0x18, 0x01} };
    for (const auto& h : heads) {
        std::vector<std::uint8_t> f2 = h, f5 = h;
        for (std::uint8_t b : {0x0A, 0x01, 0x30, 0x19, 0x05, 0x00}) f2.push_back(b);
        for (std::uint8_t b : {0x0A, 0x01, 0x30, 0x19, 0x14, 0x00}) f5.push_back(b);
        RuntimeContext& c1 = test_ctx();
        const auto e2 = dispatch_zcl(*s2, 0xFCCF, 1, f2, c1);
        RuntimeContext& c2 = test_ctx();
        const auto e5 = dispatch_zcl(*s5, 0xFCCF, 1, f5, c2);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7c t7b2 m-1: Sber emergencyShutoffState decodes with frame control 0x%02X code %02X%02X",
                      h[0], h.size() > 2 ? h[2] : 0, h.size() > 2 ? h[1] : 0);
        check(r_bool6(e2, "emergency_overvoltage", true) && r_bool6(e2, "emergency_overcurrent", true) &&
                  r_bool6(e5, "emergency_overcurrent", true) && r_bool6(e5, "emergency_no_load", true), what);
    }
    // m-2: m.numeric precision 1 on the write (precisionRound(value, 1)): 45.55 -> 45.6, 21.37 -> 21.4.
    const PreparedDefinition* p20 = named("POK020");
    RuntimeContext& ctx = test_ctx();
    if (p20) {
        bytes_are(encode(*p20, "rod_position", real(45.55f), ctx), {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x66, 0x66, 0x36, 0x42},
                  "w6_t7c t7b2 m-2: POK020 rod_position 45.55 -> 45.6");
        bytes_are(encode(*p20, "external_temperature", real(21.37f), ctx), {0x10, 0x00, 0x02, 0x55, 0x00, 0x39, 0x33, 0x33, 0xAB, 0x41},
                  "w6_t7c t7b2 m-2: POK020 external_temperature 21.37 -> 21.4");
        check(!encode(*p20, "control_preset", num(3), ctx).r.ok && encode(*p20, "control_preset", str("aggressive"), ctx).r.ok,
              "w6_t7c t7b2 m-3: POK020 control_preset 3 refused (0..2)");
    } else check(false, "w6_t7c t7b2 m-2: POK020");
    // m-3: numbers outside the lookup / herdsman's max are refused instead of being sent raw or truncated.
    for (const char* m : {"MULTI-ZIG-SW", "QUAD-ZIG-SW"}) {
        const PreparedDefinition* d = named(m);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7c t7b2 m-3: %s switch_type 5 / 256 refused, multi-click sent", m);
        check(d && !encode(*d, "switch_type_1", num(5), ctx).r.ok && !encode(*d, "switch_type_1", num(256), ctx).r.ok &&
                  encode(*d, "switch_type_1", str("multi-click"), ctx).r.ok, what);
    }
    const PreparedDefinition* p17 = named("POK017");
    check(p17 && !encode(*p17, "thermostat_preset", num(12), ctx).r.ok && encode(*p17, "thermostat_preset", str("level_9"), ctx).r.ok,
          "w6_t7c t7b2 m-3: POK017 thermostat_preset 12 refused");
    const PreparedDefinition* p1 = named("POK001");
    check(p1 && !encode(*p1, "offline_action", num(99), ctx).r.ok && !encode(*p1, "offline_action", num(0), ctx).r.ok &&
              encode(*p1, "offline_action", str("OPEN"), ctx).r.ok,
          "w6_t7c t7b2 m-3: POK001 offline_action 99 / 0 refused (no such label value)");
}

// W6-T7c batch 6: W6-T7a review deferrals m-6 / m-7.
void w6_t7c_t7a_deferred() {
    RuntimeContext& ctx = test_ctx();
    // m-7: command_color_loop_set publishes action_update_flags as an object of four booleans.
    const PreparedDefinition* eg = named("300686");
    const auto r = eg ? dispatch_zcl(*eg, 0x0300, 1, {0x01, 0x39, 0x44, 0x05, 0x01, 0x00, 0x0A, 0x00, 0x00, 0x00}, ctx) : DispatchResult{};
    const std::string want = std::string(1, '\x1D') + "{\"action\":true,\"direction\":false,\"time\":true,\"start_hue\":false}";
    check(r_str(r, "action", "color_loop_set") && r_str(r, "action_update_flags", want.c_str()),
          "w6_t7c t7a m-7: colorLoopSet updateflags 0x05 -> action_update_flags {action, time}");
    // m-6: 929003711201 binds what z2m's configure dump binds: genOnOff + 0xFC00.
    const PreparedDefinition* hue = named("929003711201");
    check(hue && hue->bindings_count == 2 && binds(*hue, 0x0006) && binds(*hue, 0xFC00),
          "w6_t7c t7a m-6: 929003711201 binds genOnOff + 0xFC00 only (z2m dump)");
}

// W6-T7c batch 4: per-device ledger fixes.
void w6_t7c_ledger() {
    RuntimeContext& ctx = test_ctx();
    // Perenio PEHWE20 switch_type: tzPerenio.switch_type writes genMultistateValue (0x0014), not 0x0012.
    const PreparedDefinition* per = named("PEHWE20");
    const Encoded pw = per ? encode(*per, "switch_type", str("maintained_toggle"), ctx) : Encoded{};
    check(pw.r.ok && pw.r.cluster_id == 0x0014 && pw.bytes.size() == 8 && pw.bytes[3] == 0x55 && pw.bytes[5] == 0x21 && pw.bytes[6] == 0xCC && pw.bytes[7] == 0x00,
          "w6_t7c ledger: PEHWE20 switch_type maintained_toggle -> genMultistateValue 0x0014 presentValue 0x00CC");
    // LYAI-14 (TS0049 _TZ3290_ixd9mvv4): m.onOff -> tz.on_off writes genOnOff.
    const PreparedDefinition* ly = resolve("TS0049", "_TZ3290_ixd9mvv4");
    const Encoded lw = ly ? encode(*ly, "state", str("ON"), ctx) : Encoded{};
    check(lw.r.ok && lw.r.cluster_id == 0x0006, "w6_t7c ledger: LYAI-14 state ON -> genOnOff on");
    // TYZGTH1CH-D1RF (TS000F _TZ3218_7fiyo3kv): tuyaOnOff({powerOutageMemory}) + dpChildLock 0x6f + dpTemperature 0x66
    // (scale 10) + dpHumidity 0x67 + calibration / sensitivity scale 10 + manual_mode enum dp 0x65.
    const PreparedDefinition* th = resolve("TS000F", "_TZ3218_7fiyo3kv");
    if (!th) { check(false, "w6_t7c ledger: TYZGTH1CH-D1RF resolves"); return; }
    check(r_str(dispatch_zcl(*th, 0x0006, 1, report(0x8002, 0x30, {0x02}), ctx), "power_outage_memory", "restore"),
          "w6_t7c ledger: TYZGTH1CH-D1RF 0x8002 = 2 -> power_outage_memory restore");
    check(encode(*th, "power_outage_memory", str("on"), ctx).r.ok, "w6_t7c ledger: TYZGTH1CH-D1RF power_outage_memory write");
    check(r_num(tuya_dp(*th, 102, 0x02, {0x00, 0x00, 0x00, 0xE7}), "temperature", 23.1) &&
              r_num(tuya_dp(*th, 103, 0x02, {0x00, 0x00, 0x00, 0x2D}), "humidity", 45) &&
              r_bool6(tuya_dp(*th, 111, 0x01, {0x01}), "child_lock", true) &&
              r_num(tuya_dp(*th, 108, 0x02, {0xFF, 0xFF, 0xFF, 0xF1}), "temperature_calibration", -1.5) &&
              r_num(tuya_dp(*th, 113, 0x02, {0x00, 0x00, 0x00, 0x05}), "temperature_sensitivity", 0.5) &&
              r_bool6(tuya_dp(*th, 101, 0x04, {0x01}), "manual_mode", true),
          "w6_t7c ledger: TYZGTH1CH-D1RF datapoints temperature / humidity / child_lock / calibration / sensitivity / manual_mode");
    {   // meta tuyaSendCommand "sendData": command 0x04 (W6-T7c review I-3).
        auto f = tuya_frame({101, 0x04, 0x00, 0x01, 0x01});
        f[2] = 0x04;
        bytes_are(encode(*th, "manual_mode", yes(), ctx), f, "w6_t7c ledger: TYZGTH1CH-D1RF manual_mode ON -> dp 101 enum 1 (sendData)");
    }
}

// W6-T7c batch 3: model names as z2m (ruling W5-T3) and the renamed definitions' z2m surface.
void w6_t7c_renames() {
    RuntimeContext& ctx = test_ctx();
    // Namron 4566700 (Edge Dimmer; zigbeeModel 4512782 / 4512781 / 4566700 / 4566701).
    for (const char* zm : {"4512782", "4512781", "4566700", "4566701"}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7c renames: zigbeeModel %s -> Namron 4566700", zm);
        check(is(resolve(zm, "NAMRON AS"), "4566700"), what);
    }
    const PreparedDefinition* nam = named("4566700");
    check(nam && exposes_all(nam, {{"min_brightness", Access::StateSet}, {"max_brightness", Access::StateSet},
                                   {"dimming_speed", Access::StateSet}, {"move_rate_zigbee", Access::StateSet},
                                   {"transition_time_physical", Access::StateSet}, {"move_rate_physical", Access::StateSet},
                                   {"screen_on_time", Access::StateSet}, {"display_brightness", Access::StateSet}}, "4566700"),
          "w6_t7c renames: 4566700 genLevelCtrl settings (m.numeric / m.enumLookup, access ALL)");
    if (nam) {
        const auto r = dispatch_zcl(*nam, 0x0008, 1, {0x18, 0x01, 0x0A, 0x00, 0xA0, 0x20, 0x0A, 0x01, 0xA0, 0x20, 0x1E}, ctx);
        check(r_num(r, "min_brightness", 10) && r_str(r, "screen_on_time", "30s"), "w6_t7c renames: 4566700 0xA000 10 / 0xA001 30 -> 10 %, 30s");
        bytes_are(encode(*nam, "max_brightness", num(80), ctx), {0x10, 0x00, 0x02, 0x03, 0xA0, 0x20, 0x50}, "w6_t7c renames: 4566700 max_brightness 80 -> 0xA003");
        bytes_are(encode(*nam, "screen_on_time", str("60s"), ctx), {0x10, 0x00, 0x02, 0x01, 0xA0, 0x20, 0x3C}, "w6_t7c renames: 4566700 screen_on_time 60s -> 0xA001 60");
        check(!encode(*nam, "max_brightness", num(40), ctx).r.ok && !encode(*nam, "dimming_speed", num(31), ctx).r.ok,
              "w6_t7c renames: 4566700 max_brightness 40 / dimming_speed 31 refused (valueMin / valueMax)");
    }
    // AduroSmart 83839 (was 81998): ONOFF_METER_RELAY.
    check(is(resolve("ONOFF_METER_RELAY", "AduroSmart ERIA"), "83839") && !named("81998"), "w6_t7c renames: ONOFF_METER_RELAY -> AduroSmart 83839");
    // AduroSmart 81855: dimmableLight() = m.light({powerOnBehavior: false}) (effect) + onOffReporting (bind genOnOff).
    const PreparedDefinition* adu = resolve("BDP3001", "AduroSmart ERIA");
    const Expose* eff = is(adu, "81855") ? find_expose(*adu, "effect") : nullptr;
    check(eff && eff->type == ExposeType::Enum && eff->access == Access::Set && adu->bindings_count == 1 && binds(*adu, 0x0006) &&
              encode(*adu, "effect", str("blink"), ctx).r.ok,
          "w6_t7c renames: 81855 effect (enum, set), binds genOnOff only (z2m dump)");
}

// W6-T7c batch 2: definitions that exposed nothing although z2m exposes keys (plan W6-T7 zero-expose list).
void w6_t7c_zero_expose() {
    RuntimeContext& ctx = test_ctx();
    // SNTZ009: legacy tuya_water_leak, dataPoints.waterLeak = 101.
    const PreparedDefinition* leak = named("SNTZ009");
    check(leak && access_is(*leak, "water_leak", Access::State) && find_expose(*leak, "water_leak")->type == ExposeType::Binary &&
          r_bool6(tuya_dp(*leak, 101, 0x01, {0x01}), "water_leak", true),
          "w6_t7c zero: SNTZ009 water_leak (binary, state) <- dp 101 bool");
    // TS0222: fz.battery + legacy TS0222 (dp 2 illuminance, dp 4 battery) + m.illuminance (lux formula).
    const PreparedDefinition* lux = resolve("TS0222", "_TYZB01_4mdqxxnn");
    check(is(lux, "TS0222") && access_is(*lux, "battery", Access::State) && access_is(*lux, "illuminance", Access::State),
          "w6_t7c zero: TS0222 battery + illuminance (state)");
    if (is(lux, "TS0222")) {
        check(r_num(tuya_dp(*lux, 2, 0x02, {0x00, 0x00, 0x01, 0x2C}), "illuminance", 300), "w6_t7c zero: TS0222 dp 2 = 300 -> illuminance 300");
        check(r_num(tuya_dp(*lux, 4, 0x02, {0x00, 0x00, 0x00, 0x57}), "battery", 87), "w6_t7c zero: TS0222 dp 4 = 87 -> battery 87");
        check(r_num(dispatch_zcl(*lux, 0x0400, 1, report(0x0000, 0x21, {0x11, 0x27}), ctx), "illuminance", 10),
              "w6_t7c zero: TS0222 measuredValue 10001 -> illuminance 10 lx");
        check(r_num(dispatch_zcl(*lux, 0x0001, 1, report(0x0021, 0x20, {0xC8}), ctx), "battery", 100),
              "w6_t7c zero: TS0222 batteryPercentageRemaining 200 -> battery 100");
    }
    // SM0001: tuyaOnOff() — fz.on_off + tuyaFz.power_on_behavior_1 (genOnOff 0x8002 {off, on, previous}).
    const PreparedDefinition* sw = named("SM0001");
    const Expose* pob = sw ? find_expose(*sw, "power_on_behavior") : nullptr;
    check(sw && access_is(*sw, "state", Access::StateSet) && pob && pob->type == ExposeType::Enum && pob->access == Access::StateSet &&
          pob->enum_count == 3 && binds(*sw, 0x0006), "w6_t7c zero: SM0001 state + power_on_behavior, binds genOnOff");
    if (sw) {
        check(r_str(dispatch_zcl(*sw, 0x0006, 1, report(0x8002, 0x30, {0x02}), ctx), "power_on_behavior", "previous"),
              "w6_t7c zero: SM0001 0x8002 = 2 -> previous");
        check(r_bool6(dispatch_zcl(*sw, 0x0006, 1, report(0x0000, 0x10, {0x01}), ctx), "state", true) ||
              r_str(dispatch_zcl(*sw, 0x0006, 1, report(0x0000, 0x10, {0x01}), ctx), "state", "ON"), "w6_t7c zero: SM0001 onOff 1 -> state");
        bytes_are(encode(*sw, "power_on_behavior", str("on"), ctx), {0x10, 0x00, 0x02, 0x02, 0x80, 0x30, 0x01},
                  "w6_t7c zero: SM0001 power_on_behavior on -> write 0x8002 enum8 1");
    }
    // gq8b1uv: legacy tuya_dimmer (dp 1 state, dp 3 level 10..1000 -> brightness 0..254 + level) and
    // tuya_dimmer_state / tuya_dimmer_level (brightness 0..254 -> dp 3 0..1000).
    const PreparedDefinition* dim = named("gq8b1uv");
    check(dim && access_is(*dim, "state", Access::StateSet) && access_is(*dim, "brightness", Access::StateSet) &&
          binds(*dim, 0x0006) && binds(*dim, 0x0008), "w6_t7c zero: gq8b1uv state + brightness, binds genOnOff / genLevelCtrl");
    if (dim) {
        const DispatchResult r = tuya_dp(*dim, 3, 0x02, {0x00, 0x00, 0x01, 0xF4});
        check(r_num(r, "brightness", 126) && r_num(r, "level", 500), "w6_t7c zero: gq8b1uv dp 3 = 500 -> brightness 126 (round(490*254/990)), level 500");
        check(r_bool6(tuya_dp(*dim, 1, 0x01, {0x00}), "state", false), "w6_t7c zero: gq8b1uv dp 1 = 0 -> state off");
        bytes_are(encode(*dim, "brightness", num(127), ctx), tuya_frame({3, 0x02, 0x00, 0x04, 0x00, 0x00, 0x01, 0xF4}),
                  "w6_t7c zero: gq8b1uv brightness 127 -> dp 3 = 500");
        bytes_are(encode(*dim, "state", str("ON"), ctx), tuya_frame({1, 0x01, 0x00, 0x01, 0x01}), "w6_t7c zero: gq8b1uv state ON -> dp 1 true");
        check(!encode(*dim, "brightness", num(255), ctx).r.ok, "w6_t7c zero: gq8b1uv brightness 255 refused (z2m 0..254)");
    }
    // E1746 / ZREL: m.identify() + m.linkQuality({reporting: true}) (bind genBasic, report zclVersion).
    for (const char* model : {"E1746", "ZREL"}) {
        const PreparedDefinition* d = named(model);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7c zero: %s identify (enum, set) + genBasic bind", model);
        const Expose* id = d ? find_expose(*d, "identify") : nullptr;
        check(id && id->type == ExposeType::Enum && id->access == Access::Set && binds(*d, 0x0000) &&
              encode(*d, "identify", str("identify"), ctx).r.ok, what);
    }
}

// W6-T7c2 batch 1: the W3 tail (Lidl led_control kept state, red-fix tuyaLight defs, KES-606US-L1, per-endpoint
// settings).
void w6_t7c2_w3_tail() {
    const PreparedDefinition* lidl = resolve("TS0505B", "_TZ3210_iystcadi");
    if (!is(lidl, "14149505L/14149506L_2")) { check(false, "w6_t7c2 w3: Lidl light bar resolves"); return; }
    auto rig = [](RuntimeStore<1>& store) -> RuntimeContext& {
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
        return c;
    };
    {   // W3-T3 M3: an xy write (generic red-fix writer) puts the light in colour mode, so the next dim is the colour
        // command (z2m meta.state color_mode xy != color_temp), not moveToLevel.
        RuntimeStore<1> store{};
        RuntimeContext& c = rig(store);
        encode(*lidl, "color_temp", num(300), c);
        const Encoded xy = encode(*lidl, "color_xy", str("0.701,0.299"), c);
        const Encoded b = encode(*lidl, "brightness", num(50), c);
        check(xy.r.ok && xy.r.cluster_id == 0x0300 && b.r.ok && b.r.cluster_id == 0x0300 && b.bytes.size() == 8 && b.bytes[2] == 0x06 &&
                  b.bytes[7] == 50,
              "w6_t7c2 w3: Lidl color_temp, then color_xy, then brightness 50 -> colour command 0x06 (kept mode colour)");
    }
    {   // W3-T3 M1: kept brightness 0 counts as 100 (z2m globalStore brightness || 100).
        RuntimeStore<1> store{};
        RuntimeContext& c = rig(store);
        encode(*lidl, "brightness", num(0), c);
        const Encoded hs = encode(*lidl, "color_hs", str("120,100"), c);
        check(hs.r.ok && hs.bytes.size() == 8 && hs.bytes[7] == 100, "w6_t7c2 w3: Lidl kept brightness 0 -> colour write at 100");
    }
    {   // W3-T3 M2: a genLevelCtrl currentLevel report refreshes the kept brightness.
        RuntimeStore<1> store{};
        RuntimeContext& c = rig(store);
        encode(*lidl, "color_hs", str("0,100"), c);
        dispatch_zcl(*lidl, 0x0008, 1, report(0x0000, 0x20, {0x32}), c);
        const Encoded hs = encode(*lidl, "color_hs", str("120,100"), c);
        check(hs.r.ok && hs.bytes.size() == 8 && hs.bytes[7] == 0x32, "w6_t7c2 w3: Lidl currentLevel report 50 -> next colour write at 50");
    }
    // Red-fix tuyaLight definitions (were state / battery / voltage stubs).
    RuntimeContext& ctx = test_ctx();
    struct Light { const PreparedDefinition* d; const char* model; bool hs; };
    const Light lights[] = {
        {resolve("TS0504B", "_TZ3210_sroezl0s"), "14153806L", false},
        {resolve("TS0505B", "_TZ3000_lxw3zcdk"), "HG08633", true},
        {named("CK-BL702-AL-01"), "CK-BL702-AL-01", false},
    };
    for (const Light& l : lights) {
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7c2 w3: %s tuyaLight exposes (state, brightness, color_temp, xy, effect, dnd, cpob)", l.model);
        const bool ok = is(l.d, l.model) &&
            exposes_all(l.d, {{"state", Access::StateSet}, {"brightness", Access::StateSet}, {"color_temp", Access::StateSet},
                              {"color_x", Access::StateSet}, {"color_y", Access::StateSet}, {"effect", Access::Set},
                              {"do_not_disturb", Access::StateSet}, {"color_power_on_behavior", Access::StateSet}}, l.model) &&
            !find_expose(*l.d, "battery") && !find_expose(*l.d, "voltage") &&
            (!l.hs || exposes_all(l.d, {{"hue", Access::StateSet}, {"saturation", Access::StateSet}}, l.model));
        check(ok, what);
        if (!is(l.d, l.model)) continue;
        const Encoded xy = encode(*l.d, "color_xy", str("0.701,0.299"), ctx);
        std::snprintf(what, sizeof what, "w6_t7c2 w3: %s color_xy 0.701,0.299 -> red-fixed moveToColor", l.model);
        check(xy.r.ok && xy.r.cluster_id == 0x0300 && xy.bytes.size() == 11 && xy.bytes[2] == 0x07 && xy.bytes[3] == 0x5A &&
                  xy.bytes[4] == 0xB3 && xy.bytes[5] == 0x9F && xy.bytes[6] == 0x4C, what);
    }
    if (const PreparedDefinition* ck = named("CK-BL702-AL-01")) {
        const Expose* ct = find_expose(*ck, "color_temp");
        const Expose* pob = find_expose(*ck, "power_on_behavior");
        check(ct && ct->value_min == 142 && ct->value_max == 500 && pob && pob->enum_count == 4 && ck->bindings_count == 0,
              "w6_t7c2 w3: CK-BL702-AL-01 color_temp 142..500, power_on_behavior (4 values), no binds (z2m dump)");
        check(encode(*ck, "brightness", num(100), ctx).r.cluster_id == 0x0008 &&
                  r_str(dispatch_zcl(*ck, 0x0006, 1, report(0x4003, 0x30, {0xFF}), ctx), "power_on_behavior", "previous"),
              "w6_t7c2 w3: CK-BL702-AL-01 brightness -> genLevelCtrl, startUpOnOff 0xFF -> previous");
    }
    // KES-606US-L1: tuya.tz.power_on_behavior_2 (manuSpecificTuya3 0xD010 {off 0, on 1, previous 2}) wins over m.onOff's.
    if (const PreparedDefinition* kes = named("KES-606US-L1")) {
        const Expose* pob = find_expose(*kes, "power_on_behavior");
        check(pob && pob->enum_count == 4, "w6_t7c2 w3: KES-606US-L1 power_on_behavior lists m.onOff's 4 values");
        const Encoded w = encode(*kes, "power_on_behavior", str("previous"), ctx);
        check(w.r.ok && w.r.cluster_id == 0xE001 && w.bytes.size() == 7 && w.bytes[3] == 0x10 && w.bytes[4] == 0xD0 && w.bytes[5] == 0x30 &&
                  w.bytes[6] == 0x02, "w6_t7c2 w3: KES-606US-L1 power_on_behavior previous -> manuSpecificTuya3 0xD010 = 2");
        check(!encode(*kes, "power_on_behavior", str("toggle"), ctx).r.ok, "w6_t7c2 w3: KES-606US-L1 power_on_behavior toggle refused (z2m lookup)");
        check(r_str(dispatch_zcl(*kes, 0xE001, 1, report(0xD010, 0x30, {0x01}), ctx), "power_on_behavior", "on"),
              "w6_t7c2 w3: KES-606US-L1 0xE001 0xD010 = 1 -> on");
    } else check(false, "w6_t7c2 w3: KES-606US-L1");
    // L&S 756200030: endpoint names 11..14 as z2m, per-endpoint color_temp_startup / power_on_behavior / effect.
    if (const PreparedDefinition* ls = named("756200030")) {
        check(exposes_all(ls, {{"state_11", Access::StateSet}, {"brightness_14", Access::StateSet}, {"color_temp_12", Access::StateSet},
                               {"color_temp_startup_13", Access::StateSet}, {"power_on_behavior_11", Access::StateSet},
                               {"effect_14", Access::Set}}, "756200030") &&
                  !find_expose(*ls, "state_l11") && ls->bindings_count == 0,
              "w6_t7c2 w3: 756200030 per-endpoint keys _11.._14 (z2m names), no binds (z2m dump)");
        check(r_str(dispatch_zcl(*ls, 0x0006, 12, report(0x4003, 0x30, {0x01}), ctx), "power_on_behavior_12", "on"),
              "w6_t7c2 w3: 756200030 startUpOnOff 1 on endpoint 12 -> power_on_behavior_12 on");
    } else check(false, "w6_t7c2 w3: 756200030");
    // Dresden FLS-PP: deviceEndpoints {rgb: 10, white: 11}, m.light per endpoint.
    if (const PreparedDefinition* fls = named("FLS-PP")) {
        check(exposes_all(fls, {{"state_rgb", Access::StateSet}, {"color_x_white", Access::StateSet}, {"color_temp_startup_rgb", Access::StateSet},
                                {"power_on_behavior_white", Access::StateSet}, {"effect_rgb", Access::Set}}, "FLS-PP") &&
                  !find_expose(*fls, "state") && fls->bindings_count == 0,
              "w6_t7c2 w3: FLS-PP per-endpoint rgb / white keys, no binds (z2m dump)");
        check(r_bool6(dispatch_zcl(*fls, 0x0006, 11, report(0x0000, 0x10, {0x01}), ctx), "state_white", true) ||
                  r_str(dispatch_zcl(*fls, 0x0006, 11, report(0x0000, 0x10, {0x01}), ctx), "state_white", "ON"),
              "w6_t7c2 w3: FLS-PP onOff on endpoint 11 -> state_white");
    } else check(false, "w6_t7c2 w3: FLS-PP");
    // Moes SR-ZS: tuyaOnOff l1..l3 (powerOnBehavior2, switchMode) + scene buttons + tuyaLedIndicator.
    if (const PreparedDefinition* sr = named("SR-ZS")) {
        check(exposes_all(sr, {{"state_l1", Access::StateSet}, {"state_l3", Access::StateSet}, {"power_on_behavior_l2", Access::StateSet},
                               {"switch_mode_l3", Access::StateSet}, {"backlight_mode", Access::StateSet}, {"action", Access::State}}, "SR-ZS") &&
                  !find_expose(*sr, "state"),
              "w6_t7c2 w3: SR-ZS per-gang state / power_on_behavior / switch_mode, backlight_mode, action");
        check(r_str(dispatch_zcl(*sr, 0x0006, 2, {0x11, 0x05, 0xFD, 0x00}, ctx), "action", "button_2_down"),
              "w6_t7c2 w3: SR-ZS commandTuyaAction value 0 on endpoint 2 -> button_2_down");
        check(r_str(dispatch_zcl(*sr, 0xE001, 3, report(0xD010, 0x30, {0x02}), ctx), "power_on_behavior_l3", "previous"),
              "w6_t7c2 w3: SR-ZS 0xE001 0xD010 = 2 on endpoint 3 -> power_on_behavior_l3 previous");
        bytes_are(encode(*sr, "backlight_mode", str("inverted"), ctx), {0x10, 0x00, 0x02, 0x01, 0x80, 0x30, 0x02},
                  "w6_t7c2 w3: SR-ZS backlight_mode inverted -> genOnOff 0x8001 = 2");
        bytes_are(encode(*sr, "switch_mode", str("scene"), ctx), {0x10, 0x00, 0x02, 0x20, 0xD0, 0x30, 0x01},
                  "w6_t7c2 w3: SR-ZS switch_mode scene -> manuSpecificTuya3 0xD020 = 1");
    } else check(false, "w6_t7c2 w3: SR-ZS");
}

// W6-T7c2: T7c fix round 1 (w6_t7c-review.md I-1..I-3, m-1, m-4, m-6, m-10).
void w6_t7c_fix1() {
    RuntimeContext& ctx = test_ctx();
    auto sd = [](std::initializer_list<std::uint8_t> dps) { auto f = tuya_frame(dps); f[2] = 0x04; return f; };
    // I-1 / I-2: Engo running_state falls back to idle (z2m lookup(…, "idle")); E25-BATB preset frost protection = 3.
    const PreparedDefinition* batb = resolve("TS0601", "_TZE204_cg8hdnjv");
    const PreparedDefinition* eone = resolve("TS0601", "_TZE204_djurk6p5");
    check(batb && r_str(tuya_dp(*batb, 3, 0x04, {0x00}), "running_state", "idle") && r_str(tuya_dp(*batb, 3, 0x04, {0x01}), "running_state", "idle") &&
              r_str(tuya_dp(*batb, 3, 0x04, {0x02}), "running_state", "heat"),
          "w6_t7c fix1 I-1: E25-BATB dp 3 = 0 / 1 -> idle, 2 -> heat");
    check(eone && r_str(tuya_dp(*eone, 3, 0x04, {0x00}), "running_state", "idle") && r_str(tuya_dp(*eone, 3, 0x04, {0x02}), "running_state", "idle"),
          "w6_t7c fix1 I-1: EONE dp 3 = 0 / 2 -> idle");
    if (batb) {
        check(r_str(tuya_dp(*batb, 58, 0x04, {0x03}), "preset", "frost protection"), "w6_t7c fix1 I-2: E25-BATB dp 58 = 3 -> frost protection");
        bytes_are(encode(*batb, "preset", str("frost protection"), ctx), tuya_frame({58, 0x04, 0x00, 0x01, 0x03}),
                  "w6_t7c fix1 I-2: E25-BATB preset frost protection -> dp 58 enum 3");
    }
    // I-3: z2m meta tuyaSendCommand "sendData" — datapoint writes are command 0x04.
    struct Sd { const char* zm; const char* manu; const char* key; Value v; };
    const Sd sds[] = {
        {"TS000F", "_TZ3218_7fiyo3kv", "child_lock", yes()},          // TYZGTH1CH-D1RF
        {"TS0049", "_TZ3290_ixd9mvv4", "rain_sensor_switch", yes()},  // LYAI-14
        {"TS0049", "_TZ3000_any", "state", yes()},                    // TS0049
        {"TS011F", "_TZ3218_kwht8j5m", "status_report", yes()},       // QASZP
        {"TS0001", "_TZ3210_dse8ogfy", "lower", num(60)},              // TS0001_fingerbot
        {"TS0225", "_TZ321C_fkzihax8", "radar_sensitivity", num(50)}, // MTD085-ZB
        {"TS0225", "_TZ3210_eep3fewj", "presence_delay", num(30)},    // TS0225_EKAZA
        {"TS0601", "_TZ3210_5rta89nj", "button_position", str("UP")}, // ZC-LP01
    };
    for (const Sd& s : sds) {
        const PreparedDefinition* d = resolve(s.zm, s.manu);
        const Encoded e = d ? encode(*d, s.key, s.v, ctx) : Encoded{};
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7c fix1 I-3: %s %s %s write -> Tuya sendData (0x04)", s.manu, d ? d->model : "?", s.key);
        check(e.r.ok && e.r.cluster_id == 0xEF00 && e.bytes.size() > 5 && e.bytes[2] == 0x04, what);
    }
    const PreparedDefinition* eka = resolve("TS0225", "_TZ3210_eep3fewj");
    check(eka && access_is(*eka, "presence_delay", Access::StateSet), "w6_t7c fix1 I-3: TS0225_EKAZA presence_delay writable (state, set)");
    // ZC-LP01: the DP port (was a ZCL cover stub).
    if (const PreparedDefinition* zc = resolve("TS0601", "_TZ3210_5rta89nj"); is(zc, "ZC-LP01")) {
        check(exposes_all(zc, {{"state", Access::StateSet}, {"position", Access::StateSet}, {"charging", Access::State},
                               {"automatic_mode", Access::StateSet}, {"slow_mode", Access::StateSet}, {"button_position", Access::StateSet},
                               {"battery", Access::State}}, "ZC-LP01"),
              "w6_t7c fix1: ZC-LP01 exposes = z2m");
        bytes_are(encode(*zc, "state", str("CLOSE"), ctx), sd({102, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01}),
                  "w6_t7c fix1: ZC-LP01 state CLOSE -> dp 102 value 1 (sendData)");
        bytes_are(encode(*zc, "automatic_mode", yes(), ctx), sd({106, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01}),
                  "w6_t7c fix1: ZC-LP01 automatic_mode ON -> dp 106 value 1 (sendData)");
        bytes_are(encode(*zc, "slow_mode", no(), ctx), sd({110, 0x04, 0x00, 0x01, 0x00}),
                  "w6_t7c fix1: ZC-LP01 slow_mode OFF -> dp 110 enum 0 (sendData)");
        check(r_bool6(tuya_dp(*zc, 105, 0x02, {0, 0, 0, 1}), "charging", true) && r_bool6(tuya_dp(*zc, 106, 0x04, {0x00}), "automatic_mode", false) &&
                  r_num(tuya_dp(*zc, 104, 0x02, {0, 0, 0, 40}), "position", 40) && r_str(tuya_dp(*zc, 102, 0x04, {0x02}), "state", "STOP"),
              "w6_t7c fix1: ZC-LP01 decodes charging / automatic_mode / position / state");
    } else check(false, "w6_t7c fix1: ZC-LP01 resolves");
    // m-4: the datapoint type z2m writes.
    if (const PreparedDefinition* z = resolve("TS0601", "_TZE204_s139roas"))
        bytes_are(encode(*z, "temperature_unit", str("fahrenheit"), ctx), tuya_frame({9, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01}),
                  "w6_t7c fix1 m-4: ZWSH16 temperature_unit fahrenheit -> dp 9 value 1");
    else check(false, "w6_t7c fix1 m-4: ZWSH16");
    if (const PreparedDefinition* z = resolve("TS0601", "_TZE204_xdtnpp1a")) {
        bytes_are(encode(*z, "running_state", str("idle"), ctx), tuya_frame({3, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01}),
                  "w6_t7c fix1 m-4: TRV26 running_state idle -> dp 3 value 1");
        check(r_str(tuya_dp(*z, 3, 0x04, {0x00}), "running_state", "heat") && r_str(tuya_dp(*z, 3, 0x02, {0, 0, 0, 1}), "running_state", "idle"),
              "w6_t7c fix1 m-4: TRV26 running_state decodes enum and value reports");
    } else check(false, "w6_t7c fix1 m-4: TRV26");
    if (const PreparedDefinition* fh = named("TS0601_futurehome_thermostat")) {
        bytes_are(encode(*fh, "system_mode", str("heat"), ctx), tuya_frame({1, 0x01, 0x00, 0x01, 0x01}),
                  "w6_t7c fix1 m-4: Futurehome system_mode heat -> dp 1 bool true");
        const Expose* rs = find_expose(*fh, "running_state");
        check(rs && rs->type == ExposeType::Enum && rs->access == Access::State && r_str(tuya_dp(*fh, 104, 0x01, {0x01}), "running_state", "heat") &&
                  r_str(tuya_dp(*fh, 1, 0x01, {0x00}), "system_mode", "off"),
              "w6_t7c fix1 m-1: Futurehome running_state enum (idle / heat), bool dp 104 -> heat; dp 1 false -> off");
    } else check(false, "w6_t7c fix1: Futurehome");
    // m-10: AduroSmart 81849 = dimmableLight() as 81855.
    const PreparedDefinition* a49 = resolve("AD-Dimmer", "AduroSmart ERIA");
    check(is(a49, "81849") && access_is(*a49, "effect", Access::Set) && a49->bindings_count == 1 && binds(*a49, 0x0006) && a49->reports_count == 1,
          "w6_t7c fix1 m-10: 81849 effect, binds genOnOff only, onOff reporting");
    // m-6: an enumLookup key refuses every number (z2m getFromLookup), also one equal to a raw value.
    const PreparedDefinition* msw = named("MULTI-ZIG-SW");
    const PreparedDefinition* p17 = named("POK017");
    const PreparedDefinition* p20 = named("POK020");
    const PreparedDefinition* p1 = named("POK001");
    check(msw && !encode(*msw, "switch_type_1", num(1), ctx).r.ok, "w6_t7c fix1 m-6: MULTI-ZIG-SW switch_type_1 1 refused");
    check(p17 && !encode(*p17, "thermostat_preset", num(5), ctx).r.ok, "w6_t7c fix1 m-6: POK017 thermostat_preset 5 refused");
    check(p20 && !encode(*p20, "control_preset", num(1), ctx).r.ok, "w6_t7c fix1 m-6: POK020 control_preset 1 refused");
    check(p1 && !encode(*p1, "offline_action", num(4), ctx).r.ok, "w6_t7c fix1 m-6: POK001 offline_action 4 refused");
}

// W6-T7c2 batch 4: the binary-audit keys z2m exposes as binary publish Bool (EnumBool / plain bool rows).
void w6_t7c2_binbool() {
    struct Row { const char* zm; const char* manu; const char* model; const char* key; std::uint8_t dp, type, on; };
    static const Row rows[] = {
#include "test_parity_sls_w6_t7c2_binbool.inc"
    };
    int bad = 0;
    for (const Row& r : rows) {
        const PreparedDefinition* d = resolve(r.zm, r.manu);
        if (!is(d, r.model)) {
            // By name only where exactly one definition carries it (QT06_2): z2m's names are shared by several definitions since
            // Task 32, and the first of them is not the one this fingerprint belongs to.
            int n = 0;
            const PreparedDefinition* only = nullptr;
            for (const PreparedDefinition* x : registries())
                if (is(x, r.model)) { ++n; only = x; }
            d = n == 1 ? only : nullptr;
        } else {
            // The model was the generated, per-fingerprint name before Task 32, so the pin meant "the definition made for this fingerprint".
            // With the shared z2m name the definition must also list this fingerprint itself.
            bool lists = false;
            for (std::size_t i = 0; i < d->manufacturer_names_count; ++i) lists |= std::strcmp(d->manufacturer_names[i], r.manu) == 0;
            for (std::size_t i = 0; i < d->fingerprints_count; ++i)
                lists |= d->fingerprints[i].model && d->fingerprints[i].manufacturer && std::strcmp(d->fingerprints[i].model, r.zm) == 0 &&
                         std::strcmp(d->fingerprints[i].manufacturer, r.manu) == 0;
            if (!lists) d = nullptr;
        }
        if (!d) { std::printf("  binbool: %s missing\n", r.model); ++bad; continue; }
        const auto t = tuya_dp(*d, r.dp, r.type, {r.on});
        const auto f = tuya_dp(*d, r.dp, r.type, {static_cast<std::uint8_t>(1 - r.on)});
        bool ok = r_bool6(t, r.key, true) && r_bool6(f, r.key, false);
        const Expose* e = find_expose(*d, r.key);
        if (ok && e && e->access != Access::State) {
            RuntimeContext& ctx = test_ctx();
            const Encoded w = encode(*d, r.key, yes(), ctx);
            ok = w.r.ok && w.bytes.size() >= 10 && w.bytes[5] == r.dp && w.bytes[6] == r.type && w.bytes.back() == r.on;
        }
        if (!ok) { std::printf("  binbool: %s %s dp %u\n", r.model, r.key, unsigned(r.dp)); ++bad; }
    }
    char what[96];
    std::snprintf(what, sizeof what, "w6_t7c2 binbool: %zu z2m-binary keys publish Bool / write the boolean (%d bad)",
                  sizeof(rows) / sizeof(rows[0]), bad);
    check(bad == 0, what);
}

// W6-T7c2 batch 3: FP400 zone reporting order (ledger C10), Hue kept effect per endpoint (W4 tail).
std::vector<std::uint8_t> g_fp_bound;
bool fp_bind_ok(std::uint16_t, std::uint8_t ep, std::uint16_t) { g_fp_bound.push_back(ep); return true; }
bool fp_bind_fail(std::uint16_t, std::uint8_t ep, std::uint16_t) { g_fp_bound.push_back(ep); return false; }
bool fp_report(std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t,
               std::uint32_t, std::uint16_t) { return true; }
bool fp_read(std::uint16_t, std::uint8_t, std::uint16_t, const std::uint8_t*, std::uint8_t, std::uint16_t) { return true; }
void w6_t7c2_fp400_hue() {
    // Dymera top light (endpoint 11) with only the bare `effect` kept: the labelled light runs nothing.
    if (const PreparedDefinition* dy = resolve("LCW004", "Signify Netherlands B.V.")) {
        g_kept_effect = "candle";
        RuntimeContext& ctx = test_ctx();
        ctx.state_text = &kept;
        ctx.tz_endpoint = 11;
        const Encoded e = encode(*dy, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), ctx);
        check(e.r.ok && e.bytes.size() == 11 && e.bytes[5] == 0x08,
              "w6_t7c2 w4: Dymera top, only bare effect kept -> effect_color colour only (no fallback)");
        RuntimeContext& c2 = test_ctx();
        c2.state_text = &kept;
        const Encoded b = encode(*dy, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), c2);
        check(b.r.ok && b.bytes.size() == 12 && b.bytes[5] == 0x28, "w6_t7c2 w4: Dymera default endpoint -> bare effect (candle re-sent)");
        g_kept_effect = nullptr;
    } else check(false, "w6_t7c2 w4: Dymera resolves");
    // FP400: zones listed 9, 4, 7, 3 -> the three lowest endpoints (3, 4, 7) get bind + report, in endpoint order.
    const PreparedDefinition* fp = named("FP400");
    if (!fp) { check(false, "w6_t7c2 fp400: FP400"); return; }
    std::size_t poll = fp->config_steps_count;
    for (std::size_t i = 0; i < fp->config_steps_count; ++i)
        if (fp->config_steps[i].op == ConfigStepOp::Callback && fp->config_steps[i].flags & kStepFlagPoll &&
            fp->config_steps[i].wait_ms == 15) poll = i;
    if (poll == fp->config_steps_count || !fp->config_callbacks) { check(false, "w6_t7c2 fp400: zones poll step"); return; }
    const auto cb = fp->config_callbacks[fp->config_steps[poll].cmd_id];
    // childEndpointList answer: 0xFC0B attr 0x0000, array (0x48) of uint8 (0x20), 4 entries.
    const std::vector<std::uint8_t> answer = {0x1C, 0x5F, 0x11, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x20, 0x04, 0x00, 0x09, 0x04, 0x07, 0x03};
    for (bool ok : {true, false}) {
        RuntimeStore<1> store{};
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
        c.configure_bind = ok ? &fp_bind_ok : &fp_bind_fail;
        c.configure_report = &fp_report;
        c.configure_read = &fp_read;
        dispatch_zcl(*fp, 0xFC0B, 1, answer, c);
        g_fp_bound.clear();
        cb(0, 1, c);
        if (ok) {
            check(g_fp_bound == std::vector<std::uint8_t>({3, 4}) || g_fp_bound == std::vector<std::uint8_t>({3, 4, 7}),
                  "w6_t7c2 fp400: zones 9, 4, 7, 3 listed -> binds go to the lowest endpoints first (3, 4, …)");
            g_fp_bound.clear();
            cb(0, 1, c);
            cb(0, 1, c);
            const auto* st = c.device_state();
            check(st && st->scratch[1] == 0x13, "w6_t7c2 fp400: reported zones = endpoints 3, 4, 7 (mask 0x13)");
        } else {
            cb(0, 1, c);
            const auto* st = c.device_state();
            check(st && st->scratch[1] == 0, "w6_t7c2 fp400: a refused bind leaves the zone unreported (polled)");
        }
    }
}

// W6-T7c2 batch 2: W5-T5 carry-overs.
void w6_t7c2_w5_carry() {
    RuntimeContext& ctx = test_ctx();
    // ZP01 / ZG-204Z: the shared ZM35HQ writers (UINT8 0x20, ssIasZone 0x0013 / 0xF001).
    for (const char* m : {"ZP01", "ZG-204Z"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7c2 w5: %s sensitivity high / keep_time 120 (shared writers)", m);
        const Encoded s = d ? encode(*d, "sensitivity", str("high"), ctx) : Encoded{};
        const Encoded k = d ? encode(*d, "keep_time", str("120"), ctx) : Encoded{};
        check(s.r.ok && s.bytes == std::vector<std::uint8_t>({0x10, 0x00, 0x02, 0x13, 0x00, 0x20, 0x02}) && k.r.ok &&
                  k.bytes == std::vector<std::uint8_t>({0x10, 0x00, 0x02, 0x01, 0xF0, 0x20, 0x02}), what);
    }
    // Extra voltage exposes gone, configure = z2m dump (W5-T5 review M2 / M3).
    const PreparedDefinition* zs05 = resolve("TS1201", "_TZ3290_lidgqyzu");
    check(is(zs05, "ZS05") && !find_expose(*zs05, "voltage") && zs05->bindings_count == 1 && binds(*zs05, 0x0001) && zs05->reports_count == 1,
          "w6_t7c2 w5: ZS05 no voltage, binds genPowerCfg only, battery % report");
    const PreparedDefinition* vb = resolve("TS004F", "_TZ3000_wc3gjyp3");
    const Expose* vba = is(vb, "ERS-10TZBVB-AA") ? find_expose(*vb, "action") : nullptr;
    check(vba && vba->enum_count == 9 && !find_expose(*vb, "voltage") && vb->reports_count == 1 && vb->bindings_count == 2 &&
              vb->config_steps_count >= 2 && vb->config_steps[1].op == ConfigStepOp::Write && vb->config_steps[1].attr_id == 0x8004,
          "w6_t7c2 w5: ERS-10TZBVB-AA action list, no voltage, battery report, operation_mode event write");
    const PreparedDefinition* zt = resolve("TS0043", "_TZ3000_sj7jbgks");
    const Expose* zta = is(zt, "ZT-B-EU3") ? find_expose(*zt, "action") : nullptr;
    check(zta && zta->enum_count == 9 && !find_expose(*zt, "voltage") && zt->bindings_count == 0,
          "w6_t7c2 w5: ZT-B-EU3 action list, no voltage, no binds (z2m dump)");
    // ERS-10TZBVK-AA: z2m's 6 ids, action_color_temperature_delta, binds genPowerCfg / genOnOff + battery report.
    const PreparedDefinition* vk = resolve("TS004F", "_TZ3000_4fjiwweb");
    if (is(vk, "ERS-10TZBVK-AA")) {
        check(access_is(*vk, "action_color_temperature_delta", Access::State) && !find_expose(*vk, "voltage") && vk->bindings_count == 2 &&
                  !binds(*vk, 0x0008) && vk->reports_count == 1,
              "w6_t7c2 w5: ERS-10TZBVK-AA action_color_temperature_delta, no voltage, binds / report = z2m");
        const auto r = dispatch_zcl(*vk, 0x0300, 1, {0x01, 0x05, 0x4C, 0x03, 0x0A, 0x00, 0x05, 0x00}, ctx);
        check(r_str(r, "action", "color_temperature_step_down") && r_num(r, "action_color_temperature_delta", -10),
              "w6_t7c2 w5: stepColorTemp down 10 -> action_color_temperature_delta -10");
    } else check(false, "w6_t7c2 w5: ERS-10TZBVK-AA resolves");
    // ZG-101ZD: the three HOBEIAN ids + HYSYIOT model ids.
    check(is(resolve("TS004F", "_TZ3000_402vrq2i"), "ZG-101ZD") && is(resolve("TS004F", "_TZ3000_gwkzibhs"), "ZG-101ZD") &&
              is(resolve("HS101ZD", "HYSYIOT"), "ZG-101ZD") && is(resolve("ZG-101ZD", "x"), "ZG-101ZD"),
          "w6_t7c2 w5: _TZ3000_402vrq2i / _gwkzibhs / HS101ZD -> ZG-101ZD");
    if (const PreparedDefinition* zd = resolve("TS004F", "_TZ3000_402vrq2i"); is(zd, "ZG-101ZD"))
        check(access_is(*zd, "operation_mode", Access::StateSet) && find_expose(*zd, "action")->enum_count == 13,
              "w6_t7c2 w5: ZG-101ZD knob surface (13 actions, operation_mode)");
    // ADCBZI01: z2m's datapoints + calibration.
    if (const PreparedDefinition* ad = resolve("TS030F", "_TZ3210_sxtfesc6"); is(ad, "ADCBZI01")) {
        check(r_num(tuya_dp(*ad, 13, 0x02, {0, 0, 0, 77}), "battery", 77) && r_str(tuya_dp(*ad, 7, 0x04, {0x01}), "work_state", "opening") &&
                  r_str(tuya_dp(*ad, 101, 0x02, {0, 0, 0, 2}), "charging_status", "charging") &&
                  r_num(tuya_dp(*ad, 3, 0x02, {0, 0, 0, 30}), "position", 70),
              "w6_t7c2 w5: ADCBZI01 battery / work_state / charging_status / inverted position datapoints");
        bytes_are(encode(*ad, "situation_set", str("fully_close"), ctx), tuya_frame({11, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01}),
                  "w6_t7c2 w5: ADCBZI01 situation_set fully_close -> dp 11 value 1");
        const Encoded c = encode(*ad, "calibration", str("calibrate"), ctx);
        check(c.r.ok && c.r.cluster_id == 0x0102 && c.bytes == std::vector<std::uint8_t>({0x10, 0x00, 0x02, 0x02, 0xF0, 0x30, 0x01}),
              "w6_t7c2 w5: ADCBZI01 calibration calibrate -> closuresWindowCovering 0xF002 = 1");
        check(r_str(dispatch_zcl(*ad, 0x0102, 1, report(0xF002, 0x30, {0x02}), ctx), "calibration", "calibrate_reverse"),
              "w6_t7c2 w5: ADCBZI01 0xF002 = 2 -> calibrate_reverse");
    } else check(false, "w6_t7c2 w5: ADCBZI01 resolves");
    // C3007: IAS zone pressure + battery_low (no tamper), m.battery({voltage}).
    if (const PreparedDefinition* c3 = resolve("TS0203", "_TZ3000_pjb1ua0m"); is(c3, "C3007")) {
        const auto r = dispatch_zcl(*c3, 0x0500, 1, {0x19, 0x01, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00}, ctx);
        check(r_bool6(r, "pressure", true) && r_bool6(r, "battery_low", true) && !r.merged.find("tamper"),
              "w6_t7c2 w5: C3007 zoneStatus 0x000D -> pressure, battery_low (tamper not published)");
        check(access_is(*c3, "pressure", Access::State) && access_is(*c3, "voltage", Access::State) && binds(*c3, 0x0001) && c3->reports_count == 1 && !reads(*c3, 0x0001, 0x0020),
              "w6_t7c2 w5: C3007 exposes + battery configure");
    } else check(false, "w6_t7c2 w5: C3007 resolves");
}

// ── W6-T7c2 fix round 1 (w6_t7c2-review.md I-1 / I-2, w6_t7c-fix1-review.md N-1) ──
void w6_t7c2_fix1() {
    RuntimeContext& ctx = test_ctx();
    // I-1: TV02 frost_protection = valueConverter.TV02FrostProtection: ON -> DP 10 bool true, OFF -> DP 2 enum 1
    // (manual); a bool DP report decodes (the binbool rows feed type 1).
    int bad = 0;
    for (const char* id : {"_TZE200_7yoranx2", "_TZE200_e9ba97vf", "_TZE200_fsow0qsk", "_TZE200_hue3yfsn", "_TZE200_k1tumq4t",
                           "_TZE200_kds0pmmv", "_TZE200_lhzapfg9", "_TZE200_lllliz3p", "_TZE200_lnbfnyxd", "_TZE200_py4cm3he",
                           "_TZE200_sur6q7ko", "_TZE200_wsbfwodu", "_TZE200_x9axofse"}) {
        const PreparedDefinition* d = resolve("TS0601", id);
        bool ok = d != nullptr;
        for (const Value& v : {no(), str("OFF"), num(0), str("false")}) {
            const Encoded e = ok ? encode(*d, "frost_protection", v, ctx) : Encoded{};
            ok = ok && e.r.ok && e.r.cluster_id == 0xEF00 && e.bytes.size() == 10 && e.bytes[2] == 0x00 && e.bytes[5] == 2 &&
                 e.bytes[6] == 4 && e.bytes[9] == 1;
        }
        for (const Value& v : {yes(), str("ON"), num(1), str("1")}) {
            const Encoded e = ok ? encode(*d, "frost_protection", v, ctx) : Encoded{};
            ok = ok && e.r.ok && e.bytes.size() == 10 && e.bytes[5] == 10 && e.bytes[6] == 1 && e.bytes[9] == 1;
        }
        ok = ok && !encode(*d, "frost_protection", str("maybe"), ctx).r.ok && !encode(*d, "frost_protection", num(2), ctx).r.ok;
        if (!ok) {
            std::printf("  tv02 frost: %s", id);
            for (const Value& v : {no(), yes()}) {
                const Encoded e = d ? encode(*d, "frost_protection", v, ctx) : Encoded{};
                std::printf(" | ok=%d:", int(e.r.ok));
                for (auto x : e.bytes) std::printf(" %02X", x);
            }
            std::printf("\n");
            ++bad;
        }
    }
    check(bad == 0, "w6_t7c2 fix1 I-1: TV02 x13 frost_protection ON = DP 10 bool, OFF = DP 2 enum 1 (manual)");
    // I-2: hs -> xy -> dim carries the xy colour (kept hue / saturation from the xy sent).
    if (const PreparedDefinition* lidl = resolve("TS0505B", "_TZ3210_iystcadi")) {
        RuntimeStore<1> store{};
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
        encode(*lidl, "color_hs", str("120,100"), c);   // green: hue 85, saturation 254
        const Encoded xy = encode(*lidl, "color_xy", str("0.701,0.299"), c);   // red
        const Encoded b = encode(*lidl, "brightness", num(50), c);
        check(xy.r.ok && b.r.ok && b.bytes.size() == 8 && b.bytes[2] == 0x06 && (b.bytes[3] <= 3 || b.bytes[3] >= 251) &&
                  b.bytes[4] >= 250 && b.bytes[7] == 50,
              "w6_t7c2 fix1 I-2: Lidl hs green -> xy red -> brightness 50 = colour command with red's hue / saturation");
        // W6-T7c2 fix round 2 (m-A): z2m's own xy -> hs (ColorXY.toRGB().toHSV(), rounded(0), mapNumberRange),
        // values from z2m's code run on the wire xy: pastel red 251 / 165 (was 94 sat), warm white 23 / 206,
        // orange 11 / 246, blue 169 / 246, green 87 / 254, D65 131 / 23; y = 0 (NaN) -> z2m's `|| 100`.
        struct XyRow { const char* xy; std::uint8_t hue, sat; };
        for (const XyRow& r : {XyRow{"0.45,0.31", 251, 165}, XyRow{"0.4576,0.4097", 23, 206}, XyRow{"0.58,0.38", 11, 246},
                               XyRow{"0.15,0.06", 169, 246}, XyRow{"0.17,0.7", 87, 254}, XyRow{"0.3127,0.329", 131, 23}}) {
            RuntimeStore<1> st{};
            RuntimeContext& k = test_ctx();
            k.store = &st; k.store_get = &RuntimeStore<1>::get; k.device_index = 0;
            encode(*lidl, "color_hs", str("120,100"), k);
            const Encoded x2 = encode(*lidl, "color_xy", str(r.xy), k);
            const Encoded b2 = encode(*lidl, "brightness", num(50), k);
            char what[120];
            std::snprintf(what, sizeof what, "w6_t7c2 fix2 m-A: Lidl xy %s -> dim carries z2m's hue %u / sat %u", r.xy,
                          unsigned(r.hue), unsigned(r.sat));
            if (!(x2.r.ok && b2.r.ok && b2.bytes.size() == 8 && b2.bytes[3] == r.hue && b2.bytes[4] == r.sat))
                std::printf("  got hue %d sat %d\n", b2.bytes.size() > 4 ? b2.bytes[3] : -1, b2.bytes.size() > 4 ? b2.bytes[4] : -1);
            check(x2.r.ok && b2.r.ok && b2.bytes.size() == 8 && b2.bytes[3] == r.hue && b2.bytes[4] == r.sat, what);
        }
        {
            RuntimeStore<1> st{};
            RuntimeContext& k = test_ctx();
            k.store = &st; k.store_get = &RuntimeStore<1>::get; k.device_index = 0;
            encode(*lidl, "color_hs", str("120,100"), k);   // green 85 / 254 kept
            const Encoded x2 = encode(*lidl, "color_xy", str("0.5,0"), k);
            const Encoded b2 = encode(*lidl, "brightness", num(50), k);
            check(!x2.r.ok || (b2.r.ok && b2.bytes.size() == 8 && b2.bytes[3] == 100 && b2.bytes[4] == 100),
                  "w6_t7c2 fix2 m-A: Lidl xy 0.5,0 (z2m NaN) -> hue / sat 100, not the old green");
        }
    } else check(false, "w6_t7c2 fix1 I-2: Lidl resolves");
    // N-1: every registered fingerprint of the 9 z2m tuyaSendCommand "sendData" definitions writes its datapoints with
    // command 0x04 (each writable expose whose write goes to 0xEF00).
    struct Fp { const char* zm; const char* manu; };
    const Fp fps[] = {
        {"TS000F", "_TZ3218_7fiyo3kv"}, {"TS0049", "_TZ3290_ixd9mvv4"}, {"TS0049", nullptr}, {"TS011F", "_TZ3218_kwht8j5m"},
        {"TS0001", "_TZ3210_dse8ogfy"}, {"TS0001", "_TZ3210_j4pdtz9v"}, {"TS0001", "_TZ3210_7vgttna6"},
        {"TS0001", "_TZ3210_a04acm9s"}, {"TS0001", "_TZ3210_cm9mbpr1"}, {"TS0225", "_TZ321C_fkzihax8"},
        {"TS0225", "_TZ321C_4slreunp"}, {"5rta89nj", nullptr}, {"TS0601", "_TZ3210_emqmwtym"},
        {"TS0601", "_TZ3210_5rta89nj"}, {"TS0225", "_TZ3210_eep3fewj"}, {"TS0225", "_TZ3210_ekjc2rzh"},
    };
    bad = 0;
    for (const Fp& f : fps) {
        const PreparedDefinition* d = resolve(f.zm, f.manu);
        int dp_writes = 0, wrong = 0;
        for (std::size_t i = 0; d && i < d->exposes_count; ++i) {
            const Expose& e = d->exposes[i];
            if (!e.name || !(e.access == Access::Set || e.access == Access::StateSet)) continue;
            Value v = e.type == ExposeType::Binary ? yes()
                    : e.type == ExposeType::Enum && e.enum_count ? str(e.enum_values[0])
                    : e.type == ExposeType::Numeric ? num(e.value_max > e.value_min && e.value_min > 0 ? std::uint64_t(e.value_min) : 1)
                    : str("1");
            const Encoded w = encode(*d, e.name, v, ctx);
            if (!w.r.ok || w.r.cluster_id != 0xEF00) continue;
            ++dp_writes;
            if (w.bytes.size() < 3 || w.bytes[2] != 0x04) { ++wrong; std::printf("  sendData: %s %s %s cmd %02X\n", f.zm, f.manu ? f.manu : "-", e.name, w.bytes.size() > 2 ? w.bytes[2] : 0xFF); }
        }
        if (!d || dp_writes == 0 || wrong) { std::printf("  sendData: %s %s def %s, %d dp writes, %d wrong\n", f.zm, f.manu ? f.manu : "-", d && d->model ? d->model : "none", dp_writes, wrong); ++bad; }
    }
    char what[128];
    std::snprintf(what, sizeof what, "w6_t7c2 fix1 N-1: %zu sendData fingerprints write datapoints with 0x04 (%d bad)", sizeof(fps) / sizeof(fps[0]), bad);
    check(bad == 0, what);
}

// W6-T7b3 Third Reality lights: m.light effect / colour / configure, 3RPL01084Z radar settings, 3RSNL02043Z private
// motion bit and illuminance, 3RCB01057Z start_bind.
void w6_t7b3_third_reality_lights() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t7b3_3r_lights_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t7b3_3r_lights_models.inc"
    };
    check_t5_models(models, "w6_t7b3 3r lights");
    check_t5_rows(rows, "w6_t7b3 3r lights");
    RuntimeContext& ctx = test_ctx();
    auto refused = [&](const PreparedDefinition& d, const char* key, const Value& v) { return !encode(d, key, v, ctx).r.ok; };
    auto effect_values = [](const PreparedDefinition& d) {
        const Expose* e = find_expose(d, "effect");
        std::string all;
        for (std::size_t i = 0; e && i < e->enum_count; ++i) { all += e->enum_values[i]; all += ','; }
        return all;
    };
    // e.effect(): identify effects; colorloop / stop_colorloop only with colour (m.light effect + color).
    for (const char* m : {"3RSL011Z", "3RSL012Z"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7b3 %s: effect = identify effects, blink -> genIdentify triggerEffect", m);
        const Encoded e = d ? encode(*d, "effect", str("blink"), ctx) : Encoded{};
        check(d && effect_values(*d) == "blink,breathe,okay,channel_change,finish_effect,stop_effect," && e.r.ok &&
              e.r.cluster_id == 0x0003 && refused(*d, "effect", str("colorloop")), what);
    }
    for (const char* m : {"3RPL01084Z", "3RSNL02043Z", "3RCB01057Z"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7b3 %s: effect with colorloop (colour light)", m);
        const Encoded e = d ? encode(*d, "effect", str("colorloop"), ctx) : Encoded{};
        check(d && effect_values(*d) == "blink,breathe,okay,channel_change,finish_effect,stop_effect,colorloop,stop_colorloop," &&
              e.r.ok && e.r.cluster_id == 0x0300, what);
    }
    if (const PreparedDefinition* d = named("3RPL01084Z")) {
        check(refused(*d, "presence_sensor_sensitivity", num(0)) && refused(*d, "presence_sensor_sensitivity", num(7)) &&
              refused(*d, "tvoc_alert_threshold", num(2999)) && refused(*d, "tvoc_alert_threshold", num(50001)) &&
              refused(*d, "motion_detect_sensitivity_level", num(21)) && refused(*d, "presence_hold_time_level", num(5)) &&
              refused(*d, "tvoc_sensor_calibration", num(1)) &&
              encode(*d, "tvoc_alert_enable", yes(), ctx).bytes == std::vector<std::uint8_t>{0x14, 0x07, 0x14, 0x00, 0x02, 0x07, 0xF0, 0x20, 0x01} &&
              encode(*d, "color_x", real(0.3f), ctx).r.ok && encode(*d, "color_temp", num(300), ctx).r.ok,
              "w6_t7b3 3RPL01084Z: herdsman ranges, Bool forms, colour + color_temp writes");
    } else check(false, "w6_t7b3: 3RPL01084Z resolves");
    if (const PreparedDefinition* d = named("3RSNL02043Z")) {
        // thirdreality_private_motion_sensor: occupancy = (attr 2 & 1) > 0; fz.ias_occupancy_alarm_1_report.
        const auto p2 = dispatch_zcl(*d, 0xFC00, 1, {0x1C, 0x0D, 0x13, 0x01, 0x0A, 0x02, 0x00, 0x20, 0x02}, ctx);
        const auto p3 = dispatch_zcl(*d, 0xFC00, 1, {0x18, 0x01, 0x0A, 0x02, 0x00, 0x20, 0x03}, ctx);
        const auto z = dispatch_zcl(*d, 0x0500, 1, report(0x0002, 0x19, {0x01, 0x00}), ctx);
        check(r_bool6(p2, "occupancy", false) && r_bool6(p3, "occupancy", true) && r_bool6(z, "occupancy", true) &&
              encode(*d, "color_x", real(0.3f), ctx).r.ok,
              "w6_t7b3 3RSNL02043Z: private motion bit 0, zoneStatus report occupancy, colour writable");
    } else check(false, "w6_t7b3: 3RSNL02043Z resolves");
    if (const PreparedDefinition* d = named("3RCB01057Z"))
        check(refused(*d, "start_bind", num(1)) && refused(*d, "start_bind", str("Bind")), "w6_t7b3 3RCB01057Z: start_bind word only");
    else check(false, "w6_t7b3: 3RCB01057Z resolves");
}

// W6-T7b3 Gewiss GWA1201 / GWA1231 (GWA1531) / GWA1221: gewissLed (0xFD79, code 0x1994) LED brightness with scale
// 255 / 100 (frames from z2m's run: 50 % -> 127, 100 % -> 255; raw 1 -> 0.392…), shutter opening / closing time
// (closuresWindowCovering 0x0101 / 0x0102 with the code), GWA1201 power_on_behavior.
void w6_t7b3_gewiss() {
    static constexpr T5Model models[] = {
        {"GWA1201_TWO_WAY_SWITCH", "GWA1201_TWO_WAY_SWITCH", "state:b:3,power_on_behavior:e:3,led_standby_brightness:n:3",
         "B0006,R0006.0000.0.65000,D0006.0000,D0006.4003,DFD79.0001"},
        {"GWA1231_SHUTTER", "GWA1531", "state:e:3,position:n:3,opening_time:n:3,closing_time:n:3,led_standby_brightness:n:3,led_moving_brightness:n:3",
         "B0102,R0102.0008.1.600,D0102.0101,D0102.0102,DFD79.0001,DFD79.0003"},
        {"GWA1221_DIMMER", "GWA1221", "device_temperature:n:1,state:b:3,brightness:n:3,power_on_behavior:e:3,ballast_minimum_level:n:3,"
         "ballast_maximum_level:n:3,current:n:1,led_standby_brightness:n:3,led_moving_brightness:n:3", "DFD79.0001,DFD79.0003"},
    };
    check_t5_models(models, "w6_t7b3 gewiss");
    RuntimeContext& ctx = test_ctx();
    using B = std::vector<std::uint8_t>;
    for (const char* zm : {"GWA1201_TWO_WAY_SWITCH", "GWA1231_SHUTTER", "GWA1221_DIMMER"}) {
        const PreparedDefinition* d = resolve(zm, nullptr);
        char what[128];
        std::snprintf(what, sizeof what, "w6_t7b3 gewiss %s: led_standby 50 -> 127, 100 -> 255, 101 refused, raw 1 -> 0.392", zm);
        const auto r = d ? dispatch_zcl(*d, 0xFD79, 1, {0x1C, 0x94, 0x19, 0x01, 0x0A, 0x01, 0x00, 0x20, 0x01}, ctx) : DispatchResult{};
        const auto r2 = d ? dispatch_zcl(*d, 0xFD79, 1, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x20, 0xFF}, ctx) : DispatchResult{};
        check(d && encode(*d, "led_standby_brightness", num(50), ctx).bytes == B({0x14, 0x94, 0x19, 0x00, 0x02, 0x01, 0x00, 0x20, 0x7F}) &&
              encode(*d, "led_standby_brightness", num(100), ctx).bytes == B({0x14, 0x94, 0x19, 0x00, 0x02, 0x01, 0x00, 0x20, 0xFF}) &&
              !encode(*d, "led_standby_brightness", num(101), ctx).r.ok && !encode(*d, "led_standby_brightness", str("50"), ctx).r.ok &&
              t5_num(r, "led_standby_brightness", 1.0 / 2.55) && t5_num(r2, "led_standby_brightness", 100), what);
    }
    for (const char* zm : {"GWA1231_SHUTTER", "GWA1221_DIMMER"}) {
        const PreparedDefinition* d = resolve(zm, nullptr);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7b3 gewiss %s: led_moving_brightness 50 -> 127 (attr 3)", zm);
        check(d && encode(*d, "led_moving_brightness", num(50), ctx).bytes == B({0x14, 0x94, 0x19, 0x00, 0x02, 0x03, 0x00, 0x20, 0x7F}) &&
              t5_num(dispatch_zcl(*d, 0xFD79, 1, {0x1C, 0x94, 0x19, 0x01, 0x0A, 0x03, 0x00, 0x20, 0x02}, ctx), "led_moving_brightness", 2.0 / 2.55), what);
    }
    if (const PreparedDefinition* d = resolve("GWA1531_Shutter", nullptr)) {
        check(encode(*d, "opening_time", num(150), ctx).bytes == B({0x14, 0x94, 0x19, 0x00, 0x02, 0x01, 0x01, 0x21, 0x96, 0x00}) &&
              encode(*d, "closing_time", num(300), ctx).bytes == B({0x14, 0x94, 0x19, 0x00, 0x02, 0x02, 0x01, 0x21, 0x2C, 0x01}) &&
              !encode(*d, "closing_time", num(65536), ctx).r.ok &&
              t5_num(dispatch_zcl(*d, 0x0102, 1, {0x1C, 0x94, 0x19, 0x01, 0x0A, 0x01, 0x01, 0x21, 0x02, 0x00}, ctx), "opening_time", 2) &&
              t5_num(dispatch_zcl(*d, 0x0102, 1, {0x18, 0x01, 0x0A, 0x02, 0x01, 0x21, 0x01, 0x00}, ctx), "closing_time", 1),
              "w6_t7b3 gewiss GWA1531_Shutter: opening / closing time with the code, decode with or without it");
    } else check(false, "w6_t7b3 gewiss: GWA1531_Shutter resolves");
    if (const PreparedDefinition* d = resolve("GWA1201_TWO_WAY_SWITCH", nullptr))
        check(encode(*d, "power_on_behavior", str("toggle"), ctx).bytes == B({0x10, 0x00, 0x02, 0x03, 0x40, 0x30, 0x02}) &&
              r_str(dispatch_zcl(*d, 0x0006, 1, report(0x4003, 0x30, {0xFF}), ctx), "power_on_behavior", "previous"),
              "w6_t7b3 gewiss GWA1201: power_on_behavior");
    else check(false, "w6_t7b3 gewiss: GWA1201 resolves");
}

// ── W6-T7b3: Third Reality per-model custom clusters ──────────────────
// Rows from z2m v26.139.0's run per model (w6t5b/run.js: convertSet frames per value, fromZigbee per report; custom
// clusters resolved as herdsman does), exposes from the oracle, configure from z2m's configure (custom reads added).
void w6_t7b3_third_reality() {
    static constexpr T5Row rows[] = {
#include "test_parity_sls_w6_t7b3_3r_rows.inc"
    };
    static constexpr T5Model models[] = {
#include "test_parity_sls_w6_t7b3_3r_models.inc"
    };
    check_t5_models(models, "w6_t7b3 third_reality");
    check_t5_rows(rows, "w6_t7b3 third_reality");
    RuntimeContext& ctx = test_ctx();
    auto int_v = [](std::int64_t n) { Value v{}; v.type = ValueType::Int; v.i = n; return v; };
    auto bytes = [&](const PreparedDefinition& d, const char* key, const Value& v) { return encode(d, key, v, ctx).bytes; };
    auto refused = [&](const PreparedDefinition& d, const char* key, const Value& v) { return !encode(d, key, v, ctx).r.ok; };
    using B = std::vector<std::uint8_t>;
    // 3RWS18BZ: z2m m.binary sirenOnOff (valueOn ["ON", 1]); every Bool form the hub stores; IAS water_leak from the
    // command and from a zoneStatus report, no tamper (zoneAttributes alarm_1 + battery_low).
    if (const PreparedDefinition* d = named("3RWS18BZ")) {
        const B on{0x14, 0x33, 0x12, 0x00, 0x02, 0x10, 0x00, 0x20, 0x01}, off{0x14, 0x33, 0x12, 0x00, 0x02, 0x10, 0x00, 0x20, 0x00};
        check(bytes(*d, "water_leak_buzzer", yes()) == on && bytes(*d, "water_leak_buzzer", num(1)) == on &&
              bytes(*d, "water_leak_buzzer", int_v(1)) == on && bytes(*d, "water_leak_buzzer", str("1")) == on &&
              bytes(*d, "water_leak_buzzer", str("true")) == on && bytes(*d, "water_leak_buzzer", str("on")) == on &&
              bytes(*d, "water_leak_buzzer", no()) == off && bytes(*d, "water_leak_buzzer", str("false")) == off &&
              bytes(*d, "water_leak_buzzer", str("0")) == off && bytes(*d, "water_leak_buzzer", str("OFF")) == off &&
              refused(*d, "water_leak_buzzer", num(2)) && refused(*d, "water_leak_buzzer", str("maybe")),
              "w6_t7b3 3RWS18BZ: water_leak_buzzer takes every Bool form, refuses 2 / other words");
        check(refused(*d, "water_leak_buzzer_alarm_mode", num(256)) &&
                  bytes(*d, "water_leak_buzzer_alarm_mode", num(255)) == B({0x14, 0x33, 0x12, 0x00, 0x02, 0x11, 0x00, 0x20, 0xFF}),
              "w6_t7b3 3RWS18BZ: buzzer minutes uint8 (256 refused)");
        const auto c = dispatch_zcl(*d, 0x0500, 1, {0x19, 0x01, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00}, ctx);
        const auto r = dispatch_zcl(*d, 0x0500, 1, report(0x0002, 0x19, {0x01, 0x00}), ctx);
        check(r_bool6(c, "water_leak", true) && r_bool6(c, "battery_low", true) && !c.merged.find("tamper") &&
              r_bool6(r, "water_leak", true) && !find_expose(*d, "tamper"),
              "w6_t7b3 3RWS18BZ: water_leak from command + report, no tamper");
        const auto u = dispatch_zcl(*d, 0xFF01, 1, {0x18, 0x01, 0x0A, 0x10, 0x00, 0x20, 0x01}, ctx);
        check(r_bool6(u, "water_leak_buzzer", true), "w6_t7b3 3RWS18BZ: buzzer report without the code decodes (herdsman by id)");
    } else check(false, "w6_t7b3: 3RWS18BZ resolves");
    // 3RSB02015Z: ir_remote ON = 0 (valueOn ["ON", 0x00]); herdsman attribute min / max refuse writes.
    if (const PreparedDefinition* d = named("3RSB02015Z")) {
        check(bytes(*d, "ir_remote", yes()) == B({0x14, 0x33, 0x12, 0x00, 0x02, 0x00, 0x00, 0x20, 0x00}) &&
              bytes(*d, "ir_remote", str("OFF")) == B({0x14, 0x33, 0x12, 0x00, 0x02, 0x00, 0x00, 0x20, 0x01}) &&
              bytes(*d, "bottom_balance_adjustment", int_v(-100)) == B({0x14, 0x33, 0x12, 0x00, 0x02, 0x01, 0x00, 0x28, 0x9C}) &&
              refused(*d, "bottom_balance_adjustment", int_v(-101)) && refused(*d, "preset_bottom_position", num(49)) &&
              refused(*d, "preset_bottom_position", num(4101)) && refused(*d, "estimated_usable_curtain_cycles", num(199)) &&
              refused(*d, "estimated_usable_curtain_cycles", num(335)) &&
              bytes(*d, "estimated_usable_curtain_cycles", num(200)) == B({0x14, 0x33, 0x12, 0x00, 0x02, 0x03, 0x00, 0x21, 0xC8, 0x00}),
              "w6_t7b3 3RSB02015Z: ir_remote ON = 0, ranges as herdsman");
        check(r_bool6(dispatch_zcl(*d, 0xFFF1, 1, {0x1C, 0x33, 0x12, 0x01, 0x0A, 0x00, 0x00, 0x20, 0x01}, ctx), "ir_remote", false),
              "w6_t7b3 3RSB02015Z: infraredEnable 1 -> ir_remote OFF");
    } else check(false, "w6_t7b3: 3RSB02015Z resolves");
    // 3RWK0148Z: alarm_1 (zoneType generic), watering ranges.
    if (const PreparedDefinition* d = named("3RWK0148Z")) {
        const auto c = dispatch_zcl(*d, 0x0500, 1, {0x19, 0x01, 0x00, 0x05, 0x00, 0x00, 0x01, 0x00, 0x00}, ctx);
        check(r_bool6(c, "alarm_1", true) && !c.merged.find("alarm") && !c.merged.find("tamper") &&
              refused(*d, "watering_times", num(0)) && refused(*d, "watering_times", num(1801)) &&
              refused(*d, "interval_day", num(31)) &&
              bytes(*d, "watering_times", num(1800)) == B({0x14, 0x07, 0x14, 0x00, 0x02, 0x00, 0x00, 0x21, 0x08, 0x07}),
              "w6_t7b3 3RWK0148Z: alarm_1, watering 1..1800 / 0..30");
    } else check(false, "w6_t7b3: 3RWK0148Z resolves");
    // 3RVS01031Z: z2m m.numeric axes publish every reading, 0 included (T7b3 fix round 1, I-1: was fzLocal's
    // "non-zero only", a converter v26.139.0 no longer uses); cool_down_time max 7200.
    if (const PreparedDefinition* d = named("3RVS01031Z")) {
        const auto r0 = dispatch_zcl(*d, 0xFFF1, 1, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x29, 0x07, 0x00}, ctx);
        const auto r = dispatch_zcl(*d, 0xFFF1, 1, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x29, 0x00, 0x00, 0x02, 0x00, 0x29, 0xFB, 0xFF}, ctx);
        const Value* x0 = r0.merged.find("x_axis");
        const Value* x = r.merged.find("x_axis");
        const Value* y = r.merged.find("y_axis");
        check(x0 && x0->type == ValueType::Int && x0->i == 7 && x && x->type == ValueType::Int && x->i == 0 && y &&
                  y->type == ValueType::Int && y->i == -5 && refused(*d, "cool_down_time", num(7201)),
              "w6_t7b3 3RVS01031Z: x 7 then x 0 published (z2m), y -5, cool_down_time 7201 refused");
    } else check(false, "w6_t7b3: 3RVS01031Z resolves");
    // 3RPS01083Z: enumLookup takes its word only.
    if (const PreparedDefinition* d = named("3RPS01083Z"))
        check(refused(*d, "sensor_calibration", num(1)) && encode(*d, "sensor_calibration", str("Press"), ctx).r.ok,
              "w6_t7b3 3RPS01083Z: sensor_calibration Press only");
    else check(false, "w6_t7b3: 3RPS01083Z resolves");
    // 3RSP02064Z: thresholds 1..3200, LED max 100 on genBasic (attribute code: a frame without it is not this attribute),
    // binaries take Bool forms.
    if (const PreparedDefinition* d = named("3RSP02064Z")) {
        check(refused(*d, "power_rise_threshold", num(0)) && refused(*d, "power_drop_threshold", num(3201)) &&
              refused(*d, "led_brightness", num(101)) &&
              bytes(*d, "metering_only_mode", yes()) == B({0x14, 0x07, 0x14, 0x00, 0x02, 0x50, 0x00, 0x20, 0x01}) &&
              bytes(*d, "overload_protection", str("true")) == B({0x14, 0x07, 0x14, 0x00, 0x02, 0x60, 0x00, 0x20, 0x01}) &&
              bytes(*d, "overload_protection", int_v(0)) == B({0x14, 0x07, 0x14, 0x00, 0x02, 0x60, 0x00, 0x20, 0x00}) &&
              !dispatch_zcl(*d, 0x0000, 1, {0x18, 0x01, 0x0A, 0x01, 0xFF, 0x20, 0x32}, ctx).merged.find("led_brightness"),
              "w6_t7b3 3RSP02064Z: ranges, Bool forms, genBasic LED only with the code");
    } else check(false, "w6_t7b3: 3RSP02064Z resolves");
    for (const char* m : {"3RSP02028BZ", "3RSPE01044BZ"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7b3 %s: countdown 65536 / LED 101 refused, Reset only, onOff reporting", m);
        check(d && refused(*d, "countdown_to_turn_off", num(65536)) && refused(*d, "led_brightness", num(101)) &&
              refused(*d, "reset_total_energy", num(1)) && reports_attr(*d, 0x0006, 0x0000, 0, 3600), what);
    }
    // 3RKS030Z: set_weight_button is text (Number(value)); herdsman writeUInt8 refuses > 255 / < 0.
    if (const PreparedDefinition* d = named("3RKS030Z")) {
        check(bytes(*d, "set_weight_button", str("120")) == B({0x01, 0x00, 0x03, 0x78}) &&
              bytes(*d, "set_weight_button", num(255)) == B({0x01, 0x00, 0x03, 0xFF}) &&
              refused(*d, "set_weight_button", num(256)) && refused(*d, "set_weight_button", int_v(-1)) &&
              refused(*d, "set_weight_button", str("abc")) && t5_num(dispatch_zcl(*d, 0x0001, 1, report(0x0021, 0x20, {0xC8}), ctx), "battery", 100),
              "w6_t7b3 3RKS030Z: set_weight text / range, battery");
        // fzLocal.scale_weight: `${pound}lb ${parseFloat((oz % 16).toFixed(2))}oz` (JS %: dividend's sign).
        check(r_str(dispatch_zcl(*d, 0xFF0C, 1, report(0x0001, 0x29, {0xE8, 0x03}), ctx), "weight_pound_ounce", "2lb 3.27oz") &&
              r_str(dispatch_zcl(*d, 0xFF0C, 1, report(0x0001, 0x29, {0x9C, 0xFF}), ctx), "weight_pound_ounce", "-1lb -3.53oz"),
              "w6_t7b3 3RKS030Z: weight_pound_ounce as z2m prints it");
    } else check(false, "w6_t7b3: 3RKS030Z resolves");
}

#include "test_parity_sls_w6_t7b4.inc"
#include "test_parity_sls_w6_t7b5.inc"
#include "test_parity_sls_w6_t7c3.inc"
#include "test_parity_sls_w6_h.inc"
#include "test_parity_sls_w6_h2.inc"
#include "test_parity_sls_w6_h3.inc"
#include "test_parity_sls_w6_h5.inc"
#include "test_parity_sls_w6_h4.inc"
#include "test_parity_sls_w6_h4_fix1.inc"

int main() {
    w6_t6a_fix1_audit();
    w6_t1_overflow();
    w6_t1_registry_tuya_frames();
    w6_t1_registry_arena();
    w6_t1_store_and_types();
    w6_t1_identify();
    w6_t1_precision();
    w6_t1_labels();
    w6_t1_hue();
    w6_t1_led_control();
    w6_t1_lumi_pom();
    w6_t1_layouts();
    w6_t1_any_manufacturer();
    w6_t3_level_commands();
    w6_t3_battery();
    w6_t3_meter_polls();
    w6_t3_configure_reads();
    w6_t3_bind_cleanup();
    w6_t3_inching();
    w6_t3_gated();
    w6_t3_zyct202();
    w6_t3_meter_extras();
    w6_t3b_meter_configure();
    w6_t3b_fix1();
    w6_t2b_light_onoff_brightness();
    w6_t2b_fix1();
    w6_t4_locks();
    w6_t4_ias_wd();
    w6_t4_ballast();
    w6_t4_thermostats();
    w6_t4_listed();
    w6_t4_actions();
    w6_t4_fix1();
    w6_t4_fix2();
    w6_t4b_attr_settings();
    w6_t4b_fix1();
    w6_t5_efekta();
    w6_t5_batch_b();
    w6_t5b_lytko();
    w6_t5b_batch_b();
    w6_fix_t5();
    w6_fix_t5b();
    w6_t6a_danfoss();
    w6_t6a_danfoss_ally();
    w6_t6a_trvzb();
    w6_t6a_bosch();
    w6_t6a_eurotronic();
    w6_t6a2_sinope();
    w6_t6a2_moes();
    w6_t6a2_lidl();
    w6_t6a2_onokom();
    w6_t6a2_hive();
    w6_t6b_sonoff();
    w6_t6b_heiman();
    w6_t6b_inovelli();
    w6_t6b_yokis();
    w6_t6b_shelly();
    w6_t6b_third_reality();
    w6_t6b_gewiss();
    w6_t6b_sber();
    w6_t6b_schneider_fan();
    w6_t6b_gl_spi_206p();
    w6_t6b_awox_eglo();
    w6_t6b_lixee();
    w6_t6b_fix1();
    w6_t7a_actions();
    w6_t7a_binary_audit();
    w6_t7b_rows();
    w6_t7b_slacky();
    w6_t7b_bacchus();
    w6_t7b_edflab();
    w6_t7b_micasa();
    w6_t7b_halo();
    w6_t7b_fix1();
    w6_t7b_fix1_zg101k();
    w6_t7b2_slacky_ias();
    w6_t7b2_shelly();
    w6_t7b2_pushok();
    w6_t7b2_custom_diy();
    w6_t7b2_sber();
    w6_t7b2_energy_reset();
    w6_t7b2_micasa_gas();
    w6_t7c_binary_enums();
    w6_t7c_zero_expose();
    w6_t7c_t7b2_fix1();
    w6_t7c_renames();
    w6_t7c_ledger();
    w6_t7c_t7a_deferred();
    w6_t7c2_w3_tail();
    w6_t7c_fix1();
    w6_t7c2_w5_carry();
    w6_t7c2_fp400_hue();
    w6_t7c2_binbool();
    w6_t7b3_third_reality();
    w6_t7b3_third_reality_lights();
    w6_t7b3_gewiss();
    w6_t7c2_fix1();
    w6_t7b4_inovelli();
    w6_t7c2_fix2();
    w6_t7b3_fix1();
    w6_t7b4_sonoff_plans();
    w6_t7b5_easyiot();
    w6_t7b5_slacky_therm();
    w6_t7b5_makegood();
    w6_t7b5_lixee();
    w6_t7c3_os_thermostat();
    w6_t7c3_swv();
    w6_t7c3_sonoff_composites();
    w6_t7c3_t7b5_fix1();
    w6_t7c3_zero_expose();
    w6_t7c3_wall_clock();
    w6_t7c3_t7b4_minors();
    w6_t7c3_halo_weather();
    w6_h1_exposes_count();
    w6_h2_fractional_bounds();
    w6_h3_shelly_rpc();
    w6_h4_action_group();
    w6_h5_engo_idle();
    w6_h6_app_version();
    w6_h8_dedup();
    w6_h9_level_memory();
    w6_h_t7c3_fix1();
    w6_h7_blast_radius();
    w6_h2_writes();
    w6_h2_safety();
    w6_h2_icon2();
    w6_h2_minors();
    w6_h2_r06_setpoint();
    w6_h2_fix1();
    w6_h3_rows();
    w6_h5_rows();
    w6h4_vact();
    w6h4_gap();
    w6h4_fix1();
    w6h4_running_reset();
    if (g_failures) {
        std::printf("zhc_parity_sls_w6_tests: %d FAILED\n", g_failures);
        return 1;
    }
    std::printf("zhc_parity_sls_w6_tests: all passed\n");
    return 0;
}
