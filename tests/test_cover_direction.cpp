// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// C3 (SLS z2m parity round 2026-12-07): cover position direction. z2m fz.cover_position_tilt publishes
// position = 100 - currentPositionLiftPercentage (100 = open, CLOSE at lift 100) and tz.cover_position_tilt
// sends goToLiftPercentage(100 - position); under meta.coverInverted both are as is (CLOSE at lift 0). Tilt
// likewise. Values > 100 are dropped. Expected values come from z2m v26.139.0's converter code; the
// coverInverted list from z2m's definitions (meta.coverInverted / m.windowCovering({coverInverted: true})).
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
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
#include "definitions/_generic/_shared.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}


// The registries in zhc_adapter.cpp's order: vendor registries, tier E last.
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
std::span<const PreparedDefinition* const> all() {
    return std::span<const PreparedDefinition* const>(registries().data(), registries().size());
}

const PreparedDefinition& by_model(const char* model) {
    static const PreparedDefinition kNone{};
    for (const PreparedDefinition* d : all())
        if (d && d->model && std::strcmp(d->model, model) == 0) return *d;
    std::printf("  %s not registered\n", model);
    check(false, "definition found");
    return kNone;
}

// A write through the library's own selection (dispatch_to_zigbee), sent to endpoint `ep` (0 = not known).
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v, std::uint8_t ep = 0) {
    Encoded e{};
    std::uint8_t buf[64] = {};
    RuntimeContext& ctx = test_ctx();
    ctx.tz_endpoint = ep;
    const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    ctx.tz_endpoint = 0;
    if (r.ok) { e.ok = true; e.cluster = r.cluster_id; e.frame.assign(buf, buf + r.frame_size); }
    return e;
}
Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
Value str(const char* s)   { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value flag(bool b)         { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
// Cluster-specific command frame [fc tsn cmd payload…], closuresWindowCovering unless told.
bool is_cmd(const Encoded& e, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload,
            std::uint16_t cluster = 0x0102) {
    if (!e.ok || e.cluster != cluster || e.frame.size() != 3 + payload.size() || e.frame[2] != cmd) return false;
    return std::equal(payload.begin(), payload.end(), e.frame.begin() + 3);
}

DispatchResult frame_in(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep, std::vector<std::uint8_t> f) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(f.data(), f.size());
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}
// closuresWindowCovering attribute report: lift 0x0008 and / or tilt 0x0009 (uint8), 0xFF-free unless asked.
DispatchResult report(const PreparedDefinition& def, std::uint8_t ep, int lift, int tilt = -1) {
    std::vector<std::uint8_t> f{0x18, 0x01, 0x0A};
    if (lift >= 0) f.insert(f.end(), {0x08, 0x00, 0x20, std::uint8_t(lift)});
    if (tilt >= 0) f.insert(f.end(), {0x09, 0x00, 0x20, std::uint8_t(tilt)});
    return frame_in(def, 0x0102, ep, f);
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (d.exposes[i].name && std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}
// z2m's cover state: e.cover_position() / windowCovering's enum OPEN / CLOSE / STOP, state + set.
bool is_cover_state(const Expose* e) {
    if (!e || e->type != ExposeType::Enum || e->access != Access::StateSet || e->enum_count != 3) return false;
    return std::strcmp(e->enum_values[0], "OPEN") == 0 && std::strcmp(e->enum_values[1], "CLOSE") == 0 &&
           std::strcmp(e->enum_values[2], "STOP") == 0;
}
bool binds(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}
bool binds_cluster(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].cluster_id == cluster) return true;
    return false;
}
long num_of(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    if (!v) return -1;
    if (v->type == ValueType::Uint) return static_cast<long>(v->u);
    if (v->type == ValueType::Int) return static_cast<long>(v->i);
    if (v->type == ValueType::Float) return static_cast<long>(v->f);
    return -2;
}
bool str_is(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}

// ── samples: report -> position / tilt as z2m; write -> goToLift / goToTilt value as z2m ──

void plain_cover() {
    std::printf("plain generic cover (Ikea E1926, Somfy 1241755)\n");
    const PreparedDefinition& d = by_model("E1926");
    const DispatchResult half = report(d, 1, 30);
    check(num_of(half, "position") == 70 && str_is(half, "state", "OPEN"), "E1926 lift 30 -> position 70, OPEN");
    const DispatchResult shut = report(d, 1, 100);
    check(num_of(shut, "position") == 0 && str_is(shut, "state", "CLOSE"), "E1926 lift 100 -> position 0, CLOSE");
    const DispatchResult open = report(d, 1, 0);
    check(num_of(open, "position") == 100 && str_is(open, "state", "OPEN"), "E1926 lift 0 -> position 100, OPEN");
    check(!report(d, 1, 0xFF).merged.find("position"), "E1926 lift 0xFF dropped");
    check(is_cmd(encode(d, "position", num(30)), 0x05, {70}), "E1926 position 30 -> goToLiftPercentage 70");
    check(is_cmd(encode(d, "position", num(100)), 0x05, {0}), "E1926 position 100 -> goToLiftPercentage 0");
    check(is_cmd(encode(d, "state", str("OPEN")), 0x00, {}) && is_cmd(encode(d, "state", str("CLOSE")), 0x01, {}) &&
          is_cmd(encode(d, "state", str("STOP")), 0x02, {}), "E1926 state OPEN / CLOSE / STOP unchanged");

    const PreparedDefinition& s = by_model("1241755");   // generated, m.windowCovering({controls: ["lift"]})
    check(num_of(report(s, 1, 25), "position") == 75, "1241755 lift 25 -> position 75");
    check(is_cmd(encode(s, "position", num(25)), 0x05, {75}), "1241755 position 25 -> goToLiftPercentage 75");
}

void inverted_cover() {
    std::printf("z2m coverInverted cover (Smartwings WM25L-Z, Lumi ZNMHLDJ01LM)\n");
    const PreparedDefinition& d = by_model("WM25L-Z");
    const DispatchResult half = report(d, 1, 30);
    check(num_of(half, "position") == 30 && str_is(half, "state", "OPEN"), "WM25L-Z lift 30 -> position 30, OPEN");
    const DispatchResult shut = report(d, 1, 0);
    check(num_of(shut, "position") == 0 && str_is(shut, "state", "CLOSE"), "WM25L-Z lift 0 -> position 0, CLOSE");
    check(is_cmd(encode(d, "position", num(30)), 0x05, {30}), "WM25L-Z position 30 -> goToLiftPercentage 30");

    const PreparedDefinition& l = by_model("ZNMHLDJ01LM");
    const DispatchResult lt = report(l, 1, 30, 40);
    check(num_of(lt, "position") == 30 && num_of(lt, "tilt") == 40, "ZNMHLDJ01LM lift 30 / tilt 40 as is");
    check(is_cmd(encode(l, "position", num(30)), 0x05, {30}) && is_cmd(encode(l, "tilt", num(40)), 0x08, {40}),
          "ZNMHLDJ01LM position / tilt writes as is");
}

void tilt_cover() {
    std::printf("cover with tilt (Ubisys J1, Somfy 1245600, CP180335E-01, Smarli S-ZB-COV1-R251)\n");
    const PreparedDefinition& j = by_model("J1");
    const DispatchResult lt = report(j, 1, 40, 20);
    check(num_of(lt, "position") == 60 && num_of(lt, "tilt") == 80, "J1 lift 40 / tilt 20 -> position 60 / tilt 80");
    const DispatchResult unk = report(j, 1, 0xFF, 0xFF);
    check(!unk.merged.find("position") && !unk.merged.find("tilt"), "J1 0xFF (unknown) dropped");
    check(is_cmd(encode(j, "tilt", num(25)), 0x08, {75}), "J1 tilt 25 -> goToTiltPercentage 75");
    check(is_cmd(encode(j, "position", num(10)), 0x05, {90}), "J1 position 10 -> goToLiftPercentage 90");

    const PreparedDefinition& s = by_model("1245600");   // m.windowCovering({controls: ["tilt"]})
    check(num_of(report(s, 1, -1, 30), "tilt") == 70, "1245600 tilt 30 -> tilt 70");
    check(is_cmd(encode(s, "tilt", num(30)), 0x08, {70}), "1245600 tilt 30 -> goToTiltPercentage 70");

    const PreparedDefinition& c = by_model("CP180335E-01");
    check(num_of(report(c, 1, -1, 30), "tilt") == 70, "CP180335E-01 tilt 30 -> tilt 70");
    check(is_cmd(encode(c, "tilt", num(30)), 0x08, {70}), "CP180335E-01 tilt 30 -> goToTiltPercentage 70");

    const PreparedDefinition& m = by_model("S-ZB-COV1-R251");   // coverInverted, lift + tilt
    const DispatchResult mt = report(m, 1, 30, 20);
    check(num_of(mt, "position") == 30 && num_of(mt, "tilt") == 20, "S-ZB-COV1-R251 lift / tilt as is");
    check(is_cmd(encode(m, "tilt", num(25)), 0x08, {25}), "S-ZB-COV1-R251 tilt 25 -> goToTiltPercentage 25");
}

void tuya_zcl_cover() {
    std::printf("Tuya ZCL cover (Lonsonho QS-Zigbee-C01 TS130F, coverInverted) + Sber SBDV-00200 channel\n");
    const PreparedDefinition& d = by_model("QS-Zigbee-C01");
    const DispatchResult half = report(d, 1, 30);
    check(num_of(half, "position") == 30 && str_is(half, "state", "OPEN"), "QS-Zigbee-C01 lift 30 -> position 30");
    check(str_is(report(d, 1, 0), "state", "CLOSE"), "QS-Zigbee-C01 lift 0 -> CLOSE");
    check(is_cmd(encode(d, "position", num(40)), 0x05, {40}), "QS-Zigbee-C01 position 40 -> goToLiftPercentage 40");

    const PreparedDefinition& sb = by_model("SBDV-00200");   // sdevices.fz.cover_position_tilt: 100 - lift
    check(num_of(report(sb, 3, 20), "position_cover") == 80, "SBDV-00200 cover lift 20 -> position_cover 80");
}

// ── registry-wide: every windowCovering lift / tilt converter follows z2m's direction ──

// z2m v26.139.0 meta.coverInverted (or m.windowCovering({coverInverted: true})), plus GWA1531 (white label of
// GWA1231) and ZM-CSW032-D (its local fz publishes the lift percentage as is, CLOSE at 0).
constexpr const char* kInverted[] = {
    "CK-MG22-JLDJ-01(7015)", "MYRX25Z-1", "AM25B-1-25-ES-E-Z", "GWA1231", "GWA1531", "9135", "067776_inverted",
    "QS-Zigbee-C01", "11830304", "TS130F_dual", "QS-Zigbee-C03", "ZNMHLDJ01LM", "ZNCLDJ01LM", "C200",
    "DS-K02D/DS-K02E", "552-72301", "ROB_200-029-0", "ROB_200-010-0", "CCT5015-0001", "S520567",
    "MEG5113-0300/MEG5165-0000", "S-ZB-COV1-R251", "WM25L-Z", "SR-ZG9081A", "SR-ZG9098A-Win", "SR-ZG9080A",
    "TS130F", "MS-108ZR", "VES-ZB-MOT-019", "ZB-ERSM-01", "ZM-CSW032-D",
};
// Left alone by C3: z2m drives their position through a Tuya datapoint (GM25TEQ, ZC-LP01, ZM-AM02_cover) or
// genLevelCtrl (HS2CM-N-DC); the windowCovering converters these generated definitions carry never fire.
// TS0301_dual_rail_2: z2m's own converters split one lift percentage over two rails (checked in dual_rail()).
constexpr const char* kExcluded[] = {"HS2CM-N-DC", "GM25TEQ-TYZ-2/25", "ZC-LP01", "ZM-AM02_cover", "TS0301_dual_rail_2"};

template <std::size_t N> bool listed(const char* const (&list)[N], const char* model) {
    return model && std::any_of(list, list + N, [&](const char* m) { return std::strcmp(m, model) == 0; });
}
template <class C> bool uses(const C* const* list, std::size_t n, const C& conv) {
    return std::find(list, list + n, &conv) != list + n;
}

void registry_direction() {
    std::printf("registry: no raw generic cover converter outside coverInverted / exclusions\n");
    using namespace ::zhc::generic;
    int checked = 0;
    for (const PreparedDefinition* d : all()) {
        if (!d) continue;
        const auto fz = [&](const FzConverter& c) { return uses(d->from_zigbee, d->from_zigbee_count, c); };
        const auto tz = [&](const TzConverter& c) { return uses(d->to_zigbee, d->to_zigbee_count, c); };
        const bool raw_fz = fz(kFzCoverPosition) || fz(kFzCoverTilt);
        const bool raw_tz = tz(kTzCoverPosition) || tz(kTzCoverPositionLift) || tz(kTzCoverPositionTilt);
        const bool flip = fz(kFzCoverPositionTiltZ2m) || tz(kTzCoverPositionZ2m) || tz(kTzCoverTiltZ2m);
        const bool as_is = fz(kFzCoverPositionTiltZ2mInverted) || raw_tz;
        if (!(raw_fz || flip || as_is) || listed(kExcluded, d->model)) continue;
        ++checked;
        const bool inverted = listed(kInverted, d->model);
        if (raw_fz || (inverted ? flip : as_is)) {
            std::printf("  FAIL: %s/%s:%s%s%s\n", d->vendor ? d->vendor : "?", d->model ? d->model : "?",
                        raw_fz ? " raw generic fz" : "", inverted && flip ? " flips a coverInverted cover" : "",
                        !inverted && as_is ? " raw direction on a normal cover" : "");
            ++g_failures;
        }
    }
    std::printf("  %d cover definitions checked\n", checked);
    check(checked > 90, "the registry walk reaches the covers");
}

// Fix round 1, I-1: Sprut Drivent, m.windowCovering({controls: ["lift"]}) — decode and write both 100 - value.
void drivent() {
    std::printf("Sprut Drivent (vendor decoder next to the cover)\n");
    const PreparedDefinition& d = by_model("Drivent");
    const DispatchResult r = report(d, 1, 30);
    check(num_of(r, "position") == 70 && str_is(r, "state", "OPEN"), "Drivent lift 30 -> position 70, OPEN");
    check(num_of(report(d, 1, 100), "position") == 0, "Drivent lift 100 -> position 0");
    check(is_cmd(encode(d, "position", num(30)), 0x05, {70}), "Drivent position 30 -> goToLiftPercentage 70");
}

// Fix round 1, I-2: a cover's `state` is z2m's enum OPEN / CLOSE / STOP, never an on/off Binary.
void cover_state_exposes() {
    std::printf("cover state enum (BMCT-SLZ, Legrand 067776 / 067776A, Pushok, MEG5113, 5128.10)\n");
    for (const char* m : {"BMCT-SLZ", "067776", "067776A", "POK016", "POK017", "POK019", "MEG5113-0300/MEG5165-0000",
                          "5128.10"}) {
        const PreparedDefinition& d = by_model(m);
        if (!is_cover_state(find_expose(d, "state"))) { std::printf("  %s: ", m); check(false, "state is the cover enum"); }
    }
    // z2m has no on_off on these: no genOnOff decoder, writer or bind (a SPA enum write reaches the cover).
    for (const char* m : {"067776", "067776A", "POK016", "POK017", "POK019", "MEG5113-0300/MEG5165-0000"}) {
        const PreparedDefinition& d = by_model(m);
        const bool onoff = uses(d.from_zigbee, d.from_zigbee_count, ::zhc::generic::kFzOnOff) ||
                           uses(d.to_zigbee, d.to_zigbee_count, ::zhc::generic::kTzOnOff) || binds_cluster(d, 0x0006);
        if (onoff) { std::printf("  %s: ", m); check(false, "no genOnOff decoder / writer / bind"); }
    }
    const PreparedDefinition& m = by_model("MEG5113-0300/MEG5165-0000");
    check(is_cmd(encode(m, "state", str("CLOSE")), 0x01, {}), "MEG5113 state CLOSE -> downClose");
    const PreparedDefinition& l = by_model("067776");
    check(is_cmd(encode(l, "state", str("STOP")), 0x02, {}), "067776 state STOP -> stop");

    // Sber: the cover is the `cover` endpoint's (position_cover / state_cover).
    for (const char* sm : {"SBDV-00199", "SBDV-00200"}) {
        const PreparedDefinition& s = by_model(sm);
        const Expose* p = find_expose(s, "position_cover");
        check(is_cover_state(find_expose(s, "state_cover")) && p && p->access == Access::StateSet &&
              !find_expose(s, "position"), "Sber state_cover enum + position_cover");
    }
}

// Fix round 1, I-2: Bosch BMCT-SLZ (z2m slzExtends): the shutter on endpoint 1 (`state` = tz.cover_state, fz
// cover_position_tilt), the relays on 2 / 3 (state_left / state_right = tz.on_off / fz.on_off).
void bmct_slz() {
    std::printf("Bosch BMCT-SLZ state by endpoint\n");
    const PreparedDefinition& d = by_model("BMCT-SLZ");
    for (const char* k : {"state_left", "state_right"}) {
        const Expose* e = find_expose(d, k);
        check(e && e->type == ExposeType::Binary && e->access == Access::StateSet, "BMCT-SLZ relay state Binary");
    }
    check(binds(d, 2, 0x0006) && binds(d, 3, 0x0006) && !binds(d, 1, 0x0006) && binds(d, 1, 0x0102),
          "BMCT-SLZ binds genOnOff on 2 / 3, windowCovering on 1");
    check(is_cmd(encode(d, "state", str("OPEN"), 1), 0x00, {}), "BMCT-SLZ ep1 OPEN -> upOpen");
    check(is_cmd(encode(d, "state", str("CLOSE"), 1), 0x01, {}), "BMCT-SLZ ep1 CLOSE -> downClose");
    check(is_cmd(encode(d, "state", str("STOP"), 1), 0x02, {}), "BMCT-SLZ ep1 STOP -> stop");
    check(is_cmd(encode(d, "state", str("ON"), 1), 0x00, {}), "BMCT-SLZ ep1 ON -> upOpen (tz.cover_state)");
    check(is_cmd(encode(d, "state", str("ON"), 2), 0x01, {}, 0x0006), "BMCT-SLZ ep2 ON -> genOnOff on");
    check(is_cmd(encode(d, "state", flag(false), 3), 0x00, {}, 0x0006), "BMCT-SLZ ep3 false -> genOnOff off");
    check(!encode(d, "state", str("OPEN"), 2).ok, "BMCT-SLZ ep2 OPEN refused (tz.on_off)");
    check(is_cmd(encode(d, "state", str("OPEN")), 0x00, {}) &&
          is_cmd(encode(d, "state", str("OFF")), 0x00, {}, 0x0006), "BMCT-SLZ endpoint not known: by value");
    const DispatchResult c = report(d, 1, 0);
    check(str_is(c, "state", "OPEN") && num_of(c, "position") == 100, "BMCT-SLZ ep1 lift 0 -> state OPEN, position 100");
    const DispatchResult on = frame_in(d, 0x0006, 2, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x10, 0x01});
    const Value* sl = on.merged.find("state_left");
    check(sl && sl->type == ValueType::Bool && sl->b && !on.merged.find("state"), "BMCT-SLZ ep2 onOff -> state_left");
}

// Fix round 1 (I-1 / I-2): every registered definition with a windowCovering decoder or writer, whatever the
// converter (vendor ones too), is driven like the device: a lift 30 / tilt 20 report on each endpoint it binds
// windowCovering on (else its default endpoint or 1) must publish z2m's position / tilt, every cover state it
// publishes must be exposed as z2m's enum, and position 30 / tilt 25 must go out as z2m sends them.
// Besides meta.coverInverted, z2m publishes as is for the Aqara curtains on lumi's own converters.
constexpr const char* kAsIsOwn[] = {"ZNCLDJ11LM", "ZNCLDJ12LM", "ZNCLDJ14LM", "ZNGZDJ11LM", "ZNGZDJ16LM",
                                    "ZNJLBL01LM", "ZNCLBL01LM"};
// z2m publishes the cover state of this remote but exposes position only.
constexpr const char* kStateUnexposed[] = {"QZR-ZIG2400"};

bool starts_key(const char* k, const char* base) {
    const std::size_t n = std::strlen(base);
    return std::strncmp(k, base, n) == 0 && (k[n] == '\0' || k[n] == '_');
}

void registry_probe() {
    std::printf("registry probe: decode + write of every windowCovering cover\n");
    int probed = 0;
    for (const PreparedDefinition* d : all()) {
        if (!d || listed(kExcluded, d->model)) continue;
        bool cover = false;
        for (std::size_t i = 0; i < d->from_zigbee_count && !cover; ++i)
            cover = d->from_zigbee[i] && d->from_zigbee[i]->cluster &&
                    std::strcmp(d->from_zigbee[i]->cluster, "closuresWindowCovering") == 0;
        for (std::size_t i = 0; i < d->to_zigbee_count && !cover; ++i)
            cover = d->to_zigbee[i] && d->to_zigbee[i]->cluster_id == 0x0102;
        if (!cover) continue;
        const bool as_is = listed(kInverted, d->model) || listed(kAsIsOwn, d->model);
        const long want_p = as_is ? 30 : 70, want_t = as_is ? 20 : 80;
        std::vector<std::uint8_t> eps;
        for (std::size_t i = 0; i < d->bindings_count; ++i)
            if (d->bindings[i].cluster_id == 0x0102 && std::find(eps.begin(), eps.end(), d->bindings[i].endpoint) == eps.end())
                eps.push_back(d->bindings[i].endpoint);
        // No cover bind (e.g. Sber SBDV-00199 / 00200: z2m binds endpoint 3 only in cover mode): the `cover` label.
        for (std::size_t i = 0; eps.empty() && i < d->endpoint_map_count; ++i)
            if (d->endpoint_map[i].label && std::strcmp(d->endpoint_map[i].label, "cover") == 0)
                eps.push_back(d->endpoint_map[i].endpoint);
        if (eps.empty()) eps.push_back(d->default_endpoint ? d->default_endpoint : 1);
        const char* why = nullptr;
        bool decoded = false;
        for (std::uint8_t ep : eps) {
            const DispatchResult r = report(*d, ep, 30, 20);
            for (std::size_t i = 0; i < r.merged.count; ++i) {
                const char* k = r.merged.items[i].key;
                const Value& v = r.merged.items[i].value;
                if (!k) continue;
                const long n = v.type == ValueType::Uint ? static_cast<long>(v.u)
                             : v.type == ValueType::Float ? static_cast<long>(v.f) : -1;
                if (starts_key(k, "position")) { decoded = true; if (n != want_p) why = "position direction"; }
                if (starts_key(k, "tilt") && n != want_t) why = "tilt direction";
                if (starts_key(k, "state") && v.type == ValueType::StringRef && !listed(kStateUnexposed, d->model) &&
                    !is_cover_state(find_expose(*d, k))) why = "cover state not exposed as z2m's enum";
            }
        }
        const Encoded p = encode(*d, "position", num(30), eps[0]);
        if (p.ok && p.cluster == 0x0102 && p.frame.size() == 4 && p.frame[2] == 0x05 && p.frame[3] != (as_is ? 30 : 70))
            why = "position write direction";
        const Encoded t = encode(*d, "tilt", num(25), eps[0]);
        if (t.ok && t.cluster == 0x0102 && t.frame.size() == 4 && t.frame[2] == 0x08 && t.frame[3] != (as_is ? 25 : 75))
            why = "tilt write direction";
        if (decoded || p.ok) ++probed;
        if (why) {
            std::printf("  FAIL: %s/%s: %s\n", d->vendor ? d->vendor : "?", d->model ? d->model : "?", why);
            ++g_failures;
        }
    }
    std::printf("  %d covers probed\n", probed);
    check(probed > 90, "the probe reaches the covers");
}

// tuya.ts fzLocal / tzLocal TS0301_dual_rail_2 (W5-T5 batch C2): the lift percentage N goes through as is
// (no 100 - N): position N, bottom rail mapNumberRange(N, 50, 100, 0, 100) above 50, top rail
// mapNumberRange(N, 0, 50, 0, 100) below 50; a position write is goToLiftPercentage N.
void dual_rail() {
    std::printf("TS0301_dual_rail_2: z2m's own rail split\n");
    const PreparedDefinition& d = by_model("TS0301_dual_rail_2");
    const DispatchResult r = report(d, 1, 30);
    auto num_of = [&](const char* k) {
        const Value* v = r.merged.find(k);
        return v && v->type == ValueType::Uint ? static_cast<long>(v->u) : -1L;
    };
    check(num_of("position") == 30 && num_of("position_bottom") == 0 && num_of("position_top") == 60,
          "dual rail: N 30 -> position 30, bottom 0, top 60");
    const Encoded p = encode(d, "position", num(30), 1);
    check(p.ok && p.cluster == 0x0102 && p.frame.size() == 4 && p.frame[2] == 0x05 && p.frame[3] == 30,
          "dual rail: position 30 -> goToLiftPercentage 30");
}

}  // namespace

int main() {
    std::printf("== C3 cover direction ==\n");
    plain_cover();
    inverted_cover();
    tilt_cover();
    tuya_zcl_cover();
    registry_direction();
    // Fix round 1.
    drivent();
    cover_state_exposes();
    bmct_slz();
    registry_probe();
    dual_rail();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
