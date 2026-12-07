// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 1, against
// zigbee-herdsman-converters v26.139.0. Expected exposes come from the z2m
// oracle (zhac-tools/parity/z2m_oracle/z2m_exposes.json), decode values from
// z2m's converter code. Worklists and reports: zhac-tools/parity/sls_2026_12_07/.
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
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    RuntimeContext ctx{};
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
    check(m.model && std::strcmp(m.model, "SSM-U02") == 0, "lumi.switch.l0acn1 (DLKZMK12LM) on the SSM-U02 module def");
    const PreparedDefinition& k = def_for("lumi.dimmer.rcbac1", "LUMI");
    check(k.model && std::strcmp(k.model, "ZNDDMK11LM") == 0 && has_expose(k, "state") && has_expose(k, "brightness"),
          "lumi.dimmer.rcbac1 is ZNDDMK11LM and keeps its light");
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
    return approx(f, float(w.u));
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
    // lumi_specific / lumiElectricityMeter: 0x00F7 tags 149 energy (LLKZMK12LM / 1000),
    // 151 current x 0.001, 152 power.
    for (const char* zm : {"lumi.switch.n0agl1", "lumi.switch.n1aeu1", "lumi.switch.n2aeu1", "lumi.switch.rkna01",
                           "lumi.switch.acn047", "lumi.switch.acn048", "lumi.switch.acn049", "lumi.switch.acn054",
                           "lumi.switch.acn055", "lumi.switch.acn056", "lumi.switch.acn057", "lumi.switch.acn058",
                           "lumi.switch.acn059", "lumi.switch.acn061", "lumi.switch.agl007"}) {
        const PreparedDefinition& d = def_for(zm, "LUMI");
        Report r(0x115F);
        r.raw(0x00F7, 0x41, {0x12, 0x95, 0x39, 0x00, 0x00, 0x10, 0x40, 0x97, 0x39, 0x00, 0x00, 0xF0, 0x42,
                             0x98, 0x39, 0x00, 0x00, 0xBC, 0x41});
        const DispatchResult res = dispatch(d, 0xFCC0, 1, r.span());
        const float energy = std::strcmp(d.model, "LLKZMK12LM") == 0 ? 0.00225f : 2.25f;
        if (!approx(r_float(res, "energy"), energy, 0.0001f) ||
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
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
