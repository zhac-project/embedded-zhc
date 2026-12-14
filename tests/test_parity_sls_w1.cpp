// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 1, against
// zigbee-herdsman-converters v26.139.0. Expected exposes come from the z2m
// oracle (zhac-tools/parity/z2m_oracle/z2m_exposes.json), decode values from
// z2m's converter code. Worklists and reports: zhac-tools/parity/sls_2026_12_07/.
#include <algorithm>
#include <cassert>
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
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}
bool approx(float a, float b, float eps = 0.01f) { return std::fabs(a - b) <= eps; }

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

const PreparedDefinition& def_for(const char* zm, const char* manu) {
    static const PreparedDefinition kNone{};
    const PreparedDefinition* d = find_definition(zm, manu, all());
    if (!d) { std::printf("  %s/%s resolves to nothing\n", zm, manu); check(false, "definition found"); }
    return d ? *d : kNone;
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}
bool has_expose(const PreparedDefinition& d, const char* name) { return find_expose(d, name) != nullptr; }
bool has_option(const Expose* e, const char* value) {
    for (std::size_t i = 0; e && i < e->enum_count; ++i)
        if (std::strcmp(e->enum_values[i], value) == 0) return true;
    return false;
}

// Outbound: encode one key through the definition's to_zigbee list.
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::uint8_t endpoint = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v, RuntimeContext* in = nullptr) {
    Encoded e{};
    RuntimeContext own{};
    RuntimeContext& ctx = in ? *in : own;
    std::uint8_t buf[96] = {};
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || (c->key && std::strcmp(c->key, key) != 0)) continue;   // null key = wildcard
        std::size_t n = 0;
        if (c->fn(key, v, *c, def, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n) && n) {
            e.ok = true; e.cluster = c->cluster_id; e.endpoint = c->endpoint;
            e.frame.assign(buf, buf + n);
            return e;
        }
    }
    return e;
}
Value str(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value flag(bool b)       { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
// ZCL writeAttributes frame [fc (manu lo hi) tsn 0x02 attr lo hi type value…].
bool is_write(const Encoded& e, std::uint16_t cluster, std::uint16_t attr, std::uint8_t type, std::uint32_t v,
              std::uint16_t manu = 0) {
    const std::size_t o = manu ? 2 : 0;
    if (!e.ok || e.cluster != cluster || e.frame.size() < 7 + o || e.frame[2 + o] != 0x02) return false;
    if (manu && (e.frame[1] != (manu & 0xFF) || e.frame[2] != (manu >> 8))) return false;
    std::uint32_t got = 0;
    for (std::size_t i = 6 + o; i < e.frame.size(); ++i) got |= std::uint32_t(e.frame[i]) << (8 * (i - 6 - o));
    return e.frame[3 + o] == (attr & 0xFF) && e.frame[4 + o] == (attr >> 8) && e.frame[5 + o] == type && got == v;
}

// ── ZCL path ────────────────────────────────────────────────────────
DispatchResult dispatch_in(RuntimeContext& ctx, const PreparedDefinition& def, std::uint16_t cluster_id,
                           std::uint8_t src_ep, std::span<const std::uint8_t> bytes) {
    InboundApsFrame raw{};
    raw.cluster_id   = cluster_id;
    raw.src_endpoint = src_ep;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = bytes;
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, ctx);
}
DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster_id, std::uint8_t src_ep,
                        std::span<const std::uint8_t> bytes) {
    return dispatch_in(test_ctx(), def, cluster_id, src_ep, bytes);
}
// Attribute report, plain (frame control 0x18) or with a manufacturer code (0x1C).
struct Report {
    std::vector<std::uint8_t> v;
    Report() : v{0x18, 0x01, 0x0A} {}
    explicit Report(std::uint16_t manu) : v{0x1C, std::uint8_t(manu & 0xFF), std::uint8_t(manu >> 8), 0x01, 0x0A} {}
    Report& u8(std::uint16_t attr, std::uint8_t type, std::uint8_t val) {
        v.insert(v.end(), {std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type, val}); return *this; }
    Report& u16(std::uint16_t attr, std::uint8_t type, std::uint16_t val) {
        v.insert(v.end(), {std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type,
                           std::uint8_t(val & 0xFF), std::uint8_t(val >> 8)}); return *this; }
    // Any width: the value bytes little-endian (u32, single float, strings with their length byte).
    Report& raw(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> val) {
        v.insert(v.end(), {std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type});
        v.insert(v.end(), val); return *this; }
    std::span<const std::uint8_t> span() const { return std::span<const std::uint8_t>(v.data(), v.size()); }
};
float r_float(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    if (!v) return -1e9f;
    if (v->type == ValueType::Float) return v->f;
    if (v->type == ValueType::Int)   return static_cast<float>(v->i);
    if (v->type == ValueType::Uint)  return static_cast<float>(v->u);
    return -1e9f;
}
bool r_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}
bool r_bool(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
const char* r_action(const DispatchResult& r) {
    const Value* v = r.merged.find("action");
    return v && v->type == ValueType::StringRef && v->str ? v->str : "";
}

// ── W1-T1: Aqara/Xiaomi wall switches QBKG* ─────────────────────────

// z2m access bits 1 state / 2 set / 4 get; the hub has no get bit, so a set
// bit means StateSet and anything else State.
constexpr Access S = Access::State;
constexpr Access SS = Access::StateSet;
struct Ex { const char* name; Access access; };
struct Switch { const char* zm; const char* model; std::initializer_list<Ex> exposes; };

// Every expose of the z2m oracle, per model.
const Switch kSwitches[] = {
    {"lumi.ctrl_neutral2", "QBKG03LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"action", S}}},
    {"lumi.ctrl_neutral1", "QBKG04LM", {{"state", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.ctrl_ln2.aq1", "QBKG12LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"energy", S}, {"power", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"action", S}}},
    {"lumi.switch.b1lacn02", "QBKG21LM", {{"state", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.switch.b2lacn02", "QBKG22LM", {{"state_left", SS}, {"state_right", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"action", S}}},
    {"lumi.switch.b1nacn02", "QBKG23LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.switch.b2nacn02", "QBKG24LM", {{"state_left", SS}, {"state_right", SS}, {"energy", S}, {"power", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"action", S}}},
    {"lumi.switch.l3acn3", "QBKG25LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"operation_mode_left", SS}, {"operation_mode_center", SS}, {"operation_mode_right", SS}, {"mode_switch", SS}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.switch.b1lacn01", "QBKG17LM", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.b2lacn01", "QBKG18LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.b1nacn01", "QBKG19LM", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"action", S}}},
    {"lumi.switch.b2nacn01", "QBKG20LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"action", S}}},
    {"lumi.switch.n3acn3", "QBKG26LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"operation_mode_left", SS}, {"operation_mode_center", SS}, {"operation_mode_right", SS}, {"power", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"voltage", S}, {"energy", S}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.l1acn1", "QBKG27LM", {{"state", SS}, {"device_temperature", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"operation_mode", SS}, {"power_outage_count", S}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.l2acn1", "QBKG28LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"power_outage_memory", SS}, {"flip_indicator_light", SS}, {"led_disabled_night", SS}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.l3acn1", "QBKG29LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_outage_memory", SS}, {"flip_indicator_light", SS}, {"led_disabled_night", SS}, {"power_outage_count", S}, {"operation_mode_left", SS}, {"operation_mode_center", SS}, {"operation_mode_right", SS}, {"mode_switch", SS}, {"device_temperature", S}, {"action", S}}},
    {"lumi.switch.n1acn1", "QBKG30LM", {{"state", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"device_temperature", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"operation_mode", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.switch.n2acn1", "QBKG31LM", {{"state_left", SS}, {"state_right", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"device_temperature", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.switch.n3acn1", "QBKG32LM", {{"state_left", SS}, {"state_right", SS}, {"state_center", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"device_temperature", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"operation_mode_center", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.switch.b3l01", "QBKG33LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode_left", SS}, {"operation_mode_center", SS}, {"operation_mode_right", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.b3n01", "QBKG34LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode_left", SS}, {"operation_mode_center", SS}, {"operation_mode_right", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"action", S}}},
    {"lumi.switch.b1lc04", "QBKG38LM", {{"state", SS}, {"power_outage_memory", SS}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"operation_mode", SS}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.b2lc04", "QBKG39LM", {{"state_left", SS}, {"state_right", SS}, {"device_temperature", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"mode_switch", SS}, {"power_outage_memory", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.b1nc01", "QBKG40LM", {{"state", SS}, {"power_outage_memory", SS}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.switch.b2nc01", "QBKG41LM", {{"state_left", SS}, {"state_right", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"power_outage_memory", SS}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"action", S}}},
    // Fix round 1: acn029 / acn030 are z2m's H1M switches, not QBKG40LM / QBKG41LM.
    {"lumi.switch.acn029", "ZNQBKG24LM", {{"state", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"device_temperature", S}, {"operation_mode", SS}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.acn030", "ZNQBKG25LM", {{"power", S}, {"energy", S}, {"voltage", S}, {"state_left", SS}, {"state_right", SS}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"action", S}}},
};

bool has(const Switch& s, const char* name) {
    for (const Ex& e : s.exposes) if (std::strcmp(e.name, name) == 0) return true;
    return false;
}

void w1_t1_exposes() {
    std::printf("W1-T1 QBKG exposes as the z2m oracle\n");
    for (const Switch& s : kSwitches) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (!d.model || std::strcmp(d.model, s.model) != 0) {
            std::printf("  %s -> %s\n", s.zm, d.model ? d.model : "none"); check(false, "QBKG resolves"); continue;
        }
        for (const Ex& e : s.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) {
                std::printf("  %s %s: %s\n", s.model, e.name, x ? "wrong access" : "missing");
                check(false, "z2m expose present with z2m access");
            }
        }
        // A multi-rocker publishes state_<rocker> only, as z2m does.
        if (has(s, "state_left") && has_expose(d, "state")) {
            std::printf("  %s\n", s.model); check(false, "multi-rocker exposes no plain state");
        }
    }
}

// lumi_action_multistate / lumiAction: genMultistateInput presentValue (u16) from
// the button's endpoint. The decoded value must also be an action option.
void w1_t1_multistate_actions() {
    std::printf("W1-T1 QBKG genMultistateInput actions\n");
    const struct { const char* zm; std::uint8_t ep; std::uint16_t raw; const char* want; } acts[] = {
        // QBKG12LM / QBKG24LM: buttonLookup {5 left, 6 right, 7 both}, full actionLookup.
        {"lumi.ctrl_ln2.aq1", 5, 1, "single_left"}, {"lumi.ctrl_ln2.aq1", 6, 2, "double_right"},
        {"lumi.ctrl_ln2.aq1", 7, 0, "hold_both"}, {"lumi.ctrl_ln2.aq1", 5, 255, "release_left"},
        {"lumi.switch.b2nacn02", 5, 1, "single_left"}, {"lumi.switch.b2nacn02", 7, 2, "double_both"},
        // No buttonLookup: the action alone.
        {"lumi.switch.b1nacn02", 1, 1, "single"}, {"lumi.switch.b1nacn02", 1, 255, "release"},
        {"lumi.switch.l1acn1", 1, 2, "double"}, {"lumi.switch.n1acn1", 1, 1, "single"},
        {"lumi.switch.b1lc04", 1, 2, "double"}, {"lumi.switch.b1nc01", 1, 1, "single"},
        // {41 left, 42 right, 51 both}.
        {"lumi.switch.l2acn1", 41, 1, "single_left"}, {"lumi.switch.l2acn1", 51, 2, "double_both"},
        {"lumi.switch.n2acn1", 42, 2, "double_right"}, {"lumi.switch.b2lc04", 41, 2, "double_left"},
        {"lumi.switch.b2nc01", 51, 1, "single_both"},
        // {41 left, 42 center, 43 right, 51 left_center, 52 left_right, 53 center_right, 61 all}.
        {"lumi.switch.l3acn3", 41, 1, "single_left"}, {"lumi.switch.l3acn3", 61, 2, "double_all"},
        {"lumi.switch.n3acn3", 42, 2, "double_center"}, {"lumi.switch.n3acn3", 52, 1, "single_left_right"},
        {"lumi.switch.l3acn1", 53, 1, "single_center_right"}, {"lumi.switch.n3acn1", 43, 2, "double_right"},
        // T1 lumiAction: actionLookup {single 1, double 2}.
        {"lumi.switch.b1lacn01", 1, 1, "single"}, {"lumi.switch.b1nacn01", 1, 2, "double"},
        {"lumi.switch.b2lacn01", 41, 1, "single_left"}, {"lumi.switch.b2nacn01", 51, 2, "double_both"},
        {"lumi.switch.b3l01", 53, 1, "single_center_right"}, {"lumi.switch.b3n01", 61, 2, "double_all"},
        // ZNQBKG24LM: no buttonLookup; ZNQBKG25LM: {41 left, 42 right, 51 both}.
        {"lumi.switch.acn029", 1, 2, "double"}, {"lumi.switch.acn030", 41, 1, "single_left"},
        {"lumi.switch.acn030", 51, 2, "double_both"},
    };
    for (const auto& a : acts) {
        const PreparedDefinition& d = def_for(a.zm, "LUMI");
        Report r; r.u16(0x0055, 0x21, a.raw);
        const DispatchResult res = dispatch(d, 0x0012, a.ep, r.span());
        if (std::strcmp(r_action(res), a.want) != 0 || !has_option(find_expose(d, "action"), a.want)) {
            std::printf("  %s ep %u value %u: got '%s' want '%s'\n", d.model, unsigned(a.ep), unsigned(a.raw),
                        r_action(res), a.want);
            check(false, "QBKG multistate action");
        }
    }
    // Nothing for an endpoint the buttonLookup does not name, nor (T1) a value outside {1, 2}.
    const struct { const char* zm; std::uint8_t ep; std::uint16_t raw; } none[] = {
        {"lumi.ctrl_ln2.aq1", 1, 1}, {"lumi.switch.l2acn1", 1, 1}, {"lumi.switch.l3acn3", 44, 1},
        {"lumi.switch.b1lacn01", 1, 0}, {"lumi.switch.b2lacn01", 41, 255}, {"lumi.switch.b3l01", 41, 3},
    };
    for (const auto& n : none) {
        const PreparedDefinition& d = def_for(n.zm, "LUMI");
        Report r; r.u16(0x0055, 0x21, n.raw);
        if (dispatch(d, 0x0012, n.ep, r.span()).merged.find("action")) {
            std::printf("  %s ep %u value %u\n", d.model, unsigned(n.ep), unsigned(n.raw));
            check(false, "QBKG: no action outside z2m's lookups");
        }
    }
}

// lumi_action: a rocker press arrives as a genOnOff onOff report (the raw byte,
// 2 = double) from endpoint 4 / 5 / 6; a report with a truthy 0xF000 is the
// relay's own and no action.
void w1_t1_onoff_actions() {
    std::printf("W1-T1 QBKG genOnOff (lumi_action) actions\n");
    static RuntimeStore<1> store;
    auto ctx_with_store = []() -> RuntimeContext& {
        RuntimeContext& ctx = test_ctx();
        ctx.store = &store;
        ctx.store_get = &RuntimeStore<1>::get;
        ctx.device_index = 0;
        return ctx;
    };
    auto press = [&](const PreparedDefinition& d, std::uint8_t ep, std::uint8_t raw) {
        Report r; r.u8(0x0000, 0x10, raw);
        return dispatch_in(ctx_with_store(), d, 0x0006, ep, r.span());
    };
    // QBKG03LM / QBKG22LM: {4 left, 5 right, 6 both}, {0 hold, 1 release, 2 double};
    // a release publishes hold_release after a hold, single otherwise.
    for (const char* zm : {"lumi.ctrl_neutral2", "lumi.switch.b2lacn02"}) {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const Expose* ae = find_expose(d, "action");
        const char* got[4] = {};
        std::string g0 = r_action(press(d, 4, 2)); got[0] = g0.c_str();
        std::string g1 = r_action(press(d, 5, 0)); got[1] = g1.c_str();
        std::string g2 = r_action(press(d, 5, 1)); got[2] = g2.c_str();
        std::string g3 = r_action(press(d, 6, 1)); got[3] = g3.c_str();
        const char* want[4] = {"double_left", "hold_right", "hold_release_right", "single_both"};
        for (int i = 0; i < 4; ++i) {
            if (std::strcmp(got[i], want[i]) != 0 || !has_option(ae, want[i])) {
                std::printf("  %s step %d: got '%s' want '%s'\n", d.model, i, got[i], want[i]);
                check(false, "QBKG03LM/QBKG22LM lumi_action");
            }
        }
    }
    // QBKG04LM / QBKG21LM: endpoint 4 only, no button name.
    for (const char* zm : {"lumi.ctrl_neutral1", "lumi.switch.b1lacn02"}) {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const Expose* ae = find_expose(d, "action");
        std::string a = r_action(press(d, 4, 2));
        std::string b = r_action(press(d, 4, 0));
        std::string c = r_action(press(d, 4, 1));
        std::string e = r_action(press(d, 4, 1));
        const bool ep5_silent = !press(d, 5, 1).merged.find("action");
        if (a != "double" || b != "hold" || c != "hold_release" || e != "single" || !ep5_silent ||
            !has_option(ae, "double") || !has_option(ae, "hold") || !has_option(ae, "hold_release") ||
            !has_option(ae, "single")) {
            std::printf("  %s: '%s' '%s' '%s' '%s' ep5 silent %d\n", d.model, a.c_str(), b.c_str(), c.c_str(),
                        e.c_str(), ep5_silent);
            check(false, "QBKG04LM/QBKG21LM lumi_action");
        }
    }
    // QBKG12LM: {0 single, 1 single}, {4 left, 5 right, 6 both}.
    {
        const PreparedDefinition& d = def_for("lumi.ctrl_ln2.aq1", "LUMI");
        check(std::string(r_action(press(d, 4, 1))) == "single_left" &&
                  std::string(r_action(press(d, 6, 0))) == "single_both",
              "QBKG12LM lumi_action");
    }
    // The relay's own report (0xF000 set): state, no action.
    {
        const PreparedDefinition& d = def_for("lumi.ctrl_neutral2", "LUMI");
        Report r; r.u8(0x0000, 0x10, 1).raw(0xF000, 0x23, {0x01, 0x00, 0x00, 0x00});
        const DispatchResult res = dispatch(d, 0x0006, 2, r.span());
        check(!res.merged.find("action") && r_bool(res, "state_left", true),
              "QBKG03LM relay report: state_left ON, no action");
    }
}

// Relay state per rocker endpoint (z2m endpoint map) and the tz.on_off routing.
void w1_t1_states() {
    std::printf("W1-T1 QBKG rocker endpoints\n");
    struct Rocker { const char* key; std::uint8_t ep; };
    const struct { const char* zm; std::initializer_list<Rocker> rockers; } maps[] = {
        {"lumi.ctrl_neutral2", {{"state_left", 2}, {"state_right", 3}}},
        {"lumi.switch.b2lacn02", {{"state_left", 2}, {"state_right", 3}}},
        {"lumi.ctrl_ln2.aq1", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2nacn02", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2lacn01", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2nacn01", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.l2acn1", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.n2acn1", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2lc04", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2nc01", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.l3acn3", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.n3acn3", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.l3acn1", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.n3acn1", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.b3l01", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.b3n01", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.b1lacn01", {{"state", 1}}}, {"lumi.switch.b1nacn01", {{"state", 1}}},
        {"lumi.switch.b1nacn02", {{"state", 1}}}, {"lumi.switch.l1acn1", {{"state", 1}}},
        {"lumi.switch.n1acn1", {{"state", 1}}}, {"lumi.switch.b1lc04", {{"state", 1}}},
        {"lumi.switch.b1nc01", {{"state", 1}}},
        {"lumi.switch.acn029", {{"state", 1}}},
        {"lumi.switch.acn030", {{"state_left", 1}, {"state_right", 2}}},
    };
    for (const auto& m : maps) {
        const PreparedDefinition& d = def_for(m.zm, "LUMI");
        for (const Rocker& k : m.rockers) {
            Report r; r.u8(0x0000, 0x10, 1).raw(0xF000, 0x23, {0x01, 0x00, 0x00, 0x00});
            const bool decoded = r_bool(dispatch(d, 0x0006, k.ep, r.span()), k.key, true);
            const Encoded e = encode(d, k.key, str("ON"));
            // A plain `state` goes where the caller sends it (endpoint 1 here).
            const bool routed = e.ok && e.cluster == 0x0006 &&
                                (e.endpoint == k.ep || (e.endpoint == 0 && std::strcmp(k.key, "state") == 0));
            if (!decoded || !routed) {
                std::printf("  %s %s @%u: decoded %d routed %d (ep %u)\n", d.model, k.key, unsigned(k.ep), decoded,
                            routed, unsigned(e.endpoint));
                check(false, "QBKG rocker state on z2m's endpoint");
            }
        }
    }
    // QBKG04LM / QBKG21LM: z2m endpoint {system: 1, default: 2}.
    for (const char* zm : {"lumi.ctrl_neutral1", "lumi.switch.b1lacn02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.u8(0x0000, 0x10, 0).raw(0xF000, 0x23, {0x01, 0x00, 0x00, 0x00});
        check(d.default_endpoint == 2 && r_bool(dispatch(d, 0x0006, 2, r.span()), "state", false),
              "QBKG04LM/QBKG21LM relay on endpoint 2");
    }
}

// lumi_specific settings read back (0xFCC0, code 0x115F) and their writes.
void w1_t1_settings() {
    std::printf("W1-T1 QBKG settings\n");
    for (const Switch& s : kSwitches) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (has(s, "flip_indicator_light")) {
            Report r(0x115F); r.u8(0x00F0, 0x20, 1);
            if (!r_bool(dispatch(d, 0xFCC0, 1, r.span()), "flip_indicator_light", true) ||
                !is_write(encode(d, "flip_indicator_light", str("ON")), 0xFCC0, 0x00F0, 0x20, 1, 0x115F)) {
                std::printf("  %s\n", s.model); check(false, "flip_indicator_light read / write (0x00F0)");
            }
        }
        if (has(s, "power_outage_memory")) {
            Report r(0x115F); r.u8(0x0201, 0x10, 1);
            if (!r_bool(dispatch(d, 0xFCC0, 1, r.span()), "power_outage_memory", true) ||
                !is_write(encode(d, "power_outage_memory", flag(true)), 0xFCC0, 0x0201, 0x10, 1, 0x115F)) {
                std::printf("  %s\n", s.model); check(false, "power_outage_memory read / write (0x0201)");
            }
        }
        if (has(s, "led_disabled_night")) {
            Report r(0x115F); r.u8(0x0203, 0x10, 1);
            if (!r_bool(dispatch(d, 0xFCC0, 1, r.span()), "led_disabled_night", true) ||
                !is_write(encode(d, "led_disabled_night", flag(true)), 0xFCC0, 0x0203, 0x10, 1, 0x115F)) {
                std::printf("  %s\n", s.model); check(false, "led_disabled_night read / write (0x0203)");
            }
        }
        if (has(s, "mode_switch")) {
            Report r(0x115F); r.u16(0x0004, 0x21, 4);
            if (!r_str(dispatch(d, 0xFCC0, 1, r.span()), "mode_switch", "anti_flicker_mode") ||
                !is_write(encode(d, "mode_switch", str("quick_mode")), 0xFCC0, 0x0004, 0x21, 1, 0x115F)) {
                std::printf("  %s\n", s.model); check(false, "mode_switch read / write (0x0004)");
            }
        }
    }
}

// power (genAnalogInput presentValue, lumi_power / lumiPower), energy from the
// MI struct (genBasic 0xFF01 tag 149) and the 0x00F7 heartbeat (tags 149 / 151 / 152).
void w1_t1_metering() {
    std::printf("W1-T1 QBKG power / energy / current\n");
    for (const char* zm : {"lumi.ctrl_ln2.aq1", "lumi.switch.b1nacn02", "lumi.switch.b2nacn02", "lumi.switch.n3acn3",
                           "lumi.switch.n1acn1", "lumi.switch.n2acn1", "lumi.switch.n3acn1", "lumi.switch.b1nacn01",
                           "lumi.switch.b2nacn01", "lumi.switch.acn029", "lumi.switch.acn030"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.raw(0x0055, 0x39, {0x00, 0x00, 0xBC, 0x41});   // 23.5 W
        if (!approx(r_float(dispatch(d, 0x000C, 1, r.span()), "power"), 23.5f)) {
            std::printf("  %s\n", d.model); check(false, "power from genAnalogInput presentValue");
        }
    }
    // lumi_basic: MI struct tag 149 (single float 1.5) -> energy as is.
    for (const char* zm : {"lumi.ctrl_ln2.aq1", "lumi.switch.b1nacn02", "lumi.switch.b2nacn02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.raw(0xFF01, 0x42, {0x06, 0x95, 0x39, 0x00, 0x00, 0xC0, 0x3F});
        if (!approx(r_float(dispatch(d, 0x0000, 1, r.span()), "energy"), 1.5f)) {
            std::printf("  %s\n", d.model); check(false, "energy from the 0xFF01 MI struct (tag 149)");
        }
    }
    // QBKG23LM lumi_basic: tag 1 as is, then tag 150 x 0.1 over it (z2m handles the
    // keys in ascending order): 3000, then 2302.0 -> 230.2 V; e.voltage() is in V.
    {
        const PreparedDefinition& d = def_for("lumi.switch.b1nacn02", "LUMI");
        Report r; r.raw(0xFF01, 0x42, {0x0A, 0x01, 0x21, 0xB8, 0x0B, 0x96, 0x39, 0x00, 0xE0, 0x0F, 0x45});
        const Expose* v = find_expose(d, "voltage");
        check(approx(r_float(dispatch(d, 0x0000, 1, r.span()), "voltage"), 230.2f) && v && v->unit &&
                  std::strcmp(v->unit, "V") == 0,
              "QBKG23LM voltage from MI tag 150 x 0.1, in V");
    }
    // lumiElectricityMeter: 0x00F7 tags 149 energy, 151 current x 0.001.
    for (const char* zm : {"lumi.switch.b1nacn01", "lumi.switch.b2nacn01", "lumi.switch.b3n01"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r(0x115F);
        r.raw(0x00F7, 0x41, {0x0C, 0x95, 0x39, 0x00, 0x00, 0x10, 0x40, 0x97, 0x39, 0x00, 0x00, 0xF0, 0x42});
        const DispatchResult res = dispatch(d, 0xFCC0, 1, r.span());
        if (!approx(r_float(res, "energy"), 2.25f) || !approx(r_float(res, "current"), 0.12f, 0.001f)) {
            std::printf("  %s\n", d.model); check(false, "energy / current from the 0x00F7 heartbeat");
        }
    }
}

// ── W1-T1 fix round 1 ───────────────────────────────────────────────

bool t1_has_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}
const ReportingSpec* t1_report(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster, std::uint16_t attr) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].endpoint == ep && d.reports[i].cluster_id == cluster && d.reports[i].attr_id == attr)
            return &d.reports[i];
    return nullptr;
}

// I1: z2m lumiOnOff -> modernExtend.onOff configure: setupAttributes binds genOnOff
// and reports onOff {MIN 0, MAX 65000, change 1} on every endpoint with genOnOff;
// lumiPower reports genAnalogInput presentValue {10 s, 1 h, 5}.
void w1_t1_fix1_configure() {
    std::printf("W1-T1 fix 1: T1 genOnOff bind / report per rocker, lumiPower reporting\n");
    const struct { const char* zm; std::initializer_list<std::uint8_t> eps; bool power; } t1[] = {
        {"lumi.switch.b1lacn01", {1}, false},    {"lumi.switch.b2lacn01", {1, 2}, false},
        {"lumi.switch.b1nacn01", {1}, true},     {"lumi.switch.b2nacn01", {1, 2}, true},
        {"lumi.switch.b3l01", {1, 2, 3}, false}, {"lumi.switch.b3n01", {1, 2, 3}, false},
    };
    for (const auto& t : t1) {
        const PreparedDefinition& d = def_for(t.zm, "LUMI");
        for (std::uint8_t ep : t.eps) {
            const ReportingSpec* r = t1_report(d, ep, 0x0006, 0x0000);
            if (!t1_has_bind(d, ep, 0x0006) || !r || r->attr_type != 0x10 || r->min_interval != 0 ||
                r->max_interval != 65000 || r->reportable_change != 1 || r->manufacturer_code != 0) {
                std::printf("  %s ep %u\n", d.model, unsigned(ep)); check(false, "genOnOff bind + onOff report");
            }
        }
        const ReportingSpec* p = t1_report(d, 1, 0x000C, 0x0055);
        const bool power_ok = p && p->attr_type == 0x39 && p->min_interval == 10 && p->max_interval == 3600 &&
                              p->reportable_change == 0x40A00000u;   // 5.0f
        if (power_ok != t.power) { std::printf("  %s\n", d.model); check(false, "lumiPower presentValue reporting"); }
        for (std::size_t i = 0; i < d.bindings_count; ++i)
            check(d.bindings[i].cluster_id != 0xFCC0, "no 0xFCC0 bind");
    }
}

// I2: lumi_action_multistate drops a transaction number the same endpoint sent in
// the last 10 s (utils.ts hasAlreadyProcessedMessage); lumiAction (T1) does not.
void w1_t1_fix1_dedup() {
    std::printf("W1-T1 fix 1: multistate re-send de-dup\n");
    static RuntimeStore<1> store;
    static std::uint32_t now = 5000;
    auto press = [](const PreparedDefinition& d, std::uint8_t ep, std::uint8_t tsn, std::uint16_t raw) {
        RuntimeContext& ctx = test_ctx();
        ctx.store = &store;
        ctx.store_get = &RuntimeStore<1>::get;
        ctx.device_index = 0;
        ctx.now_ms = [] { return now; };
        Report r; r.v[1] = tsn; r.u16(0x0055, 0x21, raw);
        return std::string(r_action(dispatch_in(ctx, d, 0x0012, ep, r.span())));
    };
    {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for("lumi.switch.l2acn1", "LUMI");   // QBKG28LM
        const std::string a = press(d, 41, 0x20, 1), b = press(d, 41, 0x20, 1), c = press(d, 42, 0x20, 1),
                          e = press(d, 41, 0x21, 2);
        now += 11000;
        const std::string f = press(d, 41, 0x21, 2);
        if (a != "single_left" || !b.empty() || c != "single_right" || e != "double_left" || f != "double_left") {
            std::printf("  QBKG28LM: '%s' '%s' '%s' '%s' '%s'\n", a.c_str(), b.c_str(), c.c_str(), e.c_str(), f.c_str());
            check(false, "QBKG28LM: a re-sent frame is one action, per endpoint, for 10 s");
        }
    }
    for (const char* zm : {"lumi.switch.l1acn1", "lumi.ctrl_ln2.aq1", "lumi.switch.l3acn3", "lumi.switch.l2aeu1",
                           "lumi.switch.b2naus01", "lumi.switch.b1naus01"}) {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const std::uint8_t ep = std::strcmp(zm, "lumi.switch.l1acn1") == 0 || std::strcmp(zm, "lumi.switch.b1naus01") == 0
                                    ? 1 : std::strcmp(zm, "lumi.ctrl_ln2.aq1") == 0 ? 5 : 41;
        const std::string a = press(d, ep, 0x30, 1), b = press(d, ep, 0x30, 1);
        if (a.empty() || !b.empty()) {
            std::printf("  %s: '%s' '%s'\n", d.model, a.c_str(), b.c_str());
            check(false, "lumi_action_multistate re-send published once");
        }
    }
    {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for("lumi.switch.b2lacn01", "LUMI");   // QBKG18LM, lumiAction
        check(press(d, 41, 0x40, 1) == "single_left" && press(d, 41, 0x40, 1) == "single_left",
              "QBKG18LM lumiAction: no de-dup (actionEnumLookup)");
    }
}

// Minor: relay state from the MI struct (lumi_basic 0xFF01) and the 0x00F7
// heartbeat (lumi_specific), numericAttributes2Payload cases 100 / 101 / 102.
void w1_t1_fix1_relay_state() {
    std::printf("W1-T1 fix 1: relay state from MI tags 100 / 101 / 102\n");
    auto f7 = [](const PreparedDefinition& d, std::initializer_list<std::uint8_t> tags) {
        Report r(0x115F);
        std::vector<std::uint8_t> v{static_cast<std::uint8_t>(tags.size())};
        v.insert(v.end(), tags);
        r.v.insert(r.v.end(), {0xF7, 0x00, 0x41});
        r.v.insert(r.v.end(), v.begin(), v.end());
        return dispatch(d, 0xFCC0, 1, r.span());
    };
    auto ff01 = [](const PreparedDefinition& d, std::initializer_list<std::uint8_t> tags) {
        Report r;
        r.v.insert(r.v.end(), {0x01, 0xFF, 0x42, static_cast<std::uint8_t>(tags.size())});
        r.v.insert(r.v.end(), tags);
        return dispatch(d, 0x0000, 1, r.span());
    };
    {
        const DispatchResult r = f7(def_for("lumi.switch.b2lacn01", "LUMI"), {0x64, 0x10, 0x01, 0x65, 0x10, 0x00});
        check(r_bool(r, "state_left", true) && r_bool(r, "state_right", false), "QBKG18LM heartbeat tags 100 / 101");
    }
    {
        const DispatchResult r =
            f7(def_for("lumi.switch.l3acn3", "LUMI"), {0x64, 0x10, 0x00, 0x65, 0x10, 0x01, 0x66, 0x10, 0x01});
        check(r_bool(r, "state_left", false) && r_bool(r, "state_center", true) && r_bool(r, "state_right", true),
              "QBKG25LM heartbeat tags 100 / 101 / 102");
    }
    {
        // QBKG33LM is in z2m's 101 / 102 lists, not in its 100 list.
        const DispatchResult r =
            f7(def_for("lumi.switch.b3l01", "LUMI"), {0x64, 0x10, 0x01, 0x65, 0x10, 0x01, 0x66, 0x10, 0x00});
        check(!r.merged.find("state_left") && r_bool(r, "state_center", true) && r_bool(r, "state_right", false),
              "QBKG33LM heartbeat tags 101 / 102 only");
    }
    for (const char* zm : {"lumi.ctrl_neutral2", "lumi.ctrl_ln2.aq1"}) {
        const DispatchResult r = ff01(def_for(zm, "LUMI"), {0x64, 0x10, 0x01, 0x65, 0x20, 0x00});
        check(r_bool(r, "state_left", true) && r_bool(r, "state_right", false), "QBKG03LM / QBKG12LM MI tags 100 / 101");
    }
    {
        const DispatchResult r = f7(def_for("lumi.switch.l2acn1", "LUMI"), {0x64, 0x10, 0x01, 0x65, 0x10, 0x01});
        check(!r.merged.find("state_left") && !r.merged.find("state_right"), "QBKG28LM: not in z2m's lists");
    }
}

// Minors: QBKG03LM / QBKG22LM endpoint 1 is z2m's `system` (postfixWithEndpointName);
// model IDs: lumi.switch.b3nacn02 stays on QBKG29LM.
void w1_t1_fix1_minors() {
    std::printf("W1-T1 fix 1: endpoint 1 of QBKG03LM / QBKG22LM, model IDs\n");
    for (const char* zm : {"lumi.ctrl_neutral2", "lumi.switch.b2lacn02"}) {
        Report r; r.u8(0x0000, 0x10, 1).raw(0xF000, 0x23, {0x01, 0x00, 0x00, 0x00});
        const DispatchResult res = dispatch(def_for(zm, "LUMI"), 0x0006, 1, r.span());
        check(r_bool(res, "state_system", true) && !res.merged.find("state"), "endpoint 1 -> state_system");
    }
    const PreparedDefinition& d = def_for("lumi.switch.b3nacn02", "LUMI");
    check(d.model && std::strcmp(d.model, "QBKG29LM") == 0, "lumi.switch.b3nacn02 -> QBKG29LM");
}

// ── W1-T2: Aqara/Xiaomi switches and relays (SSM-U*, WS-EUK*, WS-USC*, WS-K*,
//    ZNQBKG38-45LM, ZNXNKG*, LLKZMK*, ZNTGMK12LM) ──────────────────────

// Every expose of the z2m oracle, per model. Left out, deferred: LLKZMK11LM
// power_outage_memory (two genBasic 0xFFF0 writes) and WS-K05E level_config
// (a nested composite: execute_if_off, on/off_transition_time, on_level).
const Switch kSwitchesT2[] = {
    {"lumi.switch.n0agl1", "SSM-U01", {{"state", SS}, {"energy", S}, {"power", S}, {"device_temperature", S}, {"power_outage_memory", SS}, {"power_outage_count", S}, {"switch_type", SS}, {"voltage", S}, {"current", S}}},
    {"lumi.switch.l0agl1", "SSM-U02", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"power_outage_count", S}, {"device_temperature", S}}},
    {"lumi.switch.l1aeu1", "WS-EUK01", {{"state", SS}, {"power_outage_memory", SS}, {"flip_indicator_light", SS}, {"led_disabled_night", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"operation_mode", SS}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.n1aeu1", "WS-EUK03", {{"state", SS}, {"power", S}, {"energy", S}, {"flip_indicator_light", SS}, {"power_outage_memory", SS}, {"device_temperature", S}, {"led_disabled_night", SS}, {"power_outage_count", S}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.switch.n2aeu1", "WS-EUK04", {{"state_left", SS}, {"state_right", SS}, {"power", S}, {"energy", S}, {"operation_mode_left", SS}, {"operation_mode_right", SS}, {"device_temperature", S}, {"power_outage_memory", SS}, {"flip_indicator_light", SS}, {"led_disabled_night", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.switch.rkna01", "ZNXNKG01LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode", SS}, {"action_rotation_angle", S}, {"action_rotation_angle_speed", S}, {"action_rotation_percent", S}, {"action_rotation_percent_speed", S}, {"action_rotation_time", S}, {"action_rotation_button_state", S}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"action", S}}},
    {"lumi.remote.rkba01", "ZNXNKG02LM", {{"operation_mode", SS}, {"battery", S}, {"voltage", S}, {"action_rotation_angle", S}, {"action_rotation_angle_speed", S}, {"action_rotation_percent", S}, {"action_rotation_percent_speed", S}, {"action_rotation_time", S}, {"action_rotation_button_state", S}, {"sensitivity", SS}, {"action", S}}},
    {"lumi.switch.b1laus01", "WS-USC01", {{"state", SS}, {"flip_indicator_light", SS}, {"power_outage_memory", SS}, {"operation_mode", SS}, {"mode_switch", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"action", S}}},
    {"lumi.switch.b2laus01", "WS-USC02", {{"state_top", SS}, {"state_bottom", SS}, {"operation_mode_top", SS}, {"operation_mode_bottom", SS}, {"mode_switch", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"flip_indicator_light", SS}, {"power_outage_memory", SS}, {"action", S}}},
    {"lumi.relay.c2acn01", "LLKZMK11LM", {{"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"state_l1", SS}, {"state_l2", SS}, {"power_outage_count", S}, {"interlock", SS}}},
    {"lumi.switch.acn047", "LLKZMK12LM", {{"state_l1", SS}, {"state_l2", SS}, {"power", S}, {"current", S}, {"energy", S}, {"voltage", S}, {"device_temperature", S}, {"switch_type", SS}, {"power_on_behavior", SS}, {"operation_mode_l1", SS}, {"operation_mode_l2", SS}, {"interlock", SS}, {"mode", SS}, {"pulse_length", SS}, {"action", S}}},
    {"lumi.light.cwacn1", "ZNTGMK12LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}}},
    {"lumi.switch.acn048", "ZNQBKG38LM", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode", SS}, {"lock_relay", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action", S}}},
    {"lumi.switch.acn049", "ZNQBKG39LM", {{"state_top", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action", S}}},
    {"lumi.switch.acn054", "ZNQBKG40LM", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_center", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_center", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action", S}}},
    {"lumi.switch.acn055", "ZNQBKG41LM", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_center", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_center", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action", S}}},
    {"lumi.switch.acn056", "ZNQBKG42LM", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode", SS}, {"lock_relay", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action_slide_time", S}, {"action_slide_speed", S}, {"action_slide_relative_displacement", S}, {"action_slide_time_delta", S}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.acn057", "ZNQBKG43LM", {{"state_top", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action_slide_time", S}, {"action_slide_speed", S}, {"action_slide_relative_displacement", S}, {"action_slide_time_delta", S}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.acn058", "ZNQBKG44LM", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_center", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_center", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action_slide_time", S}, {"action_slide_speed", S}, {"action_slide_relative_displacement", S}, {"action_slide_time_delta", S}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.acn059", "ZNQBKG45LM", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_center", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_center", SS}, {"lock_relay_bottom", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"click_mode", SS}, {"action_slide_time", S}, {"action_slide_speed", S}, {"action_slide_relative_displacement", S}, {"action_slide_time_delta", S}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.acn061", "WS-K01D", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_outage_memory", SS}, {"operation_mode", SS}, {"energy", S}, {"voltage", S}, {"current", S}, {"power", S}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.switch.agl009", "WS-K07E", {{"power", S}, {"current", S}, {"energy", S}, {"led_indicator", SS}, {"flip_indicator_light", SS}, {"state_up", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_up", SS}, {"lock_relay_up", SS}, {"multi_click_down", SS}, {"action", S}}},
    {"lumi.switch.agl007", "WS-K05E", {{"state", SS}, {"brightness", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power", S}, {"energy", S}, {"voltage", S}, {"current", S}, {"led_indicator", SS}, {"flip_indicator_light", SS}, {"mode_switch", SS}, {"operation_mode_power", SS}, {"operation_mode_bright", SS}, {"operation_mode_dim", SS}, {"power_on_behavior", SS}, {"multi_click_power", SS}, {"multi_click_bright", SS}, {"multi_click_dim", SS}, {"phase", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"action", S}}},
    {"lumi.switch.agl006", "WS-K04E", {{"power", S}, {"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"operation_mode_center", SS}, {"operation_mode_bottom", SS}, {"lock_relay_top", SS}, {"lock_relay_center", SS}, {"lock_relay_bottom", SS}, {"multi_click_wireless", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.agl004", "WS-K02E", {{"power", S}, {"state_top", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_top", SS}, {"lock_relay_top", SS}, {"multi_click_wireless", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"mode_switch", SS}, {"action", S}}},
    {"lumi.switch.agl005", "WS-K03E", {{"power", S}, {"state_up", SS}, {"state_down", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"operation_mode_up", SS}, {"operation_mode_down", SS}, {"lock_relay_up", SS}, {"lock_relay_down", SS}, {"led_disabled_night", SS}, {"flip_indicator_light", SS}, {"mode_switch", SS}, {"action", S}}},
};

void w1_t2_exposes() {
    std::printf("W1-T2 exposes as the z2m oracle\n");
    for (const Switch& s : kSwitchesT2) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (!d.model || std::strcmp(d.model, s.model) != 0) {
            std::printf("  %s -> %s\n", s.zm, d.model ? d.model : "none"); check(false, "W1-T2 model resolves"); continue;
        }
        bool per_rocker = false;
        for (const Ex& e : s.exposes) {
            per_rocker = per_rocker || std::strncmp(e.name, "state_", 6) == 0;
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) {
                std::printf("  %s %s: %s\n", s.model, e.name, x ? "wrong access" : "missing");
                check(false, "z2m expose present with z2m access");
            }
        }
        if (per_rocker && has_expose(d, "state")) {
            std::printf("  %s\n", s.model); check(false, "per-rocker device exposes no plain state");
        }
    }
    // zigbeeModels ZHAC had filed under these definitions that z2m gives other models:
    // lumi.switch.l0acn1 is DLKZMK12LM (single switch module, as SSM-U02), not a
    // double-rocker WS-EUK04; lumi.dimmer.rcbac1 is ZNDDMK11LM (light strip driver),
    // not the ZNXNKG01LM knob.
    const PreparedDefinition& m = def_for("lumi.switch.l0acn1", "LUMI");
    check(m.model && std::strcmp(m.model, "DLKZMK12LM") == 0, "lumi.switch.l0acn1 on z2m's DLKZMK12LM (W5-T4)");
    const PreparedDefinition& k = def_for("lumi.dimmer.rcbac1", "LUMI");
    check(k.model && std::strcmp(k.model, "ZNDDMK11LM") == 0 && has_expose(k, "state_l1") &&
              has_expose(k, "brightness_l1"),
          "lumi.dimmer.rcbac1 is ZNDDMK11LM and keeps its light (z2m's l1 / l2 names)");
}

// lumi_action_multistate / lumiAction: genMultistateInput presentValue (u16). The
// decoded value must also be an action option.
void w1_t2_actions() {
    std::printf("W1-T2 genMultistateInput actions\n");
    const struct { const char* zm; std::uint8_t ep; std::uint16_t raw; const char* want; } acts[] = {
        // lumi_action_multistate, no buttonLookup.
        {"lumi.switch.l1aeu1", 1, 1, "single"}, {"lumi.switch.n1aeu1", 1, 2, "double"},
        {"lumi.switch.b1laus01", 1, 1, "single"},
        // {41 left, 42 right, 51 both} and {41 top, 42 bottom, 51 both}.
        {"lumi.switch.n2aeu1", 41, 1, "single_left"}, {"lumi.switch.n2aeu1", 51, 2, "double_both"},
        {"lumi.switch.b2laus01", 41, 1, "single_top"}, {"lumi.switch.b2laus01", 42, 2, "double_bottom"},
        {"lumi.switch.b2laus01", 51, 1, "single_both"},
        // lumiAction {hold 0, single 1, double 2, release 255}, no endpoint names.
        {"lumi.switch.rkna01", 1, 0, "hold"}, {"lumi.switch.rkna01", 1, 255, "release"},
        {"lumi.remote.rkba01", 1, 2, "double"},
        // lumiAction() = {single 1}.
        {"lumi.switch.acn048", 1, 1, "single"}, {"lumi.switch.acn056", 1, 1, "single"},
        {"lumi.switch.acn047", 1, 1, "single_l1"}, {"lumi.switch.acn047", 2, 1, "single_l2"},
        // lumiAction {single 1, double 2}.
        {"lumi.switch.acn061", 1, 2, "double"},
        // {hold, single, double, release} on the device's endpoint names.
        {"lumi.switch.acn049", 1, 0, "hold_top"}, {"lumi.switch.acn049", 2, 255, "release_bottom"},
        {"lumi.switch.acn057", 2, 2, "double_bottom"},
        {"lumi.switch.acn054", 2, 1, "single_center"}, {"lumi.switch.acn054", 3, 2, "double_bottom"},
        {"lumi.switch.acn058", 3, 0, "hold_bottom"},
        {"lumi.switch.acn055", 4, 1, "single_wireless"}, {"lumi.switch.acn059", 1, 2, "double_top"},
        {"lumi.switch.agl006", 4, 0, "hold_wireless"}, {"lumi.switch.agl006", 2, 1, "single_center"},
        {"lumi.switch.agl004", 1, 1, "single_top"}, {"lumi.switch.agl004", 4, 2, "double_wireless"},
        {"lumi.switch.agl005", 1, 1, "single_up"}, {"lumi.switch.agl005", 2, 2, "double_down"},
        {"lumi.switch.agl009", 1, 1, "single_up"}, {"lumi.switch.agl009", 4, 2, "double_down"},
        {"lumi.switch.agl007", 1, 1, "single_power"}, {"lumi.switch.agl007", 2, 0, "hold_bright"},
        {"lumi.switch.agl007", 3, 255, "release_dim"},
    };
    for (const auto& a : acts) {
        const PreparedDefinition& d = def_for(a.zm, "LUMI");
        Report r; r.u16(0x0055, 0x21, a.raw);
        const DispatchResult res = dispatch(d, 0x0012, a.ep, r.span());
        if (std::strcmp(r_action(res), a.want) != 0 || !has_option(find_expose(d, "action"), a.want)) {
            std::printf("  %s ep %u value %u: got '%s' want '%s'\n", d.model, unsigned(a.ep), unsigned(a.raw),
                        r_action(res), a.want);
            check(false, "W1-T2 multistate action");
        }
    }
    // Nothing outside the lookup (z2m getFromLookupByValue throws).
    const struct { const char* zm; std::uint8_t ep; std::uint16_t raw; } none[] = {
        {"lumi.switch.acn047", 1, 2}, {"lumi.switch.acn048", 1, 2}, {"lumi.switch.acn061", 1, 0},
        {"lumi.switch.acn049", 1, 3},
    };
    for (const auto& n : none) {
        const PreparedDefinition& d = def_for(n.zm, "LUMI");
        Report r; r.u16(0x0055, 0x21, n.raw);
        if (dispatch(d, 0x0012, n.ep, r.span()).merged.find("action")) {
            std::printf("  %s ep %u value %u\n", d.model, unsigned(n.ep), unsigned(n.raw));
            check(false, "W1-T2: no action outside z2m's lookup");
        }
    }
}

// lumiSlider (Z1 Pro): manuSpecificLumi 652 → action slider_*, with 561 / 562 /
// 563 / 769 as reported.
void w1_t2_slider() {
    std::printf("W1-T2 Z1 Pro slider\n");
    for (const char* zm : {"lumi.switch.acn056", "lumi.switch.acn057", "lumi.switch.acn058", "lumi.switch.acn059"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r(0x115F);
        r.u8(0x028C, 0x20, 4).u16(0x0231, 0x21, 120).u16(0x0232, 0x21, 300).u8(0x0233, 0x20, 25).u16(0x0301, 0x21, 40);
        const DispatchResult res = dispatch(d, 0xFCC0, 1, r.span());
        if (!r_str(res, "action", "slider_up") || !has_option(find_expose(d, "action"), "slider_up") ||
            !approx(r_float(res, "action_slide_time"), 120) || !approx(r_float(res, "action_slide_speed"), 300) ||
            !approx(r_float(res, "action_slide_relative_displacement"), 25) ||
            !approx(r_float(res, "action_slide_time_delta"), 40)) {
            std::printf("  %s: action '%s'\n", d.model, r_action(res)); check(false, "Z1 Pro slider");
        }
        Report h(0x115F); h.u8(0x028C, 0x20, 3);
        check(r_str(dispatch(d, 0xFCC0, 1, h.span()), "action", "slider_hold"), "Z1 Pro slider_hold");
    }
}

// Relay state per rocker endpoint (z2m endpoint map) and tz.on_off routing.
void w1_t2_states() {
    std::printf("W1-T2 rocker endpoints\n");
    struct Rocker { const char* key; std::uint8_t ep; };
    const std::initializer_list<Rocker> tcb = {{"state_top", 1}, {"state_center", 2}, {"state_bottom", 3}};
    const struct { const char* zm; std::initializer_list<Rocker> rockers; } maps[] = {
        {"lumi.switch.n0agl1", {{"state", 1}}}, {"lumi.switch.l0agl1", {{"state", 1}}},
        {"lumi.switch.l0acn1", {{"state", 1}}}, {"lumi.switch.l1aeu1", {{"state", 1}}},
        {"lumi.switch.n1aeu1", {{"state", 1}}}, {"lumi.switch.b1laus01", {{"state", 1}}},
        {"lumi.switch.acn061", {{"state", 1}}}, {"lumi.switch.acn048", {{"state", 1}}},
        {"lumi.switch.acn056", {{"state", 1}}}, {"lumi.light.cwacn1", {{"state", 1}}},
        {"lumi.switch.agl007", {{"state", 1}}},
        {"lumi.switch.n2aeu1", {{"state_left", 1}, {"state_right", 2}}},
        {"lumi.switch.b2laus01", {{"state_top", 1}, {"state_bottom", 2}}},
        {"lumi.relay.c2acn01", {{"state_l1", 1}, {"state_l2", 2}}},
        {"lumi.switch.acn047", {{"state_l1", 1}, {"state_l2", 2}}},
        {"lumi.switch.rkna01", {{"state_left", 1}, {"state_center", 2}, {"state_right", 3}}},
        {"lumi.switch.acn049", {{"state_top", 1}, {"state_bottom", 2}}},
        {"lumi.switch.acn057", {{"state_top", 1}, {"state_bottom", 2}}},
        {"lumi.switch.acn054", tcb}, {"lumi.switch.acn055", tcb}, {"lumi.switch.acn058", tcb},
        {"lumi.switch.acn059", tcb}, {"lumi.switch.agl006", tcb},
        {"lumi.switch.agl004", {{"state_top", 1}}},
        {"lumi.switch.agl005", {{"state_up", 1}, {"state_down", 2}}},
        {"lumi.switch.agl009", {{"state_up", 1}}},
    };
    for (const auto& m : maps) {
        const PreparedDefinition& d = def_for(m.zm, "LUMI");
        for (const Rocker& k : m.rockers) {
            Report r; r.u8(0x0000, 0x10, 1);
            const bool decoded = r_bool(dispatch(d, 0x0006, k.ep, r.span()), k.key, true);
            const Encoded e = encode(d, k.key, str("ON"));
            const bool routed = e.ok && e.cluster == 0x0006 &&
                                (e.endpoint == k.ep || (e.endpoint == 0 && std::strcmp(k.key, "state") == 0));
            if (!decoded || !routed) {
                std::printf("  %s %s @%u: decoded %d routed %d (ep %u)\n", d.model, k.key, unsigned(k.ep), decoded,
                            routed, unsigned(e.endpoint));
                check(false, "W1-T2 rocker state on z2m's endpoint");
            }
        }
    }
}

Value num(std::uint32_t u) { Value v{}; v.type = ValueType::Uint; v.u = u; return v; }
bool same(const Value* v, const Value& w) {
    if (!v) return false;
    if (w.type == ValueType::StringRef) return v->type == ValueType::StringRef && v->str && std::strcmp(v->str, w.str) == 0;
    if (w.type == ValueType::Bool) return v->type == ValueType::Bool && v->b == w.b;
    const float f = v->type == ValueType::Uint ? float(v->u) : v->type == ValueType::Int ? float(v->i)
                  : v->type == ValueType::Float ? v->f : -1e9f;
    return approx(f, w.type == ValueType::Float ? w.f : float(w.u));
}

// A manuSpecificLumi setting (code 0x115F): its report from `ep` reads back as
// `key` = `want` (from another endpoint not at all), and writing `in` sends
// `attr` = `wire` of `type` to `ep` (0: the plain key, wherever the caller sends it).
void setting(const char* zm, const char* key, std::uint8_t ep, std::uint16_t attr, std::uint8_t type,
             const Value& in, std::uint32_t wire, std::uint32_t report, const Value& want) {
    const PreparedDefinition& d = def_for(zm, "LUMI");
    auto rep = [&](std::uint8_t from) {
        Report r(0x115F);
        if (type == 0x21) r.u16(attr, type, static_cast<std::uint16_t>(report));
        else r.u8(attr, type, static_cast<std::uint8_t>(report));
        return dispatch(d, 0xFCC0, from, r.span());
    };
    const bool read = same(rep(ep ? ep : 1).merged.find(key), want);
    const bool gated = ep == 0 || !rep(ep == 1 ? 2 : 1).merged.find(key);
    const Encoded e = encode(d, key, in);
    const bool wrote = is_write(e, 0xFCC0, attr, type, wire, 0x115F) && e.endpoint == ep;
    if (!read || !gated || !wrote) {
        std::printf("  %s %s @%u: read %d gated %d write %d\n", d.model, key, unsigned(ep), read, gated, wrote);
        check(false, "W1-T2 setting read back / written");
    }
}

void w1_t2_settings() {
    std::printf("W1-T2 settings\n");
    // The settings W1-T1's switches have too, on every model whose oracle has them.
    for (const Switch& s : kSwitchesT2) {
        if (has(s, "power_outage_memory"))
            setting(s.zm, "power_outage_memory", 0, 0x0201, 0x10, flag(true), 1, 1, flag(true));
        if (has(s, "led_disabled_night"))
            setting(s.zm, "led_disabled_night", 0, 0x0203, 0x10, flag(true), 1, 1, flag(true));
        if (has(s, "flip_indicator_light"))
            setting(s.zm, "flip_indicator_light", 0, 0x00F0, 0x20, str("ON"), 1, 1, flag(true));
        if (has(s, "mode_switch"))
            setting(s.zm, "mode_switch", 0, 0x0004, 0x21, str("quick_mode"), 1, 4, str("anti_flicker_mode"));
        if (has(s, "click_mode"))   // lumiClickMode({attribute: 0x0286}) {fast 1, multi 2}
            setting(s.zm, "click_mode", 0, 0x0286, 0x20, str("fast"), 1, 2, str("multi"));
        if (has(s, "lock_relay")) setting(s.zm, "lock_relay", 0, 0x0285, 0x20, flag(true), 1, 1, flag(true));
    }
    // lumiLockRelay per rocker: 0x0285 on the rocker's endpoint.
    const struct { const char* zm; const char* key; std::uint8_t ep; } locks[] = {
        {"lumi.switch.acn049", "lock_relay_top", 1}, {"lumi.switch.acn049", "lock_relay_bottom", 2},
        {"lumi.switch.acn057", "lock_relay_top", 1}, {"lumi.switch.acn057", "lock_relay_bottom", 2},
        {"lumi.switch.acn054", "lock_relay_top", 1}, {"lumi.switch.acn054", "lock_relay_center", 2},
        {"lumi.switch.acn054", "lock_relay_bottom", 3}, {"lumi.switch.acn055", "lock_relay_bottom", 3},
        {"lumi.switch.acn058", "lock_relay_center", 2}, {"lumi.switch.acn059", "lock_relay_top", 1},
        {"lumi.switch.agl006", "lock_relay_bottom", 3}, {"lumi.switch.agl004", "lock_relay_top", 1},
        {"lumi.switch.agl005", "lock_relay_up", 1}, {"lumi.switch.agl005", "lock_relay_down", 2},
        {"lumi.switch.agl009", "lock_relay_up", 1},
    };
    for (const auto& l : locks) setting(l.zm, l.key, l.ep, 0x0285, 0x20, flag(true), 1, 1, flag(true));
    // lumiMultiClick: 0x0286 {true 2, false 1} on the button's endpoint.
    const struct { const char* zm; const char* key; std::uint8_t ep; } clicks[] = {
        {"lumi.switch.agl009", "multi_click_down", 4}, {"lumi.switch.agl004", "multi_click_wireless", 4},
        {"lumi.switch.agl006", "multi_click_wireless", 4}, {"lumi.switch.agl007", "multi_click_power", 1},
        {"lumi.switch.agl007", "multi_click_bright", 2}, {"lumi.switch.agl007", "multi_click_dim", 3},
    };
    for (const auto& c : clicks) {
        setting(c.zm, c.key, c.ep, 0x0286, 0x20, flag(true), 2, 2, flag(true));
        setting(c.zm, c.key, c.ep, 0x0286, 0x20, flag(false), 1, 1, flag(false));
    }
    // lumiLedIndicator: 0x0203, ON = 1.
    for (const char* zm : {"lumi.switch.agl009", "lumi.switch.agl007"})
        setting(zm, "led_indicator", 0, 0x0203, 0x10, flag(true), 1, 1, flag(true));
    // lumi_switch_type {toggle 1, momentary 2} (z2m reads only 1 / 2 back); lumiSwitchType adds none 3.
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.l0agl1"}) {
        setting(zm, "switch_type", 0, 0x000A, 0x20, str("momentary"), 2, 1, str("toggle"));
        Report r(0x115F); r.u8(0x000A, 0x20, 3);
        check(!dispatch(def_for(zm, "LUMI"), 0xFCC0, 1, r.span()).merged.find("switch_type"),
              "SSM switch_type: 3 reads back as nothing");
    }
    setting("lumi.switch.acn047", "switch_type", 0, 0x000A, 0x20, str("none"), 3, 3, str("none"));
    // LLKZMK12LM: power_on_behavior {on 0, previous 1, off 2, toggle 3}, interlock 0x02D0,
    // mode 0x0289 {power 0, pulse 1, dry 3}, pulse_length 0x00EB (u16, ms).
    setting("lumi.switch.acn047", "power_on_behavior", 0, 0x0517, 0x20, str("toggle"), 3, 3, str("toggle"));
    setting("lumi.switch.acn047", "interlock", 0, 0x02D0, 0x10, flag(true), 1, 1, flag(true));
    setting("lumi.switch.acn047", "mode", 0, 0x0289, 0x20, str("pulse"), 1, 3, str("dry"));
    setting("lumi.switch.acn047", "pulse_length", 0, 0x00EB, 0x21, num(1000), 1000, 500, num(500));
    // ZNXNKG02LM sensitivity 0x0234 (u16) {low 720, medium 360, high 180}.
    setting("lumi.remote.rkba01", "sensitivity", 0, 0x0234, 0x21, str("low"), 720, 180, str("high"));
    // WS-K05E: power_on_behavior (lumiPowerOnBehavior()), phase 0x030A {forward 0, reverse 1},
    // min_brightness 0x0515 / max_brightness 0x0516 (u8, %).
    setting("lumi.switch.agl007", "power_on_behavior", 0, 0x0517, 0x20, str("inverted"), 3, 1, str("previous"));
    setting("lumi.switch.agl007", "phase", 0, 0x030A, 0x20, str("reverse"), 1, 0, str("forward"));
    setting("lumi.switch.agl007", "min_brightness", 0, 0x0515, 0x20, num(5), 5, 10, num(10));
    setting("lumi.switch.agl007", "max_brightness", 0, 0x0516, 0x20, num(100), 100, 90, num(90));
    // LLKZMK11LM lumi_interlock: genBinaryOutput 0xFF06 (bool), code 0x115F.
    check(is_write(encode(def_for("lumi.relay.c2acn01", "LUMI"), "interlock", flag(true)), 0x0010, 0xFF06, 0x10, 1,
                   0x115F),
          "LLKZMK11LM interlock -> genBinaryOutput 0xFF06");
}

// power / energy / current, as z2m decodes them per model.
void w1_t2_metering() {
    std::printf("W1-T2 power / energy / current\n");
    // lumiPower / lumi_power: genAnalogInput presentValue.
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.n2aeu1", "lumi.relay.c2acn01", "lumi.switch.acn047",
                           "lumi.switch.rkna01", "lumi.switch.acn048", "lumi.switch.acn049", "lumi.switch.acn054",
                           "lumi.switch.acn055", "lumi.switch.acn056", "lumi.switch.acn057", "lumi.switch.acn058",
                           "lumi.switch.acn059", "lumi.switch.acn061", "lumi.switch.agl007", "lumi.switch.agl006",
                           "lumi.switch.agl004", "lumi.switch.agl005"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.raw(0x0055, 0x39, {0x00, 0x00, 0xBC, 0x41});   // 23.5 W
        if (!approx(r_float(dispatch(d, 0x000C, 1, r.span()), "power"), 23.5f)) {
            std::printf("  %s\n", d.model); check(false, "power from genAnalogInput presentValue");
        }
    }
    // lumi_specific / lumiElectricityMeter: 0x00F7 tags 149 energy (as reported; z2m divides
    // LLKZMK12LM's by 1000 only on old firmware), 151 current x 0.001, 152 power.
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.n1aeu1", "lumi.switch.n2aeu1", "lumi.switch.rkna01",
                           "lumi.switch.acn047", "lumi.switch.acn048", "lumi.switch.acn049", "lumi.switch.acn054",
                           "lumi.switch.acn055", "lumi.switch.acn056", "lumi.switch.acn057", "lumi.switch.acn058",
                           "lumi.switch.acn059", "lumi.switch.acn061", "lumi.switch.agl007"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r(0x115F);
        r.raw(0x00F7, 0x41, {0x12, 0x95, 0x39, 0x00, 0x00, 0x10, 0x40, 0x97, 0x39, 0x00, 0x00, 0xF0, 0x42,
                             0x98, 0x39, 0x00, 0x00, 0xBC, 0x41});
        const DispatchResult res = dispatch(d, 0xFCC0, 1, r.span());
        // z2m divides LLKZMK12LM's tag 149 by 1000 only below firmware 33 / date code
        // 20250917 (llkzmk12lmReportsEnergyInKwh); converters see neither, and ZHAC
        // takes current firmware: kWh as reported, like every other model.
        if (!approx(r_float(res, "energy"), 2.25f, 0.0001f) ||
            (has_expose(d, "current") && !approx(r_float(res, "current"), 0.12f, 0.001f)) ||
            !approx(r_float(res, "power"), 23.5f)) {
            std::printf("  %s\n", d.model); check(false, "energy / current / power from the 0x00F7 heartbeat");
        }
    }
    // WS-EUK03 fz.electrical_measurement: activePower x 1 (no multiplier / divisor read).
    {
        const PreparedDefinition& d = def_for("lumi.switch.n1aeu1", "LUMI");
        Report r; r.u16(0x050B, 0x29, 42);
        check(approx(r_float(dispatch(d, 0x0B04, 1, r.span()), "power"), 42), "WS-EUK03 power from activePower");
    }
    // WS-K07E m.electricityMeter: activePower, rmsCurrent (divisor 1), currentSummDelivered.
    {
        const PreparedDefinition& d = def_for("lumi.switch.agl009", "LUMI");
        Report p; p.u16(0x050B, 0x29, 42).u16(0x0508, 0x21, 3);
        const DispatchResult rp = dispatch(d, 0x0B04, 1, p.span());
        Report e; e.raw(0x0000, 0x25, {0x0A, 0x00, 0x00, 0x00, 0x00, 0x00});
        check(approx(r_float(rp, "power"), 42) && approx(r_float(rp, "current"), 3) &&
                  approx(r_float(dispatch(d, 0x0702, 1, e.span()), "energy"), 10),
              "WS-K07E power / current / energy from the standard clusters");
    }
    // LLKZMK11LM lumi_basic: MI struct (0xFF01) tags 149 energy, 150 voltage x 0.1,
    // 151 current as is, 152 power.
    {
        const PreparedDefinition& d = def_for("lumi.relay.c2acn01", "LUMI");
        Report r;
        r.raw(0xFF01, 0x42, {0x14, 0x95, 0x39, 0x00, 0x00, 0xC0, 0x3F, 0x96, 0x21, 0x01, 0x09, 0x97, 0x21, 0x03, 0x00,
                             0x98, 0x39, 0x00, 0x00, 0xBC, 0x41});
        const DispatchResult res = dispatch(d, 0x0000, 1, r.span());
        check(approx(r_float(res, "energy"), 1.5f) && approx(r_float(res, "voltage"), 230.5f) &&
                  approx(r_float(res, "current"), 3) && approx(r_float(res, "power"), 23.5f),
              "LLKZMK11LM energy / voltage / current / power from the MI struct");
    }
    // SSM-U01 fz.device_temperature: genDeviceTempCfg currentTemperature (°C), which
    // its configure reports.
    {
        Report r; r.u16(0x0000, 0x29, 31);
        check(approx(r_float(dispatch(def_for("lumi.switch.n0agl1", "LUMI"), 0x0002, 1, r.span()), "device_temperature"),
                     31),
              "SSM-U01 device_temperature from genDeviceTempCfg");
    }
}

// ── W1-T3: Aqara/Xiaomi sensors and buttons (motion, FP1/FP1E/FP300/FP310,
//    contact, water, gas, vibration, air, cube, wireless switches, KD-R01D,
//    DS-K02D, JW lights, TH-S04D) ───────────────────────────────────────

constexpr Access W = Access::Set;   // z2m access 2: set only

// Every expose of the z2m oracle, per model. Left out, deferred: identify (the hub
// has no genIdentify writer), RTCZCGQ11LM region_upsert / region_delete / zones /
// region_id / configured_regions (a list-of-objects input and a z2m-side cache),
// KD-R01D level_config (execute_if_off, on/off_transition_time: flattened in W3),
// TH-S04D's W100 thermostat and external sensor (multi-frame PMTSD protocol) and
// PS-S04D detection_range_composite (its detection_range_<n> are flat keys here).
const Switch kDevicesT3[] = {
    {"lumi.remote.cagl02", "CTP-R01", {{"battery", S}, {"voltage", S}, {"power_outage_count", S}, {"operation_mode", W}, {"side", S}, {"action_from_side", S}, {"action_angle", S}, {"action", S}}},
    {"lumi.vibration.aq1", "DJT11LM", {{"battery", S}, {"device_temperature", S}, {"vibration", S}, {"strength", S}, {"sensitivity", SS}, {"angle_x", S}, {"angle_y", S}, {"angle_z", S}, {"x_axis", S}, {"y_axis", S}, {"z_axis", S}, {"voltage", S}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.vibration.agl01", "DJT12LM", {{"report_interval", W}, {"sensitivity_adjustment", W}, {"battery", S}, {"voltage", S}, {"action", S}}},
    {"lumi.sen_ill.agl01", "GZCGQ11LM", {{"battery", S}, {"voltage", S}, {"detection_period", SS}, {"illuminance", S}}},
    {"lumi.sensor_magnet.aq2", "MCCGQ11LM", {{"battery", S}, {"contact", S}, {"device_temperature", S}, {"voltage", S}, {"power_outage_count", S}, {"trigger_count", S}}},
    {"lumi.magnet.ac01", "MCCGQ13LM", {{"contact", S}, {"tamper", S}, {"battery", S}, {"voltage", S}, {"detection_distance", SS}, {"action", S}}},
    {"lumi.magnet.acn001", "MCCGQ14LM", {{"contact", S}, {"battery", S}, {"battery_low", S}, {"voltage", S}}},
    {"lumi.motion.agl02", "RTCGQ12LM", {{"occupancy", S}, {"illuminance", S}, {"detection_interval", SS}, {"device_temperature", S}, {"battery", S}, {"voltage", S}, {"power_outage_count", S}}},
    {"lumi.motion.agl04", "RTCGQ13LM", {{"occupancy", S}, {"motion_sensitivity", SS}, {"detection_interval", SS}, {"device_temperature", S}, {"battery", S}, {"voltage", S}, {"power_outage_count", S}}},
    {"lumi.motion.ac02", "RTCGQ14LM", {{"occupancy", S}, {"illuminance", S}, {"motion_sensitivity", SS}, {"detection_interval", SS}, {"trigger_indicator", SS}, {"device_temperature", S}, {"battery", S}, {"voltage", S}}},
    {"lumi.motion.acn001", "RTCGQ15LM", {{"occupancy", S}, {"illuminance", S}, {"detection_interval", SS}, {"device_temperature", S}, {"battery", S}, {"voltage", S}, {"power_outage_count", S}}},
    {"lumi.motion.ac01", "RTCZCGQ11LM", {{"presence", S}, {"device_temperature", S}, {"power_outage_count", S}, {"presence_event", S}, {"monitoring_mode", SS}, {"approach_distance", SS}, {"motion_sensitivity", SS}, {"reset_nopresence_status", W}, {"action", S}}},
    {"lumi.sensor_wleak.aq1", "SJCGQ11LM", {{"battery", S}, {"voltage", S}, {"device_temperature", S}, {"power_outage_count", S}, {"trigger_count", S}, {"water_leak", S}, {"battery_low", S}}},
    {"lumi.flood.agl02", "SJCGQ12LM", {{"battery", S}, {"water_leak", S}, {"battery_low", S}, {"tamper", S}, {"voltage", S}}},
    {"lumi.flood.acn001", "SJCGQ13LM", {{"water_leak", S}, {"battery", S}, {"battery_low", S}, {"voltage", S}, {"device_temperature", S}, {"power_outage_count", S}}},
    {"lumi.remote.b286opcn01", "WXCJKG11LM", {{"battery", S}, {"voltage", S}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.remote.b486opcn01", "WXCJKG12LM", {{"battery", S}, {"voltage", S}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.remote.b686opcn01", "WXCJKG13LM", {{"battery", S}, {"voltage", S}, {"operation_mode", SS}, {"power_outage_count", S}, {"action", S}}},
    {"lumi.remote.b18ac1", "WXKG14LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.remote.b28ac1", "WXKG15LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.remote.acn003", "WXKG16LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"action", S}}},
    {"lumi.remote.acn008", "WXKG21LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"action", S}}},
    {"lumi.remote.acn009", "WXKG22LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"operation_mode", SS}, {"action", S}}},
    {"lumi.airm.fhac01", "KQJCMB11LM", {{"temperature", S}, {"humidity", S}, {"pm25", S}, {"co2", S}}},
    {"lumi.light.cwjwcn01", "JWSP001A", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.light.cwjwcn02", "JWDL001A", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.sensor_occupy.agl1", "FP1E", {{"device_temperature", S}, {"power_outage_count", S}, {"motion_sensitivity", SS}, {"presence", S}, {"movement", S}, {"target_distance", S}, {"detection_range", SS}, {"spatial_learning", W}, {"restart_device", W}, {"ai_interference_source_selfidentification", SS}, {"ai_sensitivity_adaptive", SS}}},
    {"lumi.sensor_natgas", "JTQJ-BF-01LM/BW", {{"gas", S}, {"tamper", S}, {"sensitivity", SS}, {"gas_density", S}, {"selftest", W}}},
    {"lumi.airmonitor.acn01", "VOCKQJK11LM", {{"device_temperature", S}, {"battery", S}, {"voltage", S}, {"air_quality", S}, {"voc", S}, {"temperature", S}, {"humidity", S}, {"display_unit", SS}}},
    {"lumi.remote.acn004", "WXKG17LM", {{"battery", S}, {"voltage", S}, {"click_mode", SS}, {"action", S}}},
    {"lumi.switch.aeu003", "DS-K02D/DS-K02E", {{"energy", S}, {"state", SS}, {"position", SS}, {"multi_click_top_wireless_button", SS}, {"multi_click_bottom_wireless_button", SS}, {"action", S}}},
    {"lumi.switch.agl011", "KD-R01D", {{"device_temperature", S}, {"power", S}, {"energy", S}, {"voltage", S}, {"current", S}, {"led_indicator", SS}, {"flip_indicator_light", SS}, {"power_on_behavior", SS}, {"state", SS}, {"brightness", SS}, {"on_transition_time", SS}, {"off_transition_time", SS}, {"execute_if_off", SS}, {"effect", W}, {"action_rotation_angle", S}, {"action_rotation_angle_speed", S}, {"action_rotation_percent", S}, {"action_rotation_percent_speed", S}, {"action_rotation_time", S}, {"action_rotation_button_state", S}, {"operation_mode", SS}, {"multi_click", SS}, {"mode_switch", SS}, {"event_mode", SS}, {"sensitivity", SS}, {"phase", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"action", S}}},
    {"lumi.sensor_ht.agl001", "TH-S04D", {{"battery", S}, {"temperature", S}, {"humidity", S}, {"auto_hide_middle_line", SS}, {"high_temperature", SS}, {"low_temperature", SS}, {"high_humidity", SS}, {"low_humidity", SS}, {"sampling", SS}, {"period", SS}, {"temp_report_mode", SS}, {"temp_period", SS}, {"temp_threshold", SS}, {"humi_report_mode", SS}, {"humi_period", SS}, {"humi_threshold", SS}, {"action", S}}},
    {"lumi.sensor_occupy.agl8", "PS-S04D", {{"power_outage_count", S}, {"motion_sensitivity", SS}, {"battery", S}, {"voltage", S}, {"presence", S}, {"pir_detection", S}, {"presence_detection_options", SS}, {"ai_interference_source_selfidentification", SS}, {"ai_sensitivity_adaptive", SS}, {"absence_delay_timer", SS}, {"pir_detection_interval", SS}, {"illuminance", S}, {"humidity", S}, {"temperature", S}, {"spatial_learning", W}, {"restart_device", W}, {"temp_and_humidity_sampling", SS}, {"temp_and_humidity_sampling_period", SS}, {"temp_reporting_interval", SS}, {"temp_reporting_threshold", SS}, {"temp_reporting_mode", SS}, {"humidity_reporting_interval", SS}, {"humidity_reporting_threshold", SS}, {"humidity_report_mode", SS}, {"light_sampling", SS}, {"light_sampling_period", SS}, {"light_reporting_interval", SS}, {"light_reporting_threshold", SS}, {"light_report_mode", SS}, {"track_target_distance", W}, {"target_distance", S}, {"detection_range", SS}, {"detection_range_0", W}, {"detection_range_1", W}, {"detection_range_2", W}, {"detection_range_3", W}, {"detection_range_4", W}, {"detection_range_5", W}, {"detection_range_6", W}, {"detection_range_7", W}, {"detection_range_8", W}, {"detection_range_9", W}, {"detection_range_10", W}, {"detection_range_11", W}, {"detection_range_12", W}, {"detection_range_13", W}, {"detection_range_14", W}, {"detection_range_15", W}, {"detection_range_16", W}, {"detection_range_17", W}, {"detection_range_18", W}, {"detection_range_19", W}, {"detection_range_20", W}, {"detection_range_21", W}, {"detection_range_22", W}, {"detection_range_23", W}, {"led_disabled_night", SS}, {"schedule_start_time", SS}, {"schedule_end_time", SS}}},
    {"lumi.sensor_occupy.acn1", "FP310", {{"battery", S}, {"voltage", S}, {"presence", S}, {"illuminance", S}, {"humidity", S}, {"temperature", S}, {"presence_sensitivity", SS}, {"absence_delay_timer", SS}, {"spatial_learning", W}, {"restart_device", W}, {"ai_interference_source_selfidentification", SS}, {"ai_sensitivity_adaptive", SS}, {"temp_and_humidity_sampling", SS}, {"temp_and_humidity_sampling_period", SS}, {"temp_reporting_interval", SS}, {"temp_reporting_threshold", SS}, {"temp_reporting_mode", SS}, {"humidity_reporting_interval", SS}, {"humidity_reporting_threshold", SS}, {"humidity_report_mode", SS}, {"light_sampling", SS}, {"light_sampling_period", SS}, {"light_reporting_interval", SS}, {"light_reporting_threshold", SS}, {"light_report_mode", SS}, {"track_target_distance", W}, {"target_distance", S}, {"detection_range", SS}, {"led_disabled_night", SS}, {"schedule_start_time", SS}, {"schedule_end_time", SS}}},
};

void w1_t3_exposes() {
    std::printf("W1-T3 exposes as the z2m oracle\n");
    for (const Switch& s : kDevicesT3) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (!d.model || std::strcmp(d.model, s.model) != 0) {
            std::printf("  %s -> %s\n", s.zm, d.model ? d.model : "none"); check(false, "W1-T3 model resolves"); continue;
        }
        for (const Ex& e : s.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) {
                std::printf("  %s %s: %s\n", s.model, e.name, x ? "wrong access" : "missing");
                check(false, "z2m expose present with z2m access");
            }
        }
        // z2m's action is an enum.
        const Expose* a = find_expose(d, "action");
        if (a && (a->type != ExposeType::Enum || a->enum_count == 0)) {
            std::printf("  %s action\n", s.model); check(false, "action is an enum with options");
        }
    }
    // 0x0102 is z2m's detection_interval; the old detection_period name on the
    // motion sensors was this attribute, and RTCGQ13LM / 15LM have no trigger indicator.
    for (const char* zm : {"lumi.motion.agl04", "lumi.motion.ac02", "lumi.motion.acn001"})
        check(!has_expose(def_for(zm, "LUMI"), "detection_period"), "motion sensor: 0x0102 is detection_interval");
    check(!has_expose(def_for("lumi.motion.agl04", "LUMI"), "trigger_indicator") &&
              !has_expose(def_for("lumi.motion.acn001", "LUMI"), "trigger_indicator") &&
              !has_expose(def_for("lumi.motion.acn001", "LUMI"), "motion_sensitivity"),
          "RTCGQ13LM / RTCGQ15LM expose only z2m's settings");
    check(!has_expose(def_for("lumi.sensor_natgas", "LUMI"), "water_leak"), "the gas detector exposes no water_leak");
    // z2m's enum types (motion_sensitivity was a binary).
    const Expose* ms = find_expose(def_for("lumi.motion.agl04", "LUMI"), "motion_sensitivity");
    check(ms && ms->type == ExposeType::Enum && has_option(ms, "high"), "RTCGQ13LM motion_sensitivity is an enum");
}

// `action` is `want` and one of the definition's action options.
bool action_is(const PreparedDefinition& d, const DispatchResult& r, const char* want) {
    return std::strcmp(r_action(r), want) == 0 && has_option(find_expose(d, "action"), want);
}
const Value kNone{};
Value real(float f) { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// A manuSpecificLumi setting (code 0x115F): a report of `attr` (`type`, value bytes
// `val`, from endpoint 1) reads back as `key` = `want` (kNone: z2m reads nothing
// back), and writing `in` (kNone: not writable) sends `attr` = `wire` of `type`.
void t3_setting(const char* zm, const char* key, std::uint16_t attr, std::uint8_t type,
                std::initializer_list<std::uint8_t> val, const Value& want, const Value& in, std::uint32_t wire) {
    const PreparedDefinition& d = def_for(zm, "LUMI");
    bool read = true, wrote = true;
    if (want.type != ValueType::None) {
        Report r(0x115F); r.raw(attr, type, val);
        read = same(dispatch(d, 0xFCC0, 1, r.span()).merged.find(key), want);
    }
    if (in.type != ValueType::None) wrote = is_write(encode(d, key, in), 0xFCC0, attr, type, wire, 0x115F);
    if (!read || !wrote) {
        std::printf("  %s %s: read %d write %d\n", d.model, key, read, wrote);
        check(false, "W1-T3 setting read back / written");
    }
}
// A manuSpecificLumi state report (code 0x115F) from endpoint 1.
DispatchResult t3_manu(const PreparedDefinition& d, std::uint16_t attr, std::uint8_t type,
                       std::initializer_list<std::uint8_t> val) {
    Report r(0x115F); r.raw(attr, type, val);
    return dispatch(d, 0xFCC0, 1, r.span());
}
// The 0x00F7 heartbeat carrying `tags` (tag · type · value records).
DispatchResult t3_heartbeat(const PreparedDefinition& d, std::initializer_list<std::uint8_t> tags) {
    std::vector<std::uint8_t> body{static_cast<std::uint8_t>(tags.size())};
    body.insert(body.end(), tags);
    Report r(0x115F); r.v.insert(r.v.end(), {0xF7, 0x00, 0x41}); r.v.insert(r.v.end(), body.begin(), body.end());
    return dispatch(d, 0xFCC0, 1, r.span());
}
// The genBasic 0xFF01 MI struct carrying `tags`.
DispatchResult t3_mi(const PreparedDefinition& d, std::initializer_list<std::uint8_t> tags) {
    Report r; r.v.insert(r.v.end(), {0x01, 0xFF, 0x42, static_cast<std::uint8_t>(tags.size())});
    r.v.insert(r.v.end(), tags);
    return dispatch(d, 0x0000, 1, r.span());
}
// ssIasZone zoneStatusChangeNotification carrying `status`.
DispatchResult t3_zone(const PreparedDefinition& d, std::uint16_t status) {
    const std::uint8_t b[] = {0x09, 0x01, 0x00, std::uint8_t(status & 0xFF), std::uint8_t(status >> 8),
                              0x00, 0x01, 0x00, 0x00};
    return dispatch(d, 0x0500, 1, std::span<const std::uint8_t>(b, sizeof(b)));
}
// A genMultistateInput presentValue press from `ep`.
DispatchResult t3_press(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t raw) {
    Report r; r.u16(0x0055, 0x21, raw);
    return dispatch(d, 0x0012, ep, r.span());
}

// Motion sensors RTCGQ12-15LM: lumi_occupancy(_illuminance), lumi_specific, detection_interval.
void w1_t3_motion() {
    std::printf("W1-T3 motion sensors\n");
    // lumi_occupancy_illuminance: 0xFCC0 0x0112 (u32) = 65536 + lux → occupancy + illuminance.
    for (const char* zm : {"lumi.motion.agl02", "lumi.motion.ac02", "lumi.motion.acn001"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_manu(d, 0x0112, 0x23, {0x78, 0x00, 0x01, 0x00});   // 65656
        const DispatchResult big = t3_manu(d, 0x0112, 0x23, {0xE9, 0xFD, 0x01, 0x00});  // 130537
        const DispatchResult hb = t3_heartbeat(d, {0x65, 0x21, 0xC8, 0x00});               // tag 101 = 200
        const DispatchResult hb0 = t3_heartbeat(d, {0x65, 0x21, 0xE9, 0xFD});              // 65001 -> 0
        if (!r_bool(r, "occupancy", true) || !approx(r_float(r, "illuminance"), 120) ||
            !approx(r_float(big, "illuminance"), 0) || !approx(r_float(hb, "illuminance"), 200) ||
            !approx(r_float(hb0, "illuminance"), 0)) {
            std::printf("  %s\n", d.model); check(false, "lumi illuminance (0x0112 / tag 101) -> occupancy + illuminance");
        }
    }
    // RTCGQ13LM has no illuminance; tag 105 is its motion_sensitivity.
    {
        const PreparedDefinition& d = def_for("lumi.motion.agl04", "LUMI");
        check(r_str(t3_heartbeat(d, {0x69, 0x20, 0x02}), "motion_sensitivity", "medium"),
              "RTCGQ13LM tag 105 -> motion_sensitivity");
        check(!t3_manu(d, 0x0112, 0x23, {0x78, 0x00, 0x01, 0x00}).merged.find("illuminance"),
              "RTCGQ13LM: no illuminance");
    }
    // RTCGQ14LM tags 105 detection_interval, 106 motion_sensitivity, 107 trigger_indicator.
    {
        const DispatchResult r = t3_heartbeat(def_for("lumi.motion.ac02", "LUMI"),
                                              {0x69, 0x20, 0x1E, 0x6A, 0x20, 0x03, 0x6B, 0x20, 0x01});
        check(approx(r_float(r, "detection_interval"), 30) && r_str(r, "motion_sensitivity", "high") &&
                  r_bool(r, "trigger_indicator", true),
              "RTCGQ14LM tags 105 / 106 / 107");
    }
    // RTCGQ15LM tag 100 -> occupancy.
    check(r_bool(t3_heartbeat(def_for("lumi.motion.acn001", "LUMI"), {0x64, 0x20, 0x01}), "occupancy", true),
          "RTCGQ15LM tag 100 -> occupancy");
    // detection_interval: 0x0102 u8 (lumi_detection_interval) on all four.
    for (const char* zm : {"lumi.motion.agl02", "lumi.motion.agl04", "lumi.motion.ac02", "lumi.motion.acn001"})
        t3_setting(zm, "detection_interval", 0x0102, 0x20, {0x3C}, num(60), num(30), 30);
    // motion_sensitivity: 0x010C u8 {low 1, medium 2, high 3}.
    for (const char* zm : {"lumi.motion.agl04", "lumi.motion.ac02"})
        t3_setting(zm, "motion_sensitivity", 0x010C, 0x20, {0x03}, str("high"), str("low"), 1);
    // trigger_indicator: 0x0152 u8, 1 = true.
    t3_setting("lumi.motion.ac02", "trigger_indicator", 0x0152, 0x20, {0x01}, flag(true), flag(false), 0);
}

// FP1 (RTCZCGQ11LM), FP1E, FP300 (PS-S04D), FP310.
void w1_t3_presence() {
    std::printf("W1-T3 presence sensors\n");
    // FP1: lumi_specific 0x0142 presence {0 false, 1 true, 255 null}, 0x0143 presence_event.
    {
        const PreparedDefinition& d = def_for("lumi.motion.ac01", "LUMI");
        const DispatchResult on = t3_manu(d, 0x0142, 0x20, {0x01});
        check(r_bool(on, "presence", true) && !on.merged.find("power_outage_count"),
              "FP1 0x0142 -> presence (not power_outage_count)");
        check(r_bool(t3_manu(d, 0x0142, 0x20, {0x00}), "presence", false), "FP1 0x0142 = 0 -> no presence");
        check(!t3_manu(d, 0x0142, 0x20, {0xFF}).merged.find("presence"), "FP1 0x0142 = 255 -> nothing");
        check(r_str(t3_manu(d, 0x0143, 0x20, {0x02}), "presence_event", "left_enter"), "FP1 0x0143 -> presence_event");
        // lumi_presence_region_events: 0x0151 [region, event {1 enter, 2 leave, 4 occupied, 8 unoccupied}].
        check(action_is(d, t3_manu(d, 0x0151, 0x41, {0x02, 0x03, 0x01}), "region_3_enter"), "FP1 region 3 enter");
        check(action_is(d, t3_manu(d, 0x0151, 0x41, {0x02, 0x0A, 0x08}), "region_10_unoccupied"),
              "FP1 region 10 unoccupied");
        check(!t3_manu(d, 0x0151, 0x41, {0x02, 0x01, 0x03}).merged.find("action"), "FP1 unknown region event -> nothing");
        // Heartbeat tags 101 presence, 103 monitoring_mode, 105 approach_distance.
        const DispatchResult hb = t3_heartbeat(d, {0x65, 0x20, 0x01, 0x67, 0x20, 0x01, 0x69, 0x20, 0x02});
        check(r_bool(hb, "presence", true) && r_str(hb, "monitoring_mode", "left_right") &&
                  r_str(hb, "approach_distance", "near"),
              "FP1 heartbeat tags 101 / 103 / 105");
        t3_setting("lumi.motion.ac01", "monitoring_mode", 0x0144, 0x20, {0x00}, str("undirected"), str("left_right"), 1);
        t3_setting("lumi.motion.ac01", "approach_distance", 0x0146, 0x20, {0x01}, str("medium"), str("near"), 2);
        t3_setting("lumi.motion.ac01", "motion_sensitivity", 0x010C, 0x20, {0x02}, str("medium"), str("high"), 3);
        t3_setting("lumi.motion.ac01", "reset_nopresence_status", 0x0157, 0x20, {}, kNone, str(""), 1);
    }
    // z2m reads 0x0142 on no other model: the contact sensors publish nothing for it.
    for (const char* zm : {"lumi.magnet.ac01", "lumi.magnet.acn001"})
        check(t3_manu(def_for(zm, "LUMI"), 0x0142, 0x20, {0x01}).merged.count == 0,
              "MCCGQ13LM / MCCGQ14LM: 0x0142 publishes nothing (z2m lumi_specific case 322)");
    // FP1E: fp1ePresence (binary: 1 true, else false), movement, target_distance (/100 m).
    {
        const PreparedDefinition& d = def_for("lumi.sensor_occupy.agl1", "LUMI");
        check(r_bool(t3_manu(d, 0x0142, 0x20, {0x01}), "presence", true) &&
                  r_bool(t3_manu(d, 0x0142, 0x20, {0xFF}), "presence", false),
              "FP1E 0x0142 -> presence");
        check(r_str(t3_manu(d, 0x0160, 0x20, {0x03}), "movement", "movement"), "FP1E 0x0160 -> movement");
        check(approx(r_float(t3_manu(d, 0x015F, 0x23, {0x96, 0x00, 0x00, 0x00}), "target_distance"), 1.5f),
              "FP1E 0x015F -> target_distance m");
    }
    t3_setting("lumi.sensor_occupy.agl1", "detection_range", 0x015B, 0x23, {0x2C, 0x01, 0x00, 0x00}, real(3.0f),
               real(1.5f), 150);
    t3_setting("lumi.sensor_occupy.agl1", "motion_sensitivity", 0x010C, 0x20, {0x01}, str("low"), str("medium"), 2);
    for (const char* zm : {"lumi.sensor_occupy.agl1", "lumi.sensor_occupy.agl8", "lumi.sensor_occupy.acn1"}) {
        t3_setting(zm, "ai_interference_source_selfidentification", 0x015E, 0x20, {0x01}, flag(true), str("ON"), 1);
        t3_setting(zm, "ai_sensitivity_adaptive", 0x015D, 0x20, {0x00}, flag(false), flag(true), 1);
        t3_setting(zm, "spatial_learning", 0x0157, 0x20, {}, kNone, str("Start Learning"), 1);
        t3_setting(zm, "restart_device", 0x00E8, 0x10, {}, kNone, str("Restart Device"), 0);
    }
    // FP300 / FP310 shared settings (m.numeric scale, m.enumLookup).
    for (const char* zm : {"lumi.sensor_occupy.agl8", "lumi.sensor_occupy.acn1"}) {
        t3_setting(zm, "absence_delay_timer", 0x0197, 0x23, {0x1E, 0x00, 0x00, 0x00}, num(30), num(60), 60);
        t3_setting(zm, "temp_and_humidity_sampling", 0x0170, 0x20, {0x02}, str("medium"), str("custom"), 4);
        t3_setting(zm, "temp_and_humidity_sampling_period", 0x0162, 0x23, {0xD0, 0x07, 0x00, 0x00}, num(2),
                   real(1.5f), 1500);
        t3_setting(zm, "temp_reporting_interval", 0x0163, 0x23, {0xA0, 0xBB, 0x0D, 0x00}, num(900), num(600), 600000);
        t3_setting(zm, "temp_reporting_threshold", 0x0164, 0x21, {0x32, 0x00}, real(0.5f), real(0.3f), 30);
        t3_setting(zm, "temp_reporting_mode", 0x0165, 0x20, {0x02}, str("reporting interval"),
                   str("threshold and interval"), 3);
        t3_setting(zm, "humidity_reporting_interval", 0x016A, 0x23, {0x40, 0x77, 0x1B, 0x00}, num(1800), num(1200),
                   1200000);
        t3_setting(zm, "humidity_reporting_threshold", 0x016B, 0x21, {0xC8, 0x00}, num(2), real(2.5f), 250);
        t3_setting(zm, "humidity_report_mode", 0x016C, 0x20, {0x01}, str("threshold"), str("reporting interval"), 2);
        t3_setting(zm, "light_sampling", 0x0192, 0x20, {0x00}, str("off"), str("high"), 3);
        t3_setting(zm, "light_sampling_period", 0x0193, 0x23, {0xF4, 0x01, 0x00, 0x00}, real(0.5f), num(10), 10000);
        t3_setting(zm, "light_reporting_interval", 0x0194, 0x23, {0x20, 0x4E, 0x00, 0x00}, num(20), num(40), 40000);
        t3_setting(zm, "light_reporting_threshold", 0x0195, 0x21, {0xE8, 0x03}, num(10), real(3.5f), 350);
        t3_setting(zm, "light_report_mode", 0x0196, 0x20, {0x03}, str("threshold and interval"), str("threshold"), 1);
        t3_setting(zm, "track_target_distance", 0x0198, 0x20, {}, kNone, str("start_tracking_distance"), 1);
        t3_setting(zm, "led_disabled_night", 0x0203, 0x10, {0x01}, flag(true), flag(false), 0);
        const PreparedDefinition& d = def_for(zm, "LUMI");
        check(approx(r_float(t3_manu(d, 0x015F, 0x23, {0xFA, 0x00, 0x00, 0x00}), "target_distance"), 2.5f),
              "FP300 / FP310 target_distance");
        // lumiLedDisabledNightTime: 0x023E u32 = start h | start m << 8 | end h << 16 | end m << 24.
        const DispatchResult t = t3_manu(d, 0x023E, 0x23, {0x16, 0x1E, 0x07, 0x05});
        check(r_str(t, "schedule_start_time", "22:30") && r_str(t, "schedule_end_time", "07:05"),
              "LED night schedule read back");
        check(r_str(t3_manu(d, 0x023E, 0x23, {0x19, 0x00, 0x00, 0x00}), "schedule_start_time", "--:--"),
              "LED night schedule out of range -> --:--");
        // Writing one end takes the other from the state, 00:00 when unknown.
        check(is_write(encode(d, "schedule_start_time", str("21:00")), 0xFCC0, 0x023E, 0x23, 21, 0x115F) &&
                  is_write(encode(d, "schedule_end_time", str("6:45")), 0xFCC0, 0x023E, 0x23,
                           (6u << 16) | (45u << 24), 0x115F),
              "LED night schedule written");
        // Temperature / humidity / illuminance from the standard clusters (m.temperature etc.).
        Report tr; tr.u16(0x0000, 0x29, 2150);
        Report hr; hr.u16(0x0000, 0x21, 4520);
        Report ir; ir.u16(0x0000, 0x21, 10001);
        check(approx(r_float(dispatch(d, 0x0402, 1, tr.span()), "temperature"), 21.5f) &&
                  approx(r_float(dispatch(d, 0x0405, 1, hr.span()), "humidity"), 45.2f) &&
                  approx(r_float(dispatch(d, 0x0400, 1, ir.span()), "illuminance"), 10.0f),
              "FP300 / FP310 temperature / humidity / illuminance");
    }
    // FP300: presence (lumi_specific + fp1ePresence), pir_detection, its own settings.
    {
        const PreparedDefinition& d = def_for("lumi.sensor_occupy.agl8", "LUMI");
        check(r_bool(t3_manu(d, 0x0142, 0x20, {0x01}), "presence", true) &&
                  r_bool(t3_manu(d, 0x014D, 0x20, {0x01}), "pir_detection", true),
              "FP300 presence / pir_detection");
        t3_setting("lumi.sensor_occupy.agl8", "motion_sensitivity", 0x010C, 0x20, {0x03}, str("high"), str("low"), 1);
        t3_setting("lumi.sensor_occupy.agl8", "presence_detection_options", 0x0199, 0x20, {0x01}, str("mmwave"),
                   str("pir"), 2);
        t3_setting("lumi.sensor_occupy.agl8", "pir_detection_interval", 0x014F, 0x21, {0x0A, 0x00}, num(10), num(20), 20);
        // fp300DetectionRange: 0x019A octet string [prefix u16][24-bit range mask].
        check(approx(r_float(t3_manu(d, 0x019A, 0x41, {0x05, 0x00, 0x03, 0xFF, 0x0F, 0x00}), "detection_range"), 4095),
              "FP300 detection_range read back");
        const std::vector<std::uint8_t> want{0x14, 0x5F, 0x11, 0x00, 0x02, 0x9A, 0x01, 0x41, 0x05, 0x00, 0x03, 0xFF, 0x00, 0x00};
        const Encoded e = encode(d, "detection_range", num(255));
        check(e.ok && e.cluster == 0xFCC0 && e.frame == want, "FP300 detection_range written with prefix 0x0300");
        const std::vector<std::uint8_t> bit5{0x14, 0x5F, 0x11, 0x00, 0x02, 0x9A, 0x01, 0x41, 0x05, 0x00, 0x03, 0x20, 0x00, 0x00};
        const Encoded b = encode(d, "detection_range_5", flag(true));
        check(b.ok && b.frame == bit5, "FP300 detection_range_5 sets bit 5");
    }
    // FP310: presence_sensitivity (0x010C) and its zone-count detection_range (0.25 m per zone).
    {
        const PreparedDefinition& d = def_for("lumi.sensor_occupy.acn1", "LUMI");
        t3_setting("lumi.sensor_occupy.acn1", "presence_sensitivity", 0x010C, 0x20, {0x01}, str("low"), str("high"), 3);
        check(approx(r_float(t3_manu(d, 0x019A, 0x41, {0x05, 0x00, 0x03, 0xFF, 0x00, 0x00}), "detection_range"), 2.0f),
              "FP310 detection_range: 8 zones = 2 m");
        const std::vector<std::uint8_t> want{0x14, 0x5F, 0x11, 0x00, 0x02, 0x9A, 0x01, 0x41, 0x05, 0x00, 0x03, 0x3F, 0x00, 0x00};
        const Encoded e = encode(d, "detection_range", real(1.5f));
        check(e.ok && e.frame == want, "FP310 detection_range 1.5 m written as 6 zones");
        check(r_bool(t3_manu(d, 0x0142, 0x20, {0x01}), "presence", true), "FP310 presence");
    }
}

// Contact, water, gas, vibration and light sensors.
void w1_t3_sensors() {
    std::printf("W1-T3 contact / water / gas / vibration / light sensors\n");
    // MCCGQ11LM lumi_basic: MI tag 6 trigger_count (low 16 bits - 1), tag 100 contact (0 = closed).
    {
        const PreparedDefinition& d = def_for("lumi.sensor_magnet.aq2", "LUMI");
        const DispatchResult r = t3_mi(d, {0x06, 0x21, 0x05, 0x00, 0x64, 0x20, 0x00});
        check(approx(r_float(r, "trigger_count"), 4) && r_bool(r, "contact", true), "MCCGQ11LM MI tags 6 / 100");
        Report o; o.u8(0x0000, 0x10, 0x01);
        check(r_bool(dispatch(d, 0x0006, 1, o.span()), "contact", false), "MCCGQ11LM lumi_contact");
    }
    // SJCGQ11LM: MI tag 6 trigger_count; m.iasZoneAlarm water_leak + battery_low.
    {
        const PreparedDefinition& d = def_for("lumi.sensor_wleak.aq1", "LUMI");
        check(approx(r_float(t3_mi(d, {0x06, 0x23, 0x02, 0x00, 0x01, 0x00}), "trigger_count"), 1),
              "SJCGQ11LM MI tag 6 (65538 -> low 16 bits 2) -> trigger_count 1");
        const DispatchResult z = t3_zone(d, 0x0009);
        check(r_bool(z, "water_leak", true) && r_bool(z, "battery_low", true), "SJCGQ11LM IAS water_leak / battery_low");
    }
    // MCCGQ13LM: 0x0140 tamper; fz.ias_contact_alarm_1.
    {
        const PreparedDefinition& d = def_for("lumi.magnet.ac01", "LUMI");
        check(r_bool(t3_manu(d, 0x0140, 0x20, {0x01}), "tamper", true), "MCCGQ13LM 0x0140 -> tamper");
        const DispatchResult z = t3_zone(d, 0x0005);
        check(r_bool(z, "contact", false) && r_bool(z, "tamper", true), "MCCGQ13LM IAS contact / tamper");
    }
    // MCCGQ14LM: fz.ias_contact_alarm_1 (battery_low), heartbeat tag 100 contact.
    {
        const PreparedDefinition& d = def_for("lumi.magnet.acn001", "LUMI");
        const DispatchResult z = t3_zone(d, 0x0008);
        check(r_bool(z, "battery_low", true) && r_bool(z, "contact", true), "MCCGQ14LM IAS battery_low / contact");
        check(r_bool(t3_heartbeat(d, {0x64, 0x20, 0x01}), "contact", false), "MCCGQ14LM tag 100 -> contact");
    }
    // SJCGQ12LM: tamper from the IAS zone; SJCGQ13LM: IAS water_leak + heartbeat tag 100.
    check(r_bool(t3_zone(def_for("lumi.flood.agl02", "LUMI"), 0x0004), "tamper", true), "SJCGQ12LM IAS tamper");
    {
        const PreparedDefinition& d = def_for("lumi.flood.acn001", "LUMI");
        const DispatchResult z = t3_zone(d, 0x0009);
        check(r_bool(z, "water_leak", true) && r_bool(z, "battery_low", true), "SJCGQ13LM IAS water_leak / battery_low");
        check(r_bool(t3_heartbeat(d, {0x64, 0x20, 0x01}), "water_leak", true), "SJCGQ13LM tag 100 -> water_leak");
    }
    // JTQJ-BF-01LM/BW: fz.ias_gas_alarm_1, lumi_gas_density (MI tag 100), lumi_gas_sensitivity
    // (ssIasZone 0xFFF0 "0x020<n>…"), lumi_sensitivity / lumi_selftest (ssIasZone 0xFFF1 u32).
    {
        const PreparedDefinition& d = def_for("lumi.sensor_natgas", "LUMI");
        const DispatchResult z = t3_zone(d, 0x0005);
        check(r_bool(z, "gas", true) && r_bool(z, "tamper", true) && !z.merged.find("water_leak"),
              "JTQJ IAS gas / tamper");
        check(approx(r_float(t3_mi(d, {0x64, 0x21, 0x0F, 0x00}), "gas_density"), 15), "JTQJ MI tag 100 -> gas_density");
        // z2m `value.startsWith("0x020")`: the attribute as a character string.
        Report s; s.raw(0xFFF0, 0x42, {10, '0', 'x', '0', '2', '0', '3', '0', '0', '0', '0'});
        check(r_str(dispatch(d, 0x0500, 1, s.span()), "sensitivity", "high"), "JTQJ 0xFFF0 \"0x0203....\" -> high");
        Report u; u.raw(0xFFF0, 0x23, {0x00, 0x00, 0x03, 0x02});
        check(!dispatch(d, 0x0500, 1, u.span()).merged.find("sensitivity"),
              "JTQJ 0xFFF0 as a number: nothing (z2m's startsWith throws)");
        check(is_write(encode(d, "sensitivity", str("medium")), 0x0500, 0xFFF1, 0x23, 0x04020000, 0x115F) &&
                  is_write(encode(d, "selftest", str("")), 0x0500, 0xFFF1, 0x23, 0x03010000, 0x115F),
              "JTQJ sensitivity / selftest written");
        // The smoke detector still has them (shared now).
        const PreparedDefinition& smoke = def_for("lumi.sensor_smoke", "LUMI");
        check(is_write(encode(smoke, "sensitivity", str("high")), 0x0500, 0xFFF1, 0x23, 0x04030000, 0x115F) &&
                  is_write(encode(smoke, "selftest", str("")), 0x0500, 0xFFF1, 0x23, 0x03010000, 0x115F),
              "JTYJ-GD-01LM/BW sensitivity / selftest unchanged");
    }
    // DJT11LM lumi_vibration_analog: closuresDoorLock 0x0055 action, 0x0505 strength,
    // 0x0508 x / y / z + angles; lumi_vibration_sensitivity genBasic 0xFF0D.
    {
        const PreparedDefinition& d = def_for("lumi.vibration.aq1", "LUMI");
        Report v; v.u16(0x0055, 0x21, 1);
        const DispatchResult rv = dispatch(d, 0x0101, 1, v.span());
        check(action_is(d, rv, "vibration") && r_bool(rv, "vibration", true), "DJT11LM vibration");
        Report t; t.u16(0x0055, 0x21, 2);
        const DispatchResult rt = dispatch(d, 0x0101, 1, t.span());
        check(action_is(d, rt, "tilt") && !rt.merged.find("vibration"), "DJT11LM tilt");
        Report s; s.raw(0x0505, 0x23, {0x00, 0x34, 0x12, 0x00});
        check(approx(r_float(dispatch(d, 0x0101, 1, s.span()), "strength"), 0x3412), "DJT11LM strength");
        Report a; a.raw(0x0508, 0x25, {0x64, 0x00, 0x00, 0x00, 0x9C, 0xFF});
        const DispatchResult ra = dispatch(d, 0x0101, 1, a.span());
        check(approx(r_float(ra, "x_axis"), 100) && approx(r_float(ra, "y_axis"), 0) &&
                  approx(r_float(ra, "z_axis"), -100) && approx(r_float(ra, "angle_x"), 45) &&
                  approx(r_float(ra, "angle_y"), 0) && approx(r_float(ra, "angle_z"), -45),
              "DJT11LM axes and angles");
        check(is_write(encode(d, "sensitivity", str("high")), 0x0000, 0xFF0D, 0x20, 1, 0x115F) &&
                  is_write(encode(d, "sensitivity", num(11)), 0x0000, 0xFF0D, 0x20, 11, 0x115F),
              "DJT11LM sensitivity -> genBasic 0xFF0D");
    }
    // DJT12LM lumiVibration: ssIasZone attr 45 {1 shake, 2 triple_strike}, multistate 1, 0x0118 movement.
    {
        const PreparedDefinition& d = def_for("lumi.vibration.agl01", "LUMI");
        Report z; z.u8(0x002D, 0x20, 0x02);
        check(action_is(d, dispatch(d, 0x0500, 1, z.span()), "triple_strike"), "DJT12LM IAS 45 -> triple_strike");
        check(action_is(d, t3_press(d, 1, 1), "triple_strike"), "DJT12LM multistate 1 -> triple_strike");
        check(action_is(d, t3_manu(d, 0x0118, 0x20, {0x01}), "movement"), "DJT12LM 0x0118 -> movement");
        t3_setting("lumi.vibration.agl01", "report_interval", 0x0110, 0x20, {}, kNone, str("5s"), 2);
        t3_setting("lumi.vibration.agl01", "sensitivity_adjustment", 0x010E, 0x20, {}, kNone, str("low"), 3);
    }
    // GZCGQ11LM: lumi_detection_period (0x0000 u16), m.illuminance.
    {
        t3_setting("lumi.sen_ill.agl01", "detection_period", 0x0000, 0x21, {0x0A, 0x00}, num(10), num(20), 20);
        Report ir; ir.u16(0x0000, 0x21, 10001);
        check(approx(r_float(dispatch(def_for("lumi.sen_ill.agl01", "LUMI"), 0x0400, 1, ir.span()), "illuminance"), 10.0f),
              "GZCGQ11LM illuminance (lux)");
    }
    // KQJCMB11LM: fz.temperature / fz.humidity, lumi_pm25, lumi_co2 (floor of measuredValue).
    {
        const PreparedDefinition& d = def_for("lumi.airm.fhac01", "LUMI");
        Report t; t.u16(0x0000, 0x29, 2310);
        Report h; h.u16(0x0000, 0x21, 5500);
        Report p; p.raw(0x0000, 0x39, {0x00, 0x00, 0x48, 0x41});   // 12.5
        Report c; c.raw(0x0000, 0x39, {0x9A, 0x59, 0xE1, 0x43});   // 450.7
        check(approx(r_float(dispatch(d, 0x0402, 1, t.span()), "temperature"), 23.1f) &&
                  approx(r_float(dispatch(d, 0x0405, 1, h.span()), "humidity"), 55) &&
                  approx(r_float(dispatch(d, 0x042A, 1, p.span()), "pm25"), 12.5f) &&
                  approx(r_float(dispatch(d, 0x040D, 1, c.span()), "co2"), 450),
              "KQJCMB11LM temperature / humidity / pm25 / co2");
    }
    // VOCKQJK11LM: lumiVoc (genAnalogInput), lumiAirQuality (0x0129), lumiDisplayUnit (0x0114),
    // m.temperature / m.humidity, heartbeat tags 100 / 101 (/ 100).
    {
        const PreparedDefinition& d = def_for("lumi.airmonitor.acn01", "LUMI");
        Report v; v.raw(0x0055, 0x39, {0x00, 0x00, 0xF0, 0x42});   // 120
        check(approx(r_float(dispatch(d, 0x000C, 1, v.span()), "voc"), 120), "VOCKQJK11LM voc");
        check(r_str(t3_manu(d, 0x0129, 0x20, {0x02}), "air_quality", "good"), "VOCKQJK11LM air_quality");
        t3_setting("lumi.airmonitor.acn01", "display_unit", 0x0114, 0x20, {0x01}, str("ppb_celsius"),
                   str("ppb_fahrenheit"), 0x11);
        Report t; t.u16(0x0000, 0x29, 2150);
        check(approx(r_float(dispatch(d, 0x0402, 1, t.span()), "temperature"), 21.5f), "VOCKQJK11LM temperature");
        const DispatchResult hb = t3_heartbeat(d, {0x64, 0x29, 0x66, 0x08, 0x65, 0x21, 0x94, 0x11});
        check(approx(r_float(hb, "temperature"), 21.5f) && approx(r_float(hb, "humidity"), 45),
              "VOCKQJK11LM heartbeat tags 100 / 101");
    }
}

// Cube, wireless switches, Opple remotes.
void w1_t3_buttons() {
    std::printf("W1-T3 cube and wireless switches\n");
    // CTP-R01: 0x0149 side_up (side = value + 1), operation_mode 0x0148 / tag 155.
    {
        const PreparedDefinition& d = def_for("lumi.remote.cagl02", "LUMI");
        const DispatchResult r = t3_manu(d, 0x0149, 0x20, {0x02});
        check(action_is(d, r, "side_up") && approx(r_float(r, "side"), 3), "CTP-R01 0x0149 -> side_up, side 3");
        check(r_str(t3_manu(d, 0x0148, 0x20, {0x01}), "operation_mode", "scene_mode"), "CTP-R01 0x0148 -> operation_mode");
        check(r_str(t3_heartbeat(d, {0x9B, 0x20, 0x00}), "operation_mode", "action_mode"), "CTP-R01 tag 155");
        check(is_write(encode(d, "operation_mode", str("scene_mode")), 0xFCC0, 0x0148, 0x20, 1, 0x115F),
              "CTP-R01 operation_mode written");
        const DispatchResult f = t3_press(d, 1, 1026);
        check(action_is(d, f, "flip_to_side") && approx(r_float(f, "side"), 3), "CTP-R01 flip_to_side");
    }
    // lumi_action_multistate, actionLookup {0 hold, 1 single, 2 double, 3 triple, 255 release}.
    const struct { const char* zm; std::uint8_t ep; std::uint16_t raw; const char* want; } presses[] = {
        {"lumi.remote.b18ac1", 1, 1, "single"}, {"lumi.remote.b18ac1", 1, 3, "triple"},
        {"lumi.remote.acn003", 1, 2, "double"}, {"lumi.remote.acn008", 1, 0, "hold"},
        {"lumi.remote.b28ac1", 1, 1, "single_left"}, {"lumi.remote.b28ac1", 2, 2, "double_right"},
        {"lumi.remote.b28ac1", 3, 0, "hold_both"}, {"lumi.remote.acn004", 1, 1, "single_left"},
        {"lumi.remote.acn004", 2, 0, "hold_right"}, {"lumi.remote.acn009", 3, 3, "triple_both"},
        {"lumi.remote.b286opcn01", 2, 1, "button_2_single"}, {"lumi.remote.b486opcn01", 4, 5, "button_4_quintuple"},
        {"lumi.remote.b686opcn01", 6, 0, "button_6_hold"},
    };
    for (const auto& p : presses) {
        const PreparedDefinition& d = def_for(p.zm, "LUMI");
        const DispatchResult r = t3_press(d, p.ep, p.raw);
        if (!action_is(d, r, p.want)) {
            std::printf("  %s ep%u %u -> '%s' (want %s)\n", d.model, unsigned(p.ep), unsigned(p.raw), r_action(r), p.want);
            check(false, "W1-T3 multistate action");
        }
    }
    // A re-sent frame (same transaction) publishes once (hasAlreadyProcessedMessage).
    {
        const PreparedDefinition& d = def_for("lumi.remote.acn004", "LUMI");
        static RuntimeStore<1> store;
        RuntimeContext& ctx = test_ctx();
        ctx.store = &store;
        ctx.store_get = &RuntimeStore<1>::get;
        ctx.now_ms = [] { return std::uint32_t{7000}; };
        Report r; r.v[1] = 0x77; r.u16(0x0055, 0x21, 1);
        const bool first = std::strcmp(r_action(dispatch_in(ctx, d, 0x0012, 2, r.span())), "single_right") == 0;
        const bool again = dispatch_in(ctx, d, 0x0012, 2, r.span()).merged.find("action") == nullptr;
        check(first && again, "WXKG17LM re-sent press publishes once");
    }
    // click_mode: 0x0125 {fast 1, multi 2}; operation_mode: 0x0009 {command 0, event 1} @1.
    for (const char* zm : {"lumi.remote.b18ac1", "lumi.remote.b28ac1", "lumi.remote.acn003", "lumi.remote.acn004",
                           "lumi.remote.acn008", "lumi.remote.acn009"})
        t3_setting(zm, "click_mode", 0x0125, 0x20, {0x01}, str("fast"), str("multi"), 2);
    for (const char* zm : {"lumi.remote.b18ac1", "lumi.remote.b28ac1", "lumi.remote.acn009", "lumi.remote.b286opcn01",
                           "lumi.remote.b486opcn01", "lumi.remote.b686opcn01"}) {
        t3_setting(zm, "operation_mode", 0x0009, 0x20, {0x01}, str("event"), str("command"), 0);
        check(encode(def_for(zm, "LUMI"), "operation_mode", str("event")).endpoint == 1, "operation_mode on endpoint 1");
    }
    // Heartbeat tag 100 -> click_mode on WXKG14LM / WXKG16LM / WXKG17LM.
    for (const char* zm : {"lumi.remote.b18ac1", "lumi.remote.acn003", "lumi.remote.acn004"})
        check(r_str(t3_heartbeat(def_for(zm, "LUMI"), {0x64, 0x20, 0x02}), "click_mode", "multi"),
              "tag 100 -> click_mode");
    // The Opple remotes in command mode (lumi_action_on / _off / _step / _move / _stop /
    // _step_color_temp / _move_color_temp).
    {
        static RuntimeStore<1> store;
        auto cmd = [](const PreparedDefinition& d, std::uint16_t cluster, std::initializer_list<std::uint8_t> body) {
            RuntimeContext& ctx = test_ctx();
            ctx.store = &store;
            ctx.store_get = &RuntimeStore<1>::get;
            ctx.now_ms = [] { return std::uint32_t{1000}; };
            std::vector<std::uint8_t> f{0x01, 0x05};
            f.insert(f.end(), body);
            return std::string(r_action(dispatch_in(ctx, d, cluster, 1, std::span<const std::uint8_t>(f.data(), f.size()))));
        };
        const PreparedDefinition& d13 = def_for("lumi.remote.b686opcn01", "LUMI");
        const PreparedDefinition& d12 = def_for("lumi.remote.b486opcn01", "LUMI");
        const std::string on = cmd(d13, 0x0006, {0x01}), off = cmd(d13, 0x0006, {0x00});
        const std::string step = cmd(d13, 0x0008, {0x02, 0x00, 0x01, 0x00, 0x00});
        const std::string hold = cmd(d13, 0x0008, {0x01, 0x01, 0x10}), rel = cmd(d13, 0x0008, {0x03});
        const std::string ct = cmd(d13, 0x0300, {0x4C, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
        const std::string ct12 = cmd(d12, 0x0300, {0x4C, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
        const std::string mct = cmd(d13, 0x0300, {0x4B, 0x03, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00});
        const std::string mstop = cmd(d13, 0x0300, {0x4B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
        if (on != "button_2_single" || off != "button_1_single" || step != "button_4_single" ||
            hold != "button_3_hold" || rel != "button_3_release" || ct != "button_5_single" ||
            ct12 != "button_3_double" || mct != "button_6_hold" || mstop != "button_6_release") {
            std::printf("  '%s' '%s' '%s' '%s' '%s' '%s' '%s' '%s' '%s'\n", on.c_str(), off.c_str(), step.c_str(),
                        hold.c_str(), rel.c_str(), ct.c_str(), ct12.c_str(), mct.c_str(), mstop.c_str());
            check(false, "Opple command-mode actions");
        }
        check(has_option(find_expose(d13, "action"), "button_6_release") &&
                  has_option(find_expose(d12, "action"), "button_3_double"),
              "Opple command-mode actions are action options");
    }
    // lumi.remote.b186acn03 is z2m's WXKG05LM (T1 single rocker), not WXKG15LM.
    {
        const PreparedDefinition& d = def_for("lumi.remote.b186acn03", "LUMI");
        Report o; o.u8(0x0000, 0x10, 0x01);
        check(d.model && std::strcmp(d.model, "WXKG05LM") == 0 && action_is(d, t3_press(d, 1, 2), "double") &&
                  action_is(d, dispatch(d, 0x0006, 1, o.span()), "single"),
              "lumi.remote.b186acn03 -> WXKG05LM, lumi_action + lumi_action_multistate");
    }
    // WXKG17LM had a plain `state` from tag 100; z2m reads click_mode there.
    check(!t3_heartbeat(def_for("lumi.remote.acn004", "LUMI"), {0x64, 0x20, 0x01}).merged.find("state"),
          "WXKG17LM tag 100 is no state");
}

// KD-R01D dimmer, DS-K02D shutter switch, JW lights.
void w1_t3_mains() {
    std::printf("W1-T3 KD-R01D / DS-K02D / JWSP001A / JWDL001A\n");
    {
        const PreparedDefinition& d = def_for("lumi.switch.agl011", "LUMI");
        Report p; p.raw(0x0055, 0x39, {0x00, 0x00, 0xBC, 0x41});
        check(approx(r_float(dispatch(d, 0x000C, 1, p.span()), "power"), 23.5f), "KD-R01D lumiPower");
        const DispatchResult hb = t3_heartbeat(d, {0x95, 0x39, 0x00, 0x00, 0x10, 0x40, 0x97, 0x39, 0x00, 0x00, 0xF0, 0x42});
        check(approx(r_float(hb, "energy"), 2.25f) && approx(r_float(hb, "current"), 0.12f, 0.001f),
              "KD-R01D energy / current from the heartbeat");
        Report o; o.u8(0x0000, 0x10, 0x01);
        Report l; l.u8(0x0000, 0x20, 0x80);
        check(r_bool(dispatch(d, 0x0006, 1, o.span()), "state", true) &&
                  approx(r_float(dispatch(d, 0x0008, 1, l.span()), "brightness"), 128),
              "KD-R01D state / brightness");
        check(encode(d, "state", str("ON")).ok && encode(d, "brightness", num(100)).ok, "KD-R01D light writes");
        const Encoded fx = encode(d, "effect", str("blink"));
        check(fx.ok && fx.cluster == 0x0003, "KD-R01D effect -> genIdentify");
        t3_setting("lumi.switch.agl011", "led_indicator", 0x0203, 0x10, {0x01}, flag(true), flag(false), 0);
        t3_setting("lumi.switch.agl011", "flip_indicator_light", 0x00F0, 0x20, {0x01}, flag(true), str("OFF"), 0);
        t3_setting("lumi.switch.agl011", "power_on_behavior", 0x0517, 0x20, {0x01}, str("previous"), str("off"), 2);
        t3_setting("lumi.switch.agl011", "multi_click", 0x0286, 0x20, {0x01}, flag(false), flag(true), 2);
        t3_setting("lumi.switch.agl011", "sensitivity", 0x0234, 0x21, {0xD0, 0x02}, str("low"), str("high"), 180);
        t3_setting("lumi.switch.agl011", "phase", 0x030A, 0x20, {0x00}, str("forward"), str("reverse"), 1);
        t3_setting("lumi.switch.agl011", "min_brightness", 0x0515, 0x20, {0x0A}, num(10), num(5), 5);
        t3_setting("lumi.switch.agl011", "max_brightness", 0x0516, 0x20, {0x5A}, num(90), num(100), 100);
    }
    // The settings KD-R01D now shares with WS-K05E / ZNXNKG02LM still work there.
    t3_setting("lumi.switch.agl007", "phase", 0x030A, 0x20, {0x01}, str("reverse"), str("forward"), 0);
    t3_setting("lumi.switch.agl007", "max_brightness", 0x0516, 0x20, {0x50}, num(80), num(70), 70);
    t3_setting("lumi.remote.rkba01", "sensitivity", 0x0234, 0x21, {0x68, 0x01}, str("medium"), str("low"), 720);
    {
        const PreparedDefinition& d = def_for("lumi.switch.aeu003", "LUMI");
        // m.windowCovering({coverInverted: true}): position as reported, state from it.
        Report p; p.u8(0x0008, 0x20, 30);
        Report c; c.u8(0x0008, 0x20, 0);
        const DispatchResult rp = dispatch(d, 0x0102, 1, p.span());
        check(approx(r_float(rp, "position"), 30) && r_str(rp, "state", "OPEN") &&
                  r_str(dispatch(d, 0x0102, 1, c.span()), "state", "CLOSE"),
              "DS-K02D position / state");
        const Encoded pos = encode(d, "position", num(40));
        check(pos.ok && pos.cluster == 0x0102 && pos.frame.size() >= 4 && pos.frame.back() == 40,
              "DS-K02D position 40 sent as 40 (coverInverted)");
        check(encode(d, "state", str("OPEN")).cluster == 0x0102, "DS-K02D state -> closuresWindowCovering");
        // m.electricityMeter({cluster: "metering", energy: {divisor: 1000}}).
        Report e; e.raw(0x0000, 0x25, {0x39, 0x30, 0x00, 0x00, 0x00, 0x00});   // 12345
        check(approx(r_float(dispatch(d, 0x0702, 1, e.span()), "energy"), 12.345f, 0.001f), "DS-K02D energy / 1000");
        // lumiMultiClick per wireless button: 0x0286 {true 2, false 1} on endpoints 3 / 4.
        const Encoded top = encode(d, "multi_click_top_wireless_button", flag(true));
        const Encoded bottom = encode(d, "multi_click_bottom_wireless_button", flag(false));
        check(is_write(top, 0xFCC0, 0x0286, 0x20, 2, 0x115F) && top.endpoint == 3 &&
                  is_write(bottom, 0xFCC0, 0x0286, 0x20, 1, 0x115F) && bottom.endpoint == 4,
              "DS-K02D multi_click per wireless button");
        Report m(0x115F); m.u8(0x0286, 0x20, 2);
        check(r_bool(dispatch(d, 0xFCC0, 4, m.span()), "multi_click_bottom_wireless_button", true) &&
                  !dispatch(d, 0xFCC0, 4, m.span()).merged.find("multi_click_top_wireless_button"),
              "DS-K02D multi_click read back per endpoint");
    }
    // lumiLight({colorTemp: true, powerOutageMemory: "switch"}).
    for (const char* zm : {"lumi.light.cwjwcn01", "lumi.light.cwjwcn02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report o; o.u8(0x0000, 0x10, 0x01);
        Report ct; ct.u16(0x0007, 0x21, 250);
        check(r_bool(dispatch(d, 0x0006, 1, o.span()), "state", true) &&
                  approx(r_float(dispatch(d, 0x0300, 1, ct.span()), "color_temp"), 250) &&
                  encode(d, "color_temp", num(300)).cluster == 0x0300,
              "JW light state / color_temp");
        t3_setting(zm, "power_outage_memory", 0x0201, 0x10, {0x01}, flag(true), flag(false), 0);
    }
}

// ── W1-T2 fix round 1 (review w1_t2-review.md, W1-T1 re-review N1 / N4) ──

// I2: z2m lumi_specific case "247" runs numericAttributes2Payload over the
// heartbeat: case "10" is switch_type {1 toggle, 2 momentary} on SSM-U01,
// DLKZMK11LM, SSM-U02 and DLKZMK12LM, and nothing for any other value (29146 is
// seen there, z2m #17961) or model.
void w1_t2_fix1_switch_type() {
    std::printf("W1-T2 fix 1: switch_type from heartbeat tag 10\n");
    auto hb = [](const char* zm, std::uint16_t v) {
        Report r(0x115F);
        r.raw(0x00F7, 0x41, {0x04, 0x0A, 0x21, std::uint8_t(v & 0xFF), std::uint8_t(v >> 8)});
        return dispatch(def_for(zm, "LUMI"), 0xFCC0, 1, r.span());
    };
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.n0acn2", "lumi.switch.l0agl1", "lumi.switch.l0acn1"}) {
        if (!r_str(hb(zm, 2), "switch_type", "momentary") || !r_str(hb(zm, 1), "switch_type", "toggle") ||
            hb(zm, 29146).merged.find("switch_type")) {
            std::printf("  %s\n", zm); check(false, "SSM switch_type from heartbeat tag 10 (1 / 2 only)");
        }
    }
    check(!hb("lumi.switch.acn048", 2).merged.find("switch_type"), "tag 10 is switch_type on the SSM modules only");
}

// I4: z2m lumiOnOff -> modernExtend.onOff configure (setupAttributes: bind genOnOff,
// report onOff {MIN 0, MAX 65000, change 1}) on every relay endpoint; lumiPower
// reports genAnalogInput presentValue {10 s, 1 h, 5} (endpoint 1, optional, no bind);
// WS-K05E lumiLight({configureReporting: true}) adds currentLevel {5 s, MAX, 1}.
bool has_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::uint8_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}
// The bind row exists and is one of the last `bindings_optional_count` (optional) rows.
bool optional_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::uint8_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster)
            return i + d.bindings_optional_count >= d.bindings_count;
    return false;
}
const ReportingSpec* find_report(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster,
                                 std::uint16_t attr) {
    for (std::uint8_t i = 0; i < d.reports_count; ++i) {
        const ReportingSpec& r = d.reports[i];
        if (r.endpoint == ep && r.cluster_id == cluster && r.attr_id == attr) return &r;
    }
    return nullptr;
}
bool onoff_report(const PreparedDefinition& d, std::uint8_t ep) {
    const ReportingSpec* r = find_report(d, ep, 0x0006, 0x0000);
    return has_bind(d, ep, 0x0006) && r && r->attr_type == 0x10 && r->min_interval == 0 && r->max_interval == 65000 &&
           r->reportable_change == 1 && !(r->flags & kReportFlagOptional);
}
bool power_report(const PreparedDefinition& d) {
    const ReportingSpec* r = find_report(d, 1, 0x000C, 0x0055);
    return r && r->attr_type == 0x39 && r->min_interval == 10 && r->max_interval == 3600 &&
           r->reportable_change == 0x40A00000u && (r->flags & kReportFlagOptional) && !has_bind(d, 1, 0x000C);
}
void w1_t2_fix1_configure() {
    std::printf("W1-T2 fix 1: genOnOff binds / reports per relay, lumiPower reporting\n");
    struct Cfg { const char* zm; std::initializer_list<std::uint8_t> eps; bool power; };
    const Cfg cfgs[] = {
        {"lumi.switch.acn048", {1}, true},       {"lumi.switch.acn049", {1, 2}, true},
        {"lumi.switch.acn054", {1, 2, 3}, true}, {"lumi.switch.acn055", {1, 2, 3}, true},
        {"lumi.switch.acn056", {1}, true},       {"lumi.switch.acn057", {1, 2}, true},
        {"lumi.switch.acn058", {1, 2, 3}, true}, {"lumi.switch.acn059", {1, 2, 3}, true},
        {"lumi.switch.acn061", {1}, true},       {"lumi.switch.agl004", {1}, true},
        {"lumi.switch.agl005", {1, 2}, true},    {"lumi.switch.agl006", {1, 2, 3}, true},
        {"lumi.switch.agl009", {1}, false},      {"lumi.switch.rkna01", {1, 2, 3}, false},
    };
    for (const Cfg& c : cfgs) {
        const PreparedDefinition& d = def_for(c.zm, "LUMI");
        for (std::uint8_t ep : c.eps)
            if (!onoff_report(d, ep)) { std::printf("  %s ep %u\n", d.model, unsigned(ep)); check(false, "genOnOff bind + report"); }
        if (power_report(d) != c.power) { std::printf("  %s\n", d.model); check(false, "lumiPower reporting as z2m"); }
        for (std::uint8_t i = 0; i < d.bindings_count; ++i)
            check(d.bindings[i].cluster_id != 0xFCC0, "no manuSpecificLumi bind");
    }
    const PreparedDefinition& k = def_for("lumi.switch.agl007", "LUMI");   // WS-K05E
    const ReportingSpec* lv = find_report(k, 1, 0x0008, 0x0000);
    check(onoff_report(k, 1) && has_bind(k, 1, 0x0008) && lv && lv->attr_type == 0x20 && lv->min_interval == 5 &&
              lv->max_interval == 65000 && lv->reportable_change == 1 && power_report(k),
          "WS-K05E lumiLight / lumiPower configure");
}

// I5: lumi_action_multistate's hasAlreadyProcessedMessage on the H1 EU / US switches;
// lumiAction (actionEnumLookup) has none.
void w1_t2_fix1_dedup() {
    std::printf("W1-T2 fix 1: multistate re-send de-dup\n");
    static RuntimeStore<1> store;
    static std::uint32_t now = 9000;
    auto press = [](const PreparedDefinition& d, std::uint8_t ep, std::uint8_t tsn) {
        RuntimeContext& ctx = test_ctx();
        ctx.store = &store;
        ctx.store_get = &RuntimeStore<1>::get;
        ctx.device_index = 0;
        ctx.now_ms = [] { return now; };
        Report r; r.v[1] = tsn; r.u16(0x0055, 0x21, 1);
        return std::string(r_action(dispatch_in(ctx, d, 0x0012, ep, r.span())));
    };
    const struct { const char* zm; std::uint8_t ep; const char* want; } once[] = {
        {"lumi.switch.n2aeu1", 41, "single_left"}, {"lumi.switch.l1aeu1", 1, "single"},
        {"lumi.switch.n1aeu1", 1, "single"},       {"lumi.switch.b1laus01", 1, "single"},
        {"lumi.switch.b2laus01", 41, "single_top"},
    };
    for (const auto& o : once) {
        store = RuntimeStore<1>{};
        const PreparedDefinition& d = def_for(o.zm, "LUMI");
        const std::string a = press(d, o.ep, 0x50), b = press(d, o.ep, 0x50);
        if (a != o.want || !b.empty()) {
            std::printf("  %s: '%s' '%s'\n", d.model, a.c_str(), b.c_str());
            check(false, "W1-T2 lumi_action_multistate re-send published once");
        }
    }
    store = RuntimeStore<1>{};
    const PreparedDefinition& z = def_for("lumi.switch.acn049", "LUMI");
    check(press(z, 1, 0x60) == "single_top" && press(z, 1, 0x60) == "single_top", "Z1 lumiAction: no de-dup");
}

// I6: ZNDDMK11LM with z2m's names: m.deviceEndpoints {l1: 1, l2: 2}, the light per
// endpoint, power / energy / voltage / device_temperature / power_outage_memory the
// device's own (unsuffixed).
void w1_t2_fix1_znddmk11lm() {
    std::printf("W1-T2 fix 1: ZNDDMK11LM l1 / l2\n");
    const PreparedDefinition& d = def_for("lumi.dimmer.rcbac1", "LUMI");
    for (const Ex& e : {Ex{"power", S}, Ex{"energy", S}, Ex{"voltage", S}, Ex{"device_temperature", S},
                        Ex{"power_outage_memory", SS}, Ex{"state_l1", SS}, Ex{"brightness_l1", SS},
                        Ex{"color_temp_l1", SS}, Ex{"color_x_l1", SS}, Ex{"color_y_l1", SS}, Ex{"state_l2", SS},
                        Ex{"brightness_l2", SS}, Ex{"color_temp_l2", SS}}) {
        const Expose* x = find_expose(d, e.name);
        if (!x || x->access != e.access) { std::printf("  %s\n", e.name); check(false, "ZNDDMK11LM expose"); }
    }
    check(!has_expose(d, "state") && !has_expose(d, "brightness"), "ZNDDMK11LM: no plain light keys");
    Report on; on.u8(0x0000, 0x10, 1);
    Report lv; lv.u8(0x0000, 0x20, 128);
    Report ct; ct.u16(0x0007, 0x21, 250);
    check(r_bool(dispatch(d, 0x0006, 2, on.span()), "state_l2", true) &&
              approx(r_float(dispatch(d, 0x0008, 1, lv.span()), "brightness_l1"), 128) &&
              approx(r_float(dispatch(d, 0x0300, 2, ct.span()), "color_temp_l2"), 250),
          "ZNDDMK11LM light keys per endpoint");
    bool l1 = false, l2 = false;
    for (std::uint8_t i = 0; i < d.endpoint_map_count; ++i) {
        l1 = l1 || (d.endpoint_map[i].endpoint == 1 && std::strcmp(d.endpoint_map[i].label, "l1") == 0);
        l2 = l2 || (d.endpoint_map[i].endpoint == 2 && std::strcmp(d.endpoint_map[i].label, "l2") == 0);
    }
    const Encoded st = encode(d, "state", str("ON"));
    check(l1 && l2 && st.ok && st.cluster == 0x0006 && st.endpoint == 0, "ZNDDMK11LM tz by endpoint suffix");
    Report p; p.raw(0x0055, 0x39, {0x00, 0x00, 0xBC, 0x41});
    Report hb(0x115F); hb.raw(0x00F7, 0x41, {0x06, 0x95, 0x39, 0x00, 0x00, 0x10, 0x40});
    Report pom(0x115F); pom.u8(0x0201, 0x10, 1);
    check(approx(r_float(dispatch(d, 0x000C, 1, p.span()), "power"), 23.5f) &&
              approx(r_float(dispatch(d, 0xFCC0, 1, hb.span()), "energy"), 2.25f) &&
              r_bool(dispatch(d, 0xFCC0, 1, pom.span()), "power_outage_memory", true) &&
              is_write(encode(d, "power_outage_memory", flag(true)), 0xFCC0, 0x0201, 0x10, 1, 0x115F),
          "ZNDDMK11LM power / energy / power_outage_memory unsuffixed");
}

// W1-T1 re-review N1: QBKG04LM / QBKG21LM endpoint 1 is z2m's `system` ({system: 1,
// default: 2}); its report must not land on the relay's `state`.
// N4: z2m has no lumi_basic on these: a genBasic 0xFF01 struct publishes no
// `voltage` (it was tag 1 in mV under a V expose); LLKZMK11LM / QBKG23LM keep it.
void w1_t2_fix1_minors() {
    std::printf("W1-T2 fix 1: QBKG04LM / QBKG21LM state_system, no lumi_basic where z2m has none\n");
    for (const char* zm : {"lumi.ctrl_neutral1", "lumi.switch.b1lacn02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.u8(0x0000, 0x10, 1).raw(0xF000, 0x23, {0x01, 0x00, 0x00, 0x00});
        const DispatchResult one = dispatch(d, 0x0006, 1, r.span());
        const DispatchResult two = dispatch(d, 0x0006, 2, r.span());
        check(r_bool(one, "state_system", true) && !one.merged.find("state") && r_bool(two, "state", true),
              "QBKG04LM / QBKG21LM endpoint 1 -> state_system");
    }
    Report mi; mi.raw(0xFF01, 0x42, {0x04, 0x01, 0x21, 0xB8, 0x0B});   // tag 1 = 3000 mV
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.l0agl1", "lumi.switch.l1aeu1", "lumi.switch.n1aeu1",
                           "lumi.switch.n2aeu1", "lumi.switch.b1laus01", "lumi.switch.b2laus01", "lumi.switch.rkna01",
                           "lumi.remote.rkba01", "lumi.switch.acn047", "lumi.light.cwacn1", "lumi.switch.acn048",
                           "lumi.switch.acn049", "lumi.switch.acn054", "lumi.switch.acn055", "lumi.switch.acn056",
                           "lumi.switch.acn057", "lumi.switch.acn058", "lumi.switch.acn059", "lumi.switch.acn061",
                           "lumi.switch.agl004", "lumi.switch.agl005", "lumi.switch.agl006", "lumi.switch.agl007",
                           "lumi.switch.agl009", "lumi.dimmer.rcbac1", "lumi.switch.acn029", "lumi.switch.acn030",
                           "lumi.switch.n1acn1", "lumi.switch.n2acn1", "lumi.switch.n3acn1", "lumi.switch.b3n01",
                           "lumi.switch.b1nacn01", "lumi.switch.b2nacn01", "lumi.switch.n3acn3"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        if (dispatch(d, 0x0000, 1, mi.span()).merged.find("voltage")) {
            std::printf("  %s\n", d.model); check(false, "no lumi_basic (0xFF01) where z2m has none");
        }
    }
    for (const char* zm : {"lumi.relay.c2acn01", "lumi.switch.b1nacn02"})
        check(dispatch(def_for(zm, "LUMI"), 0x0000, 1, mi.span()).merged.find("voltage") != nullptr,
              "lumi_basic kept where z2m has it");
}

// ── W1-T4: Aqara/Xiaomi plugs, relays and lights (QBCZ*, ZNCZ*, SP-*, WP-*,
//    ZNQBCZ11LM, SSWQD*, T2_E27*, LGYCDD01LM, CL-L02D, LB-L18D, LS-L*,
//    HLQDQ01LM, ZNLDP*, ZNDDQDQ*) ─────────────────────────────────────

// Every expose of the z2m oracle, per model, in ZHAC's names: a colour {x, y} is
// color_x / color_y (with the endpoint's suffix), level_config's features are flat
// keys. Left out, deferred: identify (no genIdentify writer), power_outage_memory on
// QBCZ11LM / ZNCZ02LM (two genBasic 0xFFF0 writes), effect_colors / segment_colors
// (list inputs), effect_segments (z2m sizes it from the stored strip length).
const Switch kDevicesT4[] = {
    {"lumi.ctrl_86plug", "QBCZ11LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}}},
    {"lumi.plug.maeu01", "SP-EUC01", {{"state", SS}, {"power", S}, {"energy", S}, {"power_outage_memory", SS}, {"voltage", S}, {"current", S}, {"device_temperature", S}, {"consumer_connected", S}, {"led_disabled_night", SS}, {"overload_protection", SS}, {"auto_off", SS}, {"button_lock", SS}}},
    {"lumi.plug.aeu001", "WP-P01D", {{"state", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"current", S}, {"overload_protection", SS}, {"led_indicator", SS}, {"button_lock", SS}, {"charging_protection", SS}, {"charging_limit", SS}}},
    {"lumi.plug.aeu006", "SP-P06E", {{"state", SS}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"power", S}, {"energy", S}, {"current", S}, {"overload_protection", SS}, {"led_indicator", SS}, {"flip_indicator_light", SS}, {"child_lock", SS}, {"charging_protection", SS}}},
    {"lumi.plug.aeu005", "SP-P05D", {{"state_led", SS}, {"brightness_led", SS}, {"color_x_led", SS}, {"color_y_led", SS}, {"state", SS}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"power", S}, {"energy", S}, {"current", S}, {"overload_protection", SS}, {"flip_indicator_light", SS}, {"child_lock", SS}, {"charging_protection", SS}, {"led_color_mode", SS}, {"led_max_power", SS}, {"led_max_energy", SS}}},
    {"lumi.plug.aeu007", "SP-P06D", {{"state_led", SS}, {"brightness_led", SS}, {"color_x_led", SS}, {"color_y_led", SS}, {"state", SS}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"power", S}, {"energy", S}, {"current", S}, {"overload_protection", SS}, {"flip_indicator_light", SS}, {"child_lock", SS}, {"charging_protection", SS}, {"led_color_mode", SS}, {"led_max_power", SS}, {"led_max_energy", SS}}},
    {"lumi.plug", "ZNCZ02LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}}},
    {"lumi.plug.mmeu01", "ZNCZ04LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"consumer_connected", S}, {"led_disabled_night", SS}, {"power_outage_memory", SS}, {"auto_off", SS}, {"overload_protection", SS}}},
    {"lumi.plug.aq1", "ZNCZ11LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"auto_off", SS}}},
    {"lumi.plug.maus01", "ZNCZ12LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"consumer_connected", S}, {"led_disabled_night", SS}, {"power_outage_memory", SS}, {"auto_off", SS}, {"overload_protection", SS}}},
    {"lumi.plug.macn01", "ZNCZ15LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"consumer_connected", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"button_lock", SS}, {"overload_protection", SS}}},
    {"lumi.light.aqcn02", "ZNLDP12LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.light.cwac02", "ZNLDP13LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    // lumi.light.cwopcn01 / 02 sat on ZNLDP12LM / ZNLDP13LM: z2m's XDD11LM / XDD12LM.
    {"lumi.light.cwopcn01", "XDD11LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.light.cwopcn02", "XDD12LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.plug.aeu002", "WP-P09D", {{"state_1", SS}, {"state_2", SS}, {"state_usb", SS}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"power_1", S}, {"power_2", S}, {"power_usb", S}, {"energy", S}, {"current", S}, {"multi_click_1", SS}, {"multi_click_2", SS}, {"child_lock_1", SS}, {"child_lock_2", SS}, {"overload_protection", SS}, {"led_indicator", SS}, {"flip_indicator_light", SS}, {"action", S}}},
    {"lumi.light.acn132", "LGYCDD01LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_x", SS}, {"color_y", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"on_off_duration", SS}, {"off_on_duration", SS}, {"length", SS}, {"audio", SS}, {"audio_sensitivity", SS}, {"audio_effect", SS}, {"effect", SS}, {"effect_speed", SS}}},
    {"lumi.plug.acn005", "ZNQBCZ11LM", {{"button_switch_mode", SS}, {"state_relay", SS}, {"state_usb", SS}, {"device_temperature", S}, {"power_outage_count", S}, {"power_on_behavior", SS}, {"led_disabled_night", SS}, {"power", S}, {"energy", S}, {"voltage", S}, {"current", S}, {"overload_protection", SS}, {"button_lock", SS}}},
    {"lumi.light.cbacn1", "HLQDQ01LM", {{"state", SS}, {"brightness", SS}, {"effect", W}, {"power_on_behavior", SS}}},
    {"lumi.dimmer.acn003", "ZNDDQDQ11LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"off_on_duration", SS}, {"on_off_duration", SS}, {"transition_curve_curvature", SS}}},
    {"lumi.dimmer.acn004", "ZNDDQDQ12LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"off_on_duration", SS}, {"on_off_duration", SS}, {"transition_curve_curvature", SS}}},
    {"lumi.dimmer.acn005", "ZNDDQDQ13LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"off_on_duration", SS}, {"on_off_duration", SS}, {"transition_curve_curvature", SS}}},
    {"lumi.light.acn026", "SSWQD03LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.plug.sacn03", "QBCZ15LM", {{"state_relay", SS}, {"state_usb", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"button_lock", SS}, {"button_switch_mode", SS}, {"overload_protection", SS}}},
    {"lumi.plug.sacn02", "QBCZ14LM", {{"state", SS}, {"power", S}, {"energy", S}, {"device_temperature", S}, {"voltage", S}, {"current", S}, {"power_outage_memory", SS}, {"led_disabled_night", SS}, {"button_lock", SS}, {"overload_protection", SS}}},
    {"lumi.light.acn032", "CL-L02D", {{"state_white", SS}, {"brightness_white", SS}, {"color_temp_white", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"state_rgb", SS}, {"brightness_rgb", SS}, {"color_temp_rgb", SS}, {"color_x_rgb", SS}, {"color_y_rgb", SS}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"on_off_duration", SS}, {"off_on_duration", SS}, {"effect", W}, {"effect_speed", SS}}},
    {"lumi.light.agl001", "T2_E27", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_x", SS}, {"color_y", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"off_on_duration", SS}, {"on_off_duration", SS}, {"transition_curve_curvature", SS}, {"transition_initial_brightness", SS}, {"effect", SS}, {"effect_speed", SS}}},
    {"lumi.light.agl002", "T2_E27_CCT", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"dimming_range_minimum", SS}, {"dimming_range_maximum", SS}, {"off_on_duration", SS}, {"on_off_duration", SS}, {"transition_curve_curvature", SS}, {"transition_initial_brightness", SS}}},
    {"lumi.light.acn040", "SSWQD22LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"on_transition_time", SS}, {"off_transition_time", SS}, {"on_level", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"min_brightness", SS}, {"max_brightness", SS}}},
    {"lumi.models.4447_6207", "LB-L18D", {{"effect", W}, {"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"color_x", SS}, {"color_y", SS}, {"hue", SS}, {"saturation", SS}, {"power_on_behavior", SS}}},
    {"lumi.models.4447_6213", "LS-L08D", {{"effect", W}, {"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"color_x", SS}, {"color_y", SS}, {"hue", SS}, {"saturation", SS}, {"power_on_behavior", SS}}},
    {"lumi.models.4447_6212", "LS-L05E", {{"effect", W}, {"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"color_x", SS}, {"color_y", SS}, {"hue", SS}, {"saturation", SS}, {"power_on_behavior", SS}}},
};

void w1_t4_exposes() {
    std::printf("W1-T4 exposes as the z2m oracle\n");
    for (const Switch& s : kDevicesT4) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (!d.model || std::strcmp(d.model, s.model) != 0) {
            std::printf("  %s -> %s\n", s.zm, d.model ? d.model : "none"); check(false, "W1-T4 model resolves"); continue;
        }
        for (const Ex& e : s.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) {
                std::printf("  %s %s: %s\n", s.model, e.name, x ? "wrong access" : "missing");
                check(false, "z2m expose present with z2m access");
            }
        }
    }
    // Per-endpoint devices publish state_<endpoint> only, as z2m does.
    for (const char* zm : {"lumi.plug.sacn03", "lumi.plug.acn005", "lumi.plug.aeu002", "lumi.light.acn032"})
        if (has_expose(def_for(zm, "LUMI"), "state")) { std::printf("  %s\n", zm); check(false, "per-endpoint device exposes no plain state"); }
    // HLQDQ01LM is z2m m.light(): no lumi_basic battery / voltage.
    const PreparedDefinition& h = def_for("lumi.light.cbacn1", "LUMI");
    check(!has_expose(h, "battery") && !has_expose(h, "voltage"), "HLQDQ01LM: no battery / voltage (m.light only)");
    check(has_option(find_expose(h, "effect"), "finish_effect") && !has_option(find_expose(h, "effect"), "colorloop"),
          "HLQDQ01LM effect: the identify effects");
    check(has_option(find_expose(def_for("lumi.models.4447_6207", "LUMI"), "effect"), "colorloop"),
          "LB-L18D effect: + colorloop (m.light with colour)");
    check(has_option(find_expose(def_for("lumi.light.agl001", "LUMI"), "effect"), "candlelight") &&
              has_option(find_expose(def_for("lumi.light.acn132", "LUMI"), "effect"), "rainbow2") &&
              has_option(find_expose(def_for("lumi.light.acn032", "LUMI"), "effect"), "rolling"),
          "lumiRGBEffect / lumiT1MEffect options per model");
}

std::uint32_t f32(float f) { std::uint32_t u = 0; std::memcpy(&u, &f, sizeof(u)); return u; }
// A manuSpecificLumi single-float setting (type 0x39): a report of `rep` reads back
// as `rep`, writing `in` sends `in`.
void t4_float(const char* zm, const char* key, std::uint16_t attr, float rep, float in) {
    const std::uint32_t r = f32(rep);
    t3_setting(zm, key, attr, 0x39,
               {std::uint8_t(r), std::uint8_t(r >> 8), std::uint8_t(r >> 16), std::uint8_t(r >> 24)}, real(rep),
               real(in), f32(in));
}
// A genLevelCtrl attribute (no manufacturer code) from `ep`: a report of `val`
// reads back as `key` = `want` (kNone: not checked), writing `in` sends `wire`.
void t4_level(const char* zm, const char* key, std::uint16_t attr, std::uint8_t type,
              std::initializer_list<std::uint8_t> val, const Value& want, const Value& in, std::uint32_t wire,
              std::uint8_t ep = 1) {
    const PreparedDefinition& d = def_for(zm, "LUMI");
    Report r; r.raw(attr, type, val);
    const bool read = want.type == ValueType::None || same(dispatch(d, 0x0008, ep, r.span()).merged.find(key), want);
    const bool wrote = in.type == ValueType::None || is_write(encode(d, key, in), 0x0008, attr, type, wire);
    if (!read || !wrote) {
        std::printf("  %s %s: read %d write %d\n", d.model, key, read, wrote);
        check(false, "W1-T4 genLevelCtrl setting read back / written");
    }
}
// genBasic 0xFFF0 octet string, code 0x115F: [fc 5F 11 tsn 02 F0 FF 41 len bytes…].
bool is_fff0(const Encoded& e, std::initializer_list<std::uint8_t> bytes) {
    return e.ok && e.cluster == 0x0000 && e.frame.size() == 9 + bytes.size() && e.frame[1] == 0x5F &&
           e.frame[2] == 0x11 && e.frame[4] == 0x02 && e.frame[5] == 0xF0 && e.frame[6] == 0xFF && e.frame[7] == 0x41 &&
           e.frame[8] == static_cast<std::uint8_t>(bytes.size()) && std::equal(bytes.begin(), bytes.end(), e.frame.begin() + 9);
}

void w1_t4_plug_settings() {
    std::printf("W1-T4 plug settings\n");
    // lumi_switch_power_outage_memory / lumi_led_disabled_night: 0xFCC0 0x0201 / 0x0203.
    for (const char* zm : {"lumi.plug.maeu01", "lumi.plug.mmeu01", "lumi.plug.macn01", "lumi.plug.sacn02",
                           "lumi.plug.sacn03"})
        t3_setting(zm, "power_outage_memory", 0x0201, 0x10, {0x01}, flag(true), flag(false), 0);
    for (const char* zm : {"lumi.plug.maeu01", "lumi.plug.mmeu01", "lumi.plug.maus01", "lumi.plug.macn01",
                           "lumi.plug.sacn02", "lumi.plug.sacn03", "lumi.plug.acn005"})
        t3_setting(zm, "led_disabled_night", 0x0203, 0x10, {0x01}, flag(true), flag(false), 0);
    // lumi_auto_off 0x0202 (bool); lumi_specific 519 consumer_connected (read only).
    for (const char* zm : {"lumi.plug.maeu01", "lumi.plug.mmeu01", "lumi.plug.maus01"})
        t3_setting(zm, "auto_off", 0x0202, 0x10, {0x01}, flag(true), flag(false), 0);
    for (const char* zm : {"lumi.plug.maeu01", "lumi.plug.mmeu01", "lumi.plug.maus01", "lumi.plug.macn01"})
        t3_setting(zm, "consumer_connected", 0x0207, 0x10, {0x01}, flag(true), kNone, 0);
    // lumi_overload_protection / lumiOverloadProtection: 0x020B single float.
    for (const char* zm : {"lumi.plug.maeu01", "lumi.plug.mmeu01", "lumi.plug.maus01", "lumi.plug.macn01",
                           "lumi.plug.sacn02", "lumi.plug.sacn03", "lumi.plug.acn005", "lumi.plug.aeu001",
                           "lumi.plug.aeu006", "lumi.plug.aeu005", "lumi.plug.aeu007"})
        t4_float(zm, "overload_protection", 0x020B, 1500.0f, 2300.0f);
    check(is_write(encode(def_for("lumi.plug.mmeu01", "LUMI"), "overload_protection", num(2300)), 0xFCC0, 0x020B, 0x39,
                   f32(2300.0f), 0x115F),
          "overload_protection: a whole number goes out as a single float");
    // lumi_button_switch_mode 0x0226 {relay 0, relay_and_usb 1}.
    for (const char* zm : {"lumi.plug.sacn03", "lumi.plug.acn005"})
        t3_setting(zm, "button_switch_mode", 0x0226, 0x20, {0x01}, str("relay_and_usb"), str("relay"), 0);
    // lumiPowerOnBehavior() {on 0, previous 1, off 2, inverted 3}; lumiLedIndicator 0x0203.
    for (const char* zm : {"lumi.plug.aeu001", "lumi.plug.acn005"})
        t3_setting(zm, "power_on_behavior", 0x0517, 0x20, {0x01}, str("previous"), str("inverted"), 3);
    t3_setting("lumi.plug.aeu001", "led_indicator", 0x0203, 0x10, {0x01}, flag(true), flag(false), 0);
    // WP-P01D charging_protection 0x0202 (bool), charging_limit 0x0206 (single float, W).
    t3_setting("lumi.plug.aeu001", "charging_protection", 0x0202, 0x10, {0x01}, flag(true), flag(false), 0);
    t4_float("lumi.plug.aeu001", "charging_limit", 0x0206, 0.5f, 1.5f);
    // SP-P05D / SP-P06D led_max_power 0x02E0, led_max_energy 0x02E1 (single floats).
    for (const char* zm : {"lumi.plug.aeu005", "lumi.plug.aeu007"}) {
        t4_float(zm, "led_max_power", 0x02E0, 1000.0f, 2000.0f);
        t4_float(zm, "led_max_energy", 0x02E1, 50.0f, 100.0f);
    }
    // ZNCZ11LM / ZNCZ12LM: genBasic 0xFFF0 octet strings, one write each.
    for (const char* zm : {"lumi.plug.aq1", "lumi.plug.maus01"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        check(is_fff0(encode(d, "power_outage_memory", flag(true)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x00, 0x01, 0x10, 0x01}) &&
                  is_fff0(encode(d, "power_outage_memory", flag(false)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x01, 0x01, 0x10, 0x00}),
              "ZNCZ11LM / ZNCZ12LM power_outage_memory -> genBasic 0xFFF0");
    }
    {
        const PreparedDefinition& d = def_for("lumi.plug.aq1", "LUMI");
        check(is_fff0(encode(d, "led_disabled_night", flag(true)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x00, 0x03, 0x10, 0x00}) &&
                  is_fff0(encode(d, "led_disabled_night", flag(false)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x01, 0x03, 0x10, 0x01}) &&
                  is_fff0(encode(d, "auto_off", flag(true)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x00, 0x02, 0x10, 0x01}) &&
                  is_fff0(encode(d, "auto_off", flag(false)), {0xAA, 0x80, 0x05, 0xD1, 0x47, 0x01, 0x02, 0x10, 0x00}),
              "ZNCZ11LM led_disabled_night / auto_off -> genBasic 0xFFF0");
    }
    // WP-P09D: per-socket multi_click / child_lock on the socket's endpoint, read back
    // from it only and unsuffixed; the device's own settings unsuffixed from endpoint 1.
    for (std::uint8_t ep : {1, 2}) {
        char mc[16], cl[16];
        std::snprintf(mc, sizeof(mc), "multi_click_%u", unsigned(ep));
        std::snprintf(cl, sizeof(cl), "child_lock_%u", unsigned(ep));
        setting("lumi.plug.aeu002", mc, ep, 0x0286, 0x20, flag(true), 2, 2, flag(true));
        setting("lumi.plug.aeu002", cl, ep, 0x0285, 0x20, flag(true), 1, 1, flag(true));
    }
    setting("lumi.plug.aeu002", "power_on_behavior", 0, 0x0517, 0x20, str("off"), 2, 1, str("previous"));
    setting("lumi.plug.aeu002", "led_indicator", 0, 0x0203, 0x10, flag(true), 1, 1, flag(true));
    setting("lumi.plug.aeu002", "flip_indicator_light", 0, 0x00F0, 0x20, str("ON"), 1, 1, flag(true));
    t4_float("lumi.plug.aeu002", "overload_protection", 0x020B, 1500.0f, 3000.0f);
}

void w1_t4_metering() {
    std::printf("W1-T4 power / energy / current\n");
    // lumi_power / lumiPower: genAnalogInput presentValue.
    for (const char* zm : {"lumi.ctrl_86plug", "lumi.plug.maeu01", "lumi.plug.aeu001", "lumi.plug", "lumi.plug.mmeu01",
                           "lumi.plug.aq1", "lumi.plug.maus01", "lumi.plug.macn01", "lumi.plug.sacn02",
                           "lumi.plug.sacn03", "lumi.plug.acn005"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r; r.raw(0x0055, 0x39, {0x00, 0x00, 0xBC, 0x41});   // 23.5 W
        if (!approx(r_float(dispatch(d, 0x000C, 1, r.span()), "power"), 23.5f)) {
            std::printf("  %s\n", d.model); check(false, "power from genAnalogInput presentValue");
        }
    }
    // lumi_basic (0xFF01): tag 149 energy, and tag 100 the relay (numericAttributes2Payload's
    // default branch: state = value === 1).
    for (const char* zm : {"lumi.ctrl_86plug", "lumi.plug", "lumi.plug.aq1", "lumi.plug.maus01", "lumi.plug.maeu01"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_mi(d, {0x64, 0x10, 0x01, 0x95, 0x39, 0x00, 0x00, 0x10, 0x40});
        if (!approx(r_float(r, "energy"), 2.25f) || !r_bool(r, "state", true)) {
            std::printf("  %s\n", d.model); check(false, "lumi_basic energy / state from the MI struct");
        }
    }
    // lumi_specific / lumiElectricityMeter: 0x00F7 tags 149 energy, 151 current x 0.001,
    // 152 power; on WP-P09D the device's own (unsuffixed).
    for (const char* zm : {"lumi.plug.mmeu01", "lumi.plug.maus01", "lumi.plug.macn01", "lumi.plug.sacn02",
                           "lumi.plug.sacn03", "lumi.plug.acn005", "lumi.plug.aeu001", "lumi.plug.aeu002"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_heartbeat(d, {0x95, 0x39, 0x00, 0x00, 0x10, 0x40, 0x97, 0x39, 0x00, 0x00, 0xF0, 0x42});
        if (!approx(r_float(r, "energy"), 2.25f) || !approx(r_float(r, "current"), 0.12f, 0.001f)) {
            std::printf("  %s\n", d.model); check(false, "energy / current from the 0x00F7 heartbeat");
        }
    }
    // Heartbeat tag 100 on a single relay / light: state (the default branch).
    for (const char* zm : {"lumi.plug.mmeu01", "lumi.plug.macn01", "lumi.plug.sacn02", "lumi.plug.aeu001",
                           "lumi.plug.aeu006", "lumi.plug.aeu005", "lumi.light.agl001", "lumi.dimmer.acn003",
                           "lumi.light.acn026", "lumi.light.cwopcn01"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        if (!r_bool(t3_heartbeat(d, {0x64, 0x20, 0x01}), "state", true) ||
            !r_bool(t3_heartbeat(d, {0x64, 0x20, 0x00}), "state", false)) {
            std::printf("  %s\n", d.model); check(false, "heartbeat tag 100 -> state");
        }
    }
    // No lumi_basic (0xFF01 tag 1 in mV) where z2m has none.
    Report mi; mi.raw(0xFF01, 0x42, {0x04, 0x01, 0x21, 0xB8, 0x0B});   // tag 1 = 3000 mV
    for (const char* zm : {"lumi.plug.aeu001", "lumi.plug.mmeu01", "lumi.plug.macn01", "lumi.plug.sacn02",
                           "lumi.plug.sacn03", "lumi.plug.acn005", "lumi.light.aqcn02", "lumi.light.cwac02",
                           "lumi.light.acn026", "lumi.light.acn040", "lumi.dimmer.acn003", "lumi.dimmer.acn004",
                           "lumi.dimmer.acn005", "lumi.light.agl001", "lumi.light.agl002", "lumi.light.acn132",
                           "lumi.light.acn032", "lumi.light.cbacn1"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        if (dispatch(d, 0x0000, 1, mi.span()).merged.find("voltage")) {
            std::printf("  %s\n", d.model); check(false, "no lumi_basic (0xFF01) where z2m has none");
        }
    }
    // SP-EUC01 fz.device_temperature: genDeviceTempCfg currentTemperature.
    Report t; t.u16(0x0000, 0x29, 31);
    check(approx(r_float(dispatch(def_for("lumi.plug.maeu01", "LUMI"), 0x0002, 1, t.span()), "device_temperature"), 31),
          "SP-EUC01 device_temperature from genDeviceTempCfg");
    // lumiLight's lumi_bulb_interval: MI struct tags 100 state, 101 brightness, 102 color_temp.
    for (const char* zm : {"lumi.light.aqcn02", "lumi.light.acn026", "lumi.dimmer.acn003", "lumi.light.agl002"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_mi(d, {0x64, 0x10, 0x01, 0x65, 0x20, 0x80, 0x66, 0x21, 0xFA, 0x00});
        if (!r_bool(r, "state", true) || !approx(r_float(r, "brightness"), 128) || !approx(r_float(r, "color_temp"), 250)) {
            std::printf("  %s\n", d.model); check(false, "lumi_bulb_interval state / brightness / color_temp");
        }
    }
}

void w1_t4_states_actions() {
    std::printf("W1-T4 relay / USB states, WP-P09D actions\n");
    for (const char* zm : {"lumi.plug.sacn03", "lumi.plug.acn005"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        const DispatchResult r1 = dispatch(d, 0x0006, 1, on.span());
        const Encoded e1 = encode(d, "state_relay", str("ON"));
        const Encoded e2 = encode(d, "state_usb", str("OFF"));
        if (!r_bool(r1, "state_relay", true) || r1.merged.find("state") ||
            !r_bool(dispatch(d, 0x0006, 2, on.span()), "state_usb", true) || !e1.ok || e1.cluster != 0x0006 ||
            e1.endpoint != 1 || !e2.ok || e2.endpoint != 2) {
            std::printf("  %s\n", d.model); check(false, "state_relay @1 / state_usb @2");
        }
    }
    // WP-P09D lumiAction({endpointNames: ["1", "2"], {hold 0, single 1, double 2, release 255}}).
    const PreparedDefinition& w = def_for("lumi.plug.aeu002", "LUMI");
    check(action_is(w, t3_press(w, 1, 1), "single_1") && action_is(w, t3_press(w, 2, 0), "hold_2") &&
              action_is(w, t3_press(w, 2, 255), "release_2") && action_is(w, t3_press(w, 1, 2), "double_1") &&
              !t3_press(w, 3, 1).merged.find("action"),
          "WP-P09D action per socket");
}

// ConfigStep Read of `attr` on `cluster` with `manu`.
bool reads(const PreparedDefinition& d, std::uint16_t cluster, std::uint16_t attr, std::uint16_t manu) {
    for (std::uint8_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cluster || s.manu_code != manu) continue;
        for (std::uint8_t k = 0; k + 1 < s.payload_len; k += 2)
            if ((s.payload[k] | (s.payload[k + 1] << 8)) == attr) return true;
    }
    return false;
}

void w1_t4_lights() {
    std::printf("W1-T4 lights\n");
    // lumiLight / m.light: on/off, brightness, color_temp read and written.
    for (const char* zm : {"lumi.light.aqcn02", "lumi.light.cwac02", "lumi.light.acn026", "lumi.light.acn040",
                           "lumi.dimmer.acn003", "lumi.dimmer.acn004", "lumi.dimmer.acn005", "lumi.light.agl001",
                           "lumi.light.agl002", "lumi.light.acn132", "lumi.light.cbacn1"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        Report lv; lv.u8(0x0000, 0x20, 128);
        Report ct; ct.u16(0x0007, 0x21, 250);
        const bool has_ct = has_expose(d, "color_temp");
        if (!r_bool(dispatch(d, 0x0006, 1, on.span()), "state", true) ||
            !approx(r_float(dispatch(d, 0x0008, 1, lv.span()), "brightness"), 128) ||
            (has_ct && !approx(r_float(dispatch(d, 0x0300, 1, ct.span()), "color_temp"), 250)) ||
            encode(d, "state", str("ON")).cluster != 0x0006 || encode(d, "brightness", num(100)).cluster != 0x0008 ||
            (has_ct && encode(d, "color_temp", num(300)).cluster != 0x0300)) {
            std::printf("  %s\n", d.model); check(false, "light state / brightness / color_temp");
        }
    }
    // Colour (xy): currentX / currentY, written as moveToColor.
    for (const char* zm : {"lumi.light.agl001", "lumi.light.acn132"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report x; x.u16(0x0003, 0x21, 32768);
        if (!approx(r_float(dispatch(d, 0x0300, 1, x.span()), "color_x"), 0.5f) ||
            encode(d, "color_x", real(0.3f)).cluster != 0x0300) {
            std::printf("  %s\n", d.model); check(false, "light colour x / y");
        }
    }
    // CL-L02D: white on endpoint 1, rgb on 2; the device's settings unsuffixed.
    {
        const PreparedDefinition& d = def_for("lumi.light.acn032", "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        Report x; x.u16(0x0003, 0x21, 32768);
        Report ct; ct.u16(0x0007, 0x21, 250);
        check(r_bool(dispatch(d, 0x0006, 1, on.span()), "state_white", true) &&
                  r_bool(dispatch(d, 0x0006, 2, on.span()), "state_rgb", true) &&
                  approx(r_float(dispatch(d, 0x0300, 1, ct.span()), "color_temp_white"), 250) &&
                  approx(r_float(dispatch(d, 0x0300, 2, x.span()), "color_x_rgb"), 0.5f),
              "CL-L02D white / rgb per endpoint");
        Report pob(0x115F); pob.u8(0x0517, 0x20, 2);
        Report dur; dur.u16(0x0013, 0x21, 25);
        check(r_str(dispatch(d, 0xFCC0, 1, pob.span()), "power_on_behavior", "off") &&
                  approx(r_float(dispatch(d, 0x0008, 1, dur.span()), "on_off_duration"), 2.5f),
              "CL-L02D power_on_behavior / on_off_duration unsuffixed");
        t3_setting("lumi.light.acn032", "effect", 0x051F, 0x23, {0x05, 0x00, 0x00, 0x00}, kNone, str("rolling"), 5);
        t3_setting("lumi.light.acn032", "effect_speed", 0x0520, 0x20, {0x32}, num(50), num(80), 80);
        t3_setting("lumi.light.acn032", "dimming_range_minimum", 0x0515, 0x20, {0x0A}, num(10), num(5), 5);
    }
    // lumiPowerOnBehavior({on 0, previous 1, off 2}) / T2 {off 0, on 1, reverse 2, restore 3}.
    for (const char* zm : {"lumi.dimmer.acn003", "lumi.dimmer.acn004", "lumi.dimmer.acn005", "lumi.light.acn132"})
        t3_setting(zm, "power_on_behavior", 0x0517, 0x20, {0x02}, str("off"), str("previous"), 1);
    for (const char* zm : {"lumi.light.agl001", "lumi.light.agl002"})
        t3_setting(zm, "power_on_behavior", 0x0517, 0x20, {0x03}, str("restore"), str("reverse"), 2);
    // lumiDimmingRangeMin / Max, lumiOffOnDuration / lumiOnOffDuration (genLevelCtrl,
    // scale 10), lumiTransitionCurveCurvature (single float), lumiTransitionInitialBrightness.
    for (const char* zm : {"lumi.dimmer.acn003", "lumi.dimmer.acn004", "lumi.dimmer.acn005", "lumi.light.agl001",
                           "lumi.light.agl002", "lumi.light.acn132", "lumi.light.acn032"}) {
        t3_setting(zm, "dimming_range_minimum", 0x0515, 0x20, {0x0A}, num(10), num(5), 5);
        t3_setting(zm, "dimming_range_maximum", 0x0516, 0x20, {0x5A}, num(90), num(100), 100);
        t4_level(zm, "off_on_duration", 0x0012, 0x21, {0x19, 0x00}, real(2.5f), real(1.5f), 15);
        t4_level(zm, "on_off_duration", 0x0013, 0x21, {0x0A, 0x00}, real(1.0f), num(3), 30);
    }
    for (const char* zm : {"lumi.dimmer.acn003", "lumi.light.agl001", "lumi.light.agl002"})
        t4_float(zm, "transition_curve_curvature", 0x0528, 1.5f, 0.5f);
    for (const char* zm : {"lumi.light.agl001", "lumi.light.agl002"})
        t3_setting(zm, "transition_initial_brightness", 0x052C, 0x20, {0x14}, num(20), num(30), 30);
    // lumiRGBEffect (0x051F u32) and lumiRGBEffectSpeed (0x0520 %).
    t3_setting("lumi.light.agl001", "effect", 0x051F, 0x23, {0x02, 0x00, 0x00, 0x00}, str("candlelight"), str("flash"), 4);
    t3_setting("lumi.light.acn132", "effect", 0x051F, 0x23, {0x05, 0x00, 0x00, 0x00}, str("rainbow2"), str("dash"), 7);
    for (const char* zm : {"lumi.light.agl001", "lumi.light.acn132"})
        t3_setting(zm, "effect_speed", 0x0520, 0x20, {0x32}, num(50), num(80), 80);
    // LGYCDD01LM: length (scale 5), audio, audio_sensitivity, audio_effect.
    t3_setting("lumi.light.acn132", "length", 0x051B, 0x20, {0x0A}, real(2.0f), real(3.0f), 15);
    t3_setting("lumi.light.acn132", "audio", 0x051C, 0x20, {0x01}, flag(true), flag(false), 0);
    t3_setting("lumi.light.acn132", "audio_sensitivity", 0x051E, 0x20, {0x02}, str("high"), str("low"), 0);
    t3_setting("lumi.light.acn132", "audio_effect", 0x051D, 0x23, {0x03, 0x00, 0x00, 0x00}, str("wave"), str("blink"), 1);
    // SSWQD22LM: min / max_brightness and level_config's on/off transition time and on_level.
    t3_setting("lumi.light.acn040", "min_brightness", 0x0515, 0x20, {0x0A}, num(10), num(5), 5);
    t3_setting("lumi.light.acn040", "max_brightness", 0x0516, 0x20, {0x5A}, num(90), num(100), 100);
    t4_level("lumi.light.acn040", "on_transition_time", 0x0012, 0x21, {0x0F, 0x00}, real(1.5f), num(2), 20);
    t4_level("lumi.light.acn040", "on_transition_time", 0x0012, 0x21, {0xFF, 0xFF}, str("disabled"), str("disabled"), 65535);
    t4_level("lumi.light.acn040", "off_transition_time", 0x0013, 0x21, {0x0A, 0x00}, real(1.0f), real(0.5f), 5);
    t4_level("lumi.light.acn040", "on_level", 0x0011, 0x20, {0xFF}, str("previous"), str("previous"), 255);
    t4_level("lumi.light.acn040", "on_level", 0x0011, 0x20, {0x64}, num(100), num(0), 1);
    // power_outage_memory: "switch" 0xFCC0 0x0201 (ZNLDP13LM, SSWQD03LM); "light" genBasic 0xFF19 (ZNLDP12LM).
    for (const char* zm : {"lumi.light.cwac02", "lumi.light.acn026", "lumi.light.cwopcn01", "lumi.light.cwopcn02"})
        t3_setting(zm, "power_outage_memory", 0x0201, 0x10, {0x01}, flag(true), flag(false), 0);
    check(is_write(encode(def_for("lumi.light.aqcn02", "LUMI"), "power_outage_memory", flag(true)), 0x0000, 0xFF19, 0x10,
                   1, 0x115F),
          "ZNLDP12LM power_outage_memory -> genBasic 0xFF19");
    // HLQDQ01LM / LB-L18D (m.light): power_on_behavior genOnOff 0x4003, effect, color_temp_startup.
    {
        const PreparedDefinition& d = def_for("lumi.light.cbacn1", "LUMI");
        Report p; p.u8(0x4003, 0x30, 0xFF);
        check(r_str(dispatch(d, 0x0006, 1, p.span()), "power_on_behavior", "previous") &&
                  encode(d, "power_on_behavior", str("on")).cluster == 0x0006 &&
                  encode(d, "effect", str("blink")).cluster == 0x0003,
              "HLQDQ01LM power_on_behavior / effect");
    }
    for (const char* zm : {"lumi.models.4447_6207", "lumi.models.4447_6213", "lumi.models.4447_6212"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report s; s.u16(0x4010, 0x21, 300);
        if (!approx(r_float(dispatch(d, 0x0300, 1, s.span()), "color_temp_startup"), 300) ||
            encode(d, "color_temp_startup", num(250)).cluster != 0x0300 ||
            encode(d, "effect", str("breathe")).cluster != 0x0003 || encode(d, "effect", str("colorloop")).cluster != 0x0300) {
            std::printf("  %s\n", d.model); check(false, "m.light color_temp_startup / effect");
        }
    }
    // configure: z2m's reads of the settings (one attribute per read: w1_t4_fix1).
    struct Rd { const char* zm; std::initializer_list<std::uint16_t> manu; };
    const Rd rds[] = {
        {"lumi.light.acn132", {0x0515, 0x0516, 0x0517, 0x051B, 0x051C, 0x051D, 0x051E, 0x051F, 0x0520, 0x0523, 0x0527, 0x0530}},
        {"lumi.light.acn032", {0x0515, 0x0516, 0x051F, 0x0520, 0x0522, 0x0523}},
        {"lumi.light.agl001", {0x0515, 0x0516, 0x051F, 0x0520, 0x0523, 0x0528, 0x052C}},
        {"lumi.light.agl002", {0x0515, 0x0516, 0x0528, 0x052C}},
    };
    for (const Rd& r : rds) {
        const PreparedDefinition& d = def_for(r.zm, "LUMI");
        bool ok = reads(d, 0x0008, 0x0012, 0) && reads(d, 0x0008, 0x0013, 0);
        for (std::uint16_t a : r.manu) ok = ok && reads(d, 0xFCC0, a, 0x115F);
        if (!ok) { std::printf("  %s\n", d.model); check(false, "configure reads the settings"); }
    }
}

// lumiOnOff -> modernExtend.onOff configure on every relay endpoint; lumiPower reporting.
void w1_t4_configure() {
    std::printf("W1-T4 genOnOff binds / reports, lumiPower reporting\n");
    struct Cfg { const char* zm; std::initializer_list<std::uint8_t> eps; bool power; };
    const Cfg cfgs[] = {
        {"lumi.plug.aeu001", {1}, true},  {"lumi.plug.aeu006", {1}, false},       {"lumi.plug.aeu005", {1}, false},
        {"lumi.plug.aeu007", {1}, false}, {"lumi.plug.acn005", {1, 2}, true},     {"lumi.plug.aeu002", {1, 2, 3}, false},
    };
    for (const Cfg& c : cfgs) {
        const PreparedDefinition& d = def_for(c.zm, "LUMI");
        for (std::uint8_t ep : c.eps)
            if (!onoff_report(d, ep)) { std::printf("  %s ep %u\n", d.model, unsigned(ep)); check(false, "genOnOff bind + report"); }
        if (power_report(d) != c.power) { std::printf("  %s\n", d.model); check(false, "lumiPower reporting as z2m"); }
        for (std::uint8_t i = 0; i < d.bindings_count; ++i)
            check(d.bindings[i].cluster_id != 0xFCC0, "no manuSpecificLumi bind");
    }
}

// SP-P05D / SP-P06D lumiIndicatorLight: the LED's brightness on endpoint 1 is genLevelCtrl,
// written with moveToLevel (never WithOnOff, which switches the relay), level 1..254.
void w1_t4_indicator() {
    std::printf("W1-T4 SP-P05D / SP-P06D indicator light\n");
    for (const char* zm : {"lumi.plug.aeu005", "lumi.plug.aeu007"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report lv; lv.u8(0x0000, 0x20, 100);
        const DispatchResult r = dispatch(d, 0x0008, 1, lv.span());
        const Encoded e = encode(d, "brightness_led", num(300));
        const Encoded z = encode(d, "brightness_led", num(0));
        if (!approx(r_float(r, "brightness_led"), 100) || r.merged.find("brightness") || !e.ok || e.cluster != 0x0008 ||
            e.frame.size() != 6 || e.frame[2] != 0x00 || e.frame[3] != 254 || !z.ok || z.frame[3] != 1) {
            std::printf("  %s\n", d.model); check(false, "brightness_led: genLevelCtrl moveToLevel, 1..254");
        }
    }
}

// moveToColor (0x07) on lightingColorCtrl, endpoint `ep`, with these x / y.
bool is_move_to_color(const Encoded& e, std::uint16_t x, std::uint16_t y, std::uint8_t ep) {
    return e.ok && e.cluster == 0x0300 && e.endpoint == ep && e.frame.size() == 11 && e.frame[2] == 0x07 &&
           (e.frame[3] | (e.frame[4] << 8)) == x && (e.frame[5] | (e.frame[6] << 8)) == y;
}

// W1-T4 fix round 1 (w1_t4-review.md I2, I3, M1, M3; w1_t3-fix1-review.md N1).
void w1_t4_fix1() {
    std::printf("W1-T4 fix 1: plug units, indicator colour, configure reads, float ranges, DS-K02D\n");
    // I2: units as z2m's exposes (e.power W, e.energy kWh, e.current A, e.voltage V).
    struct Unit { const char* name; const char* unit; };
    static constexpr Unit kUnits[] = {
        {"power", "W"}, {"energy", "kWh"}, {"current", "A"}, {"voltage", "V"}, {"device_temperature", "°C"}};
    for (const Switch& s : kDevicesT4) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        for (const Unit& u : kUnits) {
            const Expose* x = find_expose(d, u.name);
            if (x && (!x->unit || std::strcmp(x->unit, u.unit) != 0)) {
                std::printf("  %s %s: %s\n", s.model, u.name, x->unit ? x->unit : "(none)");
                check(false, "W1-T4 expose unit as z2m");
            }
        }
    }
    // Mains plugs: no battery; ZNCZ02LM exposes no voltage. MI struct tag 1 (3000) is not
    // a battery there, and tag 150 (2304) is the mains voltage in 0.1 V.
    for (const char* zm : {"lumi.ctrl_86plug", "lumi.plug.aq1", "lumi.plug"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_mi(d, {0x01, 0x21, 0xB8, 0x0B, 0x96, 0x21, 0x00, 0x09});
        if (has_expose(d, "battery") || r.merged.find("battery") || !approx(r_float(r, "voltage"), 230.4f, 0.05f)) {
            std::printf("  %s\n", d.model); check(false, "mains plug: no battery, voltage in V from tag 150");
        }
    }
    check(!has_expose(def_for("lumi.plug", "LUMI"), "voltage"), "ZNCZ02LM exposes no voltage (z2m)");

    // I3: SP-P05D / SP-P06D lumiIndicatorLight colour: currentX / currentY on endpoint 1
    // are color_x_led / color_y_led; a write is clamped into the indicator's gamut
    // (clampToIndicatorGamut), then sent as moveToColor.
    for (const char* zm : {"lumi.plug.aeu005", "lumi.plug.aeu007"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report c; c.u16(0x0003, 0x21, 32768).u16(0x0004, 0x21, 16384);
        const DispatchResult r = dispatch(d, 0x0300, 1, c.span());
        const bool read = approx(r_float(r, "color_x_led"), 0.5f) && approx(r_float(r, "color_y_led"), 0.25f) &&
                          !r.merged.find("color_x");
        const bool inside = is_move_to_color(encode(d, "color_xy_led", str("0.3,0.3")), 19661, 19661, 1);
        const bool red = is_move_to_color(encode(d, "color_xy_led", str("0.7,0.2")), 41359, 21305, 1);
        const bool axis = is_move_to_color(encode(d, "color_x_led", real(0.1f)), 17033, 29858, 1);
        if (!read || !inside || !red || !axis) {
            std::printf("  %s: read %d inside %d red %d axis %d\n", d.model, read, inside, red, axis);
            check(false, "indicator colour: color_x_led / color_y_led, gamut-clamped moveToColor");
        }
    }

    // M1: z2m reads each manuSpecificLumi setting on its own, so no reply outgrows a frame.
    for (const char* zm : {"lumi.light.acn132", "lumi.light.acn032", "lumi.light.agl001", "lumi.light.agl002"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        for (std::uint8_t i = 0; i < d.config_steps_count; ++i) {
            const ConfigStep& s = d.config_steps[i];
            if (s.op == ConfigStepOp::Read && s.cluster_id == 0xFCC0 && s.payload_len != 2) {
                std::printf("  %s step %u: %u bytes\n", d.model, unsigned(i), unsigned(s.payload_len));
                check(false, "one manuSpecificLumi attribute per configure read");
            }
        }
    }

    // M3, W6-H2 (H7 = z2m): z2m's numeric / lumi_overload_protection converters check no range and herdsman's float
    // write checks none — a value outside the expose's range goes out as given.
    {
        const PreparedDefinition& eu = def_for("lumi.plug.maeu01", "LUMI");   // 100..2300
        const PreparedDefinition& p9 = def_for("lumi.plug.aeu002", "LUMI");   // 100..3250
        check(is_write(encode(eu, "overload_protection", num(2400)), 0xFCC0, 0x020B, 0x39, f32(2400.0f), 0x115F) &&
                  encode(eu, "overload_protection", num(50)).ok &&
                  is_write(encode(p9, "overload_protection", real(3300.0f)), 0xFCC0, 0x020B, 0x39, f32(3300.0f), 0x115F) &&
                  is_write(encode(p9, "overload_protection", real(3250.0f)), 0xFCC0, 0x020B, 0x39, f32(3250.0f), 0x115F),
              "overload_protection: a float outside the expose's range goes out as z2m");
    }

    // N1 (W1-T3 re-review): DS-K02D's cover endpoint is assumed to be 1, so the lift row is
    // optional (W1-T2 pattern): a refusal cannot abort configure. W1-T5 fix 1: the
    // closuresWindowCovering bind z2m makes is back, as an optional bind row.
    {
        const PreparedDefinition& ds = def_for("lumi.switch.aeu003", "LUMI");
        const ReportingSpec* lift = find_report(ds, 1, 0x0102, 0x0008);
        check(optional_bind(ds, 1, 0x0102) && optional_bind(ds, 0, 0x0702) && lift && (lift->flags & kReportFlagOptional) &&
                  optional_bind(ds, 3, 0x0012) == false && has_bind(ds, 3, 0x0012),
              "DS-K02D lift report optional, closuresWindowCovering / seMetering binds optional");
    }
}

// W1-T3 fix round 1 (w1_t3-review.md I1-I3 + minors).
void w1_t3_fix1() {
    std::printf("W1-T3 fix 1: vibration reset, command toggle, reporting, KD-R01D level_config\n");
    // I1: z2m lumi_vibration_analog publishes `vibration: false` vibration_timeout (90 s)
    // after the last vibration; the hub's shadow clears it from the definition's value.
    {
        const PreparedDefinition& d = def_for("lumi.vibration.aq1", "LUMI");
        check(d.vibration_timeout == 90, "DJT11LM vibration_timeout 90 s (z2m default)");
        check(def_for("lumi.vibration.agl01", "LUMI").vibration_timeout == 0 &&
                  def_for("lumi.sensor_motion.aq2", "LUMI").vibration_timeout == 0,
              "no vibration reset elsewhere (DJT12LM, RTCGQ11LM)");
    }
    // I2: fz.command_toggle on WXKG14LM (`toggle`) and the multiEndpoint WXKG15LM / WXKG22LM
    // (`toggle_<endpoint>`), re-sent frames dropped (hasAlreadyProcessedMessage).
    {
        static RuntimeStore<1> store;
        auto toggle = [](const PreparedDefinition& d, std::uint8_t ep, std::uint8_t tsn) {
            RuntimeContext& ctx = test_ctx();
            ctx.store = &store;
            ctx.store_get = &RuntimeStore<1>::get;
            ctx.now_ms = [] { return std::uint32_t{3000}; };
            const std::uint8_t f[] = {0x01, tsn, 0x02};
            return std::string(r_action(dispatch_in(ctx, d, 0x0006, ep, std::span<const std::uint8_t>(f, sizeof(f)))));
        };
        store = RuntimeStore<1>{};
        const std::string a = toggle(def_for("lumi.remote.b18ac1", "LUMI"), 1, 0x30);
        const std::string b = toggle(def_for("lumi.remote.b18ac1", "LUMI"), 1, 0x30);
        store = RuntimeStore<1>{};
        const std::string c = toggle(def_for("lumi.remote.b28ac1", "LUMI"), 2, 0x31);
        store = RuntimeStore<1>{};
        const std::string e = toggle(def_for("lumi.remote.acn009", "LUMI"), 1, 0x32);
        if (a != "toggle" || !b.empty() || c != "toggle_2" || e != "toggle_1") {
            std::printf("  '%s' '%s' '%s' '%s'\n", a.c_str(), b.c_str(), c.c_str(), e.c_str());
            check(false, "command mode toggle as z2m fz.command_toggle");
        }
    }
    // I3: configure reporting where z2m configures it.
    {
        const PreparedDefinition& kd = def_for("lumi.switch.agl011", "LUMI");
        check(power_report(kd), "KD-R01D lumiPower reporting {10 s, 1 h, 5}");
        const PreparedDefinition& ds = def_for("lumi.switch.aeu003", "LUMI");
        const ReportingSpec* lift = find_report(ds, 1, 0x0102, 0x0008);
        // m.electricityMeter: every endpoint with seMetering (endpoint-0 row, W6-T3b).
        const ReportingSpec* energy = find_report(ds, 0, 0x0702, 0x0000);
        check(lift && lift->attr_type == 0x20 && lift->min_interval == 1 && lift->max_interval == 65000 &&
                  lift->reportable_change == 1,
              "DS-K02D lift percentage reported {1 s, MAX, 1}");
        check(energy && energy->attr_type == 0x25 && energy->min_interval == 10 && energy->max_interval == 65000 &&
                  energy->reportable_change == 100,
              "DS-K02D currentSummDelivered reported {10 s, MAX, 0.1 kWh = 100}");
        const PreparedDefinition& fp = def_for("lumi.sensor_occupy.agl8", "LUMI");
        const ReportingSpec* t = find_report(fp, 1, 0x0402, 0x0000);
        const ReportingSpec* h = find_report(fp, 1, 0x0405, 0x0000);
        const ReportingSpec* l = find_report(fp, 1, 0x0400, 0x0000);
        check(t && t->attr_type == 0x29 && t->min_interval == 10 && t->max_interval == 3600 && t->reportable_change == 100 &&
                  h && h->attr_type == 0x21 && h->min_interval == 10 && h->max_interval == 3600 &&
                  h->reportable_change == 100 && l && l->attr_type == 0x21 && l->min_interval == 10 &&
                  l->max_interval == 3600 && l->reportable_change == 5,
              "PS-S04D temperature / humidity / illuminance reporting (m.temperature / humidity / illuminance)");
    }
    // KD-R01D: m.light levelConfig features as flat keys (W3 ruling), and no lumi_basic.
    {
        const PreparedDefinition& d = def_for("lumi.switch.agl011", "LUMI");
        Report lc; lc.u16(0x0012, 0x21, 15).u16(0x0013, 0x21, 65535).u8(0x000F, 0x18, 1);
        const DispatchResult r = dispatch(d, 0x0008, 1, lc.span());
        check(approx(r_float(r, "on_transition_time"), 1.5f) && r_str(r, "off_transition_time", "disabled") &&
                  r_bool(r, "execute_if_off", true),
              "KD-R01D level_config read");
        check(is_write(encode(d, "on_transition_time", num(2)), 0x0008, 0x0012, 0x21, 20) &&
                  is_write(encode(d, "execute_if_off", flag(true)), 0x0008, 0x000F, 0x18, 1),
              "KD-R01D level_config write");
        check(!t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"), "KD-R01D: no lumi_basic 0xFF01 voltage");
    }
    // ZNXNKG02LM: z2m has no lumi_specific there, so no device_temperature / power_outage_count.
    {
        const PreparedDefinition& d = def_for("lumi.remote.rkba01", "LUMI");
        check(!has_expose(d, "device_temperature") && !has_expose(d, "power_outage_count"),
              "ZNXNKG02LM exposes no device_temperature / power_outage_count");
    }
}

// ── W1-T5: Aqara/Xiaomi curtains, climate, locks and the rest ───────

// Every expose of the z2m oracle, per model, in ZHAC's names (level_config
// features flat, switch_N_text_icon as its two features). Left out, deferred:
// identify (no genIdentify writer); ZNMS11LM state / reverse (z2m exposes them,
// but its converter never publishes them for this model); ZNCLDJ01LM / C200
// automatic_calibration (z2m's multi-step calibration with waits and polling);
// ZNCWWSQ01LM schedule (list of objects); WT-A03E external_temperature_input,
// weekly_schedule_*, save / clear_schedule, schedule_upload_status (multi-frame /
// OTA-upload extends). Write-deferred keys are listed read-only (S): ZNYB01LM
// night_light_mode, SRTS-A01 sensor, WT-A03E sensor. UT-A01E ntc_sensor_type and WT-A03E system_mode
// (two / three frames) write since the access round 2026-12-14 (z2m's frames: test_parity_tuya access_t4).
const Switch kDevicesT5[] = {
    {"lumi.vibration.agl002", "DWZTCGQ11LM", {{"battery", S}, {"voltage", S}, {"device_mode", SS}, {"door_window_type", SS}, {"sensitivity", SS}, {"report_interval", SS}, {"orientation_detection", SS}, {"movement_detection", SS}, {"fall_detection", SS}, {"vibration_detection", SS}, {"triple_tap_detection", SS}, {"orientation", S}, {"contact", S}, {"device_posture", S}, {"action", S}}},
    {"lumi.light.acn036", "SSWQDYH02", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"on_transition_time", SS}, {"off_transition_time", SS}, {"on_level", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"min_brightness", SS}, {"max_brightness", SS}}},
    {"lumi.light.acn128", "TDL01LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"on_transition_time", SS}, {"off_transition_time", SS}, {"on_level", SS}, {"power_outage_count", S}, {"device_temperature", S}, {"power_on_behavior", SS}, {"min_brightness", SS}, {"max_brightness", SS}}},
    {"lumi.bhf_light.acn001", "ZNYB01LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"local_temperature", S}, {"current_heating_setpoint", SS}, {"system_mode", SS}, {"running_state", S}, {"fan_mode", SS}, {"swing_mode", SS}, {"heater_power", S}, {"operating_mode", SS}, {"night_light_mode", S}, {"mute_prompt_tone", SS}, {"mute_prompt_start_time", SS}, {"mute_prompt_end_time", SS}, {"constant_temperature_mode", SS}}},
    {"lumi.curtain.acn003", "ZNCLBL01LM", {{"state", SS}, {"position", SS}, {"hand_open", SS}, {"limits_calibration", W}, {"battery", S}, {"voltage", S}, {"device_temperature", S}, {"illuminance", S}, {"motor_state", S}, {"running", S}, {"hooks_lock", SS}, {"hooks_state", S}, {"target_position", S}, {"power_source", S}, {"charging", S}, {"action", S}}},
    {"lumi.curtain", "ZNCLDJ11LM", {{"state", SS}, {"position", SS}, {"running", S}, {"motor_state", S}}},
    {"lumi.curtain.hagl04", "ZNCLDJ12LM", {{"state", SS}, {"position", SS}, {"battery", S}, {"running", S}, {"motor_state", S}, {"power_outage_count", S}}},
    {"lumi.curtain.hagl07", "ZNCLDJ14LM", {{"state", SS}, {"position", SS}, {"reverse_direction", SS}, {"hand_open", SS}, {"running", S}, {"motor_state", S}, {"power_outage_count", S}}},
    {"lumi.lock.aq1", "ZNMS11LM", {{"action", S}}},
    {"lumi.lock.acn02", "ZNMS12LM", {{"battery", S}, {"voltage", S}, {"battery_low", S}, {"state", S}, {"reverse", S}, {"action", S}}},
    {"lumi.lock.acn03", "ZNMS13LM", {{"state", S}, {"reverse", S}, {"action", S}}},
    {"lumi.curtain.aq2", "ZNGZDJ11LM", {{"state", SS}, {"position", SS}, {"running", S}}},
    {"lumi.curtain.vagl02", "ZNGZDJ16LM", {{"state", SS}, {"position", SS}, {"running", S}}},
    {"lumi.curtain.acn04", "ZNCLDJ01LM", {{"limits_calibration", W}, {"state", SS}, {"position", SS}, {"curtain_speed", SS}, {"manual_open_close", SS}, {"adaptive_pulling_speed", SS}, {"manual_stop", SS}, {"reverse_direction", SS}, {"status", S}, {"last_manual_operation", S}, {"curtain_position", S}, {"traverse_time", S}, {"calibration_status", S}, {"calibrated", S}, {"identify_beep", SS}}},
    {"lumi.curtain.acn018", "C200", {{"limits_calibration", W}, {"state", SS}, {"position", SS}, {"curtain_speed", SS}, {"manual_open_close", SS}, {"adaptive_pulling_speed", SS}, {"manual_stop", SS}, {"reverse_direction", SS}, {"status", S}, {"last_manual_operation", S}, {"curtain_position", S}, {"traverse_time", S}, {"calibration_status", S}, {"calibrated", S}, {"identify_beep", SS}}},
    {"lumi.switch.n4acn4", "ZNCJMB14LM", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"standby_enabled", SS}, {"theme", SS}, {"beep_volume", SS}, {"lcd_brightness", SS}, {"language", SS}, {"screen_saver_style", SS}, {"standby_time", SS}, {"font_size", SS}, {"lcd_auto_brightness_enabled", SS}, {"homepage", SS}, {"screen_saver_enabled", SS}, {"standby_lcd_brightness", SS}, {"available_switches", SS}, {"switch_1_icon", SS}, {"switch_1_text", SS}, {"switch_2_icon", SS}, {"switch_2_text", SS}, {"switch_3_icon", SS}, {"switch_3_text", SS}}},
    {"lumi.airrtc.agl001", "SRTS-A01", {{"setup", S}, {"occupied_heating_setpoint", SS}, {"local_temperature", S}, {"system_mode", SS}, {"preset", SS}, {"sensor", S}, {"external_temperature_input", SS}, {"calibrated", S}, {"calibrate", SS}, {"child_lock", SS}, {"window_detection", SS}, {"window_open", S}, {"valve_detection", SS}, {"valve_alarm", S}, {"away_preset_temperature", SS}, {"voltage", S}, {"battery", S}, {"power_outage_count", S}, {"device_temperature", S}, {"schedule", SS}, {"schedule_settings", SS}}},
    {"aqara.feeder.acn001", "ZNCWWSQ01LM", {{"feed", SS}, {"feeding_source", S}, {"feeding_size", S}, {"portions_per_day", S}, {"weight_per_day", S}, {"error", S}, {"led_indicator", SS}, {"child_lock", SS}, {"mode", SS}, {"serving_size", SS}, {"portion_weight", SS}}},
    {"lumi.valve.agl001", "VC-X01D", {{"state", SS}, {"battery", S}}},
    {"lumi.airrtc.aeu005", "WT-A03E", {{"battery", S}, {"voltage", S}, {"valve_alarm", S}, {"window_open", S}, {"local_temperature", S}, {"local_temperature_calibration", SS}, {"occupied_heating_setpoint", SS}, {"running_state", S}, {"preset", SS}, {"temperature_setpoint_hold_duration", SS}, {"override_active", S}, {"local_temperature_internal", S}, {"calibrate", W}, {"calibrated", S}, {"temperature_control_abnormal_notification", SS}, {"display_flip", SS}, {"window_detection", SS}, {"child_lock", SS}, {"anti_freeze_temperature", SS}, {"position", S}, {"system_mode", SS}, {"sensor", S}, {"external_temperature_problem", S}, {"preset_home_temperature", SS}, {"preset_away_temperature", SS}, {"preset_sleep_temperature", SS}, {"preset_vacation_temperature", SS}, {"preset_wind_down_temperature", SS}}},
    {"lumi.airrtc.aeu001", "UT-A01E", {{"power", S}, {"energy", S}, {"local_temperature", S}, {"local_temperature_calibration", SS}, {"occupied_heating_setpoint", SS}, {"system_mode", SS}, {"running_state", S}, {"temperature_setpoint_hold", SS}, {"temperature_setpoint_hold_duration", SS}, {"max_heat_setpoint_limit", SS}, {"min_heat_setpoint_limit", SS}, {"preset", SS}, {"state", S}, {"humidity", S}, {"sensor", SS}, {"ntc_sensor_type", SS}, {"ntc_r25", SS}, {"ntc_beta", SS}, {"window_detection", SS}, {"power_outage_memory", SS}, {"child_lock", SS}, {"hysteresis", SS}}},
    {"lumi.light.acn037", "GDSD12LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"effect", W}, {"power_on_behavior", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
};

void w1_t5_exposes() {
    std::printf("W1-T5 exposes as the z2m oracle\n");
    for (const Switch& s : kDevicesT5) {
        const PreparedDefinition& d = def_for(s.zm, "LUMI");
        if (!d.model || std::strcmp(d.model, s.model) != 0) {
            std::printf("  %s -> %s\n", s.zm, d.model ? d.model : "none"); check(false, "W1-T5 model resolves"); continue;
        }
        for (const Ex& e : s.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) {
                std::printf("  %s %s: %s\n", s.model, e.name, x ? "wrong access" : "missing");
                check(false, "z2m expose present with z2m access");
            }
        }
    }
    check(!has_expose(def_for("lumi.switch.n4acn4", "LUMI"), "state"), "ZNCJMB14LM: state per rocker only");
    const PreparedDefinition& p = def_for("lumi.vibration.agl002", "LUMI");
    check(has_option(find_expose(p, "action"), "fall") && has_option(find_expose(p, "action"), "static"),
          "DWZTCGQ11LM action options");
    check(has_option(find_expose(def_for("lumi.curtain.acn003", "LUMI"), "motor_state"), "pause") &&
              has_option(find_expose(def_for("lumi.curtain", "LUMI"), "state"), "STOP"),
          "curtain motor_state / state options");
    check(has_option(find_expose(def_for("lumi.lock.acn02", "LUMI"), "action"), "door_closed"), "lock action options");
    // No source in z2m for these any more (no lumi_basic): battery / voltage /
    // device_temperature / power_outage_count stubs removed.
    for (const char* zm : {"lumi.valve.agl001", "aqara.feeder.acn001", "lumi.airrtc.aeu001", "lumi.curtain.acn04",
                           "lumi.lock.aq1", "lumi.lock.acn03"})
        if (has_expose(def_for(zm, "LUMI"), "device_temperature")) { std::printf("  %s\n", zm); check(false, "no stub exposes"); }
}

// A frame [fc 0x14 5F 11 tsn 02 attr lo hi type bytes…]: a manuSpecificLumi write of `attr` whose value is `bytes`.
bool is_manu_bytes(const Encoded& e, std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> bytes) {
    return e.ok && e.cluster == 0xFCC0 && e.frame.size() == 8 + bytes.size() && e.frame[0] == 0x14 &&
           e.frame[1] == 0x5F && e.frame[2] == 0x11 && e.frame[4] == 0x02 && e.frame[5] == (attr & 0xFF) &&
           e.frame[6] == (attr >> 8) && e.frame[7] == type && std::equal(bytes.begin(), bytes.end(), e.frame.begin() + 8);
}
// The hub's kept text of one key, for writers that read the device state (z2m meta.state).
const char* g_state_key = nullptr;
const char* g_state_val = nullptr;
bool fake_state(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (!g_state_key || std::strcmp(key, g_state_key) != 0) return false;
    std::snprintf(out, cap, "%s", g_state_val);
    return true;
}
Encoded encode_state(const PreparedDefinition& d, const char* key, const Value& v, const char* skey, const char* sval) {
    g_state_key = skey; g_state_val = sval;
    RuntimeContext ctx{};
    ctx.state_text = &fake_state;
    const Encoded e = encode(d, key, v, &ctx);
    g_state_key = nullptr;
    return e;
}
Report ao(float f) {
    const std::uint32_t b = f32(f);
    Report r; r.raw(0x0055, 0x39, {std::uint8_t(b), std::uint8_t(b >> 8), std::uint8_t(b >> 16), std::uint8_t(b >> 24)});
    return r;
}
bool is_ao_write(const Encoded& e, float f) { return is_write(e, 0x000D, 0x0055, 0x39, f32(f)); }
bool is_cover_cmd(const Encoded& e, std::initializer_list<std::uint8_t> tail) {
    return e.ok && e.cluster == 0x0102 && e.frame.size() == 2 + tail.size() && e.frame[0] == 0x11 &&
           std::equal(tail.begin(), tail.end(), e.frame.begin() + 2);
}
TzReadBack read_back(const PreparedDefinition& d, const char* key, const Value& v) {
    RuntimeContext ctx{};
    std::uint8_t buf[96] = {};
    return dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf))).read_back;
}

void w1_t5_curtains() {
    std::printf("W1-T5 curtains\n");
    // lumi_curtain_position (genAnalogOutput) + lumi_curtain_position_tilt (lift %,
    // as reported) + lumi_curtain_position_state; lumi_basic 0x0404 motor state.
    for (const char* zm : {"lumi.curtain", "lumi.curtain.hagl04", "lumi.curtain.hagl07", "lumi.curtain.aq2",
                           "lumi.curtain.vagl02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult a = dispatch(d, 0x000D, 1, ao(42.5f).span());
        const DispatchResult c = dispatch(d, 0x000D, 1, ao(0.0f).span());
        // (ZNCLDJ12LM drops a reported 0: checked below.)
        bool ok = approx(r_float(a, "position"), 42.5f) && r_str(a, "state", "OPEN") &&
                  (std::strcmp(zm, "lumi.curtain.hagl04") == 0 || r_str(c, "state", "CLOSE"));
        ok = ok && is_ao_write(encode(d, "state", str("OPEN")), 100.0f) && is_ao_write(encode(d, "state", str("CLOSE")), 0.0f) &&
             is_ao_write(encode(d, "position", num(40)), 40.0f);
        if (std::strcmp(zm, "lumi.curtain.hagl07") != 0) {
            Report lf; lf.u8(0x0008, 0x20, 30);
            const DispatchResult l = dispatch(d, 0x0102, 1, lf.span());
            ok = ok && approx(r_float(l, "position"), 30) && r_str(l, "state", "OPEN") &&
                 is_cover_cmd(encode(d, "state", str("STOP")), {0x02});
        }
        if (!ok) { std::printf("  %s\n", d.model); check(false, "curtain position / state read and written"); }
    }
    for (const char* zm : {"lumi.curtain", "lumi.curtain.aq2", "lumi.curtain.vagl02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report o; o.u8(0x0404, 0x20, 1);
        Report c; c.u8(0x0404, 0x20, 2);
        Report s; s.u8(0x0404, 0x20, 0);
        const DispatchResult ro = dispatch(d, 0x0000, 1, o.span());
        if (!r_str(ro, "motor_state", "opening") || !r_bool(ro, "running", true) ||
            !r_str(dispatch(d, 0x0000, 1, c.span()), "motor_state", "closing") ||
            !r_bool(dispatch(d, 0x0000, 1, s.span()), "running", false)) {
            std::printf("  %s\n", d.model); check(false, "genBasic 0x0404 motor_state / running");
        }
    }
    // The stop: ZNCLDJ14LM on genMultistateOutput, the others with the cover command;
    // all but ZNCLDJ11LM read the position back afterwards.
    {
        const PreparedDefinition& d14 = def_for("lumi.curtain.hagl07", "LUMI");
        check(is_write(encode(d14, "state", str("STOP")), 0x0013, 0x0055, 0x21, 2), "ZNCLDJ14LM stop on genMultistateOutput");
        const TzReadBack r14 = read_back(d14, "state", str("STOP"));
        const TzReadBack r12 = read_back(def_for("lumi.curtain.hagl04", "LUMI"), "state", str("STOP"));
        const TzReadBack r11 = read_back(def_for("lumi.curtain", "LUMI"), "state", str("STOP"));
        check(r14.count == 1 && r14.cluster[0] == 0x000D && r14.attr[0] == 0x0055 && r12.count == 1 &&
                  r12.cluster[0] == 0x000D && r11.count == 0,
              "stop reads the position back (not on ZNCLDJ11LM)");
    }
    // lumi_curtain_status: genMultistateOutput {0 closing, 1 opening, 2 stopped}.
    for (const char* zm : {"lumi.curtain.hagl04", "lumi.curtain.hagl07"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report m1; m1.u16(0x0055, 0x21, 1);
        Report m2; m2.u16(0x0055, 0x21, 2);
        const DispatchResult a = dispatch(d, 0x0013, 1, m1.span());
        const DispatchResult b = dispatch(d, 0x0013, 1, m2.span());
        if (!r_str(a, "motor_state", "opening") || !r_bool(a, "running", true) || !r_str(b, "motor_state", "stopped") ||
            !r_bool(b, "running", false)) {
            std::printf("  %s\n", d.model); check(false, "lumi_curtain_status");
        }
    }
    // ZNCLDJ12LM: attribute reports of 0 / 2 are wrong values (dropped); battery = MI tag 101.
    {
        const PreparedDefinition& d = def_for("lumi.curtain.hagl04", "LUMI");
        check(!dispatch(d, 0x000D, 1, ao(2.0f).span()).merged.find("position"), "ZNCLDJ12LM drops a reported 2");
        check(approx(r_float(t3_mi(d, {0x65, 0x20, 0x50}), "battery"), 80), "ZNCLDJ12LM battery = MI tag 101");
    }
    // ZNCLDJ14LM: lumi_curtain_options / hand_open (inverted) / reverse.
    t3_setting("lumi.curtain.hagl07", "hand_open", 0x0401, 0x10, {0x00}, flag(true), flag(false), 1);
    t3_setting("lumi.curtain.hagl07", "reverse_direction", 0x0400, 0x10, {0x01}, flag(true), flag(true), 1);

    // ZNCLBL01LM: lift %, lumi_specific state, fz.battery / fz.power_source, settings.
    {
        const PreparedDefinition& d = def_for("lumi.curtain.acn003", "LUMI");
        Report lf; lf.u8(0x0008, 0x20, 30);
        const DispatchResult l = dispatch(d, 0x0102, 1, lf.span());
        check(approx(r_float(l, "position"), 30) && r_str(l, "state", "OPEN"), "ZNCLBL01LM lift position");
        check(!dispatch(d, 0x000D, 1, ao(50.0f).span()).merged.find("position"), "ZNCLBL01LM: no genAnalogOutput position");
        t3_setting("lumi.curtain.acn003", "hand_open", 0x0401, 0x10, {0x00}, flag(true), flag(true), 0);
        const DispatchResult m = t3_manu(d, 0x0404, 0x20, {0x02});
        const DispatchResult s = t3_manu(d, 0x0421, 0x20, {0x02});
        const DispatchResult c = t3_manu(d, 0x0421, 0x20, {0x00});
        check(r_str(m, "motor_state", "closing") && r_bool(m, "running", true) && r_str(s, "motor_state", "stopped") &&
                  r_bool(s, "running", false) && r_str(c, "motor_state", "closing"),
              "ZNCLBL01LM motor_state 0x0404 / 0x0421");
        check(approx(r_float(t3_manu(d, 0x040B, 0x21, {0xE4, 0x0C}), "voltage"), 3300) &&
                  approx(r_float(t3_manu(d, 0x041F, 0x20, {0x37}), "target_position"), 55) &&
                  std::strcmp(r_action(t3_manu(d, 0x0425, 0x20, {0x01})), "manual_open") == 0 &&
                  approx(r_float(t3_manu(d, 0x0429, 0x20, {0x0A}), "illuminance"), 500),
              "ZNCLBL01LM voltage / target_position / action / illuminance");
        const DispatchResult h = t3_manu(d, 0x0428, 0x20, {0x02});
        check(r_str(h, "hooks_state", "locking") && r_str(h, "hooks_lock", "UNLOCK"), "ZNCLBL01LM hooks_state / hooks_lock");
        Report b; b.u8(0x0021, 0x20, 180).u8(0x0020, 0x20, 30);
        const DispatchResult br = dispatch(d, 0x0001, 1, b.span());
        check(approx(r_float(br, "battery"), 90) && approx(r_float(br, "voltage"), 3000), "ZNCLBL01LM fz.battery");
        Report ps; ps.u8(0x0007, 0x30, 4);
        Report pb; pb.u8(0x0007, 0x30, 3);
        const DispatchResult p4 = dispatch(d, 0x0000, 1, ps.span());
        const DispatchResult p3 = dispatch(d, 0x0000, 1, pb.span());
        check(r_str(p4, "power_source", "dc_source") && r_bool(p4, "charging", true) &&
                  r_str(p3, "power_source", "battery") && r_bool(p3, "charging", false),
              "ZNCLBL01LM fz.power_source / charging");
        check(is_cover_cmd(encode(d, "position", num(40)), {0x05, 40}) &&
                  is_cover_cmd(encode(d, "state", str("OPEN")), {0x05, 100}) &&
                  is_cover_cmd(encode(d, "state", str("CLOSE")), {0x05, 0}) &&
                  is_cover_cmd(encode(d, "state", str("STOP")), {0x02}),
              "ZNCLBL01LM goToLiftPercentage / stop");
        check(is_write(encode(d, "hooks_lock", str("LOCK")), 0xFCC0, 0x0427, 0x20, 1, 0x115F) &&
                  is_write(encode(d, "limits_calibration", str("start")), 0xFCC0, 0x0407, 0x20, 1, 0x115F) &&
                  is_write(encode(d, "limits_calibration", str("end")), 0xFCC0, 0x0407, 0x20, 2, 0x115F) &&
                  is_write(encode(d, "limits_calibration", str("reset")), 0xFCC0, 0x0407, 0x20, 0, 0x115F),
              "ZNCLBL01LM hooks_lock / limits_calibration");
        check(reads(d, 0xFCC0, 0x00EE, 0x115F) && reads(d, 0x0001, 0x0021, 0) && reads(d, 0xFCC0, 0x040B, 0x115F) &&
                  reads(d, 0xFCC0, 0x0428, 0x115F) && reads(d, 0x0000, 0x0007, 0) && reads(d, 0x0102, 0x0008, 0),
              "ZNCLBL01LM configure reads");
    }

    // ZNCLDJ01LM / C200: m.windowCovering (coverInverted) + the lumiCurtain* settings.
    for (const char* zm : {"lumi.curtain.acn04", "lumi.curtain.acn018"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report lf; lf.u8(0x0008, 0x20, 30);
        Report lz; lz.u8(0x0008, 0x20, 0);
        const DispatchResult l = dispatch(d, 0x0102, 1, lf.span());
        bool ok = approx(r_float(l, "position"), 30) && r_str(l, "state", "OPEN") &&
                  r_str(dispatch(d, 0x0102, 1, lz.span()), "state", "CLOSE") &&
                  is_cover_cmd(encode(d, "state", str("OPEN")), {0x00}) &&
                  is_cover_cmd(encode(d, "state", str("STOP")), {0x02}) &&
                  is_cover_cmd(encode(d, "position", num(40)), {0x05, 40});
        Report rv; rv.u8(0x0017, 0x18, 1);
        ok = ok && r_bool(dispatch(d, 0x0102, 1, rv.span()), "reverse_direction", true) &&
             is_write(encode(d, "reverse_direction", flag(true)), 0x0102, 0x0017, 0x18, 1);
        ok = ok && is_write(encode(d, "limits_calibration", str("start")), 0xFCC0, 0x0407, 0x20, 1, 0x115F);
        ok = ok && has_bind(d, 1, 0x0102) && find_report(d, 1, 0x0102, 0x0008) &&
             find_report(d, 1, 0x0102, 0x0008)->max_interval == 65000;
        if (!ok) { std::printf("  %s\n", d.model); check(false, "m.windowCovering coverInverted"); }
        t3_setting(zm, "curtain_speed", 0x043B, 0x20, {0x32}, num(50), num(80), 80);
        t3_setting(zm, "manual_open_close", 0x0401, 0x10, {0x01}, flag(true), flag(false), 0);
        t3_setting(zm, "adaptive_pulling_speed", 0x0442, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(zm, "manual_stop", 0x043A, 0x10, {0x01}, flag(true), flag(true), 1);
        t3_setting(zm, "status", 0x0421, 0x20, {0x03}, str("blocked"), kNone, 0);
        t3_setting(zm, "last_manual_operation", 0x0425, 0x20, {0x02}, str("close"), kNone, 0);
        t3_setting(zm, "curtain_position", 0x041F, 0x20, {0x2A}, num(42), kNone, 0);
        t3_setting(zm, "traverse_time", 0x0403, 0x20, {0x14}, num(20), kNone, 0);
        t3_setting(zm, "calibration_status", 0x0426, 0x20, {0x02}, str("fully_calibrated"), kNone, 0);
        t3_setting(zm, "calibrated", 0x0402, 0x10, {0x01}, flag(true), kNone, 0);
        t3_setting(zm, "identify_beep", 0x0404, 0x20, {0x01}, str("1_sec"), str("2_sec"), 2);
    }
    check(!t3_mi(def_for("lumi.curtain.acn04", "LUMI"), {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"),
          "ZNCLDJ01LM: no lumi_basic");
}

void w1_t5_locks() {
    std::printf("W1-T5 door locks\n");
    // lumi_door_lock_report: 0xFFF6 lock status string (bytes 3-4 = command).
    auto status = [](const PreparedDefinition& d, std::initializer_list<std::uint8_t> s) {
        Report r; r.v.insert(r.v.end(), {0xF6, 0xFF, 0x42, static_cast<std::uint8_t>(s.size())});
        r.v.insert(r.v.end(), s);
        return dispatch(d, 0x0101, 1, r.span());
    };
    const PreparedDefinition& d12 = def_for("lumi.lock.acn02", "LUMI");
    const PreparedDefinition& d13 = def_for("lumi.lock.acn03", "LUMI");
    const DispatchResult a = status(d12, {0x00, 0x00, 0x00, 0x03, 0x01});
    const DispatchResult b = status(d12, {0x00, 0x00, 0x00, 0x01, 0x11});
    const DispatchResult c = status(d13, {0x00, 0x00, 0x00, 0x02, 0x55});
    const DispatchResult e = status(d13, {0x00, 0x00, 0x00, 0x24, 0x01});
    // state / reverse are binary exposes, z2m value_on "UNLOCK", value_off "LOCK": published as booleans.
    check(r_str(a, "action", "reverse_lock_cancel") && r_bool(a, "state", true) && r_bool(a, "reverse", true) &&
              r_str(b, "action", "locked") && r_bool(b, "state", false) && r_bool(b, "reverse", true) &&
              r_str(c, "action", "reverse_lock") && r_bool(c, "state", false) && r_bool(c, "reverse", false) &&
              r_str(e, "action", "door_closed") && r_bool(e, "state", true),
          "ZNMS12LM / ZNMS13LM lock status");
    // 0xFF10 opened by finger / password, 0xFF11 failed / bell (strings).
    auto attr_str = [](const PreparedDefinition& d, std::uint16_t attr, std::initializer_list<std::uint8_t> s) {
        Report r; r.v.insert(r.v.end(), {std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), 0x42, static_cast<std::uint8_t>(s.size())});
        r.v.insert(r.v.end(), s);
        return dispatch(d, 0x0101, 1, r.span());
    };
    const DispatchResult o = attr_str(d12, 0xFF10, {0x00, 0x00, 0x00, 0x02, 0x20, 0x00, 0x07});
    const DispatchResult f = attr_str(d13, 0xFF11, {0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x40});
    const DispatchResult g = attr_str(d13, 0xFF11, {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00});
    check(r_str(o, "action", "password_open_user_id7") && approx(r_float(o, "action_user"), 7) &&
              r_str(f, "action", "finger_not_match") && approx(r_float(f, "action_repeat"), 3) &&
              r_str(g, "action", "ring_bell"),
          "ZNMS12LM / ZNMS13LM open / failed / bell");
    // ZNMS11LM: the same attributes as numbers (their hex digits, unpadded).
    const PreparedDefinition& d11 = def_for("lumi.lock.aq1", "LUMI");
    Report n1; n1.raw(0xFF10, 0x23, {0x78, 0x56, 0x34, 0x12});
    Report n2; n2.raw(0xFF11, 0x23, {0x00, 0x00, 0x00, 0x10});
    const DispatchResult p = dispatch(d11, 0x0101, 1, n1.span());
    check(r_str(p, "action", "finger_open_user_id103") && approx(r_float(p, "action_user"), 103) &&
              r_str(dispatch(d11, 0x0101, 1, n2.span()), "action", "ring_bell"),
          "ZNMS11LM open / bell");
    check(!t3_mi(d11, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage") &&
              !t3_mi(d13, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"),
          "ZNMS11LM / ZNMS13LM: no lumi_basic");
    // ZNMS12LM: lumi_door_lock_low_battery, lumi_basic battery on 3000-4200 mV.
    Report lb; lb.u8(0x0035, 0x18, 1);
    check(r_bool(dispatch(d12, 0x0001, 1, lb.span()), "battery_low", true), "ZNMS12LM battery_low");
    const DispatchResult v = t3_mi(d12, {0x01, 0x21, 0x10, 0x0E});
    check(approx(r_float(v, "voltage"), 3600) && approx(r_float(v, "battery"), 50), "ZNMS12LM battery 3000-4200 mV");
}

void w1_t5_sensors_lights() {
    std::printf("W1-T5 P100, spotlights, valve, track light\n");
    // DWZTCGQ11LM settings and states (manuSpecificLumi), action, contact.
    const char* p = "lumi.vibration.agl002";
    t3_setting(p, "device_mode", 0x0116, 0x20, {0x05}, str("object"), str("door_window"), 3);
    t3_setting(p, "door_window_type", 0x01EB, 0x20, {0x04}, str("hinged_door"), str("casement_window"), 1);
    t3_setting(p, "sensitivity", 0x010C, 0x20, {0x07}, num(7), num(3), 3);
    t3_setting(p, "report_interval", 0x01EC, 0x23, {0x3C, 0x00, 0x00, 0x00}, num(60), num(120), 120);
    t3_setting(p, "orientation_detection", 0x01F0, 0x10, {0x01}, flag(true), flag(false), 0);
    t3_setting(p, "movement_detection", 0x01ED, 0x10, {0x01}, flag(true), flag(false), 0);
    t3_setting(p, "fall_detection", 0x01D8, 0x10, {0x01}, flag(true), flag(false), 0);
    t3_setting(p, "vibration_detection", 0x0107, 0x10, {0x01}, flag(true), flag(false), 0);
    t3_setting(p, "triple_tap_detection", 0x01EF, 0x10, {0x01}, flag(true), flag(true), 1);
    t3_setting(p, "orientation", 0x01F1, 0x20, {0x03}, str("vertical"), kNone, 0);
    t3_setting(p, "device_posture", 0x01EE, 0x20, {0x02}, str("abnormal"), kNone, 0);
    {
        const PreparedDefinition& d = def_for(p, "LUMI");
        Report f; f.u16(0x0055, 0x21, 4);
        Report t; t.u16(0x0055, 0x21, 0);
        Report on; on.u8(0x0000, 0x10, 1);
        Report off; off.u8(0x0000, 0x10, 0);
        check(action_is(d, dispatch(d, 0x0101, 1, f.span()), "fall") &&
                  action_is(d, dispatch(d, 0x0101, 1, t.span()), "triple_tap") &&
                  action_is(d, t3_manu(d, 0x01F3, 0x20, {0x01}), "static") &&
                  !t3_manu(d, 0x01F3, 0x20, {0x00}).merged.find("action"),
              "DWZTCGQ11LM action (closuresDoorLock 0x0055, static 0x01F3)");
        check(r_bool(dispatch(d, 0x0006, 1, on.span()), "contact", false) &&
                  r_bool(dispatch(d, 0x0006, 1, off.span()), "contact", true),
              "DWZTCGQ11LM contact = onOff 0");
        check(!t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"), "DWZTCGQ11LM: no lumi_basic");
    }
    // SSWQDYH02 / TDL01LM: lumiLight with level_config, power_on_behavior enum, min / max brightness.
    for (const char* zm : {"lumi.light.acn036", "lumi.light.acn128"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        Report ct; ct.u16(0x0007, 0x21, 250);
        if (!r_bool(dispatch(d, 0x0006, 1, on.span()), "state", true) ||
            !approx(r_float(dispatch(d, 0x0300, 1, ct.span()), "color_temp"), 250) ||
            encode(d, "brightness", num(100)).cluster != 0x0008 || !r_bool(t3_mi(d, {0x64, 0x20, 0x01}), "state", true) ||
            t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage")) {
            std::printf("  %s\n", d.model); check(false, "lumiLight state / color_temp / bulb interval, no lumi_basic");
        }
        t3_setting(zm, "power_on_behavior", 0x0517, 0x20, {0x02}, str("off"), str("previous"), 1);
        t3_setting(zm, "min_brightness", 0x0515, 0x20, {0x0A}, num(10), num(5), 5);
        t3_setting(zm, "max_brightness", 0x0516, 0x20, {0x5A}, num(90), num(100), 100);
        t4_level(zm, "on_transition_time", 0x0012, 0x21, {0x0F, 0x00}, real(1.5f), num(2), 20);
        t4_level(zm, "off_transition_time", 0x0013, 0x21, {0x0A, 0x00}, real(1.0f), real(0.5f), 5);
        t4_level(zm, "on_level", 0x0011, 0x20, {0xFF}, str("previous"), num(100), 100);
    }
    // GDSD12LM (m.light): color_temp_startup, the identify effects, power_on_behavior.
    {
        const PreparedDefinition& d = def_for("lumi.light.acn037", "LUMI");
        Report s; s.u16(0x4010, 0x21, 300);
        Report pob; pob.u8(0x4003, 0x30, 0xFF);
        check(approx(r_float(dispatch(d, 0x0300, 1, s.span()), "color_temp_startup"), 300) &&
                  encode(d, "color_temp_startup", num(250)).cluster == 0x0300 &&
                  encode(d, "effect", str("blink")).cluster == 0x0003 &&
                  r_str(dispatch(d, 0x0006, 1, pob.span()), "power_on_behavior", "previous") &&
                  encode(d, "power_on_behavior", str("on")).cluster == 0x0006,
              "GDSD12LM color_temp_startup / effect / power_on_behavior");
    }
    // VC-X01D: m.onOff + m.battery({dontDividePercentage: true}), their configure.
    {
        const PreparedDefinition& d = def_for("lumi.valve.agl001", "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        Report b; b.u8(0x0021, 0x20, 80);
        check(r_bool(dispatch(d, 0x0006, 1, on.span()), "state", true) && encode(d, "state", str("ON")).cluster == 0x0006 &&
                  approx(r_float(dispatch(d, 0x0001, 1, b.span()), "battery"), 80),
              "VC-X01D state / battery (not halved)");
        const ReportingSpec* br = find_report(d, 1, 0x0001, 0x0021);
        check(onoff_report(d, 1) && has_bind(d, 1, 0x0001) && br && br->attr_type == 0x20 && br->min_interval == 3600 &&
                  br->max_interval == 65000 && br->reportable_change == 10,
              "VC-X01D configure: onOff + batteryPercentageRemaining reporting");
        check(!t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"), "VC-X01D: no lumi_basic");
    }
}

void w1_t5_panel_feeder() {
    std::printf("W1-T5 smart panel S1, pet feeder\n");
    // ZNCJMB14LM: state per rocker, the panel settings (lumi_smart_panel_ZNCJMB14LM).
    {
        const PreparedDefinition& d = def_for("lumi.switch.n4acn4", "LUMI");
        Report on; on.u8(0x0000, 0x10, 1);
        check(r_bool(dispatch(d, 0x0006, 1, on.span()), "state_left", true) &&
                  r_bool(dispatch(d, 0x0006, 2, on.span()), "state_center", true) &&
                  r_bool(dispatch(d, 0x0006, 3, on.span()), "state_right", true) &&
                  encode(d, "state_center", str("ON")).endpoint == 2 && encode(d, "state_right", str("ON")).endpoint == 3,
              "ZNCJMB14LM state_left / center / right");
        const ReportingSpec* r = find_report(d, 1, 0x0006, 0x0000);
        check(has_bind(d, 1, 0x0006) && has_bind(d, 2, 0x0006) && has_bind(d, 3, 0x0006) && r && r->max_interval == 3600 &&
                  !find_report(d, 2, 0x0006, 0x0000),
              "ZNCJMB14LM binds 1-3, reports onOff on 1");
        const char* zm = "lumi.switch.n4acn4";
        t3_setting(zm, "theme", 0x0215, 0x20, {0x01}, str("concise"), str("classic"), 0);
        t3_setting(zm, "screen_saver_style", 0x0214, 0x20, {0x02}, str("analog clock"), str("classic"), 1);
        t3_setting(zm, "standby_enabled", 0x0213, 0x10, {0x01}, flag(true), flag(false), 0);
        t3_setting(zm, "beep_volume", 0x0212, 0x20, {0x03}, str("high"), str("mute"), 0);
        t3_setting(zm, "lcd_brightness", 0x0211, 0x20, {0x32}, num(50), num(80), 80);
        t3_setting(zm, "available_switches", 0x022B, 0x20, {0x05}, str("1 and 3"), str("2 and 3"), 6);
        t3_setting(zm, "font_size", 0x0217, 0x20, {0x05}, str("large"), str("small"), 3);
        t3_setting(zm, "homepage", 0x0219, 0x20, {0x02}, str("thermostat"), str("switch"), 3);
        t3_setting(zm, "language", 0x0210, 0x20, {0x01}, str("english"), str("chinese"), 0);
        t3_setting(zm, "standby_time", 0x0216, 0x23, {0x3C, 0x00, 0x00, 0x00}, num(60), num(300), 300);
        t3_setting(zm, "lcd_auto_brightness_enabled", 0x0218, 0x10, {0x01}, flag(true), flag(false), 0);
        t3_setting(zm, "screen_saver_enabled", 0x0221, 0x10, {0x01}, flag(true), flag(true), 1);
        t3_setting(zm, "standby_lcd_brightness", 0x0222, 0x20, {0x14}, num(20), num(30), 30);
        const DispatchResult t = t3_manu(d, 0x0224, 0x41, {0x03, 0x03, 'A', 'B'});
        check(r_str(t, "switch_2_icon", "3") && r_str(t, "switch_2_text", "AB"), "ZNCJMB14LM switch_2 icon / text");
    }
    // ZNCWWSQ01LM: lumi_feeder over 0xFFF1 [00 05 seq attr(BE 4) len value].
    {
        const PreparedDefinition& d = def_for("aqara.feeder.acn001", "LUMI");
        auto fe = [&d](std::uint32_t attr, std::initializer_list<std::uint8_t> val) {
            std::vector<std::uint8_t> b{0x00, 0x05, 0x01, std::uint8_t(attr >> 24), std::uint8_t(attr >> 16),
                                       std::uint8_t(attr >> 8), std::uint8_t(attr), static_cast<std::uint8_t>(val.size())};
            b.insert(b.end(), val);
            Report r(0x115F); r.v.insert(r.v.end(), {0xF1, 0xFF, 0x41, static_cast<std::uint8_t>(b.size())});
            r.v.insert(r.v.end(), b.begin(), b.end());
            return dispatch(d, 0xFCC0, 1, r.span());
        };
        const DispatchResult rep = fe(0x041502BC, {'0', '2', ',', '3'});
        check(r_str(fe(0x04150055, {0x01}), "feed", "") && r_str(rep, "feeding_source", "remote") &&
                  approx(r_float(rep, "feeding_size"), 3) &&
                  approx(r_float(fe(0x0D680055, {0x00, 0x03}), "portions_per_day"), 3) &&
                  approx(r_float(fe(0x0D690055, {0x00, 0x00, 0x00, 0x3C}), "weight_per_day"), 60) &&
                  r_bool(fe(0x0D0B0055, {0x01}), "error", true) && r_bool(fe(0x04170055, {0x01}), "led_indicator", true) &&
                  r_bool(fe(0x04160055, {0x01}), "child_lock", true) && r_str(fe(0x04180055, {0x01}), "mode", "schedule") &&
                  approx(r_float(fe(0x0E5C0055, {0x05}), "serving_size"), 5) &&
                  approx(r_float(fe(0x0E5F0055, {0x08}), "portion_weight"), 8),
              "ZNCWWSQ01LM lumi_feeder read");
        // The write: [00 02 seq attr(BE 4) len value(BE)] as an octet string.
        auto fw = [&d](const char* key, const Value& v, std::uint32_t attr, std::initializer_list<std::uint8_t> val) {
            const Encoded e = encode(d, key, v);
            const std::size_t n = 8 + val.size();
            return e.ok && e.cluster == 0xFCC0 && e.frame.size() == 9 + n && e.frame[1] == 0x5F && e.frame[2] == 0x11 &&
                   e.frame[4] == 0x02 && e.frame[5] == 0xF1 && e.frame[6] == 0xFF && e.frame[7] == 0x41 &&
                   e.frame[8] == n && e.frame[9] == 0x00 && e.frame[10] == 0x02 && e.frame[12] == std::uint8_t(attr >> 24) &&
                   e.frame[13] == std::uint8_t(attr >> 16) && e.frame[14] == std::uint8_t(attr >> 8) &&
                   e.frame[15] == std::uint8_t(attr) && e.frame[16] == val.size() &&
                   std::equal(val.begin(), val.end(), e.frame.begin() + 17);
        };
        check(fw("feed", str("START"), 0x04150055, {0x01}) && fw("led_indicator", flag(false), 0x04170055, {0x00}) &&
                  fw("child_lock", str("LOCK"), 0x04160055, {0x01}) && fw("mode", str("manual"), 0x04180055, {0x00}) &&
                  fw("serving_size", num(5), 0x0E5C0055, {0x00, 0x00, 0x00, 0x05}) &&
                  fw("portion_weight", num(8), 0x0E5F0055, {0x00, 0x00, 0x00, 0x08}),
              "ZNCWWSQ01LM lumi_feeder write");
        check(reads(d, 0xFCC0, 0xFFF1, 0x115F) && d.power_source_override == 0x01, "ZNCWWSQ01LM configure read, mains");
    }
}

void w1_t5_climate() {
    std::printf("W1-T5 thermostats and the bathroom heater\n");
    // SRTS-A01: lumi_trv (0xFCC0), its heartbeat, fz.thermostat, fz.battery.
    const char* e1 = "lumi.airrtc.agl001";
    {
        const PreparedDefinition& d = def_for(e1, "LUMI");
        t3_setting(e1, "system_mode", 0x0271, 0x20, {0x01}, str("heat"), str("off"), 0);
        t3_setting(e1, "preset", 0x0272, 0x20, {0x02}, str("away"), str("auto"), 1);
        t3_setting(e1, "window_detection", 0x0273, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(e1, "valve_detection", 0x0274, 0x20, {0x01}, flag(true), flag(true), 1);
        t3_setting(e1, "child_lock", 0x0277, 0x20, {0x01}, flag(true), str("LOCK"), 1);
        t3_setting(e1, "away_preset_temperature", 0x0279, 0x23, {0x34, 0x08, 0x00, 0x00}, real(21.0f), real(15.5f), 1550);
        t3_setting(e1, "schedule", 0x027D, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(e1, "calibrated", 0x027B, 0x20, {0x01}, flag(true), kNone, 0);
        t3_setting(e1, "sensor", 0x027E, 0x20, {0x02}, str("external"), kNone, 0);
        t3_setting(e1, "window_open", 0x027A, 0x20, {0x01}, flag(true), kNone, 0);
        t3_setting(e1, "valve_alarm", 0x0275, 0x20, {0x04}, flag(true), kNone, 0);
        t3_setting(e1, "battery", 0x040A, 0x20, {0x5A}, num(90), kNone, 0);
        check(is_write(encode(d, "calibrate", str("calibrate")), 0xFCC0, 0x0270, 0x20, 1, 0x115F), "SRTS-A01 calibrate");
        const DispatchResult su = t3_manu(d, 0x0272, 0x20, {0x03});
        check(r_bool(su, "setup", true) && !su.merged.find("preset") && r_bool(t3_manu(d, 0x0272, 0x20, {0x00}), "setup", false),
              "SRTS-A01 setup = preset 3");
        const DispatchResult hb = t3_heartbeat(d, {0x65, 0x20, 0x01, 0x66, 0x29, 0x66, 0x08, 0x68, 0x20, 0x01, 0x69, 0x20, 0x50,
                                                   0x03, 0x28, 0x19});
        check(r_str(hb, "preset", "auto") && approx(r_float(hb, "local_temperature"), 21.5f) &&
                  r_bool(hb, "valve_alarm", true) && approx(r_float(hb, "battery"), 80) &&
                  approx(r_float(hb, "device_temperature"), 25),
              "SRTS-A01 heartbeat tags 101-105");
        Report th; th.u16(0x0000, 0x29, 2150).u16(0x0012, 0x29, 2000);
        const DispatchResult t = dispatch(d, 0x0201, 1, th.span());
        check(approx(r_float(t, "local_temperature"), 21.5f) && approx(r_float(t, "occupied_heating_setpoint"), 20),
              "SRTS-A01 fz.thermostat");
        check(is_write(encode(d, "occupied_heating_setpoint", real(21.3f)), 0x0201, 0x0012, 0x29, 2150),
              "SRTS-A01 setpoint rounded to 0.5 (tz.thermostat_occupied_heating_setpoint)");
        Report b; b.u8(0x0020, 0x20, 30).u8(0x0021, 0x20, 180);
        const DispatchResult br = dispatch(d, 0x0001, 1, b.span());
        check(approx(r_float(br, "voltage"), 3000) && approx(r_float(br, "battery"), 90), "SRTS-A01 fz.battery");
        // external_temperature_input: one 0xFFF2 frame, only with the external sensor selected.
        const Encoded x = encode_state(d, "external_temperature_input", real(21.5f), "sensor", "external");
        check(is_manu_bytes(x, 0xFFF2, 0x41, {0x19, 0xAA, 0x71, 0x13, 0x44, 0x12, 0x7C, 0x05, 0x41, 0x10, 0x00, 0x15, 0x8D,
                                              0x00, 0x01, 0x9D, 0x1B, 0x98, 0x00, 0x01, 0x00, 0x55, 0x45, 0x06, 0x60, 0x00}) &&
                  !encode_state(d, "external_temperature_input", real(21.5f), "sensor", "internal").ok,
              "SRTS-A01 external_temperature_input");
        check(reads(d, 0xFCC0, 0x040A, 0x115F) && reads(d, 0x0001, 0x0020, 0), "SRTS-A01 configure reads");
        check(!t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"), "SRTS-A01: no lumi_basic");
        // trv.decodeHeartbeat has no tag 1 (voltage comes from genPowerCfg) and no 149-152.
        const DispatchResult hv = t3_heartbeat(d, {0x01, 0x21, 0xB8, 0x0B, 0x05, 0x21, 0x03, 0x00});
        check(!hv.merged.find("voltage") && approx(r_float(hv, "power_outage_count"), 2),
              "SRTS-A01 heartbeat: no tag 1 voltage, tag 5 outage count - 1");
    }
    // UT-A01E (W500): m.thermostat, m.electricityMeter, m.humidity, settings, NTC sensor.
    const char* w5 = "lumi.airrtc.aeu001";
    {
        const PreparedDefinition& d = def_for(w5, "LUMI");
        Report th;
        th.u16(0x0000, 0x29, 2150).u8(0x0010, 0x28, 0xF1).u16(0x0012, 0x29, 2200).u8(0x001C, 0x30, 4)
          .u16(0x0029, 0x19, 1).u8(0x0023, 0x30, 1).u16(0x0024, 0x21, 60).u16(0x0015, 0x29, 500).u16(0x0016, 0x29, 3000);
        const DispatchResult t = dispatch(d, 0x0201, 1, th.span());
        check(approx(r_float(t, "local_temperature"), 21.5f) && approx(r_float(t, "local_temperature_calibration"), -1.5f) &&
                  approx(r_float(t, "occupied_heating_setpoint"), 22) && r_str(t, "system_mode", "heat") &&
                  r_str(t, "running_state", "heat") && r_bool(t, "temperature_setpoint_hold", true) &&
                  approx(r_float(t, "temperature_setpoint_hold_duration"), 60) &&
                  approx(r_float(t, "min_heat_setpoint_limit"), 5) && approx(r_float(t, "max_heat_setpoint_limit"), 30),
              "UT-A01E fz.thermostat");
        Report idle; idle.u16(0x0029, 0x19, 0).u8(0x001C, 0x30, 0);
        const DispatchResult i = dispatch(d, 0x0201, 1, idle.span());
        check(r_str(i, "running_state", "idle") && r_str(i, "system_mode", "off"), "UT-A01E idle / off");
        check(is_write(encode(d, "occupied_heating_setpoint", real(21.3f)), 0x0201, 0x0012, 0x29, 2150) &&
                  is_write(encode(d, "local_temperature_calibration", real(-1.5f)), 0x0201, 0x0010, 0x28, 0xF1) &&
                  is_write(encode(d, "system_mode", str("heat")), 0x0201, 0x001C, 0x30, 4) &&
                  is_write(encode(d, "temperature_setpoint_hold", flag(true)), 0x0201, 0x0023, 0x30, 1) &&
                  is_write(encode(d, "temperature_setpoint_hold_duration", num(120)), 0x0201, 0x0024, 0x21, 120) &&
                  is_write(encode(d, "min_heat_setpoint_limit", num(10)), 0x0201, 0x0015, 0x29, 1000) &&
                  is_write(encode(d, "max_heat_setpoint_limit", num(25)), 0x0201, 0x0016, 0x29, 2500),
              "UT-A01E thermostat writes");
        Report pw; pw.u16(0x050B, 0x29, 150);
        Report en; en.raw(0x0000, 0x25, {0x39, 0x30, 0x00, 0x00, 0x00, 0x00});
        Report hu; hu.u16(0x0000, 0x21, 5550);
        check(approx(r_float(dispatch(d, 0x0B04, 1, pw.span()), "power"), 150) &&
                  approx(r_float(dispatch(d, 0x0702, 1, en.span()), "energy"), 12.345f) &&
                  approx(r_float(dispatch(d, 0x0405, 1, hu.span()), "humidity"), 55.5f),
              "UT-A01E power / energy (/1000) / humidity");
        t3_setting(w5, "preset", 0x0311, 0x20, {0x03}, str("sleep"), str("manual"), 8);
        t3_setting(w5, "state", 0x0310, 0x20, {0x02}, str("idle"), kNone, 0);
        t3_setting(w5, "sensor", 0x0280, 0x20, {0x02}, str("ntc"), str("external"), 1);
        t3_setting(w5, "window_detection", 0x0273, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(w5, "power_outage_memory", 0x0201, 0x10, {0x01}, flag(true), flag(false), 0);
        t3_setting(w5, "child_lock", 0x0277, 0x20, {0x01}, flag(true), str("UNLOCK"), 0);
        t3_setting(w5, "hysteresis", 0x030C, 0x20, {0x0F}, real(1.5f), real(2.5f), 25);
        // w500NtcSensor: R25 in kOhm (Ohm after a power cycle), beta in the float's low 16 bits.
        const DispatchResult n = t3_manu(d, 0x0315, 0x23, {0x10, 0x27, 0x00, 0x00});
        const DispatchResult c = t3_manu(d, 0x0315, 0x23, {0x14, 0x00, 0x00, 0x00});
        check(approx(r_float(n, "ntc_r25"), 10) && r_str(n, "ntc_sensor_type", "ntc_10k") && r_str(c, "ntc_sensor_type", "custom") &&
                  approx(r_float(t3_manu(d, 0x0316, 0x39, {0x6E, 0x0F, 0x77, 0x45}), "ntc_beta"), 3950),
              "UT-A01E NTC r25 / beta / sensor type");
        check(is_write(encode(d, "ntc_r25", num(50)), 0xFCC0, 0x0315, 0x23, 50, 0x115F) &&
                  is_write(encode(d, "ntc_beta", num(3950)), 0xFCC0, 0x0316, 0x39, 0x45770F6Eu, 0x115F),
              "UT-A01E ntc_r25 / ntc_beta writes");
        const ReportingSpec* lt = find_report(d, 1, 0x0201, 0x0000);
        const ReportingSpec* pr = find_report(d, 0, 0x0B04, 0x050B);   // every endpoint with the cluster (W6-T3b)
        const ReportingSpec* er = find_report(d, 0, 0x0702, 0x0000);
        check(has_bind(d, 1, 0x0201) && lt && lt->max_interval == 3600 && lt->reportable_change == 10 &&
                  find_report(d, 1, 0x0201, 0x001C) && find_report(d, 1, 0x0201, 0x0029) && pr && pr->reportable_change == 5 &&
                  er && er->reportable_change == 100,
              "UT-A01E configure reporting");
        check(!t3_mi(d, {0x01, 0x21, 0xB8, 0x0B}).merged.find("voltage"), "UT-A01E: no lumi_basic");
    }
    // WT-A03E (W600): the thermostat's stateless part, settings, valve position, heartbeat.
    const char* w6 = "lumi.airrtc.aeu005";
    {
        const PreparedDefinition& d = def_for(w6, "LUMI");
        Report th; th.u16(0x0000, 0x29, 2150).u16(0x0012, 0x29, 2000).u8(0x0023, 0x30, 1).u16(0x0024, 0x21, 30);
        const DispatchResult t = dispatch(d, 0x0201, 1, th.span());
        Report t2; t2.u16(0x0000, 0x29, 2075);
        const DispatchResult i = dispatch(d, 0x0201, 2, t2.span());
        check(approx(r_float(t, "local_temperature"), 21.5f) && approx(r_float(t, "occupied_heating_setpoint"), 20) &&
                  r_bool(t, "override_active", true) && !t.merged.find("temperature_setpoint_hold") &&
                  approx(r_float(t, "temperature_setpoint_hold_duration"), 30) &&
                  approx(r_float(i, "local_temperature_internal"), 20.75f) && !i.merged.find("local_temperature"),
              "WT-A03E thermostat (endpoint 2 = internal sensor, hold = override_active)");
        check(is_write(encode(d, "occupied_heating_setpoint", real(21.3f)), 0x0201, 0x0012, 0x29, 2150) &&
                  is_write(encode(d, "local_temperature_calibration", real(-2.5f)), 0x0201, 0x0010, 0x28, 0xE7) &&
                  // W6-T6a fix 2: lumi.ts writes the hold duration with writeUndiv (0x03), not write (0x02).
                  encode(d, "temperature_setpoint_hold_duration", num(65535)).frame ==
                      std::vector<std::uint8_t>{0x10, 0x00, 0x03, 0x24, 0x00, 0x21, 0xFF, 0xFF},
              "WT-A03E thermostat writes");
        const DispatchResult v = t3_manu(d, 0x0360, 0x39, {0x00, 0x00, 0x0E, 0x42});
        const DispatchResult z = t3_manu(d, 0x0360, 0x39, {0x00, 0x00, 0x00, 0x00});
        check(approx(r_float(v, "position"), 35.5f) && r_str(v, "running_state", "heat") && r_str(z, "running_state", "idle"),
              "WT-A03E valve position / running_state");
        t3_setting(w6, "preset", 0x0311, 0x20, {0x06}, str("wind_down"), str("sleep"), 3);
        check(r_str(t3_manu(d, 0x0311, 0x20, {0xFF}), "preset", "none"), "WT-A03E preset 255 = none");
        check(is_write(encode(d, "calibrate", str("start")), 0xFCC0, 0x0270, 0x20, 1, 0x115F), "WT-A03E calibrate");
        t3_setting(w6, "calibrated", 0x027B, 0x20, {0x03}, str("in_progress"), kNone, 0);
        t3_setting(w6, "temperature_control_abnormal_notification", 0x0274, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(w6, "display_flip", 0x0330, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(w6, "window_detection", 0x0273, 0x20, {0x01}, flag(true), flag(false), 0);
        t3_setting(w6, "child_lock", 0x0277, 0x20, {0x01}, flag(true), str("LOCK"), 1);
        t3_setting(w6, "anti_freeze_temperature", 0x0279, 0x23, {0xF4, 0x01, 0x00, 0x00}, real(5.0f), real(7.5f), 750);
        // W600 heartbeat: 0x17 voltage, 0x18 battery, 0x9C status buffer (byte 4).
        const DispatchResult hb = t3_heartbeat(d, {0x17, 0x21, 0xB8, 0x0B, 0x18, 0x20, 0x55,
                                                   0x9C, 0x41, 0x08, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x00});
        const DispatchResult al = t3_heartbeat(d, {0x9C, 0x41, 0x08, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00});
        check(approx(r_float(hb, "voltage"), 3000) && approx(r_float(hb, "battery"), 85) && r_bool(hb, "window_open", true) &&
                  r_bool(hb, "valve_alarm", false) && r_bool(al, "valve_alarm", true) && !al.merged.find("window_open"),
              "WT-A03E heartbeat");
        const ReportingSpec* lt = find_report(d, 1, 0x0201, 0x0000);
        check(has_bind(d, 1, 0x0201) && lt && find_report(d, 1, 0x0201, 0x0012) && reads(d, 0xFCC0, 0x0311, 0x115F) &&
                  reads(d, 0x0201, 0x0023, 0),
              "WT-A03E configure");
    }
    // ZNYB01LM: m.light (color_temp_startup) + lumiBathroomHeaterT1 (0x024F packed u64 …).
    {
        const PreparedDefinition& d = def_for("lumi.bhf_light.acn001", "LUMI");
        Report s; s.u16(0x4010, 0x21, 300);
        check(approx(r_float(dispatch(d, 0x0300, 1, s.span()), "color_temp_startup"), 300) &&
                  encode(d, "color_temp_startup", num(250)).cluster == 0x0300,
              "ZNYB01LM color_temp_startup");
        // target 22.00, current 21.00, powered fan_only, fan medium + swing on.
        const DispatchResult p = t3_manu(d, 0x024F, 0x27, {0xFE, 0xFF, 0x1C, 0x14, 0x34, 0x08, 0x98, 0x08});
        check(approx(r_float(p, "current_heating_setpoint"), 22) && approx(r_float(p, "local_temperature"), 21) &&
                  r_bool(p, "heater_power", true) && r_str(p, "operating_mode", "fan_only") &&
                  r_str(p, "system_mode", "fan_only") && r_str(p, "running_state", "fan_only") &&
                  r_str(p, "fan_mode", "medium") && r_str(p, "swing_mode", "on"),
              "ZNYB01LM packed state");
        const DispatchResult o = t3_manu(d, 0x024F, 0x27, {0xFF, 0xFF, 0xFF, 0x03, 0xFF, 0xFF, 0xFF, 0xFF});
        check(r_bool(o, "heater_power", false) && r_str(o, "system_mode", "off") && r_str(o, "running_state", "idle") &&
                  !o.merged.find("local_temperature"),
              "ZNYB01LM packed state off");
        const DispatchResult h = t3_heartbeat(d, {0x78, 0x27, 0xFE, 0xFF, 0x1C, 0x14, 0x34, 0x08, 0x98, 0x08});
        check(approx(r_float(h, "local_temperature"), 21), "ZNYB01LM packed state in the heartbeat");
        const DispatchResult m = t3_manu(d, 0x0257, 0x23, {0x28, 0x05, 0xC2, 0x01});
        check(r_str(m, "mute_prompt_start_time", "22:00") && r_str(m, "mute_prompt_end_time", "07:30") &&
                  r_bool(t3_manu(d, 0x0256, 0x20, {0x01}), "mute_prompt_tone", true) &&
                  r_bool(t3_manu(d, 0x02BE, 0x20, {0x01}), "constant_temperature_mode", true) &&
                  r_bool(t3_manu(d, 0x0518, 0x23, {0x02, 0x00, 0x00, 0x00}), "night_light_mode", true),
              "ZNYB01LM mute prompt / constant temperature / night light");
        check(is_manu_bytes(encode(d, "current_heating_setpoint", num(30)), 0x024F, 0x27,
                            {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xB8, 0x0B}) &&
                  !encode(d, "current_heating_setpoint", num(50)).ok &&
                  is_manu_bytes(encode(d, "operating_mode", str("warm")), 0x024F, 0x27,
                                {0xFF, 0xFF, 0xFF, 0x10, 0xFF, 0xFF, 0xFF, 0xFF}) &&
                  is_manu_bytes(encode(d, "system_mode", str("off")), 0x024F, 0x27,
                                {0xFC, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF}) &&
                  is_manu_bytes(encode(d, "system_mode", str("dry")), 0x024F, 0x27,
                                {0xFF, 0xFF, 0xFF, 0x13, 0xFF, 0xFF, 0xFF, 0xFF}),
              "ZNYB01LM packed writes");
        check(is_manu_bytes(encode_state(d, "fan_mode", str("high"), "swing_mode", "off"), 0x024F, 0x27,
                            {0xFF, 0xFF, 0x2D, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}) &&
                  is_manu_bytes(encode_state(d, "swing_mode", str("on"), "fan_mode", "low"), 0x024F, 0x27,
                                {0xFD, 0xFF, 0x0C, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}) &&
                  !encode(d, "fan_mode", str("high")).ok,
              "ZNYB01LM fan_mode / swing_mode (with the other from the state)");
        check(is_write(encode(d, "mute_prompt_tone", flag(true)), 0xFCC0, 0x0256, 0x20, 1, 0x115F) &&
                  is_write(encode(d, "constant_temperature_mode", flag(false)), 0xFCC0, 0x02BE, 0x20, 0, 0x115F) &&
                  is_write(encode_state(d, "mute_prompt_start_time", str("23:15"), "mute_prompt_end_time", "07:30"),
                           0xFCC0, 0x0257, 0x23, 0x01C20573u, 0x115F),
              "ZNYB01LM mute prompt / constant temperature writes");
    }
}

// W1-T5 fix round 1 (w1_t5-review.md I1 / I2 + controller rulings).
std::vector<std::pair<const char*, const char*>> g_states;
bool fake_states(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const auto& [k, v] : g_states)
        if (std::strcmp(k, key) == 0) { std::snprintf(out, cap, "%s", v); return true; }
    return false;
}
Encoded encode_states(const PreparedDefinition& d, const char* key, const Value& v,
                      std::vector<std::pair<const char*, const char*>> states) {
    g_states = std::move(states);
    RuntimeContext ctx{};
    ctx.state_text = &fake_states;
    const Encoded e = encode(d, key, v, &ctx);
    g_states.clear();
    return e;
}
DispatchResult dispatch_states(const PreparedDefinition& d, const Report& r,
                               std::vector<std::pair<const char*, const char*>> states, std::uint8_t ep = 1) {
    g_states = std::move(states);
    RuntimeContext& ctx = test_ctx();
    ctx.state_text = &fake_states;
    const DispatchResult res = dispatch_in(ctx, d, 0xFCC0, ep, r.span());
    g_states.clear();
    return res;
}

void w1_t5_fix1() {
    std::printf("W1-T5 fix 1: SRTS-A01 schedule, W600 read side, panel S1 texts, curtain battery, locks\n");
    // I1 SRTS-A01 schedule_settings: lumi_trv 0x0276, trv.decodeSchedule / stringifySchedule
    // and parseSchedule / validateSchedule / encodeSchedule (one octet-string write).
    {
        const PreparedDefinition& d = def_for("lumi.airrtc.agl001", "LUMI");
        const char* week = "mon,tue,wed,thu,fri|6:00,21.0|8:00,16.0|18:00,21.5|23:00,16.0";
        const char* weekend = "sat,sun|22:00,18.0|6:00,20.0|8:00,17.5|20:00,21.0";
        const DispatchResult r = t3_manu(d, 0x0276, 0x41, {0x1A, 0x04, 0x3E, 0x01, 0x68, 0x00, 0x00, 0x08, 0x34, 0x01, 0xE0,
                                                           0x00, 0x00, 0x06, 0x40, 0x04, 0x38, 0x00, 0x00, 0x08, 0x66,
                                                           0x05, 0x64, 0x00, 0x00, 0x06, 0x40});
        const DispatchResult n = t3_manu(d, 0x0276, 0x41, {0x1A, 0x04, 0xC0, 0x05, 0x28, 0x00, 0x00, 0x07, 0x08, 0x81, 0x68,
                                                           0x00, 0x00, 0x07, 0xD0, 0x01, 0xE0, 0x00, 0x00, 0x06, 0xD6,
                                                           0x04, 0xB0, 0x00, 0x00, 0x08, 0x34});
        check(r_str(r, "schedule_settings", week) && r_str(n, "schedule_settings", weekend) &&
                  !t3_manu(d, 0x0276, 0x41, {0x00}).merged.find("schedule_settings"),
              "SRTS-A01 schedule_settings read (next-day flag masked, empty buffer ignored)");
        check(is_manu_bytes(encode(d, "schedule_settings", str(week)), 0x0276, 0x41,
                            {0x1A, 0x04, 0x3E, 0x01, 0x68, 0x00, 0x00, 0x08, 0x34, 0x01, 0xE0, 0x00, 0x00, 0x06, 0x40,
                             0x04, 0x38, 0x00, 0x00, 0x08, 0x66, 0x05, 0x64, 0x00, 0x00, 0x06, 0x40}) &&
                  is_manu_bytes(encode(d, "schedule_settings", str(weekend)), 0x0276, 0x41,
                                {0x1A, 0x04, 0xC0, 0x05, 0x28, 0x00, 0x00, 0x07, 0x08, 0x81, 0x68, 0x00, 0x00, 0x07, 0xD0,
                                 0x01, 0xE0, 0x00, 0x00, 0x06, 0xD6, 0x04, 0xB0, 0x00, 0x00, 0x08, 0x34}),
              "SRTS-A01 schedule_settings write (next-day flag on the time after midnight)");
        bool refused = true;
        for (const char* bad : {"mon|6:00,21.0|6:30,16.0|18:00,21.5|23:00,16.0", "mon|6:00,21.0",
                                "mon|6:00,31.0|8:00,16.0|18:00,21.5|23:00,16.0",
                                "xyz|6:00,21.0|8:00,16.0|18:00,21.5|23:00,16.0",
                                "mon|6:00,21.0|8:00,16.0|18:00,21.5|7:00,16.0", "mon|6:0x,21.0|8:00,16.0|18:00,21.5|23:00,16.0",
                                "mon|24:00,21.0|8:00,16.0|18:00,21.5|23:00,16.0"})
            if (encode(d, "schedule_settings", str(bad)).ok) { std::printf("  accepted %s\n", bad); refused = false; }
        check(refused, "SRTS-A01 schedule_settings: validateSchedule's refusals");
    }
    // I1 WT-A03E read side: sensor (0x0280, endpoint 1), external_temperature_problem
    // (0x027E == 2), the preset temperature table (0x0317), system_mode (0x0271 + 0x027D).
    {
        const PreparedDefinition& d = def_for("lumi.airrtc.aeu005", "LUMI");
        Report s2(0x115F); s2.u8(0x0280, 0x20, 1);
        check(r_str(t3_manu(d, 0x0280, 0x20, {0x01}), "sensor", "external") &&
                  r_str(t3_manu(d, 0x0280, 0x20, {0x00}), "sensor", "internal") &&
                  !dispatch(d, 0xFCC0, 2, s2.span()).merged.find("sensor") &&
                  r_bool(t3_manu(d, 0x027E, 0x20, {0x02}), "external_temperature_problem", true) &&
                  r_bool(t3_manu(d, 0x027E, 0x20, {0x01}), "external_temperature_problem", false),
              "WT-A03E sensor / external_temperature_problem");
        const DispatchResult p = t3_manu(d, 0x0317, 0x41, {0x1A, 0x05, 0x01, 0x00, 0x00, 0xD0, 0x07, 0x02, 0x00, 0x00, 0xDC,
                                                           0x05, 0x03, 0x00, 0x00, 0x08, 0x07, 0x05, 0x00, 0x00, 0xF4, 0x01,
                                                           0x06, 0x00, 0x00, 0x34, 0x08});
        check(approx(r_float(p, "preset_home_temperature"), 20) && approx(r_float(p, "preset_away_temperature"), 15) &&
                  approx(r_float(p, "preset_sleep_temperature"), 18) &&
                  approx(r_float(p, "preset_vacation_temperature"), 5) &&
                  approx(r_float(p, "preset_wind_down_temperature"), 21),
              "WT-A03E preset temperature table read");
        const std::vector<std::pair<const char*, const char*>> others = {
            {"preset_away_temperature", "15"}, {"preset_sleep_temperature", "18"},
            {"preset_vacation_temperature", "5"}, {"preset_wind_down_temperature", "21"}};
        check(is_manu_bytes(encode_states(d, "preset_home_temperature", real(22.5f), others), 0x0317, 0x41,
                            {0x1A, 0x05, 0x01, 0x00, 0x00, 0xCA, 0x08, 0x02, 0x00, 0x00, 0xDC, 0x05, 0x03, 0x00, 0x00,
                             0x08, 0x07, 0x05, 0x00, 0x00, 0xF4, 0x01, 0x06, 0x00, 0x00, 0x34, 0x08}) &&
                  !encode_states(d, "preset_home_temperature", real(22.3f), others).ok &&
                  !encode_states(d, "preset_home_temperature", real(31.0f), others).ok &&
                  !encode_states(d, "preset_home_temperature", real(22.5f), {{"preset_away_temperature", "15"}}).ok,
              "WT-A03E preset temperature table write (the other four from the kept state, 0.5 °C steps)");
        Report au(0x115F); au.u8(0x0271, 0x20, 1).u8(0x027D, 0x20, 1);
        Report he(0x115F); he.u8(0x0271, 0x20, 1).u8(0x027D, 0x20, 0);
        Report of(0x115F); of.u8(0x0271, 0x20, 0);
        Report on(0x115F); on.u8(0x0271, 0x20, 1);
        Report sc(0x115F); sc.u8(0x027D, 0x20, 1);
        const DispatchResult a = dispatch(d, 0xFCC0, 1, au.span());
        const DispatchResult h = dispatch(d, 0xFCC0, 1, he.span());
        const DispatchResult o = dispatch(d, 0xFCC0, 1, of.span());
        check(r_str(a, "system_mode", "auto") && r_str(a, "schedule", "ON") && r_str(h, "system_mode", "heat") &&
                  r_str(h, "schedule", "OFF") && r_str(o, "system_mode", "off") && r_str(o, "schedule", "OFF") &&
                  r_bool(o, "override_active", false) && r_str(o, "running_state", "idle"),
              "WT-A03E system_mode from 0x0271 + 0x027D");
        check(r_str(dispatch_states(d, on, {{"schedule", "ON"}}), "system_mode", "auto") &&
                  r_str(dispatch_states(d, on, {{"schedule", "OFF"}}), "system_mode", "heat") &&
                  !dispatch(d, 0xFCC0, 1, on.span()).merged.find("system_mode") &&
                  r_str(dispatch_states(d, sc, {{"system_mode", "heat"}}), "system_mode", "auto") &&
                  r_str(dispatch_states(d, sc, {{"system_mode", "off"}}), "schedule", "OFF"),
              "WT-A03E system_mode: the missing half from the kept state");
        check(reads(d, 0xFCC0, 0x0280, 0x115F) && reads(d, 0xFCC0, 0x027E, 0x115F) && reads(d, 0xFCC0, 0x0317, 0x115F),
              "WT-A03E configure reads sensor source / status / preset table");
    }
    // I1 ZNCJMB14LM switch_N_icon / switch_N_text: one 0x0223+N-1 write each, the other
    // half from the kept state. Text without a kept icon: icon 1 (z2m's default). Icon
    // without a kept text: refused, as z2m throws there (fix 2, N3: it would blank the label).
    {
        const PreparedDefinition& d = def_for("lumi.switch.n4acn4", "LUMI");
        check(is_manu_bytes(encode_state(d, "switch_1_icon", str("3"), "switch_1_text", "AB"), 0x0223, 0x41,
                            {0x03, 0x03, 'A', 'B'}) &&
                  is_manu_bytes(encode_state(d, "switch_2_text", str("Hall"), "switch_2_icon", "5"), 0x0224, 0x41,
                                {0x05, 0x05, 'H', 'a', 'l', 'l'}) &&
                  is_manu_bytes(encode(d, "switch_3_text", str("X")), 0x0225, 0x41, {0x02, 0x01, 'X'}) &&
                  !encode(d, "switch_1_icon", str("2")).ok &&
                  !encode(d, "switch_1_icon", str("12")).ok,
              "ZNCJMB14LM switch_N_icon / switch_N_text writes");
    }
    // I2: lumi_basic tag 1 is voltage only on the curtain motors (no meta.battery);
    // ZNCLDJ12LM's battery is MI tag 101, whatever the record order.
    for (const char* zm : {"lumi.curtain", "lumi.curtain.hagl07", "lumi.curtain.aq2", "lumi.curtain.vagl02"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        const DispatchResult r = t3_mi(d, {0x01, 0x21, 0xB8, 0x0B});
        if (!approx(r_float(r, "voltage"), 3000) || r.merged.find("battery") || has_expose(d, "battery")) {
            std::printf("  %s\n", d.model); check(false, "curtain: MI tag 1 voltage, no battery");
        }
    }
    {
        const PreparedDefinition& d = def_for("lumi.curtain.hagl04", "LUMI");
        const DispatchResult a = t3_mi(d, {0x01, 0x21, 0xB8, 0x0B, 0x65, 0x20, 0x50});
        const DispatchResult b = t3_mi(d, {0x65, 0x20, 0x50, 0x01, 0x21, 0xB8, 0x0B});
        check(approx(r_float(a, "battery"), 80) && approx(r_float(a, "voltage"), 3000) && approx(r_float(b, "battery"), 80),
              "ZNCLDJ12LM battery = MI tag 101 with tag 1 in the same struct");
    }
    // Ruling: the ZNMS12LM / ZNMS13LM 0xFF01 string decode has no z2m source (herdsman
    // reads 65281 as an MI struct there): nothing published.
    {
        const PreparedDefinition& d12 = def_for("lumi.lock.acn02", "LUMI");
        Report r; r.v.insert(r.v.end(), {0x01, 0xFF, 0x42, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x01});
        check(!dispatch(d12, 0x0101, 1, r.span()).merged.find("action"), "ZNMS12LM: no 0xFF01 lock action");
    }
    // M8: UT-A01E setpoint limits round to 0.5 °C (tz.thermostat_min / max_heat_setpoint_limit).
    {
        const PreparedDefinition& d = def_for("lumi.airrtc.aeu001", "LUMI");
        check(is_write(encode(d, "min_heat_setpoint_limit", real(10.3f)), 0x0201, 0x0015, 0x29, 1050) &&
                  is_write(encode(d, "max_heat_setpoint_limit", real(25.2f)), 0x0201, 0x0016, 0x29, 2500),
              "UT-A01E setpoint limits rounded to 0.5 °C");
    }
}

}  // namespace

int main() {
    std::printf("== SLS z2m parity, wave 1 ==\n");
    // W1-T1: Aqara/Xiaomi wall switches QBKG*.
    w1_t1_exposes();
    w1_t1_multistate_actions();
    w1_t1_onoff_actions();
    w1_t1_states();
    w1_t1_settings();
    w1_t1_metering();
    w1_t1_fix1_configure();
    w1_t1_fix1_dedup();
    w1_t1_fix1_relay_state();
    w1_t1_fix1_minors();
    // W1-T2: Aqara/Xiaomi switches and relays (SSM-U*, WS-*, ZNQBKG38-45LM, ZNXNKG*, LLKZMK*, ZNTGMK12LM).
    w1_t2_exposes();
    w1_t2_actions();
    w1_t2_slider();
    w1_t2_states();
    w1_t2_settings();
    w1_t2_metering();
    w1_t2_fix1_switch_type();
    w1_t2_fix1_configure();
    w1_t2_fix1_dedup();
    w1_t2_fix1_znddmk11lm();
    w1_t2_fix1_minors();
    // W1-T3: Aqara/Xiaomi sensors and buttons.
    w1_t3_exposes();
    w1_t3_motion();
    w1_t3_presence();
    w1_t3_sensors();
    w1_t3_buttons();
    w1_t3_mains();
    w1_t3_fix1();
    // W1-T4: Aqara/Xiaomi plugs, relays and lights.
    w1_t4_exposes();
    w1_t4_plug_settings();
    w1_t4_metering();
    w1_t4_states_actions();
    w1_t4_lights();
    w1_t4_configure();
    w1_t4_indicator();
    w1_t4_fix1();
    // W1-T5: Aqara/Xiaomi curtains, climate, locks and the rest.
    w1_t5_exposes();
    w1_t5_curtains();
    w1_t5_locks();
    w1_t5_sensors_lights();
    w1_t5_panel_feeder();
    w1_t5_climate();
    w1_t5_fix1();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
