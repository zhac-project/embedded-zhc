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
                           "lumi.switch.b2nacn01"}) {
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
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
