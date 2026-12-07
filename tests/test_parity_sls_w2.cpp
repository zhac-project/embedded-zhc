// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 2 (multi-endpoint devices), against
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

// z2m access bits 1 state / 2 set / 4 get; the hub has no get bit, so state +
// set means StateSet, set alone Set, anything else State.
constexpr Access S = Access::State;
constexpr Access SS = Access::StateSet;
constexpr Access W = Access::Set;
Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
struct Ex { const char* name; Access access; };
struct Row { const char* zm; const char* manu; const char* model; std::initializer_list<Ex> exposes; };

bool has_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}
const BindingSpec* find_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return &d.bindings[i];
    return nullptr;
}
// One of the trailing `bindings_optional_count` rows: its failure does not abort the configure.
bool bind_optional(const PreparedDefinition& d, const BindingSpec* b) {
    return b && static_cast<std::size_t>(b - d.bindings) + d.bindings_optional_count >= d.bindings_count;
}
const ReportingSpec* find_report(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster,
                                 std::uint16_t attr) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].endpoint == ep && d.reports[i].cluster_id == cluster && d.reports[i].attr_id == attr)
            return &d.reports[i];
    return nullptr;
}
// z2m modernExtend onOff / light configureReporting: setupAttributes binds genOnOff and
// reports onOff {MIN 0, MAX 65000, change 1} on the endpoint.
bool onoff_configured(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t max = 65000,
                      std::uint32_t change = 1) {
    const ReportingSpec* r = find_report(d, ep, 0x0006, 0x0000);
    return has_bind(d, ep, 0x0006) && r && r->attr_type == 0x10 && r->min_interval == 0 &&
           r->max_interval == max && r->reportable_change == change;
}
// The Tuya magic packet (tuya.configureMagicPacket / tuyaBase configure) as config steps.
bool has_magic_packet(const PreparedDefinition& d) {
    return d.config_steps_count >= 1 && d.config_steps[0].op == ConfigStepOp::Read &&
           d.config_steps[0].cluster_id == 0x0000 && d.config_steps[0].payload_len == 12;
}
DispatchResult onoff_report(const PreparedDefinition& d, std::uint8_t ep, bool on) {
    return dispatch(d, 0x0006, ep, Report().u8(0x0000, 0x10, on ? 1 : 0).span());
}

// ── W2-T1: multi-endpoint devices, vendors Aeotec … Ewelink ─────────

// Every expose of the z2m oracle, per model (identify left out: a round-level
// class; level_config_lN flattened into its on_level_lN / current_level_startup_lN
// features; IOMZB-110 duration_lN deferred, see the report).
const Row kRows[] = {
    {"ZGA003", "x", "ZGA003", {{"device_temperature", S}, {"state_1", SS}, {"state_2", SS}, {"power_1", S},
        {"power_2", S}, {"voltage_1", S}, {"voltage_2", S}, {"current_1", S}, {"current_2", S}, {"energy_1", S},
        {"energy_2", S}, {"action", S}}},
    {"AY-601ZL", "x", "AY-601ZL", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS},
        {"backlight_mode", SS}}},
    {"AY-602ZL", "x", "AY-602ZL", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS},
        {"countdown_right", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"AY-603ZL", "x", "AY-603ZL", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"countdown_left", SS}, {"countdown_center", SS}, {"countdown_right", SS}, {"power_on_behavior", SS},
        {"backlight_mode", SS}}},
    {"AY301Z-2CH", "AOYAN", "AY301Z-2CH", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS},
        {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"Z601", "x", "Z6", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS},
        {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}}},
    {"TS011F", "_TZ3000_j0ktmul1", "AUT000069", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"state_l4", SS}, {"state_l5", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS},
        {"countdown_l4", SS}, {"countdown_l5", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS},
        {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"power_on_behavior_l5", SS},
        {"child_lock", SS}}},
    {"TS0003", "_TYZB01_digziiav", "BW-SS7_2gang", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"C-ZB-DM201-2G", "Candeo", "C-ZB-DM201-2G", {{"state_l1", SS}, {"brightness_l1", SS}, {"on_level_l1", SS},
        {"current_level_startup_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"on_level_l2", SS},
        {"current_level_startup_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}}},
    {"C-ZB-SM205-2G", "Candeo", "C-ZB-SM205-2G", {{"external_switch_type_e11", SS}, {"state_l1", SS}, {"state_l2", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power", S}, {"voltage", S}, {"current", S},
        {"energy", S}}},
    {"C-ZB-SM30-2G", "Candeo", "C-ZB-SM30-2G", {{"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS},
        {"state_l1", SS}, {"state_l2", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
    {"alab.switch", "x", "alab.switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"input_state_in1", SS}, {"input_state_in2", SS}, {"input_state_in3", SS}, {"input_state_in4", SS},
        {"action", S}}},
    {"DNCKAT_S002", "x", "DNCKATSW002", {{"state_left", SS}, {"state_right", SS}, {"power_on_behavior_left", SS},
        {"power_on_behavior_right", SS}, {"action", S}}},
    {"DNCKAT_S003", "x", "DNCKATSW003", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS},
        {"action", S}}},
    {"ptvo_counter_2ch", "x", "ptvo_counter_2ch", {{"battery", S}, {"l3", SS}, {"l5", SS}, {"state_l6", SS},
        {"voltage", S}}},
    {"ptvo.switch", "x", "ptvo.switch", {{"l1", SS}, {"state_l1", SS}, {"l2", SS}, {"state_l2", SS}, {"l3", SS},
        {"state_l3", SS}, {"l4", SS}, {"state_l4", SS}, {"l5", SS}, {"state_l5", SS}, {"l6", SS}, {"state_l6", SS},
        {"l7", SS}, {"state_l7", SS}, {"l8", SS}, {"state_l8", SS}}},
    {"PM-S340-ZB", "x", "PM-S340-ZB", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"PM-S340R-ZB", "x", "PM-S340R-ZB", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"PM-S350-ZB", "x", "PM-S350-ZB", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"IOMZB-110", "x", "IOMZB-110", {{"input_l1", S}, {"input_l2", S}, {"input_l3", S}, {"input_l4", S},
        {"state_l11", SS}, {"state_l12", SS}, {"trigger_l11", W}, {"trigger_l12", W}}},
    {"DIYRuZ_R4_5", "x", "DIYRuZ_R4_5", {{"state_bottom_left", SS}, {"state_bottom_right", SS}, {"state_top_left", SS},
        {"state_top_right", SS}, {"state_center", SS}, {"power_on_behavior_bottom_left", SS},
        {"power_on_behavior_bottom_right", SS}, {"power_on_behavior_top_left", SS},
        {"power_on_behavior_top_right", SS}, {"power_on_behavior_center", SS}}},
    {"DIYRuZ_R8_8", "x", "DIYRuZ_R8_8", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"state_l6", SS}, {"state_l7", SS}, {"state_l8", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS},
        {"power_on_behavior_l5", SS}, {"power_on_behavior_l6", SS}, {"power_on_behavior_l7", SS},
        {"power_on_behavior_l8", SS}}},
    {"dqhome.re4", "x", "dqhome.re4", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}}},
    {"FLS-A lp (1-10V)", "x", "FLS-A", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"state_l3", SS}, {"brightness_l3", SS}, {"state_l4", SS}, {"brightness_l4", SS},
        {"effect_l1", W}, {"effect_l2", W}, {"effect_l3", W}, {"effect_l4", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}}},
    {"ZB-PSW04", "easyiot", "ZB-PSW04", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}}},
    {"ZB-SW08", "easyiot", "ZB-SW08", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"state_l6", SS}, {"state_l7", SS}, {"state_l8", SS}}},
    {"Eco-Dim.05 Zigbee", "x", "Eco-Dim.05", {{"state_left", SS}, {"brightness_left", SS}, {"state_right", SS},
        {"brightness_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}}},
    {"Ensystec.ELPC", "x", "Ensystec-Leak-Protect-Zigbee", {{"state_1", SS}, {"water_leak", S}, {"battery_low_1", S},
        {"power", S}, {"alarm_reset", W}, {"force_open_6", W}, {"input_1_water_meter_7", SS},
        {"input_1_divisor_7", SS}, {"input_1_multiplier_7", SS}, {"input_2_water_meter_8", SS},
        {"input_2_divisor_8", SS}, {"input_2_multiplier_8", SS}, {"input_3_water_meter_9", SS},
        {"input_3_divisor_9", SS}, {"input_3_multiplier_9", SS}, {"input_4_water_meter_10", SS},
        {"input_4_divisor_10", SS}, {"input_4_multiplier_10", SS}, {"input_5_water_meter_11", SS},
        {"input_5_divisor_11", SS}, {"input_5_multiplier_11", SS}, {"input_6_water_meter_12", SS},
        {"input_6_divisor_12", SS}, {"input_6_multiplier_12", SS}, {"input_7_water_meter_13", SS},
        {"input_7_divisor_13", SS}, {"input_7_multiplier_13", SS}, {"input_8_water_meter_14", SS},
        {"input_8_divisor_14", SS}, {"input_8_multiplier_14", SS}, {"input_9_water_meter_15", SS},
        {"input_9_divisor_15", SS}, {"input_9_multiplier_15", SS}, {"input_10_water_meter_16", SS},
        {"input_10_divisor_16", SS}, {"input_10_multiplier_16", SS}, {"state_2", SS}, {"position_percent_2", S},
        {"electric_valve_connection_out1_2", S}, {"state_3", SS}, {"position_percent_3", S},
        {"electric_valve_connection_out2_3", S}, {"input_1_config_7", SS}, {"input_2_config_8", SS},
        {"input_3_config_9", SS}, {"input_4_config_10", SS}, {"input_5_config_11", SS}, {"input_6_config_12", SS},
        {"input_7_config_13", SS}, {"input_8_config_14", SS}, {"input_9_config_15", SS}, {"input_10_config_16", SS},
        {"input_1_leak_detect_7", S}, {"input_2_leak_detect_8", S}, {"input_3_leak_detect_9", S},
        {"input_4_leak_detect_10", S}, {"input_5_leak_detect_11", S}, {"input_6_leak_detect_12", S},
        {"input_7_leak_detect_13", S}, {"input_8_leak_detect_14", S}, {"input_9_leak_detect_15", S},
        {"input_10_leak_detect_16", S}, {"input_1_wire_break_control_7", S}, {"input_2_wire_break_control_8", S},
        {"input_3_wire_break_control_9", S}, {"input_4_wire_break_control_10", S},
        {"input_5_wire_break_control_11", S}, {"input_6_wire_break_control_12", S},
        {"input_7_wire_break_control_13", S}, {"input_8_wire_break_control_14", S},
        {"input_9_wire_break_control_15", S}, {"input_10_wire_break_control_16", S},
        {"channel_1_connection_control_17", S}, {"channel_2_connection_control_18", S},
        {"channel_3_connection_control_19", S}, {"channel_4_connection_control_20", S},
        {"channel_5_connection_control_21", S}, {"channel_6_connection_control_22", S},
        {"channel_7_connection_control_23", S}, {"channel_8_connection_control_24", S},
        {"channel_9_connection_control_25", S}, {"channel_10_connection_control_26", S},
        {"channel_1_leak_detect_17", S}, {"channel_2_leak_detect_18", S}, {"channel_3_leak_detect_19", S},
        {"channel_4_leak_detect_20", S}, {"channel_5_leak_detect_21", S}, {"channel_6_leak_detect_22", S},
        {"channel_7_leak_detect_23", S}, {"channel_8_leak_detect_24", S}, {"channel_9_leak_detect_25", S},
        {"channel_10_leak_detect_26", S}, {"channel_1_battery_low_17", S}, {"channel_2_battery_low_18", S},
        {"channel_3_battery_low_19", S}, {"channel_4_battery_low_20", S}, {"channel_5_battery_low_21", S},
        {"channel_6_battery_low_22", S}, {"channel_7_battery_low_23", S}, {"channel_8_battery_low_24", S},
        {"channel_9_battery_low_25", S}, {"channel_10_battery_low_26", S}}},
    {"2CH-ZG-BOX-RELAY", "x", "2CH-ZG-BOX-RELAY", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"ZB-SW02", "x", "ZB-SW02", {{"state_left", SS}, {"state_right", SS}, {"power_on_behavior_left", SS},
        {"power_on_behavior_right", SS}}},
    {"ZB-SW03", "x", "ZB-SW03", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}}},
    {"ZB-SW04", "x", "ZB-SW04", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}}},
};

void check_exposes(std::span<const Row> rows) {
    for (const Row& r : rows) {
        const PreparedDefinition& d = def_for(r.zm, r.manu);
        if (!d.model || std::strcmp(d.model, r.model) != 0) {
            std::printf("  %s/%s resolves to %s, not %s\n", r.zm, r.manu, d.model ? d.model : "-", r.model);
            check(false, "resolves to the z2m model");
            continue;
        }
        bool bare_state = false;
        for (const Ex& e : r.exposes) {
            if (std::strcmp(e.name, "state") == 0) bare_state = true;
            const Expose* x = find_expose(d, e.name);
            if (!x) { std::printf("  %s: no %s\n", r.model, e.name); check(false, "expose present"); continue; }
            if (x->access != e.access) { std::printf("  %s: %s access\n", r.model, e.name); check(false, "access"); }
        }
        // z2m names every channel: no bare `state` next to the per-channel ones.
        if (!bare_state && has_expose(d, "state")) {
            std::printf("  %s: bare state exposed\n", r.model);
            check(false, "no bare state");
        }
    }
}
void w2_t1_exposes() {
    std::printf("W2-T1 exposes as the z2m oracle\n");
    check_exposes(kRows);
}

// fz.on_off postfixed with the endpoint's name (m.deviceEndpoints / endpoint()).
struct Chan { const char* zm; const char* manu; std::uint8_t ep; const char* key; };
const Chan kStates[] = {
    {"ZGA003", "x", 2, "state_2"},
    {"AY-602ZL", "x", 2, "state_right"}, {"AY-603ZL", "x", 2, "state_center"},
    {"AY301Z-2CH", "AOYAN", 2, "state_l2"}, {"Z601", "x", 3, "state_right"},
    {"TS011F", "_TZ3000_j0ktmul1", 5, "state_l5"}, {"TS0003", "_TYZB01_digziiav", 2, "state_l2"},
    {"C-ZB-DM201-2G", "Candeo", 2, "state_l2"}, {"C-ZB-SM205-2G", "Candeo", 2, "state_l2"},
    {"C-ZB-SM30-2G", "Candeo", 2, "state_l2"}, {"alab.switch", "x", 4, "state_l4"},
    {"DNCKAT_S002", "x", 2, "state_right"}, {"DNCKAT_S003", "x", 2, "state_center"},
    {"ptvo_counter_2ch", "x", 6, "state_l6"}, {"ptvo.switch", "x", 8, "state_l8"},
    {"PM-S340-ZB", "x", 3, "state_bottom"}, {"PM-S340R-ZB", "x", 2, "state_center"},
    {"PM-S350-ZB", "x", 1, "state_top"}, {"IOMZB-110", "x", 117, "state_l12"},
    {"DIYRuZ_R4_5", "x", 4, "state_top_right"}, {"DIYRuZ_R8_8", "x", 8, "state_l8"},
    {"dqhome.re4", "x", 4, "state_l4"}, {"FLS-A lp (1-10V)", "x", 14, "state_l4"},
    {"ZB-PSW04", "easyiot", 4, "state_l4"}, {"ZB-SW08", "easyiot", 8, "state_l8"},
    {"Eco-Dim.05 Zigbee", "x", 2, "state_left"}, {"Ensystec.ELPC", "x", 3, "state_3"},
    {"2CH-ZG-BOX-RELAY", "x", 2, "state_l2"}, {"ZB-SW02", "x", 2, "state_right"},
    {"ZB-SW03", "x", 3, "state_right"}, {"ZB-SW04", "x", 4, "state_l4"},
};

void check_states(std::span<const Chan> chans) {
    for (const Chan& c : chans) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        const DispatchResult r = onoff_report(d, c.ep, true);
        if (!r_bool(r, c.key, true) || r.merged.find("state")) {
            std::printf("  %s ep %u: no %s\n", c.zm, c.ep, c.key);
            check(false, "state per channel");
        }
    }
}
void w2_t1_states() {
    std::printf("W2-T1 per-channel state\n");
    check_states(kStates);
}

// fz.power_on_behavior / tz.power_on_behavior (genOnOff startUpOnOff 0x4003, enum8:
// 0 off, 1 on, 2 toggle, 255 previous), per endpoint.
const Chan kPowerOn[] = {
    {"Z601", "x", 2, "power_on_behavior_center"}, {"TS0003", "_TYZB01_digziiav", 2, "power_on_behavior_l2"},
    {"C-ZB-DM201-2G", "Candeo", 1, "power_on_behavior_l1"}, {"C-ZB-SM205-2G", "Candeo", 2, "power_on_behavior_l2"},
    {"C-ZB-SM30-2G", "Candeo", 1, "power_on_behavior_l1"}, {"DNCKAT_S002", "x", 2, "power_on_behavior_right"},
    {"DNCKAT_S003", "x", 3, "power_on_behavior_right"}, {"DIYRuZ_R4_5", "x", 5, "power_on_behavior_center"},
    {"DIYRuZ_R8_8", "x", 7, "power_on_behavior_l7"}, {"FLS-A lp (1-10V)", "x", 12, "power_on_behavior_l2"},
    {"Eco-Dim.05 Zigbee", "x", 1, "power_on_behavior_right"}, {"2CH-ZG-BOX-RELAY", "x", 2, "power_on_behavior_l2"},
    {"ZB-SW02", "x", 1, "power_on_behavior_left"}, {"ZB-SW03", "x", 2, "power_on_behavior_center"},
    {"ZB-SW04", "x", 3, "power_on_behavior_l3"},
};

void check_power_on(std::span<const Chan> chans) {
    for (const Chan& c : chans) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        const DispatchResult r = dispatch(d, 0x0006, c.ep, Report().u8(0x4003, 0x30, 0xFF).span());
        const Encoded e = encode(d, "power_on_behavior", str("toggle"));
        if (!r_str(r, c.key, "previous") || !is_write(e, 0x0006, 0x4003, 0x30, 2)) {
            std::printf("  %s ep %u: %s\n", c.zm, c.ep, c.key);
            check(false, "power_on_behavior per channel");
        }
        const Expose* x = find_expose(d, c.key);
        const bool sm30 = std::strcmp(c.zm, "C-ZB-SM30-2G") == 0;   // e.power_on_behavior(["off", "on", "previous"])
        if (!x || x->type != ExposeType::Enum || !has_option(x, "previous") || has_option(x, "toggle") == sm30) {
            std::printf("  %s: %s options\n", c.zm, c.key);
            check(false, "power_on_behavior options");
        }
    }
}
void w2_t1_power_on_behavior() {
    std::printf("W2-T1 power_on_behavior per channel\n");
    check_power_on(kPowerOn);
}

// Join-time configure: modernExtend onOff / light with configureReporting bind genOnOff
// and report onOff on every channel endpoint.
struct Cfg { const char* zm; const char* manu; std::initializer_list<std::uint8_t> eps; };
const Cfg kOnOffCfg[] = {
    {"ZGA003", "x", {1, 2}}, {"Z601", "x", {1, 2, 3}}, {"TS0003", "_TYZB01_digziiav", {1, 2}},
    {"C-ZB-DM201-2G", "Candeo", {1, 2}}, {"C-ZB-SM205-2G", "Candeo", {1, 2}}, {"C-ZB-SM30-2G", "Candeo", {1, 2}},
    {"DNCKAT_S002", "x", {1, 2}}, {"DNCKAT_S003", "x", {1, 2, 3}}, {"PM-S340-ZB", "x", {1, 2, 3}},
    {"PM-S340R-ZB", "x", {1, 2, 3}}, {"PM-S350-ZB", "x", {1, 2, 3}}, {"IOMZB-110", "x", {116, 117}},
    {"DIYRuZ_R4_5", "x", {1, 2, 3, 4, 5}}, {"DIYRuZ_R8_8", "x", {1, 2, 3, 4, 5, 6, 7, 8}},
    {"dqhome.re4", "x", {1, 2, 3, 4}}, {"Eco-Dim.05 Zigbee", "x", {1, 2}}, {"2CH-ZG-BOX-RELAY", "x", {1, 2}},
    {"Ensystec.ELPC", "x", {1, 2, 3}},
};

void w2_t1_configure() {
    std::printf("W2-T1 configure: genOnOff bind / report per channel\n");
    for (const Cfg& c : kOnOffCfg) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff bind + report"); }
    }
    // A bind on an endpoint the device has not got aborts the configure: IOMZB-110 (112-117) and
    // FLS-A (11-14) have no endpoint 1; FLS-A's m.light configures no reporting, so nothing is bound.
    const PreparedDefinition& io = def_for("IOMZB-110", "x");
    check(!has_bind(io, 1, 0x0006), "IOMZB-110 no bind on endpoint 1");
    const PreparedDefinition& fls = def_for("FLS-A lp (1-10V)", "x");
    check(fls.bindings_count == 0, "FLS-A no binds");
    // m.light levelReportingConfig: Candeo {1, 3600, 1}, Eco-Dim.05 the default {5 s, MAX, 1}.
    const PreparedDefinition& dm = def_for("C-ZB-DM201-2G", "Candeo");
    const PreparedDefinition& eco = def_for("Eco-Dim.05 Zigbee", "x");
    for (std::uint8_t ep : {1, 2}) {
        const ReportingSpec* a = find_report(dm, ep, 0x0008, 0x0000);
        const ReportingSpec* b = find_report(eco, ep, 0x0008, 0x0000);
        check(has_bind(dm, ep, 0x0008) && a && a->attr_type == 0x20 && a->min_interval == 1 &&
              a->max_interval == 3600 && a->reportable_change == 1, "C-ZB-DM201-2G currentLevel report");
        check(has_bind(eco, ep, 0x0008) && b && b->attr_type == 0x20 && b->min_interval == 5 &&
              b->max_interval == 65000 && b->reportable_change == 1, "Eco-Dim.05 currentLevel report");
    }
}

// tuya.modernExtend.tuyaOnOff: countdown (genOnOff onTime 0x4001, set by onWithTimedOff),
// powerOnBehavior (genOnOff moesStartUpOnOff 0x8002 / manuSpecificTuya3 0xD010),
// backlight_mode (0x8001), switch_type (manuSpecificTuya3 0xD030), child_lock (0x8000).
// The device-wide settings are exposed bare and decoded under that name (ruling W2-T1: z2m's
// power_on_behavior_1 fz postfixes the endpoint, a name z2m never exposes).
void w2_t1_tuya() {
    std::printf("W2-T1 Tuya on/off modules (AOYAN, AutomatOn)\n");
    const PreparedDefinition& ay2 = def_for("AY-602ZL", "x");
    const PreparedDefinition& ay3 = def_for("AY-603ZL", "x");
    const PreparedDefinition& ay1 = def_for("AY-601ZL", "x");
    check(r_float(dispatch(ay2, 0x0006, 2, Report().u16(0x4001, 0x21, 300).span()), "countdown_right") == 300,
          "AY-602ZL countdown_right from onTime");
    check(r_float(dispatch(ay3, 0x0006, 2, Report().u16(0x4002, 0x21, 60).span()), "countdown_center") == 60,
          "AY-603ZL countdown_center from offWaitTime");
    check(r_float(dispatch(ay1, 0x0006, 1, Report().u16(0x4001, 0x21, 5).span()), "countdown") == 5,
          "AY-601ZL countdown");
    const DispatchResult bl = dispatch(ay2, 0x0006, 1, Report().u8(0x8001, 0x30, 2).u8(0x8002, 0x30, 2).span());
    check(r_str(bl, "backlight_mode", "inverted") && r_str(bl, "power_on_behavior", "previous"),
          "AY-602ZL backlight_mode / power_on_behavior bare");
    const Encoded cd = encode(ay2, "countdown", num(300));
    const std::vector<std::uint8_t> timed{0x11, 0x00, 0x42, 0x00, 0x2C, 0x01, 0x2C, 0x01};
    check(cd.ok && cd.cluster == 0x0006 && cd.frame == timed, "AY-602ZL countdown -> onWithTimedOff");
    check(is_write(encode(ay3, "backlight_mode", str("normal")), 0x0006, 0x8001, 0x30, 1), "AY-603ZL backlight_mode write");
    check(is_write(encode(ay3, "power_on_behavior", str("on")), 0x0006, 0x8002, 0x30, 1), "AY-603ZL power_on_behavior write");
    for (const PreparedDefinition* d : {&ay1, &ay2, &ay3})
        check(has_magic_packet(*d) && d->power_source_override == 0x01, "AY-60xZL magic packet + mains");
    const Expose* pob = find_expose(ay2, "power_on_behavior");
    const Expose* blm = find_expose(ay2, "backlight_mode");
    const Expose* cdx = find_expose(ay2, "countdown_left");
    check(pob && has_option(pob, "previous") && !has_option(pob, "toggle") && blm && has_option(blm, "inverted") &&
          cdx && cdx->value_max == 43200 && cdx->unit && std::strcmp(cdx->unit, "s") == 0, "AY-602ZL expose shapes");

    const PreparedDefinition& ay301 = def_for("AY301Z-2CH", "AOYAN");
    check(r_str(dispatch(ay301, 0xE001, 2, Report().u8(0xD030, 0x30, 2).span()), "switch_type", "momentary"),
          "AY301Z-2CH switch_type bare");
    check(r_float(dispatch(ay301, 0x0006, 2, Report().u16(0x4001, 0x21, 30).span()), "countdown_l2") == 30,
          "AY301Z-2CH countdown_l2");
    const Encoded st = encode(ay301, "switch_type", str("state"));
    check(is_write(st, 0xE001, 0xD030, 0x30, 1), "AY301Z-2CH switch_type write");
    // reporting.onOff(endpoint): {0, 1 h, 0} on endpoints 1 and 2 after the magic packet.
    check(has_magic_packet(ay301) && onoff_configured(ay301, 1, 3600, 0) && onoff_configured(ay301, 2, 3600, 0),
          "AY301Z-2CH configure");

    const PreparedDefinition& aut = def_for("TS011F", "_TZ3000_j0ktmul1");
    check(r_str(dispatch(aut, 0xE001, 3, Report().u8(0xD010, 0x30, 1).span()), "power_on_behavior_l3", "on"),
          "AUT000069 power_on_behavior_l3 (manuSpecificTuya3)");
    const DispatchResult cl = dispatch(aut, 0x0006, 1, Report().u8(0x8000, 0x10, 1).span());
    check(r_bool(cl, "child_lock", true) && !cl.merged.find("child_lock_l1"), "AUT000069 child_lock bare");
    check(is_write(encode(aut, "child_lock", str("LOCK")), 0x0006, 0x8000, 0x10, 1) &&
          is_write(encode(aut, "child_lock", flag(false)), 0x0006, 0x8000, 0x10, 0), "AUT000069 child_lock write");
    check(is_write(encode(aut, "power_on_behavior", str("previous")), 0xE001, 0xD010, 0x30, 2),
          "AUT000069 power_on_behavior write");
    check(r_float(dispatch(aut, 0x0006, 4, Report().u16(0x4001, 0x21, 90).span()), "countdown_l4") == 90,
          "AUT000069 countdown_l4");
    check(has_magic_packet(aut) && has_bind(aut, 5, 0x0006), "AUT000069 configure");
}

void w2_t1_candeo() {
    std::printf("W2-T1 Candeo\n");
    // level_config features (fz.level_config): onLevel 0x0011, startUpCurrentLevel 0x4000 (255 previous).
    const PreparedDefinition& dm = def_for("C-ZB-DM201-2G", "Candeo");
    const DispatchResult lc = dispatch(dm, 0x0008, 2, Report().u8(0x0011, 0x20, 100).u8(0x4000, 0x20, 255).span());
    check(r_float(lc, "on_level_l2") == 100 && r_str(lc, "current_level_startup_l2", "previous"),
          "C-ZB-DM201-2G level_config features per channel");
    check(r_float(dispatch(dm, 0x0008, 1, Report().u8(0x0000, 0x20, 77).span()), "brightness_l1") == 77,
          "C-ZB-DM201-2G brightness_l1");
    check(is_write(encode(dm, "on_level", num(50)), 0x0008, 0x0011, 0x20, 50),
          "C-ZB-DM201-2G on_level write");
    // external_switch_type: genBasic 0x8803 (manu 0x1224) read on endpoint 11.
    const PreparedDefinition& sm205 = def_for("C-ZB-SM205-2G", "Candeo");
    check(r_str(dispatch(sm205, 0x0000, 11, Report(0x1224).u8(0x8803, 0x20, 0).span()), "external_switch_type_e11",
                "momentary"), "C-ZB-SM205-2G external_switch_type_e11");
    // multiEndpointSkip: one meter, bare keys whichever endpoint reports.
    for (const char* zm : {"C-ZB-SM205-2G", "C-ZB-SM30-2G"}) {
        const PreparedDefinition& d = def_for(zm, "Candeo");
        const DispatchResult p = dispatch(d, 0x0B04, 1, Report().u16(0x050B, 0x29, 120).span());
        check(p.merged.find("power") && !p.merged.find("power_l1"), "Candeo power bare");
    }
    // configure: startUpOnOff previous (0xff) on both relays, then switch type toggle on endpoint 1.
    bool w1 = false, w2 = false, sw = false;
    for (std::size_t i = 0; i < sm205.config_steps_count; ++i) {
        const ConfigStep& s = sm205.config_steps[i];
        if (s.op != ConfigStepOp::Write || !s.payload || s.payload_len != 1) continue;
        if (s.cluster_id == 0x0006 && s.attr_id == 0x4003 && s.attr_type == 0x30 && s.payload[0] == 0xFF)
            (s.endpoint == 1 ? w1 : w2) = true;
        if (s.endpoint == 1 && s.cluster_id == 0x0000 && s.attr_id == 0x8803 && s.attr_type == 0x20 &&
            s.manu_code == 0x1224 && s.payload[0] == 1) sw = true;
    }
    check(w1 && w2 && sw, "C-ZB-SM205-2G configure writes");
}

// commandsOnOff / commandsLevelCtrl({endpointNames}) and the fz that postfix the action
// value with the endpoint name: `on_3`, `release_left`.
void w2_t1_actions() {
    std::printf("W2-T1 actions per endpoint\n");
    const PreparedDefinition& zga = def_for("ZGA003", "x");
    const std::uint8_t on[] = {0x01, 0x0A, 0x01};
    const DispatchResult a = dispatch(zga, 0x0006, 3, on);
    check(std::strcmp(r_action(a), "on_3") == 0 && !a.merged.find("action_3"), "ZGA003 on_3");
    const std::uint8_t mtl[] = {0x01, 0x0A, 0x00, 0x80, 0x0A, 0x00};
    check(std::strcmp(r_action(dispatch(zga, 0x0008, 4, mtl)), "brightness_move_to_level_4") == 0,
          "ZGA003 brightness_move_to_level_4");
    const std::uint8_t step[] = {0x01, 0x0A, 0x02, 0x00, 0x20, 0x0A, 0x00};
    check(std::strcmp(r_action(dispatch(zga, 0x0008, 3, step)), "brightness_step_up_3") == 0,
          "ZGA003 brightness_step_up_3");
    const Expose* ax = find_expose(zga, "action");
    check(ax && has_option(ax, "toggle_4") && has_option(ax, "brightness_stop_3") && !has_option(ax, "open"),
          "ZGA003 action values");
    // Two meters: voltage per endpoint (z2m voltage_1 / voltage_2).
    const DispatchResult v = dispatch(zga, 0x0B04, 2, Report().u16(0x0505, 0x21, 230).span());
    check(v.merged.find("voltage_2") && !v.merged.find("voltage"), "ZGA003 voltage_2");

    const PreparedDefinition& alab = def_for("alab.switch", "x");
    const std::uint8_t toggle[] = {0x01, 0x0A, 0x02};
    check(std::strcmp(r_action(dispatch(alab, 0x0006, 4, toggle)), "toggle_l4") == 0, "alab.switch toggle_l4");
    check(has_bind(alab, 1, 0x0006) && has_bind(alab, 4, 0x0006), "alab.switch genOnOff binds");
    const DispatchResult in = dispatch(alab, 0x000C, 6, Report().raw(0x0055, 0x39, {0x00, 0x00, 0x80, 0x3F}).span());
    check(r_float(in, "input_state_in2") == 1, "alab.switch input_state_in2 (endpoint 6)");
    const Encoded wi = encode(alab, "input_state", num(1));
    check(is_write(wi, 0x000C, 0x0055, 0x39, 0x3F800000u), "alab.switch input_state write");

    // DNCKAT_S00X_buttons: an onOff report is also a button event (1 release, 0 hold).
    const PreparedDefinition& dn3 = def_for("DNCKAT_S003", "x");
    const DispatchResult rel = onoff_report(dn3, 2, true);
    check(std::strcmp(r_action(rel), "release_center") == 0 && r_bool(rel, "state_center", true), "DNCKATSW003 release_center");
    check(std::strcmp(r_action(onoff_report(def_for("DNCKAT_S002", "x"), 1, false)), "hold_left") == 0,
          "DNCKATSW002 hold_left");

    // ptvo_multistate_action: genMultistateInput presentValue {0 release, 1 single, 2 double, 3 tripple, 4 hold}.
    check(std::strcmp(r_action(dispatch(def_for("DIYRuZ_R8_8", "x"), 0x0012, 3,
                                        Report().u16(0x0055, 0x21, 1).span())), "single_l3") == 0, "DIYRuZ_R8_8 single_l3");
    check(std::strcmp(r_action(dispatch(def_for("ptvo.switch", "x"), 0x0012, 1,
                                        Report().u16(0x0055, 0x21, 2).span())), "double_l1") == 0, "ptvo.switch double_l1");
}

// ptvo_switch_analog_input: genAnalogInput presentValue on endpoint N -> `lN`
// (precisionRound 3); tz writes presentValue on that endpoint.
void w2_t1_ptvo() {
    std::printf("W2-T1 ptvo\n");
    const PreparedDefinition& cnt = def_for("ptvo_counter_2ch", "x");
    const DispatchResult l3 = dispatch(cnt, 0x000C, 3, Report().raw(0x0055, 0x39, {0x94, 0x87, 0x45, 0x41}).span());
    check(approx(r_float(l3, "l3"), 12.346f, 0.0002f) && !l3.merged.find("l3_l3"), "ptvo_counter_2ch l3");
    const Encoded w5 = encode(cnt, "l5", num(100));
    check(is_write(w5, 0x000C, 0x0055, 0x39, 0x42C80000u) && w5.endpoint == 5, "ptvo_counter_2ch l5 write");
    const PreparedDefinition& sw = def_for("ptvo.switch", "x");
    check(r_float(dispatch(sw, 0x000C, 2, Report().raw(0x0055, 0x39, {0x00, 0x00, 0xA0, 0x40}).span()), "l2") == 5,
          "ptvo.switch l2");
    const Encoded w7 = encode(sw, "l7", num(1));
    check(is_write(w7, 0x000C, 0x0055, 0x39, 0x3F800000u) && w7.endpoint == 7, "ptvo.switch l7 write");
    const Expose* l1 = find_expose(sw, "l1");
    check(l1 && l1->type == ExposeType::String, "ptvo.switch l1 is text");
}

void w2_t1_develco_lights() {
    std::printf("W2-T1 Develco IOMZB-110, FLS-A, Eco-Dim.05\n");
    const PreparedDefinition& io = def_for("IOMZB-110", "x");
    check(r_bool(dispatch(io, 0x000F, 113, Report().u8(0x0055, 0x10, 1).span()), "input_l2", true), "IOMZB-110 input_l2");
    for (std::uint8_t ep = 112; ep <= 115; ++ep) {
        const ReportingSpec* r = find_report(io, ep, 0x000F, 0x0055);
        check(has_bind(io, ep, 0x000F) && r && r->min_interval == 0 && r->max_interval == 3600,
              "IOMZB-110 genBinaryInput bind + report");
    }
    // customPulseTrigger: onWithTimedOff, ontime in tenths (1 s without a duration), offwaittime 0.
    const Encoded tr = encode(io, "trigger", str("press"));
    check(tr.ok && tr.cluster == 0x0006 && tr.frame.size() == 8 && tr.frame[2] == 0x42 && tr.frame[3] == 0 &&
          tr.frame[4] == 10 && tr.frame[5] == 0 && tr.frame[6] == 0 && tr.frame[7] == 0, "IOMZB-110 trigger");

    const PreparedDefinition& fls = def_for("FLS-A lp (1-10V)", "x");
    check(r_float(dispatch(fls, 0x0008, 14, Report().u8(0x0000, 0x20, 200).span()), "brightness_l4") == 200,
          "FLS-A brightness_l4");
    const Expose* ef = find_expose(fls, "effect_l3");
    check(ef && has_option(ef, "channel_change") && encode(fls, "effect", str("blink")).ok, "FLS-A effect");

    const PreparedDefinition& eco = def_for("Eco-Dim.05 Zigbee", "x");
    check(r_float(dispatch(eco, 0x0008, 1, Report().u8(0x0000, 0x20, 10).span()), "brightness_right") == 10,
          "Eco-Dim.05 brightness_right (endpoint 1)");
}

// Ensystec Leak-Protect: EnsystecLeakProtect (0x6604, manu 0x6666) onLine 0x6601 /
// leakDetect 0x6602 / inputConfig 0x6607 / batteryLow 0x6612, read per endpoint and
// published under the endpoint's own name: inputs 1-10 on endpoints 7-16, wireless
// channels 1-10 on 17-26 (`input_1_leak_detect_7`, `channel_10_battery_low_26`).
void w2_t1_ensystec() {
    std::printf("W2-T1 Ensystec Leak-Protect\n");
    const PreparedDefinition& d = def_for("Ensystec.ELPC", "x");
    auto custom = [&](std::uint8_t ep, std::uint16_t attr, std::uint8_t type, std::uint8_t v) {
        return dispatch(d, 0x6604, ep, Report(0x6666).u8(attr, type, v).span());
    };
    check(r_bool(custom(7, 0x6602, 0x10, 1), "input_1_leak_detect_7", true), "input_1_leak_detect_7");
    check(r_bool(custom(16, 0x6601, 0x10, 0), "input_10_wire_break_control_16", false), "input_10_wire_break_control_16");
    check(r_str(custom(12, 0x6607, 0x20, 2), "input_6_config_12", "meter"), "input_6_config_12");
    check(r_bool(custom(17, 0x6601, 0x10, 1), "channel_1_connection_control_17", true), "channel_1_connection_control_17");
    check(r_bool(custom(20, 0x6602, 0x10, 1), "channel_4_leak_detect_20", true), "channel_4_leak_detect_20");
    check(r_bool(custom(26, 0x6612, 0x10, 1), "channel_10_battery_low_26", true), "channel_10_battery_low_26");
    const DispatchResult bl = custom(1, 0x6612, 0x10, 1);
    check(r_bool(bl, "battery_low_1", true) && !bl.merged.find("battery_low"), "battery_low_1");

    // Valves on endpoints 2 / 3: genOnOff positionPercent 0x6600, electricValveConnection 0x6601 (manu 0x6666).
    const DispatchResult v2 = dispatch(d, 0x0006, 2, Report(0x6666).u8(0x6600, 0x20, 40).u8(0x6601, 0x10, 1).span());
    check(r_float(v2, "position_percent_2") == 40 && r_bool(v2, "electric_valve_connection_out1_2", true),
          "valve OUT1 on endpoint 2");
    check(r_bool(dispatch(d, 0x0006, 3, Report(0x6666).u8(0x6601, 0x10, 0).span()), "electric_valve_connection_out2_3",
                 false), "valve OUT2 on endpoint 3");

    // m.iasZoneAlarm({zoneType: "water_leak", zoneAttributes: ["alarm_1"]}): `water_leak` only, bare.
    const std::uint8_t zone[] = {0x09, 0x0A, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00};
    const DispatchResult z = dispatch(d, 0x0500, 1, zone);
    check(r_bool(z, "water_leak", true) && !z.merged.find("tamper") && !z.merged.find("battery_low") &&
          !z.merged.find("battery_low_1"), "water_leak alone");
    // m.enumLookup power: genBasic powerSource, bare.
    check(r_str(dispatch(d, 0x0000, 1, Report().u8(0x0007, 0x30, 1).span()), "power", "mains (single phase)"),
          "power (powerSource)");

    // Water meters on endpoints 7-16: currentSummDelivered x multiplier / divisor.
    const DispatchResult m = dispatch(d, 0x0702, 8, Report().raw(0x0302, 0x22, {0xE8, 0x03, 0x00})
        .raw(0x0301, 0x22, {0x01, 0x00, 0x00}).raw(0x0000, 0x25, {0x40, 0xE2, 0x01, 0x00, 0x00, 0x00}).span());
    check(r_float(m, "input_2_divisor_8") == 1000 && r_float(m, "input_2_multiplier_8") == 1 &&
          approx(r_float(m, "input_2_water_meter_8"), 123.456f, 0.001f), "input_2 water meter");
    check(r_float(dispatch(d, 0x0702, 16, Report().raw(0x0000, 0x25, {0x07, 0, 0, 0, 0, 0}).span()),
                  "input_10_water_meter_16") == 7, "input_10 water meter without divisor");

    // Writes: the adapter strips the endpoint suffix and sends to that endpoint.
    check(is_write(encode(d, "input_3_config", str("sensor")), 0x6604, 0x6607, 0x20, 1, 0x6666), "input_3_config write");
    RuntimeContext ctx{};
    const Encoded dv = encode(d, "input_1_divisor", num(1000), &ctx);
    check(is_write(dv, 0x0702, 0x0302, 0x22, 1000) && ctx.read_back.count == 1 && ctx.read_back.cluster[0] == 0x0702 &&
          ctx.read_back.attr[0] == 0x0000, "input_1_divisor write + read-back");
    check(is_write(encode(d, "input_4_multiplier", num(3)), 0x0702, 0x0301, 0x22, 3), "input_4_multiplier write");
    check(!encode(d, "input_4_multiplier", num(16777216)).ok && !encode(d, "input_4_divisor", num(0)).ok,
          "divisor / multiplier range");
    const Encoded wm = encode(d, "input_9_water_meter", num(0x010203040506ull));
    const std::vector<std::uint8_t> wm_tail{0x00, 0x00, 0x25, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
    check(wm.ok && wm.cluster == 0x0702 && wm.frame.size() == 12 && wm.frame[2] == 0x02 &&
          std::equal(wm_tail.begin(), wm_tail.end(), wm.frame.begin() + 3), "water meter write (uint48)");
    const Encoded ar = encode(d, "alarm_reset", str("reset"));
    const std::vector<std::uint8_t> reset{0x15, 0x66, 0x66, 0x00, 0x00};
    check(ar.ok && ar.cluster == 0x6604 && ar.frame == reset, "alarm_reset command");
    const Encoded fo = encode(d, "force_open", str("Force open"));
    check(fo.ok && fo.cluster == 0x0006 && fo.frame.size() == 3 && fo.frame[2] == 0x01, "force_open (genOnOff on)");

    // Configure: binds where z2m reports (optional: z2m finds the endpoints at run time).
    const BindingSpec* b17 = find_bind(d, 17, 0x6604);
    const BindingSpec* b9 = find_bind(d, 9, 0x0702);
    const ReportingSpec* r9 = find_report(d, 9, 0x0702, 0x0000);
    const ReportingSpec* r7 = find_report(d, 7, 0x6604, 0x6602);
    const ReportingSpec* r1 = find_report(d, 1, 0x6604, 0x6612);
    check(bind_optional(d, b17) && bind_optional(d, b9) && !bind_optional(d, find_bind(d, 1, 0x0006)) && r9 &&
          r9->attr_type == 0x25 && r9->min_interval == 5 && r9->max_interval == 3600 && r7 &&
          r7->manufacturer_code == 0x6666 && r7->max_interval == 65000 && r1 && (r1->flags & kReportFlagOptional),
          "Ensystec configure");
}

// ── W2-T1 fix round 1 ───────────────────────────────────────────────

void w2_t1_fix1() {
    std::printf("W2-T1 fix 1: level WithOnOff commands, optional rows, Ensystec meter scale\n");
    // I3: z2m command_move_to_level / command_move / command_step take the WithOnOff types too.
    const PreparedDefinition& zga = def_for("ZGA003", "x");
    const std::uint8_t move_on[] = {0x01, 0x0A, 0x05, 0x00, 0x32};         // moveWithOnOff up, rate 50
    const DispatchResult mv = dispatch(zga, 0x0008, 3, move_on);
    check(std::strcmp(r_action(mv), "brightness_move_up_3") == 0 && r_float(mv, "action_rate") == 50,
          "ZGA003 moveWithOnOff -> brightness_move_up_3");
    const std::uint8_t mtl_on[] = {0x01, 0x0A, 0x04, 0x80, 0x0A, 0x00};    // moveToLevelWithOnOff 128
    check(std::strcmp(r_action(dispatch(zga, 0x0008, 4, mtl_on)), "brightness_move_to_level_4") == 0,
          "ZGA003 moveToLevelWithOnOff -> brightness_move_to_level_4");
    const std::uint8_t step_on[] = {0x01, 0x0A, 0x06, 0x01, 0x20, 0x0A, 0x00};  // stepWithOnOff down 32
    check(std::strcmp(r_action(dispatch(zga, 0x0008, 4, step_on)), "brightness_step_down_4") == 0,
          "ZGA003 stepWithOnOff -> brightness_step_down_4");

    // I2: m.iasZoneAlarm without zoneStatusReporting binds nothing; Ensystec's mandatory binds
    // are m.onOff's genOnOff on 1-3 only.
    const PreparedDefinition& ens = def_for("Ensystec.ELPC", "x");
    const std::size_t mandatory = ens.bindings_count - ens.bindings_optional_count;
    bool onoff_only = mandatory == 3;
    for (std::size_t i = 0; i < mandatory; ++i) onoff_only = onoff_only && ens.bindings[i].cluster_id == 0x0006;
    check(onoff_only && !has_bind(ens, 1, 0x0500), "Ensystec mandatory binds = genOnOff 1-3, no ssIasZone");

    // Z6: one definition for Z601-Z604; the center / right rows must not abort a smaller variant.
    const PreparedDefinition& z6 = def_for("Z601", "x");
    const ReportingSpec* r1 = find_report(z6, 1, 0x0006, 0x0000);
    const ReportingSpec* r2 = find_report(z6, 2, 0x0006, 0x0000);
    const ReportingSpec* r3 = find_report(z6, 3, 0x0006, 0x0000);
    check(r1 && !(r1->flags & kReportFlagOptional) && !bind_optional(z6, find_bind(z6, 1, 0x0006)) &&
          r2 && (r2->flags & kReportFlagOptional) && bind_optional(z6, find_bind(z6, 2, 0x0006)) &&
          r3 && (r3->flags & kReportFlagOptional) && bind_optional(z6, find_bind(z6, 3, 0x0006)),
          "Z6 endpoints 2 / 3 optional, 1 mandatory");

    // I1: the meter scale lives in the device's runtime state, not in a shadow key: a later
    // currentSummDelivered-only report (no state_text at all) is scaled by the divisor seen before.
    RuntimeStore<2> store{};
    auto with_store = [&]() -> RuntimeContext& {
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<2>::get; c.device_index = 1;
        return c;
    };
    dispatch_in(with_store(), ens, 0x0702, 8, Report().raw(0x0302, 0x22, {0xE8, 0x03, 0x00})
        .raw(0x0301, 0x22, {0x02, 0x00, 0x00}).span());
    const DispatchResult later = dispatch_in(with_store(), ens, 0x0702, 8,
                                             Report().raw(0x0000, 0x25, {0x40, 0xE2, 0x01, 0, 0, 0}).span());
    check(approx(r_float(later, "input_2_water_meter_8"), 246.912f, 0.001f), "Ensystec meter keeps divisor / multiplier");
    // ... per input: input 3 (endpoint 9) has none and is scaled by 1.
    const DispatchResult other = dispatch_in(with_store(), ens, 0x0702, 9,
                                             Report().raw(0x0000, 0x25, {0x05, 0, 0, 0, 0, 0}).span());
    check(r_float(other, "input_3_water_meter_9") == 5, "Ensystec meter scale per input");
    // A divisor written through the hub holds for the read-back that follows (z2m globalStore.putValue).
    encode(ens, "input_4_divisor", num(100), &with_store());
    const DispatchResult rb = dispatch_in(with_store(), ens, 0x0702, 10,
                                          Report().raw(0x0000, 0x25, {0xE8, 0x03, 0, 0, 0, 0}).span());
    check(r_float(rb, "input_4_water_meter_10") == 10, "Ensystec divisor write kept for the read-back");
}

// ── W2-T2: multi-endpoint devices, vendors Ewelink … Lupus ─────────

bool report_is(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster, std::uint16_t attr,
               std::uint8_t type, std::uint16_t min, std::uint16_t max, std::uint32_t change) {
    const ReportingSpec* r = find_report(d, ep, cluster, attr);
    return r && r->attr_type == type && r->min_interval == min && r->max_interval == max &&
           r->reportable_change == change;
}
// A cluster-specific command frame [0x11 tsn cmd payload…] from a to_zigbee converter.
bool is_cmd(const Encoded& e, std::uint16_t cluster, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload) {
    if (!e.ok || e.cluster != cluster || e.frame.size() != 3 + payload.size() || e.frame[2] != cmd) return false;
    return std::equal(payload.begin(), payload.end(), e.frame.begin() + 3);
}

// Every expose of the z2m oracle, per model (identify left out: round-level class).
const Row kRowsT2[] = {
    {"ZB-SW05", "x", "ZB-SW05", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}, {"power_on_behavior_l5", SS}}},
    {"E220-KR3N0Z0-HA", "x", "ECW-100-A03", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS},
        {"power_on_behavior_top", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_bottom", SS}}},
    {"FB56+ZSW1HKJ2.2", "x", "SLS301ZB_2", {{"state_left", SS}, {"state_right", SS}, {"power_on_behavior_left", SS},
        {"power_on_behavior_right", SS}}},
    {"FB56+ZSW1IKJ1.1", "x", "SLS301ZB_3", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}}},
    {"FB56+CUR18SB2.0", "x", "TCUR218W-V1", {{"state_top", SS}, {"position_top", SS}, {"tilt_top", SS},
        {"state_bottom", SS}, {"position_bottom", SS}, {"tilt_bottom", SS}}},
    {"FZB56+ZSW2FYM1.1", "x", "TZSW22FW-L4", {{"state_top", SS}, {"state_bottom", SS}, {"power_on_behavior_top", SS},
        {"power_on_behavior_bottom", SS}}},
    {"GWA1522_Actuator_2_CH", "x", "GWA1522", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"HA-ZM12/24-4K", "x", "HA-ZM12/24-4K", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"state_l3", SS}, {"brightness_l3", SS}, {"state_l4", SS}, {"brightness_l4", SS},
        {"effect_l1", W}, {"effect_l2", W}, {"effect_l3", W}, {"effect_l4", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}}},
    {"HA-ZM12mw2-4K", "x", "HA-ZM12mw2-4K", {{"state_l1", SS}, {"brightness_l1", SS}, {"color_temp_l1", SS},
        {"color_temp_startup_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"color_temp_l2", SS},
        {"color_temp_startup_l2", SS}, {"state_l3", SS}, {"brightness_l3", SS}, {"color_temp_l3", SS},
        {"color_temp_startup_l3", SS}, {"state_l4", SS}, {"brightness_l4", SS}, {"color_temp_l4", SS},
        {"color_temp_startup_l4", SS}, {"effect_l1", W}, {"effect_l2", W}, {"effect_l3", W}, {"effect_l4", W},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}}},
    {"AGGE Zigbee 2 gang smart push dimmer", "x", "2619839", {{"state_l1", SS}, {"brightness_l1", SS},
        {"state_l2", SS}, {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"HS2SW3A-EF-3.0", "HEIMAN", "HS2SW3A/HS2SW3A-N", {{"state_left", SS}, {"state_center", SS},
        {"state_right", SS}, {"device_temperature", S}}},
    {"HejSW03", "x", "GLSK3ZB-1713", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"00500c35", "x", "U86K31ND6", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}}},
    {"HY0157", "x", "U86Z223A10-ZJU01(GD)", {{"state_l1", SS}, {"state_l2", SS}, {"power", S}, {"current", S},
        {"voltage", S}, {"energy", S}}},
    {"DimmerSwitch-2Gang-ZB3.0", "x", "D086-ZG", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"TOFSMYGGA plug outdoor", "x", "E2435-NA", {{"state_1", SS}, {"state_2", SS}, {"power_on_behavior_1", SS},
        {"power_on_behavior_2", SS}}},
    {"TS011F", "_TZ3000_jak16dll", "07752L", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS},
        {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"3AFE292000068622", "x", "KK-LP-Q02D", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"3AFE292000068623", "x", "KK-LP-Q03D", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
    {"HK-LN-SOCKET-A", "x", "9134", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}, {"power_on_behavior_l5", SS}}},
    {" NLIS - Double light switch", "x", "067772", {{"led_in_dark", SS}, {"led_if_on", SS}, {"state_left", SS},
        {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}}},
    {"NLIS - Triple light switch", "x", "281506", {{"led_in_dark", SS}, {"led_if_on", SS}, {"state_right", SS},
        {"state_center", SS}, {"state_left", SS}, {"power_on_behavior_right", SS}, {"power_on_behavior_center", SS},
        {"power_on_behavior_left", SS}}},
    {"JZ-ZB-002", "x", "JZ-ZB-002", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"JZ-ZB-003", "x", "JZ-ZB-003", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
    {"TS011F", "_TZ3210_c7nc9w3c", "WP30-EU", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power", S},
        {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}}},
    {"JZ-ZB-005", "x", "WP33-EU/WP34-EU", {{"power_on_behavior", SS}, {"state_l1", SS}, {"state_l2", SS},
        {"state_l3", SS}, {"state_l4", SS}, {"state_l5", SS}}},
    {"TS011F", "_TZ3000_wzauvbcs", "HG06338", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior", SS}}},
    {"TI0001-switch-2gang", "x", "TI0001-switch-2gang", {{"state_left", SS}, {"state_right", SS}}},
    {"TS110F", "_TZ3000_92chsky7", "QS-Zigbee-D02-TRIAC-2C-L", {{"state_l1", SS}, {"brightness_l1", SS},
        {"state_l2", SS}, {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"TS130F", "_TZ3000_j1xl73iw", "TS130F_dual", {{"moving_left", S}, {"moving_right", S},
        {"calibration_time_left", SS}, {"calibration_time_right", SS}, {"state_left", SS}, {"position_left", SS},
        {"calibration_left", SS}, {"motor_reversal_left", SS}, {"state_right", SS}, {"position_right", SS},
        {"calibration_right", SS}, {"motor_reversal_right", SS}, {"switch_type", SS}}},
    {"PRS3CH2_00.00.05.10TC", "x", "12127", {{"state_l1", SS}, {"state_l2", SS}}},
};

void w2_t2_exposes() {
    std::printf("W2-T2 exposes as the z2m oracle\n");
    check_exposes(kRowsT2);
    // Bounds and options as z2m declares them.
    const Expose* ct = find_expose(def_for("HA-ZM12mw2-4K", "x"), "color_temp_startup_l3");
    check(ct && ct->value_min == 160 && ct->value_max == 450, "HA-ZM12mw2-4K color_temp_startup range 160-450");
    const Expose* ct1 = find_expose(def_for("HA-ZM12mw2-4K", "x"), "color_temp_l1");
    check(ct1 && ct1->value_min == 160 && ct1->value_max == 450, "HA-ZM12mw2-4K color_temp range 160-450");
    const Expose* fx = find_expose(def_for("TS110F", "_TZ3000_92chsky7"), "effect_l2");
    check(fx && has_option(fx, "blink") && has_option(fx, "stop_effect"), "QS-Zigbee-D02 effect options");
    const Expose* cal = find_expose(def_for("TS130F", "_TZ3000_j1xl73iw"), "calibration_time_left");
    check(cal && cal->value_min == 0 && cal->value_max == 500 && cal->unit && std::strcmp(cal->unit, "s") == 0,
          "TS130F_dual calibration_time 0-500 s");
    const Expose* st = find_expose(def_for("TS130F", "_TZ3000_j1xl73iw"), "switch_type");
    check(st && has_option(st, "momentary") && has_option(st, "toggle"), "TS130F_dual switch_type options");
    const Expose* cov = find_expose(def_for("FB56+CUR18SB2.0", "x"), "state_bottom");
    check(cov && cov->type == ExposeType::Enum && has_option(cov, "OPEN") && has_option(cov, "STOP"),
          "TCUR218W-V1 cover state enum");
    const Expose* pom = find_expose(def_for("TS011F", "_TZ3000_jak16dll"), "power_outage_memory");
    check(pom && has_option(pom, "restore") && !has_option(pom, "previous"), "07752L power_outage_memory options");
    const Expose* im = find_expose(def_for("TS011F", "_TZ3000_jak16dll"), "indicator_mode");
    check(im && has_option(im, "off/on") && has_option(im, "on"), "07752L indicator_mode options");
    const Expose* pob = find_expose(def_for("TS011F", "_TZ3000_wzauvbcs"), "power_on_behavior");
    check(pob && has_option(pob, "previous") && !has_option(pob, "toggle"), "HG06338 power_on_behavior options");
}

const Chan kStatesT2[] = {
    {"ZB-SW05", "x", 5, "state_l5"}, {"E220-KR3N0Z0-HA", "x", 2, "state_center"},
    {"FB56+ZSW1HKJ2.2", "x", 17, "state_right"}, {"FB56+ZSW1IKJ2.2", "x", 17, "state_center"},
    {"FZB56+ZSW2FYM1.1", "x", 17, "state_bottom"}, {"GWA1522_Actuator_2_CH", "x", 2, "state_l2"},
    {"HA-ZM12/24-4K", "x", 3, "state_l3"}, {"HA-ZM12mw2-4K", "x", 4, "state_l4"},
    {"AGGE Zigbee 2 gang smart push dimmer", "x", 2, "state_l2"}, {"HS2SW3A-N", "x", 2, "state_center"},
    {"HejSW03", "x", 2, "state_center"}, {"00500c35", "x", 3, "state_right"}, {"HY0157", "x", 2, "state_l2"},
    {"DimmerSwitch-2Gang-ZB3.0", "x", 2, "state_l2"}, {"TOFSMYGGA plug outdoor", "x", 2, "state_2"},
    {"TS011F", "_TZ3000_jak16dll", 2, "state_l2"}, {"3AFE292000068622", "x", 2, "state_l2"},
    {"3AFE292000068623", "x", 3, "state_l3"}, {"HK-LN-SOCKET-EU-5", "x", 5, "state_l5"},
    {" NLIS - Double light switch", "x", 2, "state_left"}, {"NLIS - Triple light switch", "x", 2, "state_center"},
    {"JZ-ZB-002", "x", 2, "state_l2"}, {"JZ-ZB-003", "x", 3, "state_l3"}, {"TS011F", "_TZ3000_c7nc9w3c", 3, "state_l3"},
    {"E220-KR5N0Z0-HA", "x", 5, "state_l5"}, {"TS011F", "_TZ3000_vmpbygs5", 3, "state_l3"},
    {"TS110F", "_TZ3000_92chsky7", 2, "state_l2"}, {"PRS3CH2_00.00.05.12TC", "x", 2, "state_l2"},
};

void w2_t2_states() {
    std::printf("W2-T2 per-channel state\n");
    check_states(kStatesT2);
}

const Chan kPowerOnT2[] = {
    {"ZB-SW05", "x", 5, "power_on_behavior_l5"}, {"E220-KR3N0Z0-HA", "x", 3, "power_on_behavior_bottom"},
    {"FB56+ZSW1HKJ1.1", "x", 16, "power_on_behavior_left"}, {"FB56+ZSW1IKJ2.2", "x", 18, "power_on_behavior_right"},
    {"FZB56+ZSW2FYM1.1", "x", 16, "power_on_behavior_top"}, {"GWA1522_Actuator_2_CH", "x", 1, "power_on_behavior_l1"},
    {"HA-ZM12/24-4K", "x", 4, "power_on_behavior_l4"}, {"HA-ZM12mw2-4K", "x", 2, "power_on_behavior_l2"},
    {"AGGE Zigbee 2 gang smart push dimmer", "x", 1, "power_on_behavior_l1"},
    {"00500c35", "x", 2, "power_on_behavior_center"}, {"DimmerSwitch-2Gang-ZB3.0", "x", 2, "power_on_behavior_l2"},
    {"TOFSMYGGA plug outdoor", "x", 1, "power_on_behavior_1"}, {"3AFE292000068622", "x", 1, "power_on_behavior_l1"},
    {"3AFE292000068623", "x", 2, "power_on_behavior_l2"}, {"HK-LN-SOCKET-A", "x", 4, "power_on_behavior_l4"},
    {" NLIS - Double light switch", "x", 1, "power_on_behavior_right"},
    {"NLIS - Triple light switch", "x", 3, "power_on_behavior_left"}, {"JZ-ZB-002", "x", 2, "power_on_behavior_l2"},
    {"JZ-ZB-003", "x", 3, "power_on_behavior_l3"}, {"TS110F", "_TZ3000_92chsky7", 1, "power_on_behavior_l1"},
};

void w2_t2_power_on_behavior() {
    std::printf("W2-T2 power_on_behavior per channel\n");
    check_power_on(kPowerOnT2);
}

// m.onOff (configureReporting default true) / m.light({configureReporting: true}) / explicit
// configure: genOnOff bound and onOff reported {0, 65000, 1} on every channel endpoint.
const Cfg kOnOffCfgT2[] = {
    {"E220-KR3N0Z0-HA", "x", {1, 2, 3}}, {"FB56+ZSW1HKJ2.2", "x", {16, 17}}, {"FB56+ZSW1IKJ2.2", "x", {16, 17, 18}},
    {"FZB56+ZSW2FYM1.1", "x", {16, 17}}, {"GWA1522_Actuator_2_CH", "x", {1, 2}},
    {"AGGE Zigbee 2 gang smart push dimmer", "x", {1, 2}}, {"00500c35", "x", {1, 2, 3}},
    {"DimmerSwitch-2Gang-ZB3.0", "x", {1, 2}}, {"TOFSMYGGA plug outdoor", "x", {1, 2}},
    {"3AFE292000068622", "x", {1, 2}}, {"3AFE292000068623", "x", {1, 2, 3}}, {"HK-LN-SOCKET-A", "x", {1, 2, 3, 4, 5}},
    {" NLIS - Double light switch", "x", {1, 2}}, {"NLIS - Triple light switch", "x", {1, 2, 3}},
    {"JZ-ZB-002", "x", {1, 2}}, {"JZ-ZB-003", "x", {1, 2, 3}}, {"JZ-ZB-005", "x", {1, 2, 3, 4, 5}},
    {"TS110F", "_TZ3000_92chsky7", {1, 2}}, {"PRS3CH2_00.00.05.10TC", "x", {1, 2}},
};

void w2_t2_configure() {
    std::printf("W2-T2 configure\n");
    for (const Cfg& c : kOnOffCfgT2) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff bind + report"); }
    }
    // m.light configureReporting: currentLevel {5 s, MAX, 1} with genLevelCtrl bound.
    for (const char* zm : {"AGGE Zigbee 2 gang smart push dimmer", "DimmerSwitch-2Gang-ZB3.0", "TS110F"}) {
        const PreparedDefinition& d = def_for(zm, std::strcmp(zm, "TS110F") == 0 ? "_TZ3000_92chsky7" : "x");
        for (std::uint8_t ep : {1, 2})
            if (!has_bind(d, ep, 0x0008) || !report_is(d, ep, 0x0008, 0x0000, 0x20, 5, 65000, 1)) {
                std::printf("  %s ep %u\n", zm, ep);
                check(false, "currentLevel bind + report");
            }
    }
    // Feibit switches live on endpoints 16-18: no bind on an endpoint 1 they have not got.
    for (const char* zm : {"FB56+ZSW1HKJ2.2", "FB56+ZSW1IKJ2.2", "FZB56+ZSW2FYM1.1"})
        check(!has_bind(def_for(zm, "x"), 1, 0x0006), "Feibit switch no bind on endpoint 1");
    // z2m binds no manuSpecificLegrandDevices cluster (cluster_fc01 decodes read responses).
    check(!has_bind(def_for(" NLIS - Double light switch", "x"), 1, 0xFC01) &&
          !has_bind(def_for("NLIS - Triple light switch", "x"), 1, 0xFC01), "Legrand no 0xFC01 bind");
    // Livolo works on endpoint 6 and z2m binds nothing.
    const PreparedDefinition& liv = def_for("TI0001-switch-2gang", "x");
    check(liv.bindings_count == 0 && liv.default_endpoint == 6, "Livolo 2-gang: no binds, endpoint 6");
    // WP33-EU / WP34-EU: one definition over several products, endpoints 2-5 optional.
    const PreparedDefinition& wp33 = def_for("JZ-ZB-005", "x");
    const ReportingSpec* w1 = find_report(wp33, 1, 0x0006, 0x0000);
    const ReportingSpec* w5 = find_report(wp33, 5, 0x0006, 0x0000);
    check(w1 && !(w1->flags & kReportFlagOptional) && !bind_optional(wp33, find_bind(wp33, 1, 0x0006)) &&
          w5 && (w5->flags & kReportFlagOptional) && bind_optional(wp33, find_bind(wp33, 5, 0x0006)),
          "WP33-EU endpoint 1 mandatory, 5 optional");
    check(has_magic_packet(wp33), "WP33-EU magic packet");
    // HS2SW3A: genOnOff on 1-3, genDeviceTempCfg on 1, deviceTemperature {300, 3600, 1}.
    const PreparedDefinition& hs = def_for("HS2SW3A-EF-3.0", "HEIMAN");
    check(has_bind(hs, 1, 0x0006) && has_bind(hs, 2, 0x0006) && has_bind(hs, 3, 0x0006) && has_bind(hs, 1, 0x0002) &&
          report_is(hs, 1, 0x0002, 0x0000, 0x29, 300, 3600, 1), "HS2SW3A binds + deviceTemperature report");
    // m.windowCovering: lift + tilt reported {1 s, MAX, 1} on both tracks.
    const PreparedDefinition& cur = def_for("FB56+CUR18SB2.0", "x");
    for (std::uint8_t ep : {14, 15})
        check(has_bind(cur, ep, 0x0102) && report_is(cur, ep, 0x0102, 0x0008, 0x20, 1, 65000, 1) &&
              report_is(cur, ep, 0x0102, 0x0009, 0x20, 1, 65000, 1), "TCUR218W-V1 lift / tilt reports");
}

// Tuya modules: tuyaOnOff settings, the TS011F meter divisors, configure.
void w2_t2_tuya() {
    std::printf("W2-T2 Tuya plugs and switches\n");
    // Immax 07752L — tuyaOnOff({powerOutageMemory, indicatorMode, childLock, electricalMeasurements}).
    const PreparedDefinition& im = def_for("TS011F", "_TZ3000_jak16dll");
    const DispatchResult s = dispatch(im, 0x0006, 1, Report().u8(0x8002, 0x30, 2).u8(0x8001, 0x30, 1)
                                                         .u8(0x8000, 0x10, 1).span());
    check(r_str(s, "power_outage_memory", "restore") && r_str(s, "indicator_mode", "off/on") &&
          r_bool(s, "child_lock", true), "07752L settings decoded bare");
    check(is_write(encode(im, "power_outage_memory", str("restore")), 0x0006, 0x8002, 0x30, 2),
          "07752L power_outage_memory write");
    check(is_write(encode(im, "indicator_mode", str("on")), 0x0006, 0x8001, 0x30, 3), "07752L indicator_mode write");
    check(is_write(encode(im, "child_lock", str("LOCK")), 0x0006, 0x8000, 0x10, 1), "07752L child_lock write");
    // configure saves acCurrentDivisor 1000 and seMetering divisor 100.
    const DispatchResult el = dispatch(im, 0x0B04, 1, Report().u16(0x0505, 0x21, 231).u16(0x0508, 0x21, 1234)
                                                          .u16(0x050B, 0x29, 150).span());
    check(approx(r_float(el, "voltage"), 231) && approx(r_float(el, "current"), 1.234f, 0.0005f) &&
          approx(r_float(el, "power"), 150), "07752L voltage / current / power bare, current / 1000");
    const DispatchResult en = dispatch(im, 0x0702, 1, Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span());
    check(approx(r_float(en, "energy"), 123.45f, 0.001f), "07752L energy / 100");
    check(has_bind(im, 1, 0x0006) && has_bind(im, 1, 0x0B04) && has_bind(im, 1, 0x0702) &&
          report_is(im, 1, 0x0B04, 0x0505, 0x21, 5, 3600, 5) && report_is(im, 1, 0x0B04, 0x0508, 0x21, 5, 3600, 50) &&
          report_is(im, 1, 0x0B04, 0x050B, 0x29, 5, 3600, 10) && report_is(im, 1, 0x0702, 0x0000, 0x25, 5, 3600, 257) &&
          has_magic_packet(im), "07752L configure");

    // LELLKI WP30-EU — power_outage_memory, meter on endpoint 1, electricityMeasurementPoll.
    const PreparedDefinition& wp30 = def_for("TS011F", "_TZ3000_c7nc9w3c");
    check(r_str(dispatch(wp30, 0x0006, 1, Report().u8(0x8002, 0x30, 0).span()), "power_outage_memory", "off"),
          "WP30-EU power_outage_memory bare");
    check(is_write(encode(wp30, "power_outage_memory", str("on")), 0x0006, 0x8002, 0x30, 1),
          "WP30-EU power_outage_memory write");
    check(approx(r_float(dispatch(wp30, 0x0B04, 1, Report().u16(0x0508, 0x21, 500).span()), "current"), 0.5f),
          "WP30-EU current / 1000");
    check(approx(r_float(dispatch(wp30, 0x0702, 1, Report().raw(0x0000, 0x25, {0xE8, 0x03, 0, 0, 0, 0}).span()),
                         "energy"), 10), "WP30-EU energy / 100");
    bool wp30_ok = has_magic_packet(wp30) && wp30.meter_poll == kMeterPollElectrical &&
                   !has_bind(wp30, 1, 0x0702) && !has_bind(wp30, 1, 0x0B04);
    for (std::uint8_t ep : {1, 2, 3}) wp30_ok = wp30_ok && onoff_configured(wp30, ep, 3600, 0);
    check(wp30_ok, "WP30-EU configure: genOnOff 1-3, onOff {0, 3600, 0}, poll, no meter binds");

    // LELLKI WP33-EU / WP34-EU — tuya power_on_behavior_2 (manuSpecificTuya3 0xD010), exposed bare.
    const PreparedDefinition& wp33 = def_for("JZ-ZB-005", "x");
    check(r_str(dispatch(wp33, 0xE001, 1, Report().u8(0xD010, 0x30, 2).span()), "power_on_behavior", "previous"),
          "WP33-EU power_on_behavior bare");
    check(is_write(encode(wp33, "power_on_behavior", str("on")), 0xE001, 0xD010, 0x30, 1),
          "WP33-EU power_on_behavior write");

    // Lidl HG06338 — tuyaOnOff default power_on_behavior_1 (genOnOff 0x8002), exposed bare.
    const PreparedDefinition& hg = def_for("TS011F", "_TZ3000_1obwwnmq");
    check(r_str(dispatch(hg, 0x0006, 2, Report().u8(0x8002, 0x30, 0).span()), "power_on_behavior", "off"),
          "HG06338 power_on_behavior bare");
    check(is_write(encode(hg, "power_on_behavior", str("previous")), 0x0006, 0x8002, 0x30, 2),
          "HG06338 power_on_behavior write");
    check(has_magic_packet(hg) && has_bind(hg, 1, 0x0006) && has_bind(hg, 2, 0x0006) && has_bind(hg, 3, 0x0006),
          "HG06338 configure");

    // Honyar U86Z223A10-ZJU01(GD) — meter on endpoint 1 with z2m's saved divisors.
    const PreparedDefinition& hy = def_for("HY0157", "x");
    const DispatchResult he = dispatch(hy, 0x0B04, 1, Report().u16(0x0505, 0x21, 2301).u16(0x0508, 0x21, 1234)
                                                          .u16(0x050B, 0x29, 1500).span());
    check(approx(r_float(he, "voltage"), 230.1f) && approx(r_float(he, "current"), 1.234f, 0.0005f) &&
          approx(r_float(he, "power"), 150), "HY0157 voltage / 10, current / 1000, power / 10, bare");
    check(approx(r_float(dispatch(hy, 0x0702, 1, Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span()),
                         "energy"), 12.345f, 0.001f), "HY0157 energy / 1000");
    check(has_magic_packet(hy) && has_bind(hy, 1, 0x0006) && has_bind(hy, 1, 0x0B04) && has_bind(hy, 1, 0x0702) &&
          has_bind(hy, 2, 0x0006) && report_is(hy, 1, 0x0B04, 0x050B, 0x29, 10, 3600, 10) &&
          report_is(hy, 1, 0x0B04, 0x0508, 0x21, 10, 3600, 50) && report_is(hy, 1, 0x0B04, 0x0505, 0x21, 10, 3600, 10) &&
          report_is(hy, 1, 0x0702, 0x0000, 0x25, 10, 3600, 257), "HY0157 configure");
}

// fz.cover_position_tilt / tz.cover_state + tz.cover_position_tilt: z2m position = 100 - lift %,
// state CLOSE at lift 100; with meta.coverInverted (TS130F_dual) position = lift %, CLOSE at 0.
void w2_t2_covers() {
    std::printf("W2-T2 covers\n");
    const PreparedDefinition& cur = def_for("FB56+CUR18SB2.0", "x");
    const DispatchResult top = dispatch(cur, 0x0102, 15, Report().u8(0x0008, 0x20, 30).span());
    check(r_float(top, "position_top") == 70 && r_str(top, "state_top", "OPEN"), "TCUR218W-V1 position_top / state_top");
    const DispatchResult shut = dispatch(cur, 0x0102, 14, Report().u8(0x0008, 0x20, 100).u8(0x0009, 0x20, 20).span());
    check(r_float(shut, "position_bottom") == 0 && r_str(shut, "state_bottom", "CLOSE") &&
          r_float(shut, "tilt_bottom") == 80, "TCUR218W-V1 bottom closed, tilt_bottom");
    check(is_cmd(encode(cur, "position", num(30)), 0x0102, 0x05, {70}), "TCUR218W-V1 position write inverted");
    check(is_cmd(encode(cur, "tilt", num(25)), 0x0102, 0x08, {75}), "TCUR218W-V1 tilt write inverted");
    check(is_cmd(encode(cur, "state", str("STOP")), 0x0102, 0x02, {}), "TCUR218W-V1 state STOP");

    const PreparedDefinition& dual = def_for("TS130F", "_TZ3000_j1xl73iw");
    const DispatchResult l = dispatch(dual, 0x0102, 1, Report().u8(0x0008, 0x20, 0).span());
    check(r_float(l, "position_left") == 0 && r_str(l, "state_left", "CLOSE"), "TS130F_dual state_left CLOSE at 0");
    const DispatchResult r = dispatch(dual, 0x0102, 2, Report().u8(0x0008, 0x20, 40).span());
    check(r_float(r, "position_right") == 40 && r_str(r, "state_right", "OPEN"), "TS130F_dual state_right OPEN");
    // tuya.fz.cover_options: tuyaMovingState 0xF000, tuyaCalibration 0xF001 (0 = ON),
    // tuyaMotorReversal 0xF002 (1 = ON), moesCalibrationTime 0xF003 (/ 10); tuyaSwitchType 0x8000.
    const DispatchResult o = dispatch(dual, 0x0102, 1, Report().u8(0xF000, 0x30, 2).u8(0xF001, 0x30, 0)
                                                           .u8(0xF002, 0x30, 1).u16(0xF003, 0x21, 345)
                                                           .u8(0x8000, 0x30, 1).span());
    check(r_str(o, "moving_left", "DOWN") && r_bool(o, "calibration_left", true) &&
          r_bool(o, "motor_reversal_left", true) && approx(r_float(o, "calibration_time_left"), 34.5f) &&
          r_str(o, "switch_type", "toggle"), "TS130F_dual cover options + switch_type");
    check(r_bool(dispatch(dual, 0x0102, 2, Report().u8(0xF001, 0x30, 1).span()), "calibration_right", false),
          "TS130F_dual calibration OFF");
    check(is_write(encode(dual, "calibration", flag(true)), 0x0102, 0xF001, 0x30, 0) &&
          is_write(encode(dual, "calibration", str("OFF")), 0x0102, 0xF001, 0x30, 1), "TS130F_dual calibration write");
    check(is_write(encode(dual, "motor_reversal", str("ON")), 0x0102, 0xF002, 0x30, 1),
          "TS130F_dual motor_reversal write");
    check(is_write(encode(dual, "calibration_time", num(30)), 0x0102, 0xF003, 0x21, 300),
          "TS130F_dual calibration_time write");
    check(is_write(encode(dual, "switch_type", str("momentary")), 0x0102, 0x8000, 0x30, 0),
          "TS130F_dual switch_type write");
    check(is_cmd(encode(dual, "position", num(40)), 0x0102, 0x05, {40}), "TS130F_dual position write as given");
}

// m.light per channel: brightness, color temp, startup, effect; Heiman / Legrand / Livolo extras.
void w2_t2_misc() {
    std::printf("W2-T2 lights and the rest\n");
    const PreparedDefinition& ws = def_for("HA-ZM12mw2-4K", "x");
    check(r_float(dispatch(ws, 0x0300, 3, Report().u16(0x0007, 0x21, 300).span()), "color_temp_l3") == 300,
          "HA-ZM12mw2-4K color_temp_l3");
    check(r_float(dispatch(ws, 0x0300, 2, Report().u16(0x4010, 0x21, 250).span()), "color_temp_startup_l2") == 250,
          "HA-ZM12mw2-4K color_temp_startup_l2");
    check(is_write(encode(ws, "color_temp_startup", num(250)), 0x0300, 0x4010, 0x21, 250),
          "HA-ZM12mw2-4K color_temp_startup write");
    const PreparedDefinition& h4 = def_for("HA-ZM12/24-4K", "x");
    check(r_float(dispatch(h4, 0x0008, 2, Report().u8(0x0000, 0x20, 100).span()), "brightness_l2") == 100,
          "HA-ZM12/24-4K brightness_l2");
    for (const char* zm : {"HA-ZM12/24-4K", "AGGE Zigbee 2 gang smart push dimmer", "DimmerSwitch-2Gang-ZB3.0"})
        check(encode(def_for(zm, "x"), "effect", str("blink")).cluster == 0x0003, "light effect via genIdentify");
    // Heiman HS2SW3A: fz.device_temperature, global key.
    const DispatchResult dt = dispatch(def_for("HS2SW3A-EF-3.0", "HEIMAN"), 0x0002, 1,
                                       Report().u16(0x0000, 0x29, 35).span());
    check(r_float(dt, "device_temperature") == 35, "HS2SW3A device_temperature");
    // Legrand fzLegrand.binary_input_on_off: genBinaryInput presentValue -> state_<endpoint>.
    const DispatchResult bi = dispatch(def_for("NLIS - Triple light switch", "x"), 0x000F, 2,
                                       Report().u8(0x0055, 0x10, 1).span());
    check(r_bool(bi, "state_center", true), "281506 state_center from genBinaryInput");
    const DispatchResult bi2 = dispatch(def_for(" NLIS - Double light switch", "x"), 0x000F, 1,
                                        Report().u8(0x0055, 0x10, 0).span());
    check(r_bool(bi2, "state_right", false), "067772 state_right from genBinaryInput");
}

}  // namespace

int main() {
    std::printf("== SLS z2m parity, wave 2 ==\n");
    // W2-T1: multi-endpoint devices, vendors Aeotec … Ewelink.
    w2_t1_exposes();
    w2_t1_states();
    w2_t1_power_on_behavior();
    w2_t1_configure();
    w2_t1_tuya();
    w2_t1_candeo();
    w2_t1_actions();
    w2_t1_ptvo();
    w2_t1_develco_lights();
    w2_t1_ensystec();
    w2_t1_fix1();
    // W2-T2: multi-endpoint devices, vendors Ewelink … Lupus.
    w2_t2_exposes();
    w2_t2_states();
    w2_t2_power_on_behavior();
    w2_t2_configure();
    w2_t2_tuya();
    w2_t2_covers();
    w2_t2_misc();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
