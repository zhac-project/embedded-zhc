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

// HOMA1001 is several z2m definitions told apart by endpoints; the colour test names the RGBW one.
namespace zhc::devices::shenzhen_homa { extern const PreparedDefinition kDef_HOMA1001_RGBW; }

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
    // 12345 / 1000 = 12.345, published at z2m's default energy precision (2): 12.35 (D2).
    check(approx(r_float(dispatch(hy, 0x0702, 1, Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span()),
                         "energy"), 12.35f, 0.001f), "HY0157 energy / 1000");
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

// W2-T2 fix round 1 (review w2_t2-review.md).
void w2_t2_fix1() {
    std::printf("W2-T2 fix round 1\n");
    // M4: z2m fz.metering also publishes power = instantaneousDemand (0x0400, int24, kW) × multiplier /
    // divisor × 1000 with the configure-saved seMetering divisor (07752L / WP30-EU 100, HY0157 1000).
    struct Meter { const char* zm; const char* manu; float power; float energy; };
    for (const Meter& m : {Meter{"TS011F", "_TZ3000_jak16dll", 150, 123.45f}, Meter{"TS011F", "_TZ3000_c7nc9w3c", 150, 123.45f},
                           Meter{"HY0157", "x", 15, 12.35f}}) {   // 12.345 at z2m's precision 2 (D2)
        const DispatchResult r = dispatch(def_for(m.zm, m.manu), 0x0702, 1,
                                          Report().raw(0x0400, 0x2A, {0x0F, 0x00, 0x00})
                                                  .raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span());
        if (!approx(r_float(r, "power"), m.power) || !approx(r_float(r, "energy"), m.energy, 0.001f)) {
            std::printf("  %s/%s power %g energy %g\n", m.zm, m.manu, r_float(r, "power"), r_float(r, "energy"));
            check(false, "instantaneousDemand -> power (bare, scaled)");
        }
    }
    // z2m reads no instantaneousDemand: WP30-EU's poll stays electrical measurement only.
    check(def_for("TS011F", "_TZ3000_c7nc9w3c").meter_poll == kMeterPollElectrical, "WP30-EU poll unchanged");

    // M1: unknown percentages (> 100, 0xFF) publish nothing; a tilt-only report carries no state.
    const PreparedDefinition& cur = def_for("FB56+CUR18SB2.0", "x");
    const DispatchResult unk = dispatch(cur, 0x0102, 15, Report().u8(0x0008, 0x20, 0xFF).u8(0x0009, 0x20, 0xFF).span());
    check(!unk.merged.find("position_top") && !unk.merged.find("state_top") && !unk.merged.find("tilt_top"),
          "TCUR218W-V1 lift / tilt 0xFF dropped");
    const DispatchResult tilt = dispatch(cur, 0x0102, 14, Report().u8(0x0009, 0x20, 0).span());
    check(r_float(tilt, "tilt_bottom") == 100 && !tilt.merged.find("state_bottom"), "TCUR218W-V1 tilt-only: no state");
    const PreparedDefinition& dual = def_for("TS130F", "_TZ3000_j1xl73iw");
    const DispatchResult dunk = dispatch(dual, 0x0102, 1, Report().u8(0x0008, 0x20, 101).span());
    check(!dunk.merged.find("position_left") && !dunk.merged.find("state_left"), "TS130F_dual lift 101 dropped");
    const DispatchResult dtilt = dispatch(dual, 0x0102, 2, Report().u8(0x0009, 0x20, 30).span());
    check(r_float(dtilt, "tilt_right") == 30 && !dtilt.merged.find("state_right"), "TS130F_dual tilt-only: as is, no state");
    // tz.cover_state: OPEN upOpen 0x00, CLOSE downClose 0x01, STOP 0x02 (normal and coverInverted covers).
    for (const PreparedDefinition* d : {&cur, &dual})
        check(is_cmd(encode(*d, "state", str("OPEN")), 0x0102, 0x00, {}) &&
              is_cmd(encode(*d, "state", str("CLOSE")), 0x0102, 0x01, {}) &&
              is_cmd(encode(*d, "state", str("STOP")), 0x0102, 0x02, {}), "cover state OPEN / CLOSE / STOP");
}

// ── W2-T3: multi-endpoint devices, vendors Makegood … QA ────────────

// Every expose of the z2m oracle, per model (identify left out: round-level class;
// NFZB-2 inching_* and 046677585235 effect_* deferred, see the report; 552-721X2
// led_state_lN / led_sync_mode_lN writable since C6, encodes in test_channel_write.cpp).
const Row kRowsT3[] = {
    {"TS011F", "_TZ3000_dd8wwzcy", "MG-AUZG01", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS},
        {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS011F", "_TZ3210_bep7ccew", "MG-GPO01", {{"state_right", SS}, {"state_left", SS}, {"countdown_right", SS},
        {"countdown_left", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S},
        {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_qlmnxmac", "MG-GPO01", {{"state_right", SS}, {"state_left", SS}}},
    {"TS0013", "_TZ3000_khtlvdfc", "SSW03G", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"4512768", "x", "4512768", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power_l1", S}, {"power_l2", S}, {"voltage_l1", S}, {"voltage_l2", S},
        {"current_l1", S}, {"current_l2", S}, {"energy_l1", S}, {"energy_l2", S}}},
    {"Double connectable switch,10A", "x", "552-721X2", {{"state_l1", SS}, {"state_l2", SS}, {"operation_mode", SS},
        {"action_reporting", SS}, {"led_enable", SS}, {"led_color", SS}, {"led_state_l1", SS}, {"led_state_l2", SS},
        {"led_sync_mode_l1", SS}, {"led_sync_mode_l2", SS}, {"action", S}}},
    {"SIN-4-2-20", "x", "SIN-4-2-20", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"SIN-4-2-20_PRO", "x", "SIN-4-2-20_PRO", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"TS011F", "_TZ3210_6cmeijtd", "A11Z", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_type_button", SS},
        {"indicator_mode", SS}, {"child_lock", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
    {"TS0002", "_TZ3210_5ksufhqi", "NFZB-2", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS},
        {"countdown_l2", SS}, {"power_outage_memory", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"LXN59-2S7LX1.0", "x", "LXN59-2S7LX1.0", {{"state_left", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}}},
    {"LXN-3S27LX1.0", "x", "HGZB-43", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS},
        {"power_on_behavior_top", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_bottom", SS}}},
    {"LXN-4S27LX1.0", "x", "HGZB-4S", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}}},
    {"FB56+ZSW1IKJ2.5", "x", "HGZB-043", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS},
        {"power_on_behavior_top", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_bottom", SS}}},
    {"FB56+ZSW1HKJ1.7", "x", "HGZB-042", {{"state_top", SS}, {"state_bottom", SS}, {"power_on_behavior_top", SS},
        {"power_on_behavior_bottom", SS}}},
    {"FNB56-ZSW02LX2.0", "x", "HGZB-42", {{"state_top", SS}, {"state_bottom", SS}, {"power_on_behavior_top", SS},
        {"power_on_behavior_bottom", SS}}},
    {"FNB56-SKT1DHG1.4", "x", "MG-AUWS01", {{"state_left", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}}},
    {"LXN56-TS27LX1.2", "x", "LXN56-TS27LX1.2", {{"state_left", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}}},
    {"82c167c95ed746cdbd21d6817f72c593", "x", "RL804QZB", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
    {"396483ce8b3f4e0d8e9d79079a35a420", "x", "CM10ZW", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
    {"9ea4d5d8778d4f7089ac06a3969e784b", "x", "R20W2Z", {{"state_l1", SS}, {"state_l2", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}}},
    {"bbfed49c738948b989911f9f9f73d759", "x", "R30W3Z", {{"power_on_behavior", SS}, {"state_left", SS},
        {"state_center", SS}, {"state_right", SS}}},
    {"SLC631", "x", "SLC631", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"contact", S}}},
    // color_top / color_bottom (xy + hs) flattened as ZHAC does: color_x / color_y / hue / saturation.
    {"LCW004", "x", "046677585235", {{"state_top", SS}, {"brightness_top", SS}, {"color_temp_top", SS},
        {"color_temp_startup_top", SS}, {"color_x_top", SS}, {"color_y_top", SS}, {"hue_top", SS},
        {"saturation_top", SS}, {"state_bottom", SS}, {"brightness_bottom", SS}, {"color_temp_bottom", SS},
        {"color_temp_startup_bottom", SS}, {"color_x_bottom", SS}, {"color_y_bottom", SS}, {"hue_bottom", SS},
        {"saturation_bottom", SS}, {"power_on_behavior_top", SS}, {"power_on_behavior_bottom", SS}}},
    {"LOM013", "x", "929004296701", {{"state_l1", SS}, {"power_on_behavior_l1", SS}}},
    {"LPC-V1", "x", "LPC-V1", {{"water_leak_alarm_1", S}, {"water_leak_alarm_2", S}, {"tamper", S},
        {"battery_low", S}, {"state_2", SS}, {"state_3", SS}, {"state_4", SS}, {"state_5", SS}}},
    {"TS000F", "_TZ3210_a2erlvb8", "QARZ1DC", {{"state_l1", SS}, {"power_on_behavior", SS}}},
    {"TS0001", "_TZ3000_gtdswg8k", "QARZDC1LR", {{"state_l1", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0002", "_TZ3000_rfjctviq", "QARZ2LR", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS},
        {"switch_type", SS}}},
    {"TS0003", "_TZ3000_zeuulson", "QARZ3LR", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0004", "_TZ3000_wwtnshol", "QARZ4LR", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"state_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS110E", "_TZ3210_tkkb1ym8", "QADZ2", {{"power_on_behavior", SS}, {"switch_type", SS}, {"state_l1", SS},
        {"brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}}},
};

void w2_t3_exposes() {
    std::printf("W2-T3 exposes as the z2m oracle\n");
    check_exposes(kRowsT3);
    // Other ids z2m lists for the same models.
    for (const char* zm : {"FNB56-ZSW03LX2.0"})
        check(std::strcmp(def_for(zm, "x").model ? def_for(zm, "x").model : "", "HGZB-43") == 0, "HGZB-43 FNB56 id");
    const PreparedDefinition& hg42 = def_for("LXN-2S27LX1.0", "3A Smart Home DE");
    check(hg42.model && std::strcmp(hg42.model, "HGZB-42") == 0, "HGZB-42 fingerprint");
    // Options and bounds as z2m declares them.
    const Expose* bl = find_expose(def_for("TS0013", "_TZ3000_khtlvdfc"), "backlight_mode");
    check(bl && has_option(bl, "low") && has_option(bl, "high") && !has_option(bl, "inverted"),
          "SSW03G backlight_mode low / medium / high");
    const Expose* pob = find_expose(def_for("TS0013", "_TZ3000_khtlvdfc"), "power_on_behavior");
    check(pob && has_option(pob, "previous") && !has_option(pob, "toggle"), "SSW03G power_on_behavior options");
    const Expose* stb = find_expose(def_for("TS011F", "_TZ3210_6cmeijtd"), "switch_type_button");
    check(stb && has_option(stb, "release") && has_option(stb, "press"), "A11Z switch_type_button options");
    const Expose* cd = find_expose(def_for("TS011F", "_TZ3210_6cmeijtd"), "countdown_l3");
    check(cd && cd->value_max == 43200 && cd->unit && std::strcmp(cd->unit, "s") == 0, "A11Z countdown 0-43200 s");
    const Expose* nbl = find_expose(def_for("TS0002", "_TZ3210_5ksufhqi"), "backlight_mode");
    check(nbl && nbl->type == ExposeType::Binary, "NFZB-2 backlight_mode binary");
    const Expose* st = find_expose(def_for("TS0003", "_TZ3000_zeuulson"), "switch_type");
    check(st && has_option(st, "toggle") && has_option(st, "state") && has_option(st, "momentary"),
          "QARZ3LR switch_type options");
    const Expose* ct = find_expose(def_for("LCW004", "x"), "color_temp_startup_bottom");
    check(ct && ct->value_min == 153 && ct->value_max == 500, "046677585235 color_temp_startup 153-500");
    const Expose* lc = find_expose(def_for("Double connectable switch,10A", "x"), "led_color");
    check(lc && has_option(lc, "Purple") && has_option(lc, "OFF"), "552-721X2 led_color options");
    const Expose* sm = find_expose(def_for("Double connectable switch,10A", "x"), "led_sync_mode_l2");
    check(sm && has_option(sm, "Inverted"), "552-721X2 led_sync_mode options");
}

const Chan kStatesT3[] = {
    {"TS011F", "_TZ3000_dd8wwzcy", 2, "state_l2"}, {"TS011F", "_TZ3210_bep7ccew", 2, "state_left"},
    {"TS0013", "_TZ3000_khtlvdfc", 2, "state_center"}, {"4512768", "x", 2, "state_l2"},
    {"Double connectable switch,10A", "x", 2, "state_l2"}, {"SIN-4-2-20", "x", 2, "state_l2"},
    {"SIN-4-2-20_PRO", "x", 1, "state_l1"}, {"TS011F", "_TZ3210_6cmeijtd", 3, "state_l3"},
    {"TS0002", "_TZ3210_5ksufhqi", 2, "state_l2"}, {"LXN59-2S7LX1.0", "x", 2, "state_right"},
    {"LXN-3S27LX1.0", "x", 2, "state_center"}, {"LXN-4S27LX1.0", "x", 4, "state_l4"},
    {"FB56+ZSW1IKJ2.5", "x", 17, "state_center"}, {"FB56+ZSW1HKJ1.7", "x", 17, "state_bottom"},
    {"FNB56-ZSW02LX2.0", "x", 11, "state_top"}, {"FNB56-SKT1DHG1.4", "x", 12, "state_right"},
    {"LXN56-TS27LX1.2", "x", 1, "state_left"}, {"82c167c95ed746cdbd21d6817f72c593", "x", 3, "state_l3"},
    {"396483ce8b3f4e0d8e9d79079a35a420", "x", 2, "state_l2"}, {"9ea4d5d8778d4f7089ac06a3969e784b", "x", 2, "state_l2"},
    {"bbfed49c738948b989911f9f9f73d759", "x", 2, "state_center"}, {"SLC631", "x", 3, "state_l3"},
    {"LCW004", "x", 12, "state_bottom"}, {"LOM013", "x", 11, "state_l1"}, {"LPC-V1", "x", 4, "state_4"},
    {"TS000F", "_TZ3210_a2erlvb8", 1, "state_l1"}, {"TS0001", "_TZ3000_gtdswg8k", 1, "state_l1"},
    {"TS0002", "_TZ3000_rfjctviq", 2, "state_l2"}, {"TS0003", "_TZ3000_zeuulson", 3, "state_l3"},
    {"TS0004", "_TZ3000_wwtnshol", 4, "state_l4"}, {"TS110E", "_TZ3210_tkkb1ym8", 2, "state_l2"},
};

void w2_t3_states() {
    std::printf("W2-T3 per-channel state\n");
    check_states(kStatesT3);
}

// m.onOff / m.light power_on_behavior (genOnOff startUpOnOff 0x4003) per channel.
const Chan kPowerOnT3[] = {
    {"4512768", "x", 2, "power_on_behavior_l2"}, {"SIN-4-2-20", "x", 1, "power_on_behavior_l1"},
    {"SIN-4-2-20_PRO", "x", 2, "power_on_behavior_l2"}, {"LXN59-2S7LX1.0", "x", 1, "power_on_behavior_left"},
    {"LXN-3S27LX1.0", "x", 3, "power_on_behavior_bottom"}, {"LXN-4S27LX1.0", "x", 2, "power_on_behavior_l2"},
    {"FB56+ZSW1IKJ2.5", "x", 18, "power_on_behavior_bottom"}, {"FB56+ZSW1HKJ1.7", "x", 16, "power_on_behavior_top"},
    {"FNB56-ZSW02LX2.0", "x", 12, "power_on_behavior_bottom"}, {"FNB56-SKT1DHG1.4", "x", 11, "power_on_behavior_left"},
    {"LXN56-TS27LX1.2", "x", 2, "power_on_behavior_right"},
    {"82c167c95ed746cdbd21d6817f72c593", "x", 2, "power_on_behavior_l2"},
    {"396483ce8b3f4e0d8e9d79079a35a420", "x", 3, "power_on_behavior_l3"},
    {"9ea4d5d8778d4f7089ac06a3969e784b", "x", 1, "power_on_behavior_l1"},
    {"LCW004", "x", 11, "power_on_behavior_top"}, {"LOM013", "x", 11, "power_on_behavior_l1"},
};

void w2_t3_power_on_behavior() {
    std::printf("W2-T3 power_on_behavior per channel\n");
    check_power_on(kPowerOnT3);
}

// m.onOff configureReporting (default true): genOnOff bound, onOff {0, 65000, 1}, per channel.
const Cfg kOnOffCfgT3[] = {
    {"4512768", "x", {1, 2}}, {"SIN-4-2-20", "x", {1, 2}}, {"SIN-4-2-20_PRO", "x", {1, 2}},
    {"LXN59-2S7LX1.0", "x", {1, 2}}, {"LXN-3S27LX1.0", "x", {1, 2, 3}}, {"LXN-4S27LX1.0", "x", {1, 2, 3, 4}},
    {"FB56+ZSW1IKJ2.5", "x", {16, 17, 18}}, {"FB56+ZSW1HKJ1.7", "x", {16, 17}}, {"FNB56-SKT1DHG1.4", "x", {11, 12}},
    {"LXN56-TS27LX1.2", "x", {1, 2}}, {"396483ce8b3f4e0d8e9d79079a35a420", "x", {1, 2, 3}},
    {"9ea4d5d8778d4f7089ac06a3969e784b", "x", {1, 2}}, {"SLC631", "x", {1, 2, 3}}, {"LOM013", "x", {11}},
    {"LPC-V1", "x", {2, 3, 4, 5}}, {"TS110E", "_TZ3210_tkkb1ym8", {1, 2}},
};

void w2_t3_configure() {
    std::printf("W2-T3 configure\n");
    for (const Cfg& c : kOnOffCfgT3) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff bind + report"); }
    }
    // reporting.onOff(endpoint) defaults: {0, 1 h, 0}.
    const PreparedDefinition& niko = def_for("Double connectable switch,10A", "x");
    const PreparedDefinition& nfzb = def_for("TS0002", "_TZ3210_5ksufhqi");
    const PreparedDefinition& gpo = def_for("TS011F", "_TZ3210_bep7ccew");
    check(onoff_configured(niko, 1, 3600, 0) && onoff_configured(niko, 2, 3600, 0), "552-721X2 onOff reports");
    check(onoff_configured(nfzb, 1, 3600, 0) && onoff_configured(nfzb, 2, 3600, 0) && has_magic_packet(nfzb),
          "NFZB-2 configure");
    // MG-GPO01: genOnOff / haElectricalMeasurement / seMetering on 1, genOnOff on 2.
    check(has_magic_packet(gpo) && onoff_configured(gpo, 1, 3600, 0) && has_bind(gpo, 2, 0x0006) &&
          has_bind(gpo, 1, 0x0B04) && has_bind(gpo, 1, 0x0702) &&
          report_is(gpo, 1, 0x0B04, 0x0505, 0x21, 5, 3600, 1) && report_is(gpo, 1, 0x0B04, 0x0508, 0x21, 5, 3600, 1) &&
          report_is(gpo, 1, 0x0B04, 0x050B, 0x29, 5, 3600, 1) && report_is(gpo, 1, 0x0702, 0x0000, 0x25, 5, 3600, 5),
          "MG-GPO01 configure");
    // MG-AUZG01: the same binds, rmsVoltage {5}, rmsCurrent {50}, activePower {10}, currentSummDelivered default.
    const PreparedDefinition& auz = def_for("TS011F", "_TZ3000_dd8wwzcy");
    check(has_magic_packet(auz) && has_bind(auz, 1, 0x0006) && has_bind(auz, 2, 0x0006) && has_bind(auz, 1, 0x0B04) &&
          has_bind(auz, 1, 0x0702) && report_is(auz, 1, 0x0B04, 0x0505, 0x21, 5, 3600, 5) &&
          report_is(auz, 1, 0x0B04, 0x0508, 0x21, 5, 3600, 50) && report_is(auz, 1, 0x0B04, 0x050B, 0x29, 5, 3600, 10) &&
          report_is(auz, 1, 0x0702, 0x0000, 0x25, 5, 3600, 257), "MG-AUZG01 configure");
    // tuyaBase: the magic packet.
    for (const Row& r : kRowsT3)
        if ((std::strncmp(r.zm, "TS0", 3) == 0 || std::strncmp(r.zm, "TS1", 3) == 0) && !has_magic_packet(def_for(r.zm, r.manu))) {
            std::printf("  %s\n", r.model);
            check(false, "Tuya magic packet");
        }
    check(def_for("TS0013", "_TZ3000_khtlvdfc").power_source_override == 0x01, "SSW03G mains");
    // Switches on endpoints 11 / 12 and 16-18 have no endpoint 1.
    for (const char* zm : {"FB56+ZSW1IKJ2.5", "FB56+ZSW1HKJ1.7", "FNB56-SKT1DHG1.4", "FNB56-ZSW02LX2.0", "LCW004"})
        check(!has_bind(def_for(zm, "x"), 1, 0x0006), "no bind on a missing endpoint 1");
    // HGZB-42: configureReporting false, configure binds genOnOff on 11 and 12 only.
    const PreparedDefinition& h42 = def_for("FNB56-ZSW02LX2.0", "x");
    check(has_bind(h42, 11, 0x0006) && has_bind(h42, 12, 0x0006) && h42.reports_count == 0, "HGZB-42 binds 11 / 12");
    // Dymera: z2m's m.light binds nothing; the port's light binds went in the W6-T3 non-z2m bind cleanup.
    const PreparedDefinition& dym = def_for("LCW004", "x");
    check(dym.bindings_count == 0, "046677585235 binds nothing (z2m)");
    // R30W3Z: z2m binds nothing on manuSpecificOrvibo2.
    check(!has_bind(def_for("bbfed49c738948b989911f9f9f73d759", "x"), 1, 0xFF00), "R30W3Z no 0xFF00 bind");
    // SLC631: ssIasZone bound on endpoint 2 only if the device has it.
    const PreparedDefinition& slc = def_for("SLC631", "x");
    check(bind_optional(slc, find_bind(slc, 2, 0x0500)) && !has_bind(slc, 1, 0x0500), "SLC631 optional IAS bind on 2");
    // QADZ2 m.light configureReporting: currentLevel {5 s, MAX, 1}.
    const PreparedDefinition& qadz = def_for("TS110E", "_TZ3210_tkkb1ym8");
    for (std::uint8_t ep : {1, 2})
        check(has_bind(qadz, ep, 0x0008) && report_is(qadz, ep, 0x0008, 0x0000, 0x20, 5, 65000, 1),
              "QADZ2 currentLevel report");
}

// tuyaOnOff settings (genOnOff 0x8000-0x8002 / 0x5000, manuSpecificTuya3 0xD010 / 0xD030),
// the TS011F meter divisors, TS110E switch type.
void w2_t3_tuya() {
    std::printf("W2-T3 Tuya\n");
    const PreparedDefinition& auz = def_for("TS011F", "_TZ3000_dd8wwzcy");
    const DispatchResult a = dispatch(auz, 0x0006, 2, Report().u8(0x8002, 0x30, 2).u8(0x8001, 0x30, 3).span());
    check(r_str(a, "power_outage_memory", "restore") && r_str(a, "indicator_mode", "on"),
          "MG-AUZG01 settings bare");
    check(is_write(encode(auz, "power_outage_memory", str("off")), 0x0006, 0x8002, 0x30, 0) &&
          is_write(encode(auz, "indicator_mode", str("off/on")), 0x0006, 0x8001, 0x30, 1), "MG-AUZG01 setting writes");
    const DispatchResult am = dispatch(auz, 0x0B04, 1, Report().u16(0x0508, 0x21, 2500).u16(0x050B, 0x29, 400).span());
    check(approx(r_float(am, "current"), 2.5f) && approx(r_float(am, "power"), 400) && !am.merged.find("power_l1"),
          "MG-AUZG01 meter bare, current / 1000");
    check(approx(r_float(dispatch(auz, 0x0702, 1, Report().raw(0x0000, 0x25, {0x10, 0x27, 0, 0, 0, 0}).span()),
                         "energy"), 100), "MG-AUZG01 energy / 100");

    const PreparedDefinition& gpo = def_for("TS011F", "_TZ3210_bep7ccew");
    check(r_float(dispatch(gpo, 0x0006, 2, Report().u16(0x4001, 0x21, 120).span()), "countdown_left") == 120,
          "MG-GPO01 countdown_left");
    const DispatchResult g = dispatch(gpo, 0x0006, 1, Report().u8(0x8000, 0x10, 1).u8(0x8002, 0x30, 1).span());
    check(r_bool(g, "child_lock", true) && r_str(g, "power_outage_memory", "on") && !g.merged.find("child_lock_right"),
          "MG-GPO01 child_lock / power_outage_memory bare");
    check(is_cmd(encode(gpo, "countdown", num(60)), 0x0006, 0x42, {0x00, 0x3C, 0x00, 0x3C, 0x00}),
          "MG-GPO01 countdown -> onWithTimedOff");
    check(is_write(encode(gpo, "child_lock", str("UNLOCK")), 0x0006, 0x8000, 0x10, 0), "MG-GPO01 child_lock write");
    check(approx(r_float(dispatch(gpo, 0x0B04, 1, Report().u16(0x0508, 0x21, 1500).span()), "current"), 1.5f),
          "MG-GPO01 current / 1000");

    // Mercator SSW03G: backlightModeLowMediumHigh on 0x8001, power_on_behavior_1 (0x8002), both bare.
    const PreparedDefinition& ssw = def_for("TS0013", "_TZ3000_khtlvdfc");
    const DispatchResult s = dispatch(ssw, 0x0006, 3, Report().u8(0x8001, 0x30, 2).u8(0x8002, 0x30, 2).span());
    check(r_str(s, "backlight_mode", "high") && r_str(s, "power_on_behavior", "previous"), "SSW03G settings bare");
    check(is_write(encode(ssw, "backlight_mode", str("medium")), 0x0006, 0x8001, 0x30, 1) &&
          is_write(encode(ssw, "power_on_behavior", str("on")), 0x0006, 0x8002, 0x30, 1), "SSW03G writes");

    // Nous A11Z: powerOnBehavior2 per channel, switch_type_button, indicator_mode, child_lock, countdown.
    const PreparedDefinition& nous = def_for("TS011F", "_TZ3210_6cmeijtd");
    check(r_str(dispatch(nous, 0xE001, 2, Report().u8(0xD010, 0x30, 2).span()), "power_on_behavior_l2", "previous"),
          "A11Z power_on_behavior_l2");
    check(is_write(encode(nous, "power_on_behavior", str("off")), 0xE001, 0xD010, 0x30, 0), "A11Z power_on_behavior write");
    const DispatchResult nb = dispatch(nous, 0xE001, 1, Report().u8(0xD030, 0x30, 1).span());
    check(r_str(nb, "switch_type_button", "press") && !nb.merged.find("switch_type_button_l1"),
          "A11Z switch_type_button bare");
    check(is_write(encode(nous, "switch_type_button", str("release")), 0xE001, 0xD030, 0x30, 0),
          "A11Z switch_type_button write");
    const DispatchResult ni = dispatch(nous, 0x0006, 1, Report().u8(0x8001, 0x30, 2).u8(0x8000, 0x10, 0).span());
    check(r_str(ni, "indicator_mode", "on/off") && r_bool(ni, "child_lock", false), "A11Z indicator_mode / child_lock");
    check(r_float(dispatch(nous, 0x0006, 3, Report().u16(0x4001, 0x21, 30).span()), "countdown_l3") == 30,
          "A11Z countdown_l3");
    const DispatchResult nm = dispatch(nous, 0x0B04, 1, Report().u16(0x0508, 0x21, 750).u16(0x0505, 0x21, 230).span());
    check(approx(r_float(nm, "current"), 0.75f) && approx(r_float(nm, "voltage"), 230), "A11Z meter bare");

    // Nova Digital NFZB-2: backlightModeOffOn (0x5000), power_outage_memory, indicator_mode, countdown.
    const PreparedDefinition& nfzb = def_for("TS0002", "_TZ3210_5ksufhqi");
    const DispatchResult nf = dispatch(nfzb, 0x0006, 1, Report().u8(0x5000, 0x30, 1).u8(0x8002, 0x30, 0)
                                                           .u8(0x8001, 0x30, 1).span());
    check(r_bool(nf, "backlight_mode", true) && r_str(nf, "power_outage_memory", "off") &&
          r_str(nf, "indicator_mode", "off/on"), "NFZB-2 settings bare");
    check(is_write(encode(nfzb, "backlight_mode", str("OFF")), 0x0006, 0x5000, 0x30, 0) &&
          is_write(encode(nfzb, "backlight_mode", flag(true)), 0x0006, 0x5000, 0x30, 1), "NFZB-2 backlight_mode write");
    check(r_float(dispatch(nfzb, 0x0006, 2, Report().u16(0x4002, 0x21, 15).span()), "countdown_l2") == 15,
          "NFZB-2 countdown_l2 from offWaitTime");

    // QA relays: power_on_behavior_1 (0x8002) and switch_type (manuSpecificTuya3 0xD030), both bare.
    for (const char* manu : {"_TZ3000_rfjctviq"}) {
        const PreparedDefinition& q = def_for("TS0002", manu);
        check(r_str(dispatch(q, 0xE001, 2, Report().u8(0xD030, 0x30, 2).span()), "switch_type", "momentary") &&
              r_str(dispatch(q, 0x0006, 2, Report().u8(0x8002, 0x30, 1).span()), "power_on_behavior", "on"),
              "QARZ2LR settings bare");
        check(is_write(encode(q, "switch_type", str("state")), 0xE001, 0xD030, 0x30, 1) &&
              is_write(encode(q, "power_on_behavior", str("previous")), 0x0006, 0x8002, 0x30, 2), "QARZ2LR writes");
    }
    check(r_str(dispatch(def_for("TS000F", "_TZ3210_a2erlvb8"), 0x0006, 1, Report().u8(0x8002, 0x30, 0).span()),
                "power_on_behavior", "off"), "QARZ1DC power_on_behavior bare");

    // QA QADZ2: TS110E brightness (genLevelCtrl 0xF000, 0-1000), TS110E switch type (0xFC02), POB.
    const PreparedDefinition& qd = def_for("TS110E", "_TZ3210_tkkb1ym8");
    check(r_float(dispatch(qd, 0x0008, 2, Report().u16(0xF000, 0x21, 400).span()), "brightness_l2") == 102,
          "QADZ2 brightness_l2 from 0xF000");
    const DispatchResult qs = dispatch(qd, 0x0008, 1, Report().u8(0xFC02, 0x20, 1).span());
    check(r_str(qs, "switch_type", "toggle") && !qs.merged.find("switch_type_l1"), "QADZ2 switch_type bare");
    check(is_write(encode(qd, "switch_type", str("state")), 0x0008, 0xFC02, 0x20, 2), "QADZ2 switch_type write");
    check(r_str(dispatch(qd, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_on_behavior", "previous"),
          "QADZ2 power_on_behavior bare");
}

// The rest: per-endpoint meters, IAS zones, Niko, Orvibo, Philips.
void w2_t3_misc() {
    std::printf("W2-T3 meters, IAS, Niko, Orvibo, Philips\n");
    // Namron 4512768: m.electricityMeter({endpointNames: ["l1", "l2"]}), voltage per endpoint too.
    const PreparedDefinition& nam = def_for("4512768", "x");
    // Names only: the scaling by each endpoint's multiplier / divisor is pinned in zhc_meter_divisor_tests (D2).
    const DispatchResult ne = dispatch(nam, 0x0B04, 2, Report().u16(0x0505, 0x21, 231).u16(0x050B, 0x29, 50).span());
    check(ne.merged.find("voltage_l2") && ne.merged.find("power_l2") && !ne.merged.find("voltage") &&
          !ne.merged.find("power"), "4512768 voltage_l2 / power_l2 keys");
    // D2: the meter binds every endpoint that lists the cluster (endpoint 0), as electricityMeter does.
    check(has_bind(nam, 0, 0x0B04) && has_bind(nam, 0, 0x0702), "4512768 meter binds");

    // OWON SLC631: iasZoneAlarm contact from alarm_2 (inverted), bare, nothing else.
    const PreparedDefinition& slc = def_for("SLC631", "x");
    const std::uint8_t open_frame[] = {0x09, 0x0A, 0x00, 0x02, 0x00, 0x00, 0x01, 0x00, 0x00};
    const std::uint8_t shut_frame[] = {0x09, 0x0B, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00};
    const DispatchResult so = dispatch(slc, 0x0500, 2, open_frame);
    const DispatchResult ss = dispatch(slc, 0x0500, 2, shut_frame);
    check(r_bool(so, "contact", false) && r_bool(ss, "contact", true) && !so.merged.find("contact_l2") &&
          !ss.merged.find("tamper") && !ss.merged.find("battery_low"), "SLC631 contact from alarm_2");

    // Pulsar LPC-V1: water_leak alarm_1 / alarm_2 + tamper / battery_low.
    const PreparedDefinition& lpc = def_for("LPC-V1", "x");
    const std::uint8_t leak_frame[] = {0x09, 0x0A, 0x00, 0x06, 0x00, 0x00, 0x01, 0x00, 0x00};
    const DispatchResult lz = dispatch(lpc, 0x0500, 1, leak_frame);
    check(r_bool(lz, "water_leak_alarm_1", false) && r_bool(lz, "water_leak_alarm_2", true) &&
          r_bool(lz, "tamper", true) && r_bool(lz, "battery_low", false) && !lz.merged.find("water_leak"),
          "LPC-V1 water_leak_alarm_1 / _2");

    // Niko 552-721X2: ledState bit per endpoint, ledSyncMode 4 bits per endpoint, switchAction shifts.
    const PreparedDefinition& niko = def_for("Double connectable switch,10A", "x");
    const DispatchResult nl = dispatch(niko, 0xFC00, 1, Report(0x125F).u8(0x0105, 0x18, 0x02)
                                                          .raw(0x0107, 0x1B, {0x21, 0, 0, 0}).u8(0x0000, 0x30, 2).span());
    // Binary exposes publish a Bool (true = ON), as the W1-T5 lock ruling.
    check(r_bool(nl, "led_state_l1", false) && r_bool(nl, "led_state_l2", true) &&
          r_str(nl, "led_sync_mode_l1", "On") && r_str(nl, "led_sync_mode_l2", "Inverted") &&
          r_str(nl, "operation_mode", "control_relay") && !nl.merged.find("operation_mode_l1") &&
          !nl.merged.find("led_state_l1_l1"), "552-721X2 LED state / sync per endpoint");
    auto niko_action = [&](std::uint32_t v) {
        return dispatch(niko, 0xFC01, 1, Report(0x125F).raw(0x0002, 0x1B, {std::uint8_t(v), std::uint8_t(v >> 8),
                                                                           std::uint8_t(v >> 16), 0}).span());
    };
    check(std::strcmp(r_action(niko_action(64)), "single_left") == 0, "552-721X2 single_left");
    check(std::strcmp(r_action(niko_action(2u << 12)), "hold_right") == 0, "552-721X2 hold_right");
    check(std::strcmp(r_action(niko_action(3u << 16)), "release_right_ext") == 0, "552-721X2 release_right_ext");
    check(!niko_action(16).merged.find("action"), "552-721X2 press start: no action");
    check(r_bool(dispatch(niko, 0xFC01, 1, Report(0x125F).u8(0x0001, 0x18, 0x1F).span()), "action_reporting", true),
          "552-721X2 action_reporting");
    // switch_action_reporting writes {false: 0x01, true: 0x1F}; configure enables reporting (17).
    check(is_write(encode(niko, "action_reporting", flag(true)), 0xFC01, 0x0001, 0x18, 0x1F, 0x125F) &&
          is_write(encode(niko, "action_reporting", flag(false)), 0xFC01, 0x0001, 0x18, 0x01, 0x125F),
          "552-721X2 action_reporting write");
    // (C6 fix round 1: z2m's configure reads around it, pinned in test_channel_write.cpp.)
    check(niko.config_steps_count == 7 && niko.config_steps[1].op == ConfigStepOp::Write &&
          niko.config_steps[1].cluster_id == 0xFC01 && niko.config_steps[1].attr_id == 0x0001 &&
          niko.config_steps[1].manu_code == 0x125F && niko.config_steps[1].payload[0] == 17,
          "552-721X2 configure enables action reporting");
    check(!has_expose(niko, "led_state") && !has_expose(niko, "state"), "552-721X2 no bare LED / state keys");

    // Orvibo R30W3Z: manuSpecificOrvibo2 powerOnBehavior read response, bare (1 off, 2 previous).
    const PreparedDefinition& r30 = def_for("bbfed49c738948b989911f9f9f73d759", "x");
    const std::uint8_t rr[] = {0x18, 0x0A, 0x01, 0x01, 0x00, 0x00, 0x20, 0x02};
    const DispatchResult ro = dispatch(r30, 0xFF00, 1, rr);
    check(r_str(ro, "power_on_behavior", "previous") && !ro.merged.find("power_on_behavior_left"),
          "R30W3Z power_on_behavior read");
    check(is_write(encode(r30, "power_on_behavior", str("off")), 0xFF00, 0x0001, 0x20, 1), "R30W3Z write");

    // Philips 046677585235 (Dymera): two lights on endpoints 11 / 12.
    const PreparedDefinition& dym = def_for("LCW004", "x");
    check(r_float(dispatch(dym, 0x0300, 11, Report().u16(0x4010, 0x21, 300).span()), "color_temp_startup_top") == 300,
          "046677585235 color_temp_startup_top");
    const DispatchResult dx = dispatch(dym, 0x0300, 12, Report().u16(0x0003, 0x21, 32768).span());
    check(approx(r_float(dx, "color_x_bottom"), 0.5f, 0.001f), "046677585235 color_x_bottom");
    check(r_float(dispatch(dym, 0x0008, 12, Report().u8(0x0000, 0x20, 200).span()), "brightness_bottom") == 200,
          "046677585235 brightness_bottom");
    check(is_write(encode(dym, "color_temp_startup", num(250)), 0x0300, 0x4010, 0x21, 250),
          "046677585235 color_temp_startup write");
}

// W2-T3 fix round 1 (w2_t3-review.md).
void w2_t3_fix1() {
    std::printf("W2-T3 fix round 1\n");
    // I2: the Dymera's two lights must not share colour memory. The top light goes to hs mode; the
    // bottom light then reports currentX alone — no pair and no colour can be built for it.
    static RuntimeStore<1> store{};
    auto with_store = []() -> RuntimeContext& {
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
        return c;
    };
    const PreparedDefinition& dym = def_for("LCW004", "x");
    dispatch_in(with_store(), dym, 0x0300, 11,
                Report().u8(0x0000, 0x20, 170).u8(0x0001, 0x20, 254).u8(0x0008, 0x30, 0).span());
    const DispatchResult bx = dispatch_in(with_store(), dym, 0x0300, 12, Report().u16(0x0003, 0x21, 20000).span());
    check(bx.merged.find("color_x_bottom") && !bx.merged.find("color_hex_bottom") && !bx.merged.find("color_xy_bottom"),
          "046677585235 bottom colour not built from the top light");
    const DispatchResult by = dispatch_in(with_store(), dym, 0x0300, 12,
                                          Report().u16(0x0003, 0x21, 20000).u16(0x0004, 0x21, 20000).span());
    check(r_str(by, "color_xy_bottom", "0.3052,0.3052") && by.merged.find("color_hex_bottom"),
          "046677585235 bottom pair from its own frame");
    // C6: each light keeps its own colour (z2m color_<endpoint>), so the top light's hue alone is
    // completed from its own saturation 254 (100 %).
    const DispatchResult bh = dispatch_in(with_store(), dym, 0x0300, 11, Report().u8(0x0000, 0x20, 100).span());
    check(r_str(bh, "color_hs_top", "141.7,100.0"), "046677585235 top hs pair from its own memory");

    // M4: HGZB-42 shares its fingerprint with NUE-AUWZO2 (endpoints 1 / 2): its 11 / 12 binds are optional.
    const PreparedDefinition& h42 = def_for("FNB56-ZSW02LX2.0", "x");
    check(bind_optional(h42, find_bind(h42, 11, 0x0006)) && bind_optional(h42, find_bind(h42, 12, 0x0006)),
          "HGZB-42 binds optional");

    // M5: a bare key goes to z2m's first channel, not to an endpoint 1 these devices lack.
    struct Dflt { const char* zm; std::uint8_t ep; };
    for (const Dflt& d : {Dflt{"FB56+ZSW1HKJ1.7", 16}, Dflt{"FB56+ZSW1IKJ2.5", 16}, Dflt{"FNB56-ZSW02LX2.0", 11},
                          Dflt{"FNB56-SKT1DHG1.4", 11}, Dflt{"LCW004", 11}, Dflt{"LOM013", 11}})
        if (def_for(d.zm, "x").default_endpoint != d.ep) {
            std::printf("  %s default_endpoint\n", d.zm);
            check(false, "default_endpoint = first channel");
        }

    // M6: 552-721X1 button table {"" 4, ext 8} and the single-endpoint LED decode.
    const PreparedDefinition& x1 = def_for("Single connectable switch,10A", "x");
    auto x1_action = [&](std::uint32_t v) {
        return dispatch(x1, 0xFC01, 1, Report(0x125F).raw(0x0002, 0x1B, {std::uint8_t(v), std::uint8_t(v >> 8),
                                                                         std::uint8_t(v >> 16), 0}).span());
    };
    check(std::strcmp(r_action(x1_action(64)), "single") == 0 && std::strcmp(r_action(x1_action(32)), "hold") == 0 &&
          std::strcmp(r_action(x1_action(3u << 8)), "release_ext") == 0 &&
          std::strcmp(r_action(x1_action(4u << 8)), "single_ext") == 0, "552-721X1 single / hold / release_ext");
    const DispatchResult x1l = dispatch(x1, 0xFC00, 1, Report(0x125F).u8(0x0105, 0x18, 0x01)
                                                         .raw(0x0107, 0x1B, {0x02, 0, 0, 0}).span());
    check(r_bool(x1l, "led_state", true) && r_str(x1l, "led_sync_mode", "Inverted") &&
          !x1l.merged.find("led_state_l1") && !x1l.merged.find("led_sync_mode_raw"), "552-721X1 led_state / led_sync_mode");
    // orviboSwitchPowerOnBehavior decodes read responses only.
    const PreparedDefinition& r30 = def_for("bbfed49c738948b989911f9f9f73d759", "x");
    check(!dispatch(r30, 0xFF00, 1, Report().u8(0x0001, 0x20, 2).span()).merged.find("power_on_behavior"),
          "R30W3Z ignores attribute reports");
}

// W2-T3 fix round 2 (w2_t3-fix1-review.md).
void w2_t3_fix2() {
    std::printf("W2-T3 fix round 2\n");
    // N1: only a definition with two colour endpoints builds pairs from the frame alone. One colour
    // endpoint (next to other labels) keeps the per-device memory: currentX, then currentY alone →
    // the pair, completed from the remembered x (z2m syncColorState completes it per endpoint too).
    struct One { const char* zm; std::uint8_t ep; const char* key; const PreparedDefinition* def = nullptr; };
    for (const One& o : {One{"zigfred uno", 5, "color_xy_l1"}, One{"zigfred plus", 5, "color_xy_l1"},
                         One{"lumi.light.acn032", 2, "color_xy_rgb"}, One{"lumi.dimmer.rcbac1", 1, "color_xy_l1"},
                         One{"EBF-RGB-ZMB-CLB", 3, "color_xy_rgb"},   // FLS-PP: two colour endpoints since W6-T7c2
                         One{"LGT001", 1, "color_xy_switch"},
                         One{"HOMA1001", 11, "color_xy_rgb", &devices::shenzhen_homa::kDef_HOMA1001_RGBW}}) {
        RuntimeStore<1> st{};
        auto with = [&]() -> RuntimeContext& {
            RuntimeContext& c = test_ctx();
            c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
            return c;
        };
        const PreparedDefinition& d = o.def ? *o.def : def_for(o.zm, "x");
        dispatch_in(with(), d, 0x0300, o.ep, Report().u16(0x0003, 0x21, 20000).span());
        const DispatchResult r = dispatch_in(with(), d, 0x0300, o.ep, Report().u16(0x0004, 0x21, 30000).span());
        if (!r_str(r, o.key, "0.3052,0.4578")) {
            std::printf("  %s: %s\n", o.zm, o.key);
            check(false, "single colour endpoint: pair completed from memory");
        }
    }

    // M6 leftover: a switchAction frame with two buttons. z2m publishes one action per button in
    // button order; ZHAC publishes one key per frame — the last, which is z2m's final value.
    const PreparedDefinition& niko = def_for("Double connectable switch,10A", "x");
    const std::uint32_t both = (4u << 4) | (2u << 12);   // single_left + hold_right
    const DispatchResult nb = dispatch(niko, 0xFC01, 1, Report(0x125F).raw(0x0002, 0x1B,
        {std::uint8_t(both), std::uint8_t(both >> 8), std::uint8_t(both >> 16), 0}).span());
    check(std::strcmp(r_action(nb), "hold_right") == 0, "552-721X2 two buttons in one frame: the last");
}

// ── W2-T4: multi-endpoint devices, vendors QA … Shenzhen Homa ───────

// Every expose of the z2m oracle, per model (identify left out: round-level class;
// 545D6102 level_config_l1 flattened into its features; S4PL-00416EU's Shelly RPC
// settings (LED UI, power_on_behavior_N) and Wi-Fi setup deferred, see the report).
const Row kRowsT4[] = {
    {"TS0726", "_TZ3000_wopf2sox", "QAT42Z1", {{"state_l1", SS}, {"power_on_behavior_l1", SS}, {"backlight_mode", SS},
        {"action", S}}},
    {"TS0001", "_TZ3000_dov0a3p1", "QAT42Z1H", {{"state_l1", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0726", "_TZ3000_ssup6h68", "QAT42Z2", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0002", "_TZ3000_gkesadus", "QAT42Z2H", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS},
        {"backlight_mode", SS}}},
    {"TS0726", "_TZ3000_kt6xxa4o", "QAT42Z3", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"backlight_mode", SS}, {"action", S}}},
    {"TS0003", "_TZ3000_pmsxmttq", "QAT42Z3H", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"ROB_200-012-0", "x", "ROB_200-012-0", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"ROB_200-026-0", "x", "ROB_200-026-0", {{"state_l1", SS}, {"state_l2", SS}, {"energy", S},
        {"power_on_behavior", SS}}},
    {"ROB_200-026-1", "x", "ROB_200-026-1", {{"state_1", SS}, {"state_2", SS}, {"power_on_behavior_1", SS},
        {"power_on_behavior_2", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
    {"ROB_200-050-0", "x", "ROB_200-050-0", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}, {"power_on_behavior_l5", SS}}},
    {"SM308-2CH", "x", "SM308-2CH", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
    {"SM309-S-2CH", "x", "SM309-S-2CH", {{"state_1", SS}, {"brightness_1", SS}, {"state_2", SS}, {"brightness_2", SS},
        {"effect_1", W}, {"effect_2", W}, {"power_on_behavior_1", SS}, {"power_on_behavior_2", SS}}},
    {"CH/Socket/2", "x", "3025CSGZ", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"LK Dimmer", "x", "545D6102", {{"ballast_minimum_level_l1", SS}, {"ballast_maximum_level_l1", SS},
        {"dimmer_mode_l1", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"on_off_transition_time_l1", SS},
        {"on_transition_time_l1", SS}, {"off_transition_time_l1", SS}, {"execute_if_off_l1", SS}, {"on_level_l1", SS},
        {"current_level_startup_l1", SS}, {"effect_l1", W}, {"power_on_behavior_l1", SS}, {"indicator_mode_s1", SS},
        {"indicator_mode_s2", SS}, {"indicator_mode_s3", SS}, {"indicator_mode_s4", SS}, {"switch_actions_s1", SS},
        {"switch_actions_s2", SS}, {"switch_actions_s3", SS}, {"switch_actions_s4", SS}, {"action", S}}},
    {"LK Switch", "x", "545D6514", {{"state_l1", SS}, {"state_l2", SS}, {"indicator_mode_s1", SS},
        {"indicator_mode_s2", SS}, {"indicator_mode_s3", SS}, {"indicator_mode_s4", SS}, {"switch_actions_s1", SS},
        {"switch_actions_s2", SS}, {"switch_actions_s3", SS}, {"switch_actions_s4", SS}, {"action", S}}},
    {"UFH", "x", "CCTFR6000", {{"state_1", SS}, {"state_2", SS}, {"state_3", SS}, {"state_4", SS}, {"state_5", SS},
        {"state_6", SS}, {"state_7", SS}, {"state_8", SS}, {"demand_percentage_1", SS}, {"demand_percentage_2", SS},
        {"demand_percentage_3", SS}, {"demand_percentage_4", SS}, {"demand_percentage_5", SS},
        {"demand_percentage_6", SS}, {"demand_percentage_7", SS}, {"demand_percentage_8", SS}, {"cycle_time_1", SS},
        {"cycle_time_2", SS}, {"cycle_time_3", SS}, {"cycle_time_4", SS}, {"cycle_time_5", SS}, {"cycle_time_6", SS},
        {"cycle_time_7", SS}, {"cycle_time_8", SS}}},
    {"E8331SCN200ZB", "x", "E8331SCN200ZB", {{"indicator_luminance_level", SS}, {"indicator_color", SS},
        {"indicator_mode", SS}, {"state_l1", SS}, {"position_l1", SS}, {"transition_l1", SS}, {"motor_type_1", SS},
        {"curtain_status_1", S}}},
    {"E8331SRY800ZB", "x", "E8331SRY800ZB", {{"state_l1", SS}, {"indicator_luminance_level", SS},
        {"indicator_color", SS}, {"indicator_mode", SS}}},
    {"A3N31SR800ZB_xx_C1", "x", "E8331SRY800ZB_NEW", {{"state_l1", SS}, {"indicator_mode", SS}}},
    {"E8332DST350ZB", "x", "E8332DST350ZB", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"indicator_luminance_level", SS}, {"indicator_color", SS}, {"indicator_mode", SS}}},
    {"E8332SCN300ZB", "x", "E8332SCN300ZB", {{"indicator_luminance_level", SS}, {"indicator_color", SS},
        {"indicator_mode", SS}, {"state_l1", SS}, {"position_l1", SS}, {"state_l2", SS}, {"position_l2", SS},
        {"transition_l1", SS}, {"transition_l2", SS}, {"motor_type_1", SS}, {"motor_type_2", SS},
        {"curtain_status_1", S}, {"curtain_status_2", S}}},
    {"E8332SRY800ZB", "x", "E8332SRY800ZB", {{"state_l1", SS}, {"state_l2", SS}, {"indicator_luminance_level", SS},
        {"indicator_color", SS}, {"indicator_mode", SS}}},
    {"A3N32SR800ZB_xx_C1", "x", "E8332SRY800ZB_NEW", {{"state_l1", SS}, {"state_l2", SS}, {"indicator_mode", SS}}},
    {"E8333SRY800ZB", "x", "E8333SRY800ZB", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"indicator_luminance_level", SS}, {"indicator_color", SS}, {"indicator_mode", SS}}},
    {"A3N33SR800ZB_xx_C1", "x", "E8333SRY800ZB_NEW", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"indicator_mode", SS}}},
    {"2GANG/SWITCH/2", "x", "MEG5126-0300", {{"state_l1", SS}, {"state_l2", SS}}},
    {"2GANG/DIMMER/2", "x", "MEG5126-0300/MEG5172-0000", {{"ballast_minimum_level", SS},
        {"ballast_maximum_level", SS}, {"dimmer_mode", SS}, {"state_left", SS}, {"brightness_left", SS},
        {"state_right", SS}, {"brightness_right", SS}, {"effect_left", W}, {"effect_right", W},
        {"power_on_behavior_left", SS}, {"power_on_behavior_right", SS}, {"switch_actions_left_btn", SS},
        {"switch_actions_right_btn", SS}, {"indicator_mode_left_btn", SS}}},
    {"U202DST600ZB", "x", "U202DST600ZB", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS},
        {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"U202SRY2KWZB", "x", "U202SRY2KWZB", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}}},
    {"Power Strip", "Shelly", "S4PL-00416EU", {{"state_1", SS}, {"state_2", SS}, {"state_3", SS}, {"state_4", SS},
        {"power_1", S}, {"power_2", S}, {"power_3", S}, {"power_4", S}, {"voltage_1", S}, {"voltage_2", S},
        {"voltage_3", S}, {"voltage_4", S}, {"ac_frequency_1", S}, {"ac_frequency_2", S}, {"ac_frequency_3", S},
        {"ac_frequency_4", S}, {"current_1", S}, {"current_2", S}, {"current_3", S}, {"current_4", S},
        {"energy_1", S}, {"energy_2", S}, {"energy_3", S}, {"energy_4", S}}},
    {"HOMA1005", "x", "HLC614-ZLL", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
};

// A cluster-specific command from the device (frame control 0x01: client to server).
DispatchResult command_in(const PreparedDefinition& d, std::uint16_t cluster, std::uint8_t ep,
                          std::initializer_list<std::uint8_t> body) {
    std::vector<std::uint8_t> f{0x01, 0x2A};
    f.insert(f.end(), body);
    return dispatch(d, cluster, ep, std::span<const std::uint8_t>(f.data(), f.size()));
}
bool has_options(const Expose* e, std::initializer_list<const char*> values) {
    if (!e || e->enum_count != values.size()) return false;
    for (const char* v : values) if (!has_option(e, v)) return false;
    return true;
}

void w2_t4_exposes() {
    std::printf("W2-T4 exposes as the z2m oracle\n");
    check_exposes(kRowsT4);
    // Other ids z2m lists for the same models.
    check(std::strcmp(def_for("TS0003", "_TZ3000_0q5fjqgw").model ? def_for("TS0003", "_TZ3000_0q5fjqgw").model : "",
                      "QAT42Z3H") == 0, "QAT42Z3H _TZ3000_0q5fjqgw");
    check(std::strcmp(def_for("2GANG/SWITCH/1", "x").model ? def_for("2GANG/SWITCH/1", "x").model : "",
                      "MEG5126-0300") == 0, "MEG5126-0300 2GANG/SWITCH/1");
    // Options and bounds as z2m declares them.
    const PreparedDefinition& qa1 = def_for("TS0726", "_TZ3000_wopf2sox");
    check(has_options(find_expose(qa1, "power_on_behavior_l1"), {"off", "on", "previous"}),
          "QAT42Z1 power_on_behavior_l1 off / on / previous");
    const Expose* qbl = find_expose(qa1, "backlight_mode");
    check(qbl && qbl->type == ExposeType::Binary, "QAT42Z1 backlight_mode binary");
    // actionEnumLookup publishes `button_` + the buttonLookup name of the endpoint.
    check(has_options(find_expose(def_for("TS0726", "_TZ3000_kt6xxa4o"), "action"),
                      {"button_1_up", "button_1_down", "button_2_up", "button_2_down", "button_3_up", "button_3_down"}),
          "QAT42Z3 action values");
    check(has_options(find_expose(def_for("TS0003", "_TZ3000_pmsxmttq"), "power_on_behavior"), {"off", "on", "previous"}),
          "QAT42Z3H power_on_behavior options");
    check(has_options(find_expose(def_for("ROB_200-026-0", "x"), "power_on_behavior"), {"off", "previous", "on"}),
          "ROB_200-026-0 e.power_on_behavior() options");
    check(has_options(find_expose(def_for("ROB_200-012-0", "x"), "effect_l2"),
                      {"blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect"}),
          "ROB_200-012-0 effect_l2 options");
    const PreparedDefinition& lkd = def_for("LK Dimmer", "x");
    check(has_options(find_expose(lkd, "dimmer_mode_l1"), {"RC", "RL"}), "545D6102 dimmer_mode RC / RL");
    const Expose* bmin = find_expose(lkd, "ballast_minimum_level_l1");
    check(bmin && bmin->value_min == 1 && bmin->value_max == 254, "545D6102 ballast_minimum_level 1-254");
    check(has_options(find_expose(lkd, "indicator_mode_s3"),
                      {"reverse_with_load", "consistent_with_load", "always_off", "always_on", "flash_on_click"}),
          "545D6102 indicator_mode options");
    const Expose* swa = find_expose(lkd, "switch_actions_s4");
    check(swa && swa->enum_count == 14 && has_option(swa, "light_opposite") && has_option(swa, "not_used") &&
          has_option(swa, "alternate_dimmer"), "545D6102 switch_actions options");
    const PreparedDefinition& meg = def_for("2GANG/DIMMER/2", "x");
    check(has_options(find_expose(meg, "dimmer_mode"), {"auto", "rc", "rl", "rl_led"}), "MEG5172 dimmer_mode options");
    check(has_options(find_expose(meg, "indicator_mode_left_btn"),
                      {"reverse_with_load", "consistent_with_load", "always_off", "always_on", "flash_on_click"}),
          "MEG5172 indicator_mode_left_btn options");
    const PreparedDefinition& sry = def_for("E8331SRY800ZB", "x");
    check(has_options(find_expose(sry, "indicator_luminance_level"), {"100", "80", "60", "40", "20", "0"}) &&
          has_options(find_expose(sry, "indicator_color"), {"white", "blue"}) &&
          has_options(find_expose(sry, "indicator_mode"),
                      {"reverse_with_load", "consistent_with_load", "always_off", "always_on"}),
          "E8331SRY800ZB indicator options");
    const PreparedDefinition& scn = def_for("E8332SCN300ZB", "x");
    check(has_options(find_expose(scn, "state_l2"), {"OPEN", "CLOSE", "STOP"}), "E8332SCN300ZB state_l2 OPEN / CLOSE / STOP");
    const Expose* tr = find_expose(scn, "transition_l1");
    check(tr && tr->value_min == 0 && tr->value_max == 300 && tr->unit && std::strcmp(tr->unit, "s") == 0,
          "E8332SCN300ZB transition 0-300 s");
    const Expose* pos = find_expose(scn, "position_l2");
    check(pos && pos->value_max == 100, "E8332SCN300ZB position 0-100");
    check(has_options(find_expose(scn, "motor_type_2"), {"ac_motor", "pulse_motor"}), "E8332SCN300ZB motor_type enum");
    check(has_options(find_expose(scn, "curtain_status_1"), {"stop", "opening", "closing"}),
          "E8332SCN300ZB curtain_status enum");
    const PreparedDefinition& ufh = def_for("UFH", "x");
    const Expose* dp = find_expose(ufh, "demand_percentage_1");
    const Expose* ct = find_expose(ufh, "cycle_time_8");
    check(dp && dp->value_max == 100 && ct && ct->value_min == 300 && ct->value_max == 3200, "CCTFR6000 bounds");
    check(!has_expose(ufh, "demand_percentage") && !has_expose(ufh, "cycle_time"), "CCTFR6000 no bare settings");
}

const Chan kStatesT4[] = {
    {"TS0726", "_TZ3000_wopf2sox", 1, "state_l1"}, {"TS0001", "_TZ3000_dov0a3p1", 1, "state_l1"},
    {"TS0726", "_TZ3000_ssup6h68", 2, "state_l2"}, {"TS0002", "_TZ3000_gkesadus", 2, "state_l2"},
    {"TS0726", "_TZ3000_kt6xxa4o", 3, "state_l3"}, {"TS0003", "_TZ3000_pmsxmttq", 2, "state_center"},
    {"ROB_200-012-0", "x", 2, "state_l2"}, {"ROB_200-026-0", "x", 2, "state_l2"}, {"ROB_200-026-1", "x", 2, "state_2"},
    {"ROB_200-050-0", "x", 5, "state_l5"}, {"SM308-2CH", "x", 2, "state_l2"}, {"SM309-S-2CH", "x", 2, "state_2"},
    {"CH/Socket/2", "x", 2, "state_l2"}, {"LK Dimmer", "x", 3, "state_l1"}, {"LK Switch", "x", 2, "state_l2"},
    {"UFH", "x", 7, "state_7"}, {"E8331SRY800ZB", "x", 10, "state_l1"}, {"A3N31SR800ZB_xx_C1", "x", 10, "state_l1"},
    {"E8332DST350ZB", "x", 11, "state_l2"}, {"E8332SRY800ZB", "x", 11, "state_l2"},
    {"A3N32SR800ZB_xx_C1", "x", 10, "state_l1"}, {"E8333SRY800ZB", "x", 12, "state_l3"},
    {"A3N33SR800ZB_xx_C1", "x", 12, "state_l3"}, {"2GANG/SWITCH/2", "x", 2, "state_l2"},
    {"2GANG/DIMMER/2", "x", 4, "state_left"}, {"2GANG/DIMMER/2", "x", 3, "state_right"},
    {"U202DST600ZB", "x", 11, "state_l2"}, {"U202SRY2KWZB", "x", 10, "state_l1"}, {"Power Strip", "Shelly", 3, "state_3"},
    {"HOMA1005", "x", 3, "state_l3"},
};

void w2_t4_states() {
    std::printf("W2-T4 per-channel state\n");
    check_states(kStatesT4);
}

// m.onOff / m.light power_on_behavior (genOnOff startUpOnOff 0x4003) per channel.
const Chan kPowerOnT4[] = {
    {"ROB_200-012-0", "x", 1, "power_on_behavior_l1"}, {"ROB_200-026-1", "x", 2, "power_on_behavior_2"},
    {"ROB_200-050-0", "x", 4, "power_on_behavior_l4"}, {"SM308-2CH", "x", 2, "power_on_behavior_l2"},
    {"SM309-S-2CH", "x", 1, "power_on_behavior_1"}, {"CH/Socket/2", "x", 1, "power_on_behavior_l1"},
    {"LK Dimmer", "x", 3, "power_on_behavior_l1"}, {"2GANG/DIMMER/2", "x", 4, "power_on_behavior_left"},
    {"U202DST600ZB", "x", 11, "power_on_behavior_l2"}, {"U202SRY2KWZB", "x", 10, "power_on_behavior_l1"},
    {"HOMA1005", "x", 2, "power_on_behavior_l2"},
};

void w2_t4_power_on_behavior() {
    std::printf("W2-T4 power_on_behavior per channel\n");
    check_power_on(kPowerOnT4);
    // ROBB ROB_200-026-0: fz.power_on_behavior per endpoint, exposed bare (ruling W2-T1).
    const PreparedDefinition& rob = def_for("ROB_200-026-0", "x");
    const DispatchResult r = dispatch(rob, 0x0006, 2, Report().u8(0x4003, 0x30, 0xFF).span());
    check(r_str(r, "power_on_behavior", "previous") && !r.merged.find("power_on_behavior_l2"),
          "ROB_200-026-0 power_on_behavior bare");
    check(is_write(encode(rob, "power_on_behavior", str("on")), 0x0006, 0x4003, 0x30, 1),
          "ROB_200-026-0 power_on_behavior write");
}

// m.onOff / m.light configureReporting: genOnOff bound, onOff {0, 65000, 1}, per channel.
const Cfg kOnOffCfgT4[] = {
    {"ROB_200-012-0", "x", {1, 2}}, {"ROB_200-026-1", "x", {1, 2}}, {"ROB_200-050-0", "x", {1, 2, 3, 4, 5}},
    {"SM308-2CH", "x", {1, 2}}, {"CH/Socket/2", "x", {1, 2}}, {"LK Dimmer", "x", {3}},
    {"UFH", "x", {1, 2, 3, 4, 5, 6, 7, 8}}, {"E8331SRY800ZB", "x", {10}}, {"A3N31SR800ZB_xx_C1", "x", {10}},
    {"E8332DST350ZB", "x", {10, 11}}, {"E8332SRY800ZB", "x", {10, 11}}, {"A3N32SR800ZB_xx_C1", "x", {10, 11}},
    {"E8333SRY800ZB", "x", {10, 11, 12}}, {"A3N33SR800ZB_xx_C1", "x", {10, 11, 12}},
    {"2GANG/SWITCH/2", "x", {1, 2}}, {"2GANG/DIMMER/2", "x", {3, 4}}, {"U202DST600ZB", "x", {10, 11}},
    {"U202SRY2KWZB", "x", {10, 11}}, {"Power Strip", "Shelly", {1, 2, 3, 4}}, {"HOMA1005", "x", {1, 2, 3}},
};
// m.light configureReporting: genLevelCtrl bound, currentLevel {5 s, MAX, 1}.
const Cfg kLevelCfgT4[] = {
    {"ROB_200-012-0", "x", {1, 2}}, {"LK Dimmer", "x", {3}}, {"E8332DST350ZB", "x", {10, 11}},
    {"2GANG/DIMMER/2", "x", {3, 4}}, {"U202DST600ZB", "x", {10, 11}},
};

void w2_t4_configure() {
    std::printf("W2-T4 configure\n");
    for (const Cfg& c : kOnOffCfgT4) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff bind + report"); }
    }
    for (const Cfg& c : kLevelCfgT4) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!has_bind(d, ep, 0x0008) || !report_is(d, ep, 0x0008, 0x0000, 0x20, 5, 65000, 1)) {
                std::printf("  %s ep %u\n", c.zm, ep);
                check(false, "currentLevel bind + report");
            }
    }
    // Devices whose channels sit on endpoints 3/4, 10-12: no bind on a missing endpoint 1.
    for (const char* zm : {"LK Dimmer", "2GANG/DIMMER/2", "E8331SRY800ZB", "A3N31SR800ZB_xx_C1", "E8332DST350ZB",
                           "E8332SRY800ZB", "A3N32SR800ZB_xx_C1", "E8333SRY800ZB", "A3N33SR800ZB_xx_C1", "U202DST600ZB",
                           "U202SRY2KWZB"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        bool ep1 = false;
        for (std::size_t i = 0; i < d.bindings_count; ++i) ep1 = ep1 || d.bindings[i].endpoint == 1;
        if (ep1) { std::printf("  %s\n", zm); check(false, "no bind on a missing endpoint 1"); }
    }
    // ROB_200-026-0: reporting.onOff {0, 1 h, 0} on 1/2, meter binds + activePower {5, 1 h, 1},
    // currentSummDelivered {60, 1 h, 1} on 1.
    const PreparedDefinition& rob = def_for("ROB_200-026-0", "x");
    check(onoff_configured(rob, 1, 3600, 0) && onoff_configured(rob, 2, 3600, 0) && has_bind(rob, 1, 0x0B04) &&
          has_bind(rob, 1, 0x0702) && report_is(rob, 1, 0x0B04, 0x050B, 0x29, 5, 3600, 1) &&
          report_is(rob, 1, 0x0702, 0x0000, 0x25, 60, 3600, 1), "ROB_200-026-0 configure");
    // 545D6514: genOnOff bound on every endpoint with a genOnOff client or ID <= 2, onOff reported on 1/2;
    // the button endpoints 21-24 are found at run time (optional rows).
    const PreparedDefinition& lks = def_for("LK Switch", "x");
    check(onoff_configured(lks, 1, 3600, 0) && onoff_configured(lks, 2, 3600, 0), "545D6514 onOff 1 / 2");
    for (std::uint8_t ep : {21, 22, 23, 24})
        check(bind_optional(lks, find_bind(lks, ep, 0x0006)), "545D6514 optional genOnOff bind 21-24");
    // 545D6102: lightingBallastCfg on 3; genOnOff + genLevelCtrl on 21/22, genScenes on 23/24 (optional).
    const PreparedDefinition& lkd = def_for("LK Dimmer", "x");
    check(has_bind(lkd, 3, 0x0301) && !bind_optional(lkd, find_bind(lkd, 3, 0x0301)), "545D6102 ballast bind on 3");
    for (std::uint8_t ep : {21, 22})
        check(bind_optional(lkd, find_bind(lkd, ep, 0x0006)) && bind_optional(lkd, find_bind(lkd, ep, 0x0008)),
              "545D6102 optional switch binds 21 / 22");
    for (std::uint8_t ep : {23, 24})
        check(bind_optional(lkd, find_bind(lkd, ep, 0x0005)), "545D6102 optional scene binds 23 / 24");
    // tuyaBase: the magic packet.
    for (const Row& r : kRowsT4)
        if (std::strncmp(r.zm, "TS0", 3) == 0 && !has_magic_packet(def_for(r.zm, r.manu))) {
            std::printf("  %s\n", r.model);
            check(false, "Tuya magic packet");
        }
    // m.light without configureReporting (SM309-S-2CH): no reporting.
    check(def_for("SM309-S-2CH", "x").reports_count == 0, "SM309-S-2CH no reports");
    // Shelly: the meter clusters bound on every channel (D2: endpoint 0 = every endpoint that lists them).
    const PreparedDefinition& sh = def_for("Power Strip", "Shelly");
    check(has_bind(sh, 0, 0x0B04) && has_bind(sh, 0, 0x0702), "S4PL-00416EU meter binds");
}

// QA: tuyaOnOff({powerOnBehavior2}) per channel (manuSpecificTuya3 0xD010), backlightModeOffOn (genOnOff
// 0x5000), power_on_behavior_1 (0x8002) bare on the wall switches, commandTuyaAction buttons.
void w2_t4_tuya() {
    std::printf("W2-T4 QA\n");
    const PreparedDefinition& q2 = def_for("TS0726", "_TZ3000_ssup6h68");
    check(r_str(dispatch(q2, 0xE001, 2, Report().u8(0xD010, 0x30, 2).span()), "power_on_behavior_l2", "previous"),
          "QAT42Z2 power_on_behavior_l2");
    check(is_write(encode(q2, "power_on_behavior", str("on")), 0xE001, 0xD010, 0x30, 1), "QAT42Z2 power_on_behavior write");
    const DispatchResult qb = dispatch(q2, 0x0006, 2, Report().u8(0x5000, 0x30, 1).span());
    check(r_bool(qb, "backlight_mode", true) && !qb.merged.find("backlight_mode_l2"), "QAT42Z2 backlight_mode bare");
    check(is_write(encode(q2, "backlight_mode", str("OFF")), 0x0006, 0x5000, 0x30, 0), "QAT42Z2 backlight_mode write");
    // buttonLookup {1_up: 4, 1_down: 1, 2_up: 5, 2_down: 2, 3_up: 6, 3_down: 3}; actionLookup {button: 0}.
    const PreparedDefinition& q3 = def_for("TS0726", "_TZ3000_kt6xxa4o");
    check(std::strcmp(r_action(command_in(q3, 0x0006, 4, {0xFD, 0x00})), "button_1_up") == 0, "QAT42Z3 button_1_up");
    check(std::strcmp(r_action(command_in(q3, 0x0006, 3, {0xFD, 0x00})), "button_3_down") == 0, "QAT42Z3 button_3_down");
    check(std::strcmp(r_action(command_in(q3, 0x0006, 6, {0xFD, 0x00})), "button_3_up") == 0, "QAT42Z3 button_3_up");
    check(!command_in(q3, 0x0006, 4, {0xFD, 0x01}).merged.find("action"), "QAT42Z3 value 1: no action");
    check(std::strcmp(r_action(command_in(def_for("TS0726", "_TZ3000_wopf2sox"), 0x0006, 2, {0xFD, 0x00})),
                      "button_2_down") == 0, "QAT42Z1 button_2_down");
    const PreparedDefinition& h = def_for("TS0003", "_TZ3000_pmsxmttq");
    const DispatchResult hp = dispatch(h, 0x0006, 3, Report().u8(0x8002, 0x30, 2).u8(0x5000, 0x30, 0).span());
    check(r_str(hp, "power_on_behavior", "previous") && r_bool(hp, "backlight_mode", false) &&
          !hp.merged.find("power_on_behavior_right"), "QAT42Z3H settings bare");
    check(is_write(encode(h, "power_on_behavior", str("off")), 0x0006, 0x8002, 0x30, 0) &&
          is_write(encode(h, "backlight_mode", flag(true)), 0x0006, 0x5000, 0x30, 1), "QAT42Z3H writes");
}

// Schneider: visaConfiguration (0xFC04), light-switch configuration (0xFF17), ballast (0x0301),
// the Wiser curtain on genLevelCtrl, actions from the LK front buttons.
void w2_t4_schneider() {
    std::printf("W2-T4 Schneider\n");
    // addVisaConfigurationCluster(UINT8), visaIndicatorMode([0, 1, 2, 3]): device-wide, bare.
    const PreparedDefinition& sry = def_for("E8332SRY800ZB", "x");
    const DispatchResult v = dispatch(sry, 0xFC04, 10, Report(0x105E).u8(0x0000, 0x20, 2).u8(0x0001, 0x20, 1)
                                                         .u8(0x0002, 0x20, 0).span());
    check(r_str(v, "indicator_luminance_level", "60") && r_str(v, "indicator_color", "blue") &&
          r_str(v, "indicator_mode", "reverse_with_load") && !v.merged.find("indicator_mode_l1"),
          "E8332SRY800ZB indicator settings bare");
    check(is_write(encode(sry, "indicator_mode", str("always_on")), 0xFC04, 0x0002, 0x20, 3, 0x105E) &&
          is_write(encode(sry, "indicator_luminance_level", str("20")), 0xFC04, 0x0000, 0x20, 4, 0x105E) &&
          is_write(encode(sry, "indicator_color", str("white")), 0xFC04, 0x0001, 0x20, 0, 0x105E),
          "E8332SRY800ZB indicator writes (uint8)");
    const PreparedDefinition& srn = def_for("A3N33SR800ZB_xx_C1", "x");
    check(r_str(dispatch(srn, 0xFC04, 10, Report(0x105E).u8(0x0002, 0x20, 2).span()), "indicator_mode", "always_off") &&
          is_write(encode(srn, "indicator_mode", str("consistent_with_load")), 0xFC04, 0x0002, 0x20, 1, 0x105E),
          "E8333SRY800ZB_NEW indicator_mode");
    // E8332DST350ZB: addVisaConfigurationCluster(ENUM8), visaIndicatorMode([2, 0, 3, 1]).
    const PreparedDefinition& dst = def_for("E8332DST350ZB", "x");
    check(r_str(dispatch(dst, 0xFC04, 10, Report(0x105E).u8(0x0002, 0x30, 2).span()), "indicator_mode",
                "reverse_with_load"), "E8332DST350ZB indicator_mode 2 = reverse_with_load");
    check(is_write(encode(dst, "indicator_mode", str("always_on")), 0xFC04, 0x0002, 0x30, 1, 0x105E) &&
          is_write(encode(dst, "indicator_color", str("blue")), 0xFC04, 0x0001, 0x30, 1, 0x105E),
          "E8332DST350ZB indicator writes (enum8)");
    check(r_float(dispatch(dst, 0x0008, 11, Report().u8(0x0000, 0x20, 77).span()), "brightness_l2") == 77,
          "E8332DST350ZB brightness_l2");

    // 545D6514 / 545D6102: indicatorMode / switchActions per button endpoint (0xFF17, enum8, manu 0x105E).
    const PreparedDefinition& lks = def_for("LK Switch", "x");
    check(r_str(dispatch(lks, 0xFF17, 22, Report(0x105E).u8(0x0000, 0x30, 4).span()), "indicator_mode_s2",
                "flash_on_click"), "545D6514 indicator_mode_s2");
    check(r_str(dispatch(lks, 0xFF17, 24, Report(0x105E).u8(0x0001, 0x30, 254).span()), "switch_actions_s4",
                "light_opposite"), "545D6514 switch_actions_s4");
    check(is_write(encode(lks, "indicator_mode", str("always_off")), 0xFF17, 0x0000, 0x30, 3, 0x105E) &&
          is_write(encode(lks, "switch_actions", str("dimmer_opposite")), 0xFF17, 0x0001, 0x30, 253, 0x105E),
          "545D6514 indicator_mode / switch_actions writes");
    // fz.command_on / command_off postfixed with the button's endpoint name.
    check(std::strcmp(r_action(command_in(lks, 0x0006, 21, {0x01})), "on_s1") == 0, "545D6514 on_s1");
    check(std::strcmp(r_action(command_in(lks, 0x0006, 24, {0x00})), "off_s4") == 0, "545D6514 off_s4");

    const PreparedDefinition& lkd = def_for("LK Dimmer", "x");
    const DispatchResult b = dispatch(lkd, 0x0301, 3, Report().u8(0x0010, 0x20, 10).u8(0x0011, 0x20, 200).span());
    check(r_float(b, "ballast_minimum_level_l1") == 10 && r_float(b, "ballast_maximum_level_l1") == 200,
          "545D6102 ballast levels");
    check(r_str(dispatch(lkd, 0x0301, 3, Report(0x105E).u8(0xE000, 0x30, 2).span()), "dimmer_mode_l1", "RL"),
          "545D6102 dimmer_mode RL");
    check(is_write(encode(lkd, "dimmer_mode", str("RC")), 0x0301, 0xE000, 0x30, 1, 0x105E) &&
          is_write(encode(lkd, "ballast_maximum_level", num(250)), 0x0301, 0x0011, 0x20, 250),
          "545D6102 dimmer_mode / ballast writes");
    check(r_float(dispatch(lkd, 0x0008, 3, Report().u8(0x0011, 0x20, 128).span()), "on_level_l1") == 128,
          "545D6102 on_level_l1");
    check(std::strcmp(r_action(command_in(lkd, 0x0006, 21, {0x01})), "on_s1") == 0, "545D6102 on_s1");
    const DispatchResult mv = command_in(lkd, 0x0008, 22, {0x01, 0x00, 0x32});
    check(std::strcmp(r_action(mv), "brightness_move_up_s2") == 0 && r_float(mv, "action_rate") == 50,
          "545D6102 brightness_move_up_s2");
    check(std::strcmp(r_action(command_in(lkd, 0x0008, 21, {0x07})), "brightness_stop_s1") == 0,
          "545D6102 brightness_stop_s1 (stop with on/off)");
    check(std::strcmp(r_action(command_in(lkd, 0x0005, 23, {0x05, 0x00, 0x00, 0x03})), "recall_3_s3") == 0,
          "545D6102 recall_3_s3");

    // MEG5126-0300/MEG5172-0000: ballast + wiser dimmer_mode bare, buttons left_btn 22 / right_btn 21.
    const PreparedDefinition& meg = def_for("2GANG/DIMMER/2", "x");
    const DispatchResult mb = dispatch(meg, 0x0301, 4, Report().u8(0x0010, 0x20, 3).span());
    check(r_float(mb, "ballast_minimum_level") == 3 && !mb.merged.find("ballast_minimum_level_left"),
          "MEG5172 ballast_minimum_level bare");
    check(r_str(dispatch(meg, 0x0301, 3, Report(0x105E).u8(0xE000, 0x30, 3).span()), "dimmer_mode", "rl_led"),
          "MEG5172 dimmer_mode rl_led");
    check(is_write(encode(meg, "dimmer_mode", str("auto")), 0x0301, 0xE000, 0x30, 0, 0x105E), "MEG5172 dimmer_mode write");
    check(r_str(dispatch(meg, 0xFF17, 21, Report(0x105E).u8(0x0001, 0x30, 4).span()), "switch_actions_right_btn",
                "scene") &&
          r_str(dispatch(meg, 0xFF17, 22, Report(0x105E).u8(0x0000, 0x30, 1).span()), "indicator_mode_left_btn",
                "always_on"), "MEG5172 button settings");
    check(r_float(dispatch(meg, 0x0008, 4, Report().u8(0x0000, 0x20, 99).span()), "brightness_left") == 99,
          "MEG5172 brightness_left");

    // Wiser curtain (visaWiserCurtain): position = currentLevel 0-255 -> 0-100, transition = onOffTransitionTime / 10.
    const PreparedDefinition& scn = def_for("E8332SCN300ZB", "x");
    const DispatchResult c = dispatch(scn, 0x0008, 11, Report().u8(0x0000, 0x20, 128).u16(0x0010, 0x21, 50).span());
    check(r_float(c, "position_l2") == 50 && approx(r_float(c, "transition_l2"), 5), "E8332SCN300ZB position / transition");
    check(is_cmd(encode(scn, "position", num(50)), 0x0008, 0x04, {0x80, 0x00, 0x00, 0x00, 0x00}),
          "E8332SCN300ZB position -> moveToLevelWithOnOff");
    check(is_write(encode(scn, "transition", num(3)), 0x0008, 0x0010, 0x21, 30), "E8332SCN300ZB transition write");
    RuntimeContext& ctx = test_ctx();
    ctx.tz_cluster_override = 0xFFFF;
    const Encoded open = encode(scn, "state", str("OPEN"), &ctx);
    const std::uint16_t open_cluster = ctx.tz_cluster_override == 0xFFFF ? open.cluster : ctx.tz_cluster_override;
    ctx.tz_cluster_override = 0xFFFF;
    const Encoded stop = encode(scn, "state", str("STOP"), &ctx);
    const std::uint16_t stop_cluster = ctx.tz_cluster_override == 0xFFFF ? stop.cluster : ctx.tz_cluster_override;
    ctx.tz_cluster_override = 0xFFFF;
    const Encoded close = encode(scn, "state", str("CLOSE"), &ctx);
    const std::uint16_t close_cluster = ctx.tz_cluster_override == 0xFFFF ? close.cluster : ctx.tz_cluster_override;
    ctx.tz_cluster_override = 0xFFFF;
    check(open.ok && open_cluster == 0x0006 && open.frame.size() == 3 && open.frame[2] == 0x01, "curtain OPEN -> on");
    check(close.ok && close_cluster == 0x0006 && close.frame.size() == 3 && close.frame[2] == 0x00, "curtain CLOSE -> off");
    check(stop.ok && stop_cluster == 0x0008 && stop.frame.size() == 5 && stop.frame[2] == 0x03, "curtain STOP -> stop");
    const DispatchResult cv = dispatch(scn, 0xFC04, 10, Report(0x105E).u8(0x0004, 0x20, 1).u8(0x0005, 0x20, 2).span());
    check(r_str(cv, "motor_type_2", "pulse_motor") && r_str(cv, "curtain_status_1", "closing") &&
          !cv.merged.find("position_l1"), "E8332SCN300ZB motor_type_2 / curtain_status_1");
    check(is_write(encode(scn, "motor_type_1", str("pulse_motor")), 0xFC04, 0x0003, 0x20, 1, 0x105E),
          "E8332SCN300ZB motor_type_1 write");
    const PreparedDefinition& scn1 = def_for("E8331SCN200ZB", "x");
    check(r_float(dispatch(scn1, 0x0008, 10, Report().u8(0x0000, 0x20, 255).span()), "position_l1") == 100 &&
          r_str(dispatch(scn1, 0xFC04, 10, Report(0x105E).u8(0x0003, 0x20, 0).span()), "motor_type_1", "ac_motor"),
          "E8331SCN200ZB position_l1 / motor_type_1");

    // CCTFR6000: the schneiderCycleTime settings per channel.
    const PreparedDefinition& ufh = def_for("UFH", "x");
    check(r_float(dispatch(ufh, 0xFF16, 8, Report(0x105E).u16(0x0010, 0x21, 900).span()), "cycle_time_8") == 900,
          "CCTFR6000 cycle_time_8");
}

// ROBB / Samotech / Shelly meters, ROBB light effect.
void w2_t4_misc() {
    std::printf("W2-T4 meters, lights\n");
    // ROB_200-026-0: multiEndpointSkip power / energy.
    const PreparedDefinition& rob = def_for("ROB_200-026-0", "x");
    const DispatchResult re = dispatch(rob, 0x0702, 1, Report().raw(0x0000, 0x25, {0x10, 0x27, 0, 0, 0, 0}).span());
    check(re.merged.find("energy") && !re.merged.find("energy_l1"), "ROB_200-026-0 energy bare");
    // ROB_200-026-1 / SM308-2CH: m.electricityMeter() without endpointNames, published bare.
    for (const char* zm : {"ROB_200-026-1", "SM308-2CH"}) {
        const DispatchResult m = dispatch(def_for(zm, "x"), 0x0B04, 1, Report().u16(0x050B, 0x29, 120)
                                                                     .u16(0x0508, 0x21, 500).u16(0x0505, 0x21, 230).span());
        if (r_float(m, "power") != 120 || !m.merged.find("current") || !m.merged.find("voltage") ||
            m.merged.find("current_1") || m.merged.find("current_l1")) {
            std::printf("  %s\n", zm);
            check(false, "meter bare");
        }
    }
    // S4PL-00416EU: m.electricityMeter({endpointNames: ["1".."4"], acFrequency}).
    const PreparedDefinition& sh = def_for("Power Strip", "Shelly");
    const DispatchResult s = dispatch(sh, 0x0B04, 2, Report().u16(0x050B, 0x29, 40).u16(0x0505, 0x21, 229)
                                                      .u16(0x0300, 0x21, 50).span());
    check(r_float(s, "power_2") == 40 && r_float(s, "voltage_2") == 229 && r_float(s, "ac_frequency_2") == 50 &&
          !s.merged.find("voltage"), "S4PL-00416EU meter per channel");
    check(dispatch(sh, 0x0702, 4, Report().raw(0x0000, 0x25, {0x10, 0x27, 0, 0, 0, 0}).span()).merged.find("energy_4"),
          "S4PL-00416EU energy_4");
    // m.light effect: genIdentify triggerEffect (blink = 0, variant 0).
    check(is_cmd(encode(def_for("ROB_200-012-0", "x"), "effect", str("blink")), 0x0003, 0x40, {0x00, 0x00}),
          "ROB_200-012-0 effect write");
    check(r_float(dispatch(def_for("SM309-S-2CH", "x"), 0x0008, 2, Report().u8(0x0000, 0x20, 30).span()),
                  "brightness_2") == 30, "SM309-S-2CH brightness_2");
}

// ── C5D: the binds, reporting and decoders the hub supplement used to cover ──
//
// The hub supplement now leaves a cluster to the definition when the definition binds it, decodes
// it or exposes its key (zhac-components C5). These definitions relied on the supplement for what
// z2m's own configure does. Expected rows = z2m's configure run against a mock device (the C5
// reviewer's oracle, z2m_configure.js, re-run recording every item's endpoint, interval and change).

// The registered definition with this `.model`, in the hub's registry order. A generated name `<model id>_<manufacturer>` (what the
// generator called a definition before Task 32 gave them z2m's names, e.g. TS0601__TZE200_4mh6tyyo) is the definition registered for
// that fingerprint: the rows below keep selecting the same definitions.
const PreparedDefinition& def_model(const char* model) {
    for (const PreparedDefinition* d : all())
        if (d && d->model && std::strcmp(d->model, model) == 0) return *d;
    if (const char* sep = std::strstr(model, "__")) {
        const std::string zm(model, sep);
        if (const PreparedDefinition* d = find_definition(zm.c_str(), sep + 1, all())) return *d;
    }
    static const PreparedDefinition kNone{};
    std::printf("  model %s is not registered\n", model);
    check(false, "definition registered");
    return kNone;
}

struct CBind { std::uint8_t ep; std::uint16_t cluster; bool optional; };
struct CRep {
    std::uint8_t ep; std::uint16_t cluster; std::uint16_t attr; std::uint8_t type;
    std::uint16_t min, max; std::uint32_t change; bool optional;
};
struct CRow { const char* model; std::initializer_list<CBind> binds; std::initializer_list<CRep> reports; };

constexpr CBind kBindPower{1, 0x0001, false};
constexpr CBind kBindOnOff{1, 0x0006, false};
constexpr CBind kBindLevel{1, 0x0008, false};
// m.battery(): batteryPercentageRemaining {1_HOUR, MAX, 10}.
constexpr CRep kRepBattery{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, false};
// m.onOff() / tuyaLight({configureReporting: true}): onOff {MIN, MAX, 1}.
constexpr CRep kRepOnOff{1, 0x0006, 0x0000, 0x10, 0, 65000, 1, false};
// reporting.batteryPercentageRemaining(endpoint): {HOUR, MAX, 0}.
constexpr CRep kRepBatteryReporting{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, false};
// ewelinkBattery(): percentage {3600, 7200, 2}, voltage {3600, 7200, 100}.
constexpr CRep kRepEwelinkPct{1, 0x0001, 0x0021, 0x20, 3600, 7200, 2, false};
constexpr CRep kRepEwelinkVolt{1, 0x0001, 0x0020, 0x20, 3600, 7200, 100, false};

const CRow kC5dRows[] = {
    {"AY-204Z", {kBindPower}, {kRepBattery}},                                   // tuya.ts #AY-204Z m.battery
    {"TS1101__TZ3000_7ysdnebc", {kBindOnOff}, {kRepOnOff}},                     // #TS1101_dimmer_module_2ch
    {"TS1002__TZ3000_etufnltx", {kBindPower}, {kRepBattery}},                   // #F00XN00-04-1
    {"TS0601__TZ3000_kkerjand", {kBindPower}, {kRepBattery}},                   // #SZT06 V2.0
    {"TS0049__TZ3000_kz1anoi8", {kBindPower, kBindOnOff}, {kRepBattery, kRepOnOff}},   // #HZ-WT02
    {"TS0601__TZ3000_uim07oem", {kBindOnOff}, {}},                              // #TS0601_switch
    {"TS0001__TZ3210_7vgttna6", {kBindOnOff}, {}},                              // #TS0001_fingerbot
    {"TS0001__TZ3210_a04acm9s", {kBindOnOff}, {}},
    {"TS0001__TZ3210_cm9mbpr1", {kBindOnOff}, {}},
    {"TS0001__TZ3210_dse8ogfy", {kBindOnOff}, {}},
    {"TS0001__TZ3210_j4pdtz9v", {kBindOnOff}, {}},
    {"TS0207__TZ3210_p68kms0l", {kBindPower}, {kRepBattery}},                   // #RB-SRAIN01
    {"TS0207__TZ3210_tgvtvdoc", {kBindPower}, {kRepBattery}},
    {"TS0049__TZ3290_ixd9mvv4", {kBindPower, kBindOnOff}, {kRepBattery, kRepOnOff}},   // #LYAI-14
    // #TS0601_dimmer_1_gang_1: reporting.onOff {max: 0} = {0, 0, 0}; reporting.brightness {max: 0} = {1, 0, 1}.
    {"TS0601__TZE200_4mh6tyyo", {kBindOnOff, kBindLevel},
     {{1, 0x0006, 0x0000, 0x10, 0, 0, 0, false}, {1, 0x0008, 0x0000, 0x20, 1, 0, 1, false}}},
    {"TS0601__TZE200_ykgar0ow", {kBindOnOff, kBindLevel},
     {{1, 0x0006, 0x0000, 0x10, 0, 0, 0, false}, {1, 0x0008, 0x0000, 0x20, 1, 0, 1, false}}},
    {"TS0601__TZE200_juzago6i", {kBindPower}, {kRepBattery}},                   // #TS0601-PIR-Sensor
    {"TS0601_switch_1_gang", {kBindOnOff}, {}},
    {"TS0601_din", {kBindOnOff}, {}},
    {"TS0501B_dimmer", {kBindOnOff}, {kRepOnOff}},
    {"TS004F__TZ3000_egvb1p2g", {kBindPower, kBindOnOff}, {kRepBatteryReporting}},   // moes.ts #ERS-10TZBVB-AA
    {"TS004F__TZ3000_ja5osu5g", {kBindPower, kBindOnOff}, {kRepBatteryReporting}},
    {"TS004F__TZ3000_kaflzta4", {kBindPower, kBindOnOff}, {kRepBatteryReporting}},
    {"TS004F__TZ3000_kjfzuycl", {kBindPower, kBindOnOff}, {kRepBatteryReporting}},
    {"TS004F__TZ3000_lrfvzq1e", {kBindPower, kBindOnOff}, {kRepBatteryReporting}},
    {"TS0601__TZE200_amp6tsvy", {kBindOnOff}, {}},                              // moes.ts #ZTS-EU_1gang
    {"TS0601__TZE200_tviaymwx", {kBindOnOff}, {}},
    {"ZTS-EU_1gang", {kBindOnOff}, {}},
    {"SNZB-01-KF", {kBindPower}, {kRepEwelinkPct, kRepEwelinkVolt}},           // sonoff.ts ewelinkBattery
    {"SNZB-03", {kBindPower}, {kRepEwelinkPct, kRepEwelinkVolt}},
    {"SNZB-04", {kBindPower}, {kRepEwelinkPct, kRepEwelinkVolt}},
    {"SNZB-04P", {kBindPower}, {kRepEwelinkPct, kRepEwelinkVolt}},
    {"4512793", {kBindPower}, {kRepBattery}},                                   // namron.ts m.battery
    {"SBBT-102C", {kBindOnOff}, {}},                                            // shelly.ts
    {"SBBT-104CUS", {kBindOnOff, kBindLevel}, {}},
    {"SBRC-005B-B", {kBindOnOff, kBindLevel}, {}},
    {"BN-600085", {kBindOnOff, kBindLevel, {1, 0x0300, false}}, {}},           // dresden_elektronik.ts
    // m.commands*({endpointNames: ["1", "2"]}): endpoint 2 is bound when the device has it.
    {"BN-600087", {kBindOnOff, kBindLevel, {1, 0x0300, false}, {2, 0x0006, true}, {2, 0x0008, true},
                   {2, 0x0300, true}}, {}},
    // lidl.ts #PSBZS A1: reporting.onOff {max: 0xffff} = {0, 65535, 0}.
    {"PSBZS A1", {kBindOnOff}, {{1, 0x0006, 0x0000, 0x10, 0, 65535, 0, false}}},
    // nodon.ts #IRB-4-1-00 m.humidity: measuredValue {10_SECONDS, 1_HOUR, 100}.
    {"IRB-4-1-00", {{1, 0x0405, false}}, {{1, 0x0405, 0x0000, 0x21, 10, 3600, 100, false}}},
};

void c5d_configure() {
    std::printf("C5D binds + reporting\n");
    for (const CRow& row : kC5dRows) {
        const PreparedDefinition& d = def_model(row.model);
        for (const CBind& b : row.binds) {
            const BindingSpec* got = find_bind(d, b.ep, b.cluster);
            if (!got || bind_optional(d, got) != b.optional) {
                std::printf("  %s bind ep %u cluster 0x%04X%s\n", row.model, b.ep, b.cluster,
                            got ? " (optional flag)" : "");
                check(false, "z2m bind");
            }
        }
        for (const CRep& r : row.reports) {
            const ReportingSpec* got = find_report(d, r.ep, r.cluster, r.attr);
            if (!report_is(d, r.ep, r.cluster, r.attr, r.type, r.min, r.max, r.change) ||
                ((got->flags & kReportFlagOptional) != 0) != r.optional) {
                std::printf("  %s report ep %u 0x%04X/0x%04X\n", row.model, r.ep, r.cluster, r.attr);
                check(false, "z2m report");
            }
        }
    }
    // TYZGTH1CH-D1RF: tuyaOnOff decodes and writes genOnOff but z2m binds nothing.
    check(!has_bind(def_model("TS000F__TZ3218_7fiyo3kv"), 1, 0x0006), "TYZGTH1CH-D1RF: no bind z2m does not make");
}

// C-1: keys the definition exposes but could not produce once the supplement stepped back.
void c5d_decoders() {
    std::printf("C5D decoders\n");
    // fz.on_off + tz.on_off: TS0001_fingerbot ×5 and TYZGTH1CH-D1RF.
    for (const char* model : {"TS0001__TZ3210_7vgttna6", "TS0001__TZ3210_a04acm9s", "TS0001__TZ3210_cm9mbpr1",
                              "TS0001__TZ3210_dse8ogfy", "TS0001__TZ3210_j4pdtz9v", "TS000F__TZ3218_7fiyo3kv"}) {
        const PreparedDefinition& d = def_model(model);
        if (!r_bool(onoff_report(d, 1, true), "state", true) || !r_bool(onoff_report(d, 1, false), "state", false) ||
            !is_cmd(encode(d, "state", str("ON")), 0x0006, 0x01, {}) ||
            !is_cmd(encode(d, "state", str("OFF")), 0x0006, 0x00, {})) {
            std::printf("  %s\n", model);
            check(false, "genOnOff state decode + write");
        }
    }
    // fz.battery: batteryPercentageRemaining 0x0021 counts half percent (z2m divides by 2).
    for (const char* model : {"TS0049__TZ3290_ixd9mvv4", "TS0207__TZ3210_p68kms0l", "TS0207__TZ3210_tgvtvdoc",
                              "TS0601__TZE200_juzago6i"}) {
        const DispatchResult r = dispatch(def_model(model), 0x0001, 1, Report().u8(0x0021, 0x20, 150).span());
        if (!approx(r_float(r, "battery"), 75)) { std::printf("  %s\n", model); check(false, "genPowerCfg battery"); }
    }
    // LYAI-14 fz.on_off; TS0601_dimmer_1_gang_1 fz.on_off + fz.brightness.
    check(r_bool(onoff_report(def_model("TS0049__TZ3290_ixd9mvv4"), 1, true), "state", true), "LYAI-14 genOnOff state");
    for (const char* model : {"TS0601__TZE200_4mh6tyyo", "TS0601__TZE200_ykgar0ow"}) {
        const PreparedDefinition& d = def_model(model);
        if (!r_bool(onoff_report(d, 1, false), "state", false) ||
            r_float(dispatch(d, 0x0008, 1, Report().u8(0x0000, 0x20, 120).span()), "brightness") != 120) {
            std::printf("  %s\n", model);
            check(false, "dimmer genOnOff / genLevelCtrl decode");
        }
    }
}

// z2m tuyaBase({queryOnConfigure: true}) — every z2m definition whose configure sends the Tuya
// dataQuery, as its fingerprints (zigbeeModel-only entries with any manufacturer).
struct QPair { const char* zm; const char* manu; };
const QPair kQueryOnConfigure[] = {
    // girier.ts #TS0601_GIRIER
    {"TS0601", "_TZE28C1000000_ntqql63p"},
    // iotperfect.ts #PF-PM02D-TYZ
    {"TS0601", "_TZE200_vrjkcam9"}, {"TS0601", "_TZE28C1000000_v5xjyphj"}, {"TS0601", "_TZE200_d0ypnbvn"},
    {"TS0601", "_TZE204_v5xjyphj"}, {"TS0601", "_TZE204_d0ypnbvn"}, {"TS0601", "_TZE284_v5xjyphj"},
    {"TS0601", "_TZE284_d0ypnbvn"},
    // lincukoo.ts #CZF02
    {"TS0601", "_TZE284_gw05grph"}, {"TS0601", "_TZE284_chcnj5st"}, {"TS0601", "_TZE284_pislt0wa"},
    {"TS0601", "_TZE2841000000_gw05grph"}, {"TS0601", "_TZE2841000000_chcnj5st"},
    {"TS0601", "_TZE2841000000_pislt0wa"},
    // lincukoo.ts #TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE284_aghfucwi"}, {"TS0601", "_TZE284_2qx7sivb"}, {"TS0601", "_TZE284_8sejxcue"},
    {"TS0601", "_TZE284_7trh4ihp"}, {"TS0601", "_TZE2841000000_aghfucwi"}, {"TS0601", "_TZE2841000000_2qx7sivb"},
    {"TS0601", "_TZE2841000000_8sejxcue"}, {"TS0601", "_TZE2841000000_7trh4ihp"},
    // automaton.ts #CH8Z
    {"TS0601", "_TZE284_1oft6qso"},
    // moes.ts #ZC-LS02
    {"TS0601", "_TZE284_koxaopnk"},
    // moes.ts #ZM6LT1
    {"TS0601", "_TZE28C1000000_2fnssffc"}, {"TS0601", "_TZE284_2fnssffc"}, {"TS0601", "_TZE284_y7hpvgyp"},
    // moes.ts #ZM7LT3
    {"TS0601", "_TZE284_cf4b5ktf"}, {"TS0601", "_TZE28C1000000_cf4b5ktf"},
    // mowe.ts #MW836P
    {"TS0601", "_TZE284_mexuq6lm"},
    // neo.ts #NAS-AB02B0
    {"TS0601", "_TZE200_d0yu2xgi"}, {"0yu2xgi", "x"},
    // neo.ts #NAS-AB02B2
    {"TS0601", "_TZE200_t1blo2bj"}, {"TS0601", "_TZE204_t1blo2bj"}, {"TS0601", "_TZE204_q76rtoa9"}, {"1blo2bj", "x"},
    {"lrfgpny", "x"}, {"q76rtoa9", "x"},
    // neo.ts #NAS-AB06B2
    {"TS0601", "_TZE200_nlrfgpny"}, {"TS0601", "_TZE284_nlrfgpny"}, {"TS0601", "_TZE204_nlrfgpny"},
    {"TS0601", "_TZE2841000000_nlrfgpny"},
    // neo.ts #NAS-WV03B
    {"TS0601", "_TZE204_rzrrjkz2"}, {"TS0601", "_TZE284_rzrrjkz2"}, {"TS0601", "_TZE204_uab532m0"},
    {"TS0601", "_TZE284_uab532m0"}, {"TS0601", "_TZE204_nnhwcvbk"}, {"TS0601", "_TZE284_nnhwcvbk"},
    {"TS0601", "_TZE204_z7a2jmyy"}, {"TS0601", "_TZE284_z7a2jmyy"}, {"TS0601", "_TZE204_4fblxpma"},
    {"TS0601", "_TZE284_4fblxpma"},
    // nous.ts #D4Z
    {"TS0601", "_TZE204_loejka0i"}, {"TS0601", "_TZE284_loejka0i"}, {"TS0601", "_TZE200_loejka0i"},
    // nous.ts #D5Z
    {"TS0601", "_TZE204_t9ffmdin"},
    // nous.ts #D1Z
    {"TS0601", "_TZE204_vfnf7zhq"},
    // nova_digital.ts #ZCMR-1
    {"TS0601", "_TZE204_dqy15zxy"},
    // nova_digital.ts #MS-TRI-ZB
    {"TS0601", "_TZE20C1000000_9segdjw4"},
    // sygonix.ts #SY-6872860
    {"TS0601", "_TZE284_hva0ao7p"},
    // tuya.ts #EAYCBM-Z-1P
    {"TS0601", "_TZE204_davzgqq0"},
    // tuya.ts #TS020C
    {"TS020C", "x"},
    // tuya.ts #TS0601_temperature_humidity_sensor_2
    {"TS0601", "_TZE200_yjjdcqsq"}, {"TS0601", "_TZE284_9yapgbuv"}, {"TS0601", "_TZE200_9yapgbuv"},
    {"TS0601", "_TZE200_utkemkbs"}, {"TS0601", "_TZE204_utkemkbs"}, {"TS0601", "_TZE284_utkemkbs"},
    {"TS0601", "_TZE204_9yapgbuv"}, {"TS0601", "_TZE204_upagmta9"}, {"TS0601", "_TZE200_cirvgep4"},
    {"TS0601", "_TZE204_d7lpruvi"}, {"TS0601", "_TZE200_upagmta9"}, {"TS0601", "_TZE204_yjjdcqsq"},
    {"TS0601", "_TZE204_jygvp6fk"}, {"TS0601", "_TZE204_cirvgep4"}, {"TS0601", "_TZE284_yjjdcqsq"},
    {"TS0601", "_TZE200_d7lpruvi"}, {"TS0601", "_TZE284_hdyjyqjm"}, {"TS0601", "_TZE284_d7lpruvi"},
    {"TS0601", "_TZE284_upagmta9"}, {"TS0601", "_TZE204_ksz749x8"}, {"TS0601", "_TZE204_1wnh8bqp"},
    {"TS0601", "_TZE284_1wnh8bqp"}, {"TS0601", "_TZE284_ksz749x8"}, {"TS0601", "_TZE204_kwi6bbk4"},
    // tuya.ts #TS0601_temperature_humidity_sensor_3
    {"TS0601", "_TZE200_s1xgth2u"}, {"TS0601", "_TZE200_t3xd7l44"}, {"TS0601", "_TZE284_kdqrazmy"},
    // tuya.ts #TS0601_temperature_humidity_sensor_4
    {"TS0601", "_TZE284_9ern5sfh"},
    // tuya.ts #ZTH05Z
    {"TS0601", "_TZE200_vvmbj46n"}, {"TS0601", "_TZE284_vvmbj46n"}, {"TS0601", "_TZE200_w6n8jeuu"},
    {"TS0601", "_TZE284_cwyqwqbf"}, {"TS0601", "_TZE284_qf5mzewi"}, {"TS0601", "_TZE2841000000_qf5mzewi"},
    // tuya.ts #TS0601_air_quality_sensor_3
    {"TS0601", "_TZE204_vw5ufrvc"},
    // tuya.ts #TS0601_co2_temperature_humidity_sensor
    {"TS0601", "_TZE204_pkpfn9hc"},
    // tuya.ts #JKD-839Z
    {"TS0601", "_TZE204_mqij5jas"},
    // tuya.ts #ZB-DG03
    {"TS0601", "_TZE204_v6iczj35"},
    // tuya.ts #TS0601_smoke_co
    {"TS0601", "_TZE284_6ycgarab"}, {"TS0601", "_TZE284_aoah6bv8"}, {"TS0601", "_TZE2841000000_6ycgarab"},
    // tuya.ts #Pro Line X10
    {"TS0601", "_TZE284_rfpyqax9"}, {"TS0601", "_TZE204_rfpyqax9"},
    // tuya.ts #RSH-HS06
    {"TS0601", "_TZE200_ysm4dsb1"},
    // tuya.ts #TOWSMR1
    {"TS0601", "_TZE204_kobbcyum"}, {"TS0601", "_TZE284_kobbcyum"}, {"TS0601", "_TZE284_hecsejsb"},
    {"TS0601", "_TZE284_432zhuwe"}, {"TS0601", "_TZE204_432zhuwe"}, {"TS0601", "_TZE284_s5vuaadg"},
    {"TS0601", "_TZE284_tuhfx7tf"}, {"TS0601", "_TZE204_tuhfx7tf"},
    // tuya.ts #TO-Q-SYS-JZT
    {"TS0601", "_TZE284_6ocnqlhn"},
    // tuya.ts #TS0601_din_4
    {"TS0601", "_TZE204_fhvdgeuh"}, {"TS0601", "_TZE200_abatw3kj"}, {"TS0601", "_TZE204_4bjixefp"},
    // tuya.ts #ME201WZ
    {"TS0601", "_TZE284_kyyu8rbj"}, {"TS0601", "_TZE284_mxujdmxo"}, {"TS0601", "_TZE2841000000_kyyu8rbj"},
    {"TS0601", "_TZE2841000000_7uqwvoua"},
    // tuya.ts #TLC2206
    {"TS0601", "_TZE200_lvkk0hdg"},
    // tuya.ts #872WZ
    {"TS0601", "_TZE204_7yyuo8sr"},
    // tuya.ts #GX03
    {"TS0601", "_TZE284_8zizsafo"}, {"TS0601", "_TZE284_iilebqoo"}, {"TS0601", "_TZE284_n41i9jyt"},
    // tuya.ts #TO-Q-SA1
    {"TS0601", "_TZE284_pglpvdar"}, {"TS0601", "_TZE284_4hdbt6rn"},
    // tuya.ts #07P4
    {"TS0601", "_TZE284_0or4eirj"},
    // tuya.ts #F3-Pro
    {"TS0601", "_TZE284_7zazvlyn"}, {"TS0601", "_TZE284_idn2htgu"},
    // tuya.ts #TS0601_smart_temperature_switch
    {"TS0601", "_TZE284_roujjevx"},
    // tuya.ts #ZAS-01P
    {"TS0601", "_TZE20C_ycab9txf"},
    // tuya.ts #MS032Z
    {"TS0601", "_TZE284_rovbuqdo"},
    // tuya.ts #SP107E-Zigbee
    {"TS0601", "_TZE204_zajeikkt"},
    // tuya.ts #ZY-N1
    {"TS0601", "_TZE204_r6kfl9ta"},
    // tuya.ts #HYT001ZB
    {"TS0601", "_TZE284_48ye65rk"},
    // zemismart.ts #ZM16B
    {"TS0601", "_TZE284_3mzb0sdz"}, {"TS0601", "_TZE2841000000_3mzb0sdz"},
    // zemismart.ts #ZMZ609-2
    {"TS0601", "_TZE284_o409r73p"}, {"TS0601", "_TZE28C1000000_o409r73p"},
    // engo.ts #EONE-230W
    {"TS0601", "_TZE204_ca3i8m8p"}, {"TS0601", "_TZE200_awnadkan"},
    // engo.ts #EONE-BATB
    {"TS0601", "_TZE200_gtouvmvl"},
};

void c5d_query_on_configure() {
    std::printf("C5D tuya_query_on_configure\n");
    std::vector<const PreparedDefinition*> want;
    std::size_t unsupported = 0;
    for (const QPair& p : kQueryOnConfigure) {
        const PreparedDefinition* d = find_definition(p.zm, p.manu, all());
        if (!d) { ++unsupported; continue; }
        if (!d->tuya_query_on_configure) {
            std::printf("  %s / %s -> %s [%s x%u]\n", p.zm, p.manu, d->model,
                        d->manufacturer_names_count ? d->manufacturer_names[0] : "-", d->manufacturer_names_count);
            check(false, "query flag where z2m queries");
        }
        if (std::find(want.begin(), want.end(), d) == want.end()) want.push_back(d);
    }
    std::vector<const PreparedDefinition*> flagged;
    for (const PreparedDefinition* d : all())
        if (d && d->tuya_query_on_configure && std::find(flagged.begin(), flagged.end(), d) == flagged.end())
            flagged.push_back(d);
    for (const PreparedDefinition* d : flagged)
        if (std::find(want.begin(), want.end(), d) == want.end()) {
            std::printf("  %s flagged, z2m does not query\n", d->model);
            check(false, "query flag only where z2m queries");
        }
    std::printf("  %zu definitions resolve from z2m's queryOnConfigure fingerprints (%zu flagged), "
                "%zu fingerprints unsupported\n", want.size(), flagged.size(), unsupported);
}

// ── W2-T4 fix round 1 ───────────────────────────────────────────────

void w2_t4_fix1() {
    std::printf("W2-T4 fix round 1\n");
    // I1: z2m maps the one-relay 2GANG/SWITCH/1 to MEG5126-0300 too, and m.onOff configures only the
    // endpoints the insert has: endpoint 2's bind and report are optional, endpoint 1's mandatory.
    const PreparedDefinition& meg = def_for("2GANG/SWITCH/1", "x");
    const ReportingSpec* r1 = find_report(meg, 1, 0x0006, 0x0000);
    const ReportingSpec* r2 = find_report(meg, 2, 0x0006, 0x0000);
    check(bind_optional(meg, find_bind(meg, 2, 0x0006)) && find_bind(meg, 1, 0x0006) &&
          !bind_optional(meg, find_bind(meg, 1, 0x0006)), "MEG5126-0300 endpoint-2 bind optional, endpoint 1 mandatory");
    check(r1 && !(r1->flags & kReportFlagOptional) && r2 && (r2->flags & kReportFlagOptional),
          "MEG5126-0300 endpoint-2 report optional, endpoint 1 mandatory");
    // M2: the _NEW AvatarOn switches have only visaIndicatorMode in z2m: luminance (0x0000) and colour
    // (0x0001) are not decoded there.
    for (const char* zm : {"A3N31SR800ZB_xx_C1", "A3N32SR800ZB_xx_C1", "A3N33SR800ZB_xx_C1"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        const DispatchResult v = dispatch(d, 0xFC04, 10, Report(0x105E).u8(0x0000, 0x20, 2).u8(0x0001, 0x20, 1)
                                                           .u8(0x0002, 0x20, 3).span());
        bool extra = false;   // bare or endpoint-suffixed
        for (std::uint8_t i = 0; i < v.merged.count; ++i)
            extra = extra || std::strncmp(v.merged.items[i].key, "indicator_luminance", 19) == 0 ||
                    std::strncmp(v.merged.items[i].key, "indicator_color", 15) == 0;
        if (extra || !r_str(v, "indicator_mode", "always_on")) {
            std::printf("  %s\n", zm);
            check(false, "_NEW: indicator_mode only");
        }
    }
}

// ── W2-T5 item 0: Develco ZHOT201 endpoint-0 rows ───────────────────

// m.occupancy / m.temperature / m.illuminance configure getEndpointsWithCluster(device, cluster,
// "input"): endpoint 0 = every endpoint that lists the cluster (hub, zhac-components 97341b7).
// Reporting: occupancy {MIN, 1_HOUR, 0}, temperature {10_SECONDS, 1_HOUR, 100}, illuminance {.., 5}.
void w2_t5_zhot201() {
    std::printf("W2-T5 Develco ZHOT201 endpoint-0 rows\n");
    const PreparedDefinition& d = def_model("ZHOT201");
    for (std::uint16_t cl : {0x0406, 0x0402, 0x0400}) {
        const BindingSpec* b = find_bind(d, 0, cl);
        if (!b || bind_optional(d, b)) { std::printf("  bind 0x%04X\n", cl); check(false, "ZHOT201 endpoint-0 bind"); }
    }
    check(report_is(d, 0, 0x0406, 0x0000, 0x18, 0, 3600, 0) && report_is(d, 0, 0x0402, 0x0000, 0x29, 10, 3600, 100) &&
          report_is(d, 0, 0x0400, 0x0000, 0x21, 10, 3600, 5), "ZHOT201 endpoint-0 reports as z2m");
    check(d.bindings_count == 3 && d.reports_count == 3, "ZHOT201: no rows z2m does not make");
}

// ── W2-T5: multi-endpoint devices, vendors Shinasystem … Terncy ─────

Value flt(float f) { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// Every expose of the z2m oracle, per model. Left out: identify (round-level class), Sonoff
// inching_control_set / programmable_stepper_seqN and Sunricher calibrate (deferred, see the
// report). detach_relay_mode: z2m's composite, one object since W6-T7c3 (was flat detach_relay_outletN).
#define T5_SM_LIGHT(l) {"state_" l, SS}, {"brightness_" l, SS}, {"effect_" l, W}, {"power_on_behavior_" l, SS}
#define T5_TERNCY(l) {"state_" l, SS}, {"power_on_behavior_" l, SS}, {"operation_mode_" l, SS}, \
    {"wireless_led_status_" l, SS}, {"led_feedback_mode_" l, SS}   /* z2m: ea.STATE_SET (terncy.ts ws01Exposes); written from the hub's coordinator endpoint 110 - needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110) */
#define T5_METER3 {"power_3", S}, {"voltage_3", S}, {"current_3", S}, {"energy_3", S}
#define T5_ZBM5_COMMON {"device_work_mode", S}, {"network_indicator", SS}, {"detach_relay_mode", SS}, {"action", S}
#define T5_MINI_COMMON {"action", S}, {"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS}, \
    {"power_on_behavior_l2", SS}, {"external_trigger_mode_l1", SS}, {"external_trigger_mode_l2", SS}, \
    {"detach_relay_mode", SS}, {"delayed_power_on_state_channel_1_l1", SS}, \
    {"delayed_power_on_state_channel_2_l2", SS}, {"delayed_power_on_time_l1", SS}, {"delayed_power_on_time_l2", SS}
#define T5_MOTION {"state_1", SS}, {"brightness_1", SS}, {"effect_1", W}, {"power_on_behavior_1", SS}, \
    {"occupancy_2", S}, {"illuminance_3", S}, {"dimming_brightness_curve", SS}, \
    {"motion_sensor_lux_threshold", SS}, {"motion_sensor_sensitivity", SS}, {"brightness_module_enable", SS}, \
    {"light_on_time", SS}, {"pwm_brightness_value", SS}, {"pwm_output_percentage", SS}, \
    {"light_status_after_first_delay", SS}, {"second_delay_time", SS}, {"light_status_after_second_delay", SS}, \
    {"linearity_error_ratio_lux", SS}, {"fixed_deviation_lux", SS}, {"action", S}
const Row kRowsT5[] = {
    {"ISM300Z3", "x", "ISM300Z3", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"operation_mode_l1", SS},
        {"rf_pairing_l1", SS}, {"switch_3way_mode_l1", SS}}},
    {"SBM300Z3", "x", "SBM300Z3", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"SQM300Z3", "x", "SQM300Z3", {{"state_top", SS}, {"state_center", SS}, {"state_bottom", SS}}},
    {"SM0501", "x", "SM0501", {T5_SM_LIGHT("left"), T5_SM_LIGHT("center"), T5_SM_LIGHT("right")}},
    {"SM0502", "x", "SM0502", {T5_SM_LIGHT("left"), T5_SM_LIGHT("right")}},
    {"QS-Zigbee-SEC02-Mod", "x", "QS-Zigbee-SEC02-Mod", {{"state_1", SS}, {"state_2", SS},
        {"power_on_behavior_1", SS}, {"power_on_behavior_2", SS}, {"switch_actions_1", SS}, {"switch_actions_2", SS},
        {"switch_type_1", SS}, {"switch_type_2", SS}, {"operation_mode_1", SS}, {"operation_mode_2", SS},
        {"scene_id_1", SS}, {"scene_id_2", SS}, {"group_id_1", SS}, {"group_id_2", SS}, {"min_level_1", SS},
        {"min_level_2", SS}, {"max_level_1", SS}, {"max_level_2", SS}, {"action", S}}},
    {"S-ZB-1RE1-R251", "x", "S-ZB-1RE1-R251", {{"state_1", SS}, {"state_2", SS}, T5_METER3, {"action", S}}},
    {"ZBMLC30", "x", "4040B", {{"state_l1", SS}, {"state_l2", SS}, {"power", S}, {"energy", S}}},
    {"MINI-ZB2GS", "x", "MINI-ZB2GS", {T5_MINI_COMMON, {"network_indicator", SS}, {"turbo_mode", SS}}},
    {"MINI-ZB2GS-L", "x", "MINI-ZB2GS-L", {T5_MINI_COMMON}},
    {"ZBM5-2C-120", "x", "ZBM5-2C-120", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, T5_ZBM5_COMMON}},
    {"ZBM5-2C-80/86", "x", "ZBM5-2C-80/86", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, T5_ZBM5_COMMON}},
    {"ZBM5-3C-120", "x", "ZBM5-3C-120", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, T5_ZBM5_COMMON}},
    {"ZBM5-3C-80/86", "x", "ZBM5-3C-80/86", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, T5_ZBM5_COMMON}},
    {"1719SP-PS2-02", "x", "SP-PS2-02", {{"state_left", SS}, {"state_right", SS}, {"power_on_behavior_left", SS},
        {"power_on_behavior_right", SS}}},
    {"1719SP-PS3-02", "x", "SP-PS3-02", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS},
        {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}}},
    {"ON/OFF (2CH)", "Sunricher", "SR-ZG9001T2-SW", {{"state_1", SS}, {"state_2", SS}, {"power_on_behavior_1", SS},
        {"power_on_behavior_2", SS}, {"external_switch_type", SS}, {"action", S}}},
    {"ON/OFF (2CH)", "Somfy", "SR-ZG9001T2-SW", {{"state_1", SS}, {"state_2", SS}}},
    {"SR-ZG9023A-EU", "x", "SR-ZG9023A-EU", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS},
        {"state_l5", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS},
        {"power_on_behavior_l4", SS}, {"power_on_behavior_l5", SS}}},
    {"HK-DIM-MW2", "x", "SR-ZG9032A-MW", {T5_MOTION, {"network_join_search_count", SS}, {"light_pwm_frequency", SS},
        {"start_up_on_off", SS}, {"motion_sensor_operation_mode", SS}, {"motion_sensor_microwave_detection", SS},
        {"touchlink_onoff_broadcast", SS}}},
    {"HK-DIM-PIR", "x", "SR-ZG9032A-PIR", {T5_MOTION}},
    {"ZG9041A-2R", "x", "SR-ZG9041A-2R", {{"state_1", SS}, {"state_2", SS}, T5_METER3, {"action", S}}},
    {"ZG9098A-WinOnly", "x", "SR-ZG9081A", {{"state_1", SS}, {"position_1", SS}, {"tilt_1", SS}, T5_METER3,
        {"curtain_type", SS}}},
    {"ZG9098A-Light", "x", "SR-ZG9098A-Light", {{"state_1", SS}, {"state_2", SS}, T5_METER3, {"dev_mode", SS},
        {"action", S}}},
    {"ZG9098A-Win", "x", "SR-ZG9098A-Win", {{"state_1", SS}, {"position_1", SS}, {"tilt_1", SS}, T5_METER3,
        {"dev_mode", SS}, {"curtain_type", SS}, {"action", S}}},
    {"ON/OFF(2CH)", "Sunricher", "SR-ZG9101SAC-HP-SWITCH-2CH", {{"state_l1", SS}, {"state_l2", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power", S}, {"voltage", S}, {"current", S},
        {"energy", S}, {"external_switch_type", SS}, {"action", S}}},
    {"DIM", "Sunricher", "SR-ZG9101SAC-HP2", {T5_SM_LIGHT("l1"), T5_SM_LIGHT("l2"), {"minimum_pwm", SS}}},
    {"TERNCY-WS01-S1", "x", "TERNCY-WS01-S1", {T5_TERNCY("l1"), {"action", S}, {"action_duration", S}}},
    {"TERNCY-WS01-S2", "x", "TERNCY-WS01-S2", {T5_TERNCY("l1"), T5_TERNCY("l2"), {"action", S}, {"action_duration", S}}},
    {"TERNCY-WS01-S3", "x", "TERNCY-WS01-S3", {T5_TERNCY("l1"), T5_TERNCY("l2"), T5_TERNCY("l3"), {"action", S},
        {"action_duration", S}}},
    {"TERNCY-WS01-D1", "x", "TERNCY-WS01-D1", {T5_TERNCY("l1"), {"action", S}, {"action_duration", S}}},
    {"TERNCY-WS01-D2", "x", "TERNCY-WS01-D2", {T5_TERNCY("l1"), T5_TERNCY("l2"), {"action", S}, {"action_duration", S}}},
    {"TERNCY-WS01-D3", "x", "TERNCY-WS01-D3", {T5_TERNCY("l1"), T5_TERNCY("l2"), T5_TERNCY("l3"), {"action", S},
        {"action_duration", S}}},
    {"TERNCY-WS01-D4", "x", "TERNCY-WS01-D4", {T5_TERNCY("l1"), T5_TERNCY("l2"), T5_TERNCY("l3"), T5_TERNCY("l4"),
        {"action", S}, {"action_duration", S}}},
    // Outside the worklist: the S4 was a generated copy named "TERNCY-WS01" (relays only).
    {"TERNCY-WS01-S4", "x", "TERNCY-WS01-S4", {T5_TERNCY("l1"), T5_TERNCY("l2"), T5_TERNCY("l3"), T5_TERNCY("l4"),
        {"action", S}, {"action_duration", S}}},
};
#undef T5_SM_LIGHT
#undef T5_TERNCY
#undef T5_METER3
#undef T5_ZBM5_COMMON
#undef T5_MINI_COMMON
#undef T5_MOTION

void w2_t5_exposes() {
    std::printf("W2-T5 exposes as the z2m oracle\n");
    check_exposes(kRowsT5);
    check(has_options(find_expose(def_for("ISM300Z3", "x"), "operation_mode_l1"), {"auto", "push", "latch"}) &&
              has_options(find_expose(def_for("ISM300Z3", "x"), "rf_pairing_l1"), {"none", "l1", "l2", "l3"}),
          "ISM300Z3 setting options");
    const PreparedDefinition& sec = def_for("QS-Zigbee-SEC02-Mod", "x");
    const Expose* st = find_expose(sec, "switch_type_2");
    const Expose* gid = find_expose(sec, "group_id_1");
    check(st && st->enum_count == 10 && has_option(st, "light_rgb_control_down") &&
              has_options(find_expose(sec, "operation_mode_1"), {"control_relay", "decoupled"}) && gid &&
              gid->value_max == 65527 && has_option(find_expose(sec, "action"), "quintuple_2"),
          "QS-Zigbee-SEC02-Mod options and bounds");
    check(has_options(find_expose(def_for("MINI-ZB2GS", "x"), "external_trigger_mode_l2"),
                      {"edge", "pulse", "following(off)", "following(on)"}),
          "MINI-ZB2GS external_trigger_mode options");
    // z2m 0.5-3599.5 s in 0.5 s steps: the expose holds them as tenths (value_decimals 1, W6-H); the writer checks no
    // range, as z2m's (W6-H2, H7 = z2m: 0 -> 0, 3600 -> 7200).
    const PreparedDefinition& minil = def_for("MINI-ZB2GS-L", "x");
    const Expose* dt = find_expose(minil, "delayed_power_on_time_l1");
    check(dt && dt->value_min == 5 && dt->value_max == 35995 && dt->value_step == 5 && dt->value_decimals == 1 &&
              is_write(encode(minil, "delayed_power_on_time", num(0)), 0xFC11, 0x0015, 0x21, 0) &&
              is_write(encode(minil, "delayed_power_on_time", num(3600)), 0xFC11, 0x0015, 0x21, 7200) &&
              is_write(encode(minil, "delayed_power_on_time", flt(3599.5f)), 0xFC11, 0x0015, 0x21, 7199),
          "MINI-ZB2GS-L delayed_power_on_time 0.5-3599.5");
    check(has_options(find_expose(def_for("MINI-ZB2GS", "x"), "action"),
                      {"toggle_l1", "toggle_l2", "double_click_l1", "double_click_l2", "long_press_l1",
                       "long_press_l2", "switch_on_l1", "switch_on_l2", "switch_off_l1", "switch_off_l2"}),
          "MINI-ZB2GS action values");
    check(has_options(find_expose(def_for("ZBM5-3C-120", "x"), "action"), {"toggle_l1", "toggle_l2", "toggle_l3"}) &&
              has_options(find_expose(def_for("ZBM5-2C-120", "x"), "device_work_mode"),
                          {"Zigbee end device", "Zigbee router"}),
          "ZBM5 action / device_work_mode values");
    check(has_options(find_expose(def_for("ON/OFF (2CH)", "Sunricher"), "external_switch_type"),
                      {"push_button", "normal_on_off", "three_way"}), "SR-ZG9001T2-SW external_switch_type options");
    const PreparedDefinition& mw = def_for("HK-DIM-MW2", "x");
    const Expose* fdl = find_expose(mw, "fixed_deviation_lux");
    check(has_options(find_expose(mw, "start_up_on_off"), {"off", "on", "last_state"}) &&
              has_options(find_expose(mw, "dimming_brightness_curve"), {"linear", "gamma_1_5", "gamma_1_8"}) && fdl &&
              fdl->value_min == -100 && fdl->value_max == 100,
          "SR-ZG9032A-MW options and bounds");
    check(has_options(find_expose(def_for("ZG9098A-Win", "x"), "state_1"), {"OPEN", "CLOSE", "STOP"}) &&
              has_options(find_expose(def_for("ZG9098A-Win", "x"), "dev_mode"), {"curtain", "light"}) &&
              has_options(find_expose(def_for("ZG9098A-WinOnly", "x"), "curtain_type"), {"normal", "venetian_blind"}),
          "SR-ZG9098A-Win / SR-ZG9081A options");
    const Expose* pwm = find_expose(def_for("DIM", "Sunricher"), "minimum_pwm");
    check(pwm && pwm->value_max == 50 && pwm->unit && std::strcmp(pwm->unit, "%") == 0, "SR-ZG9101SAC-HP2 minimum_pwm 0-50 %");
    const PreparedDefinition& t1 = def_for("TERNCY-WS01-D1", "x");
    const Expose* ta = find_expose(t1, "action");
    check(ta && ta->type == ExposeType::Enum && ta->enum_count == 36 && has_option(ta, "7_click_l4") &&
              has_option(ta, "release_l1") && has_options(find_expose(t1, "operation_mode_l1"), {"control_relay", "wireless"}),
          "TERNCY-WS01 action values (all four endpoints, as z2m) and options");
}

const Chan kStatesT5[] = {
    {"ISM300Z3", "x", 3, "state_l3"}, {"SBM300Z3", "x", 2, "state_center"}, {"SQM300Z3", "x", 3, "state_bottom"},
    {"SM0501", "x", 3, "state_center"}, {"SM0502", "x", 2, "state_right"}, {"QS-Zigbee-SEC02-Mod", "x", 2, "state_2"},
    {"S-ZB-1RE1-R251", "x", 2, "state_2"}, {"ZBMLC30", "x", 2, "state_l2"}, {"MINI-ZB2GS", "x", 2, "state_l2"},
    {"MINI-ZB2GS-L", "x", 1, "state_l1"}, {"ZBM5-2C-120", "x", 2, "state_l2"}, {"ZBM5-2C-80/86", "x", 2, "state_l2"},
    {"ZBM5-3C-120", "x", 3, "state_l3"}, {"ZBM5-3C-80/86", "x", 3, "state_l3"}, {"1719SP-PS2-02", "x", 17, "state_right"},
    {"1719SP-PS3-02", "x", 17, "state_center"}, {"ON/OFF (2CH)", "Sunricher", 2, "state_2"},
    {"SR-ZG9023A-EU", "x", 5, "state_l5"}, {"HK-DIM-MW2", "x", 1, "state_1"}, {"HK-DIM-PIR", "x", 1, "state_1"},
    {"ZG9041A-2R", "x", 2, "state_2"}, {"ZG9098A-Light", "x", 2, "state_2"}, {"ON/OFF(2CH)", "Sunricher", 2, "state_l2"},
    {"DIM", "Sunricher", 2, "state_l2"}, {"TERNCY-WS01-D4", "x", 4, "state_l4"}, {"TERNCY-WS01-S3", "x", 3, "state_l3"},
    {"TERNCY-WS01-D1", "x", 1, "state_l1"},
};

void w2_t5_states() {
    std::printf("W2-T5 per-channel state\n");
    check_states(kStatesT5);
}

const Chan kPowerOnT5[] = {
    {"SM0501", "x", 4, "power_on_behavior_right"}, {"SM0502", "x", 1, "power_on_behavior_left"},
    {"QS-Zigbee-SEC02-Mod", "x", 1, "power_on_behavior_1"}, {"MINI-ZB2GS", "x", 2, "power_on_behavior_l2"},
    {"MINI-ZB2GS-L", "x", 1, "power_on_behavior_l1"}, {"ZBM5-2C-120", "x", 1, "power_on_behavior_l1"},
    {"ZBM5-3C-80/86", "x", 3, "power_on_behavior_l3"}, {"1719SP-PS2-02", "x", 16, "power_on_behavior_left"},
    {"1719SP-PS3-02", "x", 18, "power_on_behavior_right"}, {"ON/OFF (2CH)", "Sunricher", 2, "power_on_behavior_2"},
    {"SR-ZG9023A-EU", "x", 4, "power_on_behavior_l4"}, {"HK-DIM-MW2", "x", 1, "power_on_behavior_1"},
    {"HK-DIM-PIR", "x", 1, "power_on_behavior_1"}, {"ON/OFF(2CH)", "Sunricher", 1, "power_on_behavior_l1"},
    {"DIM", "Sunricher", 2, "power_on_behavior_l2"}, {"TERNCY-WS01-D2", "x", 2, "power_on_behavior_l2"},
    {"TERNCY-WS01-S1", "x", 1, "power_on_behavior_l1"},
};

void w2_t5_power_on_behavior() {
    std::printf("W2-T5 power_on_behavior per channel\n");
    check_power_on(kPowerOnT5);
}

// m.onOff / m.light configureReporting: genOnOff bound, onOff {0, 65000, 1}, per channel.
const Cfg kOnOffCfgT5[] = {
    {"ISM300Z3", "x", {1, 2, 3}}, {"SBM300Z3", "x", {1, 2, 3}}, {"SQM300Z3", "x", {1, 2, 3}},
    {"QS-Zigbee-SEC02-Mod", "x", {1, 2}}, {"S-ZB-1RE1-R251", "x", {1, 2}}, {"1719SP-PS2-02", "x", {16, 17}},
    {"1719SP-PS3-02", "x", {16, 17, 18}}, {"ON/OFF (2CH)", "Sunricher", {1, 2}}, {"SR-ZG9023A-EU", "x", {1, 2, 3, 4, 5}},
    {"HK-DIM-MW2", "x", {1}}, {"ZG9041A-2R", "x", {1, 2}}, {"ZG9098A-Light", "x", {1, 2}},
    {"ON/OFF(2CH)", "Sunricher", {1, 2}}, {"DIM", "Sunricher", {1, 2}}, {"TERNCY-WS01-S1", "x", {1}},
    {"TERNCY-WS01-S2", "x", {1, 2}}, {"TERNCY-WS01-S3", "x", {1, 2, 3}}, {"TERNCY-WS01-D1", "x", {1}},
    {"TERNCY-WS01-D2", "x", {1, 2}}, {"TERNCY-WS01-D3", "x", {1, 2, 3}}, {"TERNCY-WS01-D4", "x", {1, 2, 3, 4}},
};

void w2_t5_configure() {
    std::printf("W2-T5 configure\n");
    for (const Cfg& c : kOnOffCfgT5) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff bind + report"); }
    }
    // m.light configureReporting: currentLevel {5 s, MAX, 1}.
    const Cfg kLevel[] = {{"HK-DIM-MW2", "x", {1}}, {"DIM", "Sunricher", {1, 2}}};
    for (const Cfg& c : kLevel) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!has_bind(d, ep, 0x0008) || !report_is(d, ep, 0x0008, 0x0000, 0x20, 5, 65000, 1)) {
                std::printf("  %s ep %u level\n", c.zm, ep);
                check(false, "currentLevel bind + report");
            }
    }
    // m.occupancy {MIN, 1_HOUR, 0} on "2", m.illuminance {10 s, 1_HOUR, 5} on "3".
    for (const char* zm : {"HK-DIM-MW2", "HK-DIM-PIR"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        check(has_bind(d, 2, 0x0406) && report_is(d, 2, 0x0406, 0x0000, 0x18, 0, 3600, 0) && has_bind(d, 3, 0x0400) &&
                  report_is(d, 3, 0x0400, 0x0000, 0x21, 10, 3600, 5), "SR-ZG9032A occupancy / illuminance reporting");
    }
    // m.light without configureReporting on the PIR: commandsOnOff / commandsLevelCtrl bind endpoint 1 only.
    const PreparedDefinition& pir = def_for("HK-DIM-PIR", "x");
    check(has_bind(pir, 1, 0x0006) && has_bind(pir, 1, 0x0008) && !find_report(pir, 1, 0x0006, 0x0000),
          "SR-ZG9032A-PIR binds, no on/off reporting");
    // Sonoff configure: genOnOff + 0xFC11 bound, onOff {0, 65000, 1} on every channel: z2m's definition reports {1, 1800, 0}
    // (ZBM5: 1800 / 1805 / 1810) and m.onOff's configure, which runs after it (index.ts:296), replaces that with {MIN, MAX, 1}
    // (SONOFF + MiBoxer parity task 6); MINI-ZB2GS(-L) also report externalTriggerMode {0, 3600, 1} on both channels.
    for (const char* zm : {"MINI-ZB2GS", "MINI-ZB2GS-L"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        for (std::uint8_t ep : {1, 2})
            check(has_bind(d, ep, 0x0006) && has_bind(d, ep, 0xFC11) &&
                      report_is(d, ep, 0x0006, 0x0000, 0x10, 0, 65000, 1) &&
                      report_is(d, ep, 0xFC11, 0x0016, 0x20, 0, 3600, 1), "MINI-ZB2GS configure");
    }
    for (const char* zm : {"ZBM5-3C-120", "ZBM5-3C-80/86"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        check(has_bind(d, 1, 0xFC11) && !has_bind(d, 2, 0xFC11) && has_bind(d, 3, 0x0006) &&
                  report_is(d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_is(d, 2, 0x0006, 0x0000, 0x10, 0, 65000, 1) &&
                  report_is(d, 3, 0x0006, 0x0000, 0x10, 0, 65000, 1), "ZBM5-3C configure");
    }
    const PreparedDefinition& z2 = def_for("ZBM5-2C-80/86", "x");
    check(has_bind(z2, 2, 0x0006) && report_is(z2, 2, 0x0006, 0x0000, 0x10, 0, 65000, 1), "ZBM5-2C-80/86 configure");
    // QS-Zigbee-SEC02-Mod: m.commands* bind genOnOff / genLevelCtrl / lightingColorCtrl / genScenes, localAction
    // genMultistateInput, operation_mode reports customRelayControl {0, 65000, 0}, per channel.
    const PreparedDefinition& sec = def_for("QS-Zigbee-SEC02-Mod", "x");
    for (std::uint8_t ep : {1, 2})
        check(has_bind(sec, ep, 0x0012) && has_bind(sec, ep, 0x0008) && has_bind(sec, ep, 0x0300) &&
                  has_bind(sec, ep, 0x0005) && has_bind(sec, ep, 0x0007) &&
                  report_is(sec, ep, 0x0007, 0xF001, 0x30, 0, 65000, 0), "QS-Zigbee-SEC02-Mod configure");
    // Covers: windowCovering bound on 1, lift / tilt {1 s, MAX, 1}.
    for (const char* zm : {"ZG9098A-WinOnly", "ZG9098A-Win"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        check(has_bind(d, 1, 0x0102) && report_is(d, 1, 0x0102, 0x0008, 0x20, 1, 65000, 1) &&
                  report_is(d, 1, 0x0102, 0x0009, 0x20, 1, 65000, 1), "Sunricher curtain configure");
    }
    // Meter binds (fix round 1, M4): z2m's electricityMeter binds every endpoint whose descriptor lists
    // the cluster (getEndpointsWithCluster), endpointNames or not, and binds nothing where none does —
    // optional endpoint-0 rows, never a fixed endpoint whose refusal would abort the configure.
    // Reporting needs the divisors (task D2).
    for (const char* zm : {"S-ZB-1RE1-R251", "ZG9041A-2R", "ZG9098A-Light", "ZG9098A-Win", "ZG9098A-WinOnly",
                           "ON/OFF(2CH)"}) {
        const PreparedDefinition& d = def_for(zm, std::strcmp(zm, "ON/OFF(2CH)") == 0 ? "Sunricher" : "x");
        bool ok = true;
        for (std::uint16_t cl : {std::uint16_t(0x0B04), std::uint16_t(0x0702)}) {
            ok = ok && bind_optional(d, find_bind(d, 0, cl));
            for (std::uint8_t ep = 1; ep <= 3; ++ep) ok = ok && !has_bind(d, ep, cl);
        }
        if (!ok) { std::printf("  %s\n", zm); check(false, "meter binds optional on endpoint 0"); }
    }
    // Meter on endpoint 3: voltage published as voltage_3 too (z2m), not the bare always-global key.
    for (const char* zm : {"S-ZB-1RE1-R251", "ZG9041A-2R", "ZG9098A-Light", "ZG9098A-Win", "ZG9098A-WinOnly"}) {
        const PreparedDefinition& d = def_for(zm, "x");
        const DispatchResult m = dispatch(d, 0x0B04, 3, Report().u16(0x0505, 0x21, 230).u16(0x050B, 0x29, 150).span());
        if (!m.merged.find("voltage_3") || m.merged.find("voltage") || !m.merged.find("power_3")) {
            std::printf("  %s\n", zm);
            check(false, "meter keys on endpoint 3 (voltage_3)");
        }
    }
    // SR-ZG9101SAC-HP-SWITCH-2CH: multiEndpointSkip keeps its one meter bare.
    const DispatchResult hp = dispatch(def_for("ON/OFF(2CH)", "Sunricher"), 0x0B04, 1,
                                       Report().u16(0x0505, 0x21, 230).u16(0x050B, 0x29, 150).span());
    check(hp.merged.find("voltage") && hp.merged.find("power") && !hp.merged.find("power_l1"),
          "SR-ZG9101SAC-HP-SWITCH-2CH meter bare");
    // m.light without configureReporting on the Simon dimmers: nothing reported.
    check(def_for("SM0501", "x").reports_count == 0, "SM0501 no reporting");
    const PreparedDefinition& sm = def_for("ZBMLC30", "x");
    check(has_bind(sm, 2, 0x0702) && has_bind(sm, 2, 0x0006) && sm.reports_count == 0, "4040B binds only");
}

DispatchResult zcl_report(const char* zm, const char* manu, std::uint16_t cluster, std::uint8_t ep, const Report& r) {
    return dispatch(def_for(zm, manu), cluster, ep, r.span());
}
bool is_manu_cmd(const Encoded& e, std::uint16_t cluster, std::uint16_t manu, std::uint8_t cmd, std::uint8_t value) {
    return e.ok && e.cluster == cluster && e.frame.size() == 6 && (e.frame[0] & 0x05) == 0x05 &&
           e.frame[1] == (manu & 0xFF) && e.frame[2] == (manu >> 8) && e.frame[4] == cmd && e.frame[5] == value;
}

void w2_t5_settings() {
    std::printf("W2-T5 settings\n");
    // Shinasystem ISM300Z3: m.enumLookup endpointName l1 on genOnOff 0x9000 / 0x9001 / 0x900F (uint8).
    const DispatchResult op = zcl_report("ISM300Z3", "x", 0x0006, 1, Report().u8(0x9000, 0x20, 2).u8(0x900F, 0x20, 1));
    check(r_str(op, "operation_mode_l1", "latch") && r_str(op, "switch_3way_mode_l1", "enable"), "ISM300Z3 settings decode");
    check(!zcl_report("ISM300Z3", "x", 0x0006, 2, Report().u8(0x9000, 0x20, 2)).merged.find("operation_mode_l2"),
          "ISM300Z3 settings only from l1");
    const PreparedDefinition& ism = def_for("ISM300Z3", "x");
    check(is_write(encode(ism, "operation_mode", str("push")), 0x0006, 0x9000, 0x20, 1) &&
              is_write(encode(ism, "rf_pairing", str("l3")), 0x0006, 0x9001, 0x20, 3) &&
              is_write(encode(ism, "switch_3way_mode", str("enable")), 0x0006, 0x900F, 0x20, 1), "ISM300Z3 settings write");

    // QS-Zigbee-SEC02-Mod.
    const char* sm = "QS-Zigbee-SEC02-Mod";
    const DispatchResult cfg = zcl_report(sm, "x", 0x0007, 2, Report().u8(0xF000, 0x30, 9).u8(0xF001, 0x30, 1)
                                                                .u8(0x0010, 0x30, 1));
    check(r_str(cfg, "switch_type_2", "scene") && r_str(cfg, "operation_mode_2", "decoupled") &&
              r_str(cfg, "switch_actions_2", "on"), "QS-Zigbee-SEC02-Mod switch config decode");
    const DispatchResult sc = zcl_report(sm, "x", 0x0005, 1, Report().u8(0xF000, 0x20, 7).u16(0xF001, 0x21, 300));
    const DispatchResult lv = zcl_report(sm, "x", 0x0008, 2, Report().u8(0x0002, 0x20, 5).u8(0x0003, 0x20, 200));
    check(r_float(sc, "scene_id_1") == 7 && r_float(sc, "group_id_1") == 300 && r_float(lv, "min_level_2") == 5 &&
              r_float(lv, "max_level_2") == 200, "QS-Zigbee-SEC02-Mod scene / level settings decode");
    const PreparedDefinition& sec = def_for(sm, "x");
    check(is_write(encode(sec, "switch_type", str("light_rgb_control")), 0x0007, 0xF000, 0x30, 6) &&
              is_write(encode(sec, "operation_mode", str("decoupled")), 0x0007, 0xF001, 0x30, 1) &&
              is_write(encode(sec, "switch_actions", str("off")), 0x0007, 0x0010, 0x30, 0) &&
              is_write(encode(sec, "scene_id", num(12)), 0x0005, 0xF000, 0x20, 12) &&
              is_write(encode(sec, "group_id", num(500)), 0x0005, 0xF001, 0x21, 500) &&
              is_write(encode(sec, "min_level", num(3)), 0x0008, 0x0002, 0x20, 3) &&
              is_write(encode(sec, "max_level", num(250)), 0x0008, 0x0003, 0x20, 250), "QS-Zigbee-SEC02-Mod writes");

    // Sonoff eWeLink cluster 0xFC11.
    const DispatchResult et = zcl_report("MINI-ZB2GS", "x", 0xFC11, 2, Report().u8(0x0016, 0x20, 130).u8(0x0014, 0x10, 1)
                                                                          .u16(0x0015, 0x21, 7));
    check(r_str(et, "external_trigger_mode_l2", "following(on)") &&
              r_bool(et, "delayed_power_on_state_channel_2_l2", true) && approx(r_float(et, "delayed_power_on_time_l2"), 3.5f),
          "MINI-ZB2GS channel settings decode");
    const DispatchResult g = zcl_report("MINI-ZB2GS", "x", 0xFC11, 1, Report().u8(0x0001, 0x10, 1).u16(0x0012, 0x29, 20)
                                                                         .u8(0x0019, 0x18, 0x02));
    check(r_bool(g, "network_indicator", true) && r_bool(g, "turbo_mode", true) &&
              r_str(g, "detach_relay_mode", "\x1D{\"detach_relay_outlet1\":\"DISABLE\",\"detach_relay_outlet2\":\"ENABLE\","
                                            "\"detach_relay_outlet3\":\"DISABLE\"}") &&
              !g.merged.find("network_indicator_l1"),
          "MINI-ZB2GS device settings decode (bare)");
    check(r_bool(zcl_report("MINI-ZB2GS", "x", 0xFC11, 1, Report().u16(0x0012, 0x29, 9)), "turbo_mode", false),
          "MINI-ZB2GS turbo_mode off");
    const PreparedDefinition& mini = def_for("MINI-ZB2GS", "x");
    check(is_write(encode(mini, "external_trigger_mode", str("pulse")), 0xFC11, 0x0016, 0x20, 1) &&
              is_write(encode(mini, "delayed_power_on_time", flt(2.5f)), 0xFC11, 0x0015, 0x21, 5) &&
              is_write(encode(mini, "delayed_power_on_state_channel_1", flag(true)), 0xFC11, 0x0014, 0x10, 1) &&
              is_write(encode(mini, "network_indicator", flag(false)), 0xFC11, 0x0001, 0x10, 0) &&
              is_write(encode(mini, "turbo_mode", flag(true)), 0xFC11, 0x0012, 0x29, 20) &&
              is_write(encode(mini, "turbo_mode", flag(false)), 0xFC11, 0x0012, 0x29, 9), "MINI-ZB2GS writes");
    check(!encode(def_for("MINI-ZB2GS-L", "x"), "turbo_mode", flag(true)).ok, "MINI-ZB2GS-L has no turbo_mode");
    check(r_str(zcl_report("ZBM5-2C-120", "x", 0xFC11, 1, Report().u8(0x0018, 0x20, 1)), "device_work_mode",
                "Zigbee router"), "ZBM5 device_work_mode decode");
    const DispatchResult z3 = zcl_report("ZBM5-3C-120", "x", 0xFC11, 1, Report().u8(0x0019, 0x18, 0x05));
    check(r_str(z3, "detach_relay_mode", "\x1D{\"detach_relay_outlet1\":\"ENABLE\",\"detach_relay_outlet2\":\"DISABLE\","
                                         "\"detach_relay_outlet3\":\"ENABLE\"}"), "ZBM5-3C detach relays");

    // Sunricher.
    check(r_str(zcl_report("ON/OFF (2CH)", "Sunricher", 0x0000, 1, Report(0x1224).u8(0x8803, 0x20, 2)),
                "external_switch_type", "three_way"), "SR-ZG9001T2-SW external_switch_type decode (bare)");
    check(is_write(encode(def_for("ON/OFF(2CH)", "Sunricher"), "external_switch_type", str("normal_on_off")), 0x0000,
                   0x8803, 0x20, 1, 0x1224), "SR-ZG9101SAC-HP-SWITCH-2CH external_switch_type write");
    const DispatchResult mwb = zcl_report("HK-DIM-MW2", "x", 0x0000, 1, Report().u8(0x8806, 0x20, 0x0F)
                                                                           .u16(0x9001, 0x21, 3300).u16(0x890E, 0x29, 0xFFFB));
    check(r_str(mwb, "dimming_brightness_curve", "gamma_1_5") && r_float(mwb, "light_pwm_frequency") == 3300 &&
              r_float(mwb, "fixed_deviation_lux") == -5, "SR-ZG9032A-MW settings decode");
    const DispatchResult su = zcl_report("HK-DIM-MW2", "x", 0x0006, 1, Report().u8(0x4003, 0x30, 0xFF));
    check(r_str(su, "start_up_on_off", "last_state") && r_str(su, "power_on_behavior_1", "previous"),
          "SR-ZG9032A-MW start_up_on_off next to power_on_behavior_1");
    const PreparedDefinition& mw = def_for("HK-DIM-MW2", "x");
    check(is_write(encode(mw, "light_on_time", num(120)), 0x0000, 0x8902, 0x21, 120) &&
              is_write(encode(mw, "start_up_on_off", str("on")), 0x0006, 0x4003, 0x30, 1) &&
              is_write(encode(mw, "motion_sensor_operation_mode", str("manual")), 0x0000, 0x8904, 0x20, 1),
          "SR-ZG9032A-MW writes (no manufacturer code)");
    check(is_write(encode(def_for("HK-DIM-PIR", "x"), "light_on_time", num(120)), 0x0000, 0x8902, 0x21, 120, 0x1224),
          "SR-ZG9032A-PIR writes (manufacturer code)");
    check(r_str(zcl_report("ZG9098A-Light", "x", 0x0000, 1, Report(0x1224).u8(0x0001, 0x30, 1)), "dev_mode", "light") &&
              !zcl_report("ZG9098A-Light", "x", 0x0000, 1, Report().u8(0x0001, 0x20, 1)).merged.find("dev_mode"),
          "SR-ZG9098A-Light dev_mode only from the manufacturer attribute");
    check(is_write(encode(def_for("ZG9098A-Win", "x"), "dev_mode", str("curtain")), 0x0000, 0x0001, 0x30, 0, 0x1224) &&
              is_write(encode(def_for("ZG9098A-Win", "x"), "curtain_type", str("venetian_blind")), 0x0102, 0x1000, 0x30,
                       1, 0x1224) &&
              is_write(encode(def_for("ZG9098A-WinOnly", "x"), "curtain_type", str("normal")), 0x0102, 0x1000, 0x30, 0),
          "Sunricher dev_mode / curtain_type writes");
    check(r_str(zcl_report("ZG9098A-WinOnly", "x", 0x0102, 1, Report().u8(0x1000, 0x30, 1)), "curtain_type",
                "venetian_blind"), "SR-ZG9081A curtain_type decode");
    check(r_float(zcl_report("DIM", "Sunricher", 0x0000, 1, Report(0x1224).u8(0x7809, 0x20, 51)), "minimum_pwm") == 10 &&
              is_write(encode(def_for("DIM", "Sunricher"), "minimum_pwm", num(20)), 0x0000, 0x7809, 0x20, 102, 0x1224),
          "SR-ZG9101SAC-HP2 minimum_pwm (×5.1)");
    // coverInverted: the lift percentage as is, CLOSE at 0.
    const DispatchResult cv = zcl_report("ZG9098A-WinOnly", "x", 0x0102, 1, Report().u8(0x0008, 0x20, 30)
                                                                                .u8(0x0009, 0x20, 0));
    check(r_float(cv, "position_1") == 30 && r_float(cv, "tilt_1") == 0 && r_str(cv, "state_1", "OPEN"),
          "SR-ZG9081A position / tilt per channel, as reported");
    const Encoded pos = encode(def_for("ZG9098A-Win", "x"), "position", num(40));
    check(is_cmd(pos, 0x0102, 0x05, {40}), "SR-ZG9098A-Win position write as given");

    // Terncy WS01 switch config on 0xFCCC.
    const DispatchResult tc = zcl_report("TERNCY-WS01-D2", "x", 0xFCCC, 2, Report(0x1228).u8(0x001C, 0x10, 1)
                                                                             .u8(0x0020, 0x20, 1).u8(0x001F, 0x20, 1));
    check(r_str(tc, "operation_mode_l2", "wireless") && r_str(tc, "wireless_led_status_l2", "on") &&
              r_str(tc, "led_feedback_mode_l2", "negative"), "TERNCY-WS01 switch config decode");
    const PreparedDefinition& tw = def_for("TERNCY-WS01-S3", "x");
    check(is_manu_cmd(encode(tw, "operation_mode", str("wireless")), 0xFCCC, 0x1228, 0x1D, 1) &&
              is_manu_cmd(encode(tw, "wireless_led_status", str("off")), 0xFCCC, 0x1228, 0x1F, 0),
          "TERNCY-WS01 enablePureInput / setButtonLedStatus commands");
}

void w2_t5_actions() {
    std::printf("W2-T5 actions\n");
    // localActionExtend: genMultistateInput presentValue {0 hold, 1 single, … 5 quintuple, 255 release}.
    check(std::strcmp(r_action(zcl_report("QS-Zigbee-SEC02-Mod", "x", 0x0012, 1, Report().u16(0x0055, 0x21, 2))),
                      "double_1") == 0 &&
              std::strcmp(r_action(zcl_report("QS-Zigbee-SEC02-Mod", "x", 0x0012, 2, Report().u16(0x0055, 0x21, 255))),
                          "release_2") == 0, "QS-Zigbee-SEC02-Mod multistate actions");
    const std::uint8_t on[] = {0x01, 0x0A, 0x01};
    const std::uint8_t toggle[] = {0x01, 0x0A, 0x02};
    const std::uint8_t recall[] = {0x01, 0x0A, 0x05, 0x00, 0x00, 0x03};
    check(std::strcmp(r_action(dispatch(def_for("QS-Zigbee-SEC02-Mod", "x"), 0x0006, 2, on)), "on_2") == 0,
          "QS-Zigbee-SEC02-Mod on_2");
    check(std::strcmp(r_action(dispatch(def_for("ON/OFF (2CH)", "Sunricher"), 0x0006, 1, on)), "on_1") == 0 &&
              std::strcmp(r_action(dispatch(def_for("ON/OFF(2CH)", "Sunricher"), 0x0006, 2, toggle)), "toggle_l2") == 0,
          "Sunricher switch actions per endpoint");
    check(std::strcmp(r_action(dispatch(def_for("ZG9041A-2R", "x"), 0x0005, 2, recall)), "recall_3_2") == 0 &&
              std::strcmp(r_action(dispatch(def_for("S-ZB-1RE1-R251", "x"), 0x0005, 1, recall)), "recall_3_1") == 0,
          "scene recall per endpoint");
    const PreparedDefinition& mini = def_for("MINI-ZB2GS", "x");
    const DispatchResult lp = dispatch(mini, 0xFC11, 2, Report().u8(0x0028, 0x20, 3).span());
    check(std::strcmp(r_action(lp), "long_press_l2") == 0 && !lp.merged.find("action_l2"), "MINI-ZB2GS long_press_l2");
    check(std::strcmp(r_action(dispatch(def_for("MINI-ZB2GS-L", "x"), 0x0006, 1, toggle)), "toggle_l1") == 0,
          "MINI-ZB2GS-L toggle_l1");
    check(std::strcmp(r_action(dispatch(def_for("ZBM5-2C-120", "x"), 0x0006, 2, toggle)), "toggle_l2") == 0,
          "ZBM5-2C toggle_l2");
    const std::uint8_t mtl[] = {0x01, 0x0A, 0x00, 0x80, 0x0A, 0x00};
    check(std::strcmp(r_action(dispatch(def_for("HK-DIM-PIR", "x"), 0x0008, 1, mtl)), "brightness_move_to_level_1") == 0,
          "SR-ZG9032A-PIR brightness_move_to_level_1");
}

// W2-T5 fix round 1 (w2_t5-review.md): I1 detach relay writes, I2 MW action values, M5 Terncy
// endpoints. M4 (meter binds) is in w2_t5_configure.
void w2_t5_fix1() {
    std::printf("W2-T5 fix round 1\n");
    // I1: z2m detachRelayModeControl writes detachRelayMode2 (0xFC11 0x0019 BITMAP8) whole, with default
    // responses on (defaultResponseOptions → fc 0x00): [fc tsn 0x02 attr 19 00 type 18 mask]. The outlets
    // not written keep the last bitmap the device reported (or the hub wrote); before any, 0 — z2m's mask
    // for an outlet its composite leaves out, it reads nothing first.
    static RuntimeStore<3> store{};
    auto ctx_for = [](std::uint16_t idx) -> RuntimeContext& {
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<3>::get; c.device_index = idx;
        return c;
    };
    auto detach = [](const Encoded& e, std::uint8_t mask) {
        const std::vector<std::uint8_t> want{0x00, 0x00, 0x02, 0x19, 0x00, 0x18, mask};
        return e.ok && e.cluster == 0xFC11 && e.endpoint == 0 && e.frame == want;
    };
    // W6-T7c3: detach_relay_mode is one object. SONOFF + MiBoxer parity task 6: an outlet left out is cleared (z2m's convertSet
    // sets a bit only for value[outlet] === "ENABLE", sonoff.ts:5204-5218), it no longer keeps the last known bit.
    const PreparedDefinition& mini = def_for("MINI-ZB2GS", "x");
    const auto obj = [](const char* t) { return str(t); };
    check(detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet2\":true}")), 0x02) &&
              detach(encode(def_for("MINI-ZB2GS-L", "x"), "detach_relay_mode", obj("{\"detach_relay_outlet1\":\"ENABLE\"}")),
                     0x01),
          "detach write, no store: the outlets written");
    check(detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet2\":true}"), &ctx_for(0)), 0x02) &&
              detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet1\":\"ENABLE\"}"), &ctx_for(0)), 0x01) &&
              detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet2\":false}"), &ctx_for(0)), 0x00) &&
              detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet1\":\"DISABLE\"}"), &ctx_for(0)), 0x00),
          "detach writes: only the outlets named ENABLE are set, whatever the hub wrote before");
    // The device reports 0x06: outlet 2 on; a write that leaves outlet 2 out clears it (z2m).
    dispatch_in(ctx_for(1), mini, 0xFC11, 1, Report().u8(0x0019, 0x18, 0x06).span());
    check(detach(encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet1\":true}"), &ctx_for(1)), 0x01),
          "MINI-ZB2GS detach write clears the reported outlet 2 it leaves out");
    const PreparedDefinition& z3w = def_for("ZBM5-3C-120", "x");
    dispatch_in(ctx_for(2), z3w, 0xFC11, 1, Report().u8(0x0019, 0x18, 0x05).span());
    check(detach(encode(z3w, "detach_relay_mode", obj("{\"detach_relay_outlet2\":true}"), &ctx_for(2)), 0x02) &&
              detach(encode(z3w, "detach_relay_mode", obj("{\"detach_relay_outlet3\":true}"), &ctx_for(2)), 0x04),
          "ZBM5-3C detach writes clear the other outlets");
    check(!encode(mini, "detach_relay_mode", obj("{\"detach_relay_outlet1\":\"maybe\"}")).ok &&
              !encode(mini, "detach_relay_outlet1", flag(true)).ok &&
              detach(encode(def_for("ZBM5-2C-80/86", "x"), "detach_relay_mode", obj("{\"detach_relay_outlet2\":true}")), 0x02),
          "detach: unknown word refused, flat key gone");
    // z2m publishes all three outlets whatever the relay count.
    const DispatchResult z2 = zcl_report("ZBM5-2C-120", "x", 0xFC11, 1, Report().u8(0x0019, 0x18, 0x07));
    check(r_str(z2, "detach_relay_mode", "\x1D{\"detach_relay_outlet1\":\"ENABLE\",\"detach_relay_outlet2\":\"ENABLE\","
                                         "\"detach_relay_outlet3\":\"ENABLE\"}"),
          "ZBM5-2C detach object (z2m: outlets 1-3)");
    // M8: external_trigger_mode outside z2m's lookup reads edge; delayed_power_on_state_channel_2 writer.
    check(r_str(zcl_report("MINI-ZB2GS", "x", 0xFC11, 1, Report().u8(0x0016, 0x20, 7)), "external_trigger_mode_l1",
                "edge") &&
              is_write(encode(mini, "delayed_power_on_state_channel_2", flag(false)), 0xFC11, 0x0014, 0x10, 0),
          "MINI-ZB2GS unknown trigger mode, channel-2 delayed state write");

    // I2 / M8: every action the MW's on/off and level decoders publish from endpoint 1 is in its enum
    // (HA triggers and rules take the enum). Scene recall / store carry the scene id (class item M2).
    const PreparedDefinition& mw = def_for("HK-DIM-MW2", "x");
    const Expose* mwa = find_expose(mw, "action");
    struct Cmd { std::uint16_t cluster; std::vector<std::uint8_t> frame; };
    const Cmd kMwCmds[] = {
        {0x0006, {0x01, 0x0A, 0x00}}, {0x0006, {0x01, 0x0A, 0x01}}, {0x0006, {0x01, 0x0A, 0x02}},
        {0x0006, {0x01, 0x0A, 0x40, 0x00, 0x00}},
        {0x0008, {0x01, 0x0A, 0x00, 0x80, 0x0A, 0x00}}, {0x0008, {0x01, 0x0A, 0x04, 0x80, 0x0A, 0x00}},
        {0x0008, {0x01, 0x0A, 0x01, 0x00, 0x32}}, {0x0008, {0x01, 0x0A, 0x05, 0x01, 0x32}},
        {0x0008, {0x01, 0x0A, 0x02, 0x00, 0x10, 0x0A, 0x00}}, {0x0008, {0x01, 0x0A, 0x06, 0x01, 0x10, 0x0A, 0x00}},
        {0x0008, {0x01, 0x0A, 0x03}}, {0x0008, {0x01, 0x0A, 0x07}},
    };
    for (const Cmd& c : kMwCmds) {
        const DispatchResult r = dispatch(mw, c.cluster, 1, std::span<const std::uint8_t>(c.frame.data(), c.frame.size()));
        if (!*r_action(r) || !has_option(mwa, r_action(r))) {
            std::printf("  0x%04X cmd 0x%02X -> '%s'\n", c.cluster, c.frame[2], r_action(r));
            check(false, "SR-ZG9032A-MW published action in its enum");
        }
    }
    check(has_options(mwa, {"recall_1", "store_1", "on_1", "off_1", "toggle_1", "brightness_move_to_level_1", "brightness_move_up_1",
                            "brightness_move_down_1", "brightness_step_up_1", "brightness_step_down_1",
                            "brightness_stop_1"}) && !has_option(mwa, "on"),
          "SR-ZG9032A-MW action values as published");

    // M5: z2m maps l1..l4 (WS01_ENDPOINTS) on every gang count, so a press from any of them decodes.
    const std::vector<std::uint8_t> press{0x0D, 0x28, 0x12, 0x42, 0x00, 0x08, 0x01};
    const auto ws01 = [&](const char* zm, std::uint8_t ep) {
        return std::string(r_action(dispatch(def_for(zm, "x"), 0xFCCC, ep,
                                             std::span<const std::uint8_t>(press.data(), press.size()))));
    };
    check(ws01("TERNCY-WS01-D1", 3) == "single_l3" && ws01("TERNCY-WS01-S1", 4) == "single_l4" &&
              ws01("TERNCY-WS01-S3", 4) == "single_l4" && ws01("TERNCY-WS01-D2", 1) == "single_l1" &&
              ws01("TERNCY-WS01-D4", 5).empty(),
          "TERNCY-WS01 presses from endpoints 1-4 on every gang count, nothing from 5");
}

// ── W2-T6: multi-endpoint devices, vendors Third Reality … Zemismart; bare Tuya TS000x ──
//
// The bare Tuya model definitions catch every manufacturer no fingerprint-specific definition lists;
// they are checked with an unlisted manufacturer and must match z2m's zigbeeModel definition for
// that model (its fallback), not a fingerprint one.
constexpr const char* kUnlisted = "_TZ3000_zzzzzzzz";

#define T6_L4(p) {p "l1", SS}, {p "l2", SS}, {p "l3", SS}, {p "l4", SS}
#define T6_LCR {"state_left", SS}, {"state_center", SS}, {"state_right", SS}
#define T6_TH(n) {"system_mode_th" n, SS}, {"running_mode_th" n, S}, {"occupied_heating_setpoint_th" n, SS}, \
    {"local_temperature_th" n, S}, {"pi_heating_demand_th" n, S}
#define T6_3R(n) {"state_" n, SS}, {"power_on_behavior_" n, SS}, {"power_" n, S}, {"voltage_" n, S}, \
    {"ac_frequency_" n, S}, {"power_factor_" n, S}, {"current_" n, S}, {"energy_" n, S}, \
    {"reset_total_energy_" n, SS}, {"metering_only_mode_" n, SS}, {"countdown_time_on_to_off_" n, SS}, \
    {"countdown_time_off_to_on_" n, SS}
#define T6_VSMART {"led_indicator_color_on", W}, {"led_indicator_color_off", W}, {"vibration_intensity", W}, \
    {"morning_led_intensity", W}, {"evening_led_intensity", W}, {"night_led_intensity", W}
const Row kRowsT6[] = {
    // Bare Tuya models (z2m zigbeeModel definitions).
    {"TS0002", kUnlisted, "TS0002", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS},
        {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS},
        {"indicator_mode", SS}}},
    {"TS0003", kUnlisted, "TS0003", {T6_LCR}},
    {"TS0004", kUnlisted, "TS0004", {T6_L4("state_"), T6_L4("power_on_behavior_"), {"backlight_mode", SS}}},
    {"TS0006", kUnlisted, "TS0006", {T6_L4("state_"), {"state_l5", SS}, {"state_l6", SS}, {"state", SS},
        {"power_on_behavior", SS}}},
    {"TS0013", kUnlisted, "TS0013", {T6_LCR, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"ZG-302Z3", "HOBEIAN", "TS0013", {T6_LCR, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0014", kUnlisted, "TS0014", {T6_L4("state_"), {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0108", "_TYZB01_7yidyqxd", "TS0108", {{"state_l1", SS}, {"state_l2", SS}, {"state", SS},
        {"power_on_behavior", SS}}},
    {"TS0115", kUnlisted, "TS0115", {T6_L4("state_"), {"state_l5", SS}, {"power_on_behavior", SS}}},
    {"E220-KR4N0Z0-HA", "x", "E220-KR4N0Z0-HA", {T6_L4("state_"), {"state", SS}, {"power_on_behavior", SS}}},
    {"JZ-ZB-004", "x", "E220-KR4N0Z0-HA", {T6_L4("state_"), {"state", SS}, {"power_on_behavior", SS}}},
    // HOBEIAN.
    {"ZG-305Z", "HOBEIAN", "ZG-305Z", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS},
        {"child_lock", SS}}},
    {"ZG-301Z-2CH", "HOBEIAN", "ZG-301Z-2CH", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS},
        {"switch_type", SS}}},
    {"ZG-301Z-3CH", "HOBEIAN", "ZG-301Z-3CH", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
        {"power_outage_memory", SS}, {"switch_type", SS}}},
    // Fingerprint-specific Tuya-family definitions.
    {"TS0004", "_TZ3000_nsa76jai", "KES-606US-L4", {T6_L4("state_"), T6_L4("power_on_behavior_"),
        {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0004", "_TZ3000_a37eix1s", "KES-606US-L4", {T6_L4("state_"), T6_L4("power_on_behavior_"),
        {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_vjhcenzo", "TB25", {T6_LCR, {"power_on_behavior", SS}}},
    {"TS0601", "_TZE200_1n2kyphz", "TB26-4", {T6_L4("state_")}},
    {"TS0601", "_TZE200_9mahtqtg", "TB26-6", {T6_L4("state_"), {"state_l5", SS}, {"state_l6", SS}}},
    {"TS011F", "_TZ3000_zigisuyh", "ZIGBEE-B09-UK", {{"state_l1", SS}, {"state_l2", SS},
        {"power_outage_memory", SS}}},
    {"TS011F", "_TZ3000_gazjngjl", "ZIGBEE-B09-UK", {{"state_l1", SS}, {"state_l2", SS},
        {"power_outage_memory", SS}}},
    {"TS011F", "_TZ3000_xeumnff9", "ZMO-606-P2", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS},
        {"countdown_l2", SS}, {"power_on_behavior", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    // Other vendors.
    {"3RDP01072Z", "x", "3RDP01072Z", {T6_3R("1"), T6_3R("2"), {"red_led_brightness", SS}}},
    {"H10", "x", "H10", {T6_L4("state_"), {"state_l5", SS}, {"state_l6", SS}, {"state_l7", SS}, {"state_l8", SS},
        {"state_l9", SS}, {"state_l10", SS}, T6_TH("1"), T6_TH("2"), T6_TH("3"), T6_TH("4"), T6_TH("5"),
        T6_TH("6"), T6_TH("7"), T6_TH("8"), T6_TH("9"), T6_TH("10")}},
    {"S2 (5502)", "x", "S2", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS},
        {"power_on_behavior_l2", SS}, {"power", S}, {"energy", S}, {"action", S}}},
    {"HS-SWL200ZB-VNM", "x", "HS-SW200ZB-VNM", {{"state_1", SS}, {"state_2", SS}, T6_VSMART}},
    {"HS-SWL300ZB-VNM", "x", "HS-SW300ZB-VNM", {{"state_1", SS}, {"state_2", SS}, {"state_3", SS}, T6_VSMART}},
    {"HS-SWL400ZB-VNM", "x", "HS-SW400ZB-VNM", {{"state_1", SS}, {"state_2", SS}, {"state_3", SS}, {"state_4", SS},
        T6_VSMART}},
    {"ZigUSB_C6", "x", "ZigUSB_C6", {{"restart_4", W}, {"power_1", S}, {"voltage_1", S}, {"current_1", S},
        {"temperature", S}, {"state_1", SS}, {"power_on_behavior_1", SS}, {"state_2", SS}, {"state_3", SS},
        {"alarm_1", S}}},
    {"YNDX-00531", "x", "YNDX_00531", {{"state_1", SS}, {"power_on_behavior_1", SS}, {"power_type", SS},
        {"operation_mode_1", SS}, {"led_indicator", SS}, {"action", S}}},
    {"YNDX-00532", "x", "YNDX_00532", {{"state_1", SS}, {"state_2", SS}, {"power_on_behavior_1", SS},
        {"power_on_behavior_2", SS}, {"power_type", SS}, {"operation_mode_1", SS}, {"operation_mode_2", SS},
        {"led_indicator", SS}, {"action", S}}},
    {"YNDX-00537", "x", "YNDX_00537", {{"state_1", SS}, {"power_on_behavior_1", SS}, {"power_type", SS},
        {"switch_type_1", SS}, {"action", S}}},
    {"YNDX-00538", "x", "YNDX_00538", {{"state_1", SS}, {"state_2", SS}, {"power_on_behavior_1", SS},
        {"power_on_behavior_2", SS}, {"power_type", SS}, {"interlock", SS}, {"switch_type_1", SS},
        {"switch_type_2", SS}, {"action", S}}},
};
#undef T6_L4
#undef T6_LCR
#undef T6_TH
#undef T6_3R
#undef T6_VSMART

void w2_t6_exposes() {
    std::printf("W2-T6 exposes as the z2m oracle\n");
    check_exposes(kRowsT6);
    const PreparedDefinition& ts2 = def_for("TS0002", kUnlisted);
    const Expose* cd = find_expose(ts2, "countdown_l2");
    check(has_options(find_expose(ts2, "switch_type"), {"toggle", "state", "momentary"}) &&
              has_options(find_expose(ts2, "indicator_mode"), {"off", "off/on", "on/off", "on"}) &&
              has_options(find_expose(ts2, "power_on_behavior_l1"), {"off", "on", "previous"}) && cd &&
              cd->value_max == 43200 && find_expose(ts2, "backlight_mode")->type == ExposeType::Binary,
          "TS0002 setting shapes");
    check(has_options(find_expose(def_for("TS0013", kUnlisted), "backlight_mode"), {"off", "normal", "inverted"}) &&
              has_options(find_expose(def_for("TS0014", kUnlisted), "backlight_mode"), {"low", "medium", "high"}) &&
              find_expose(def_for("TS0004", kUnlisted), "backlight_mode")->type == ExposeType::Binary &&
              !has_expose(def_for("TS0004", kUnlisted), "switch_type") &&
              !has_expose(def_for("TS0003", kUnlisted), "power_on_behavior_left"),
          "TS0004 / TS0013 / TS0014 backlight_mode, TS0003 without power-on behaviour");
    check(has_options(find_expose(def_for("ZG-301Z-2CH", "HOBEIAN"), "power_outage_memory"), {"on", "off", "restore"}),
          "ZG-301Z-2CH power_outage_memory options");
    const PreparedDefinition& h10 = def_for("H10", "x");
    const Expose* sp = find_expose(h10, "occupied_heating_setpoint_th4");
    check(has_options(find_expose(h10, "system_mode_th1"), {"off", "heat", "cool"}) &&
              has_options(find_expose(h10, "running_mode_th10"), {"off", "heat", "cool"}) && sp &&
              sp->value_min == 7 && sp->value_max == 30, "H10 climate shapes");
    check(has_options(find_expose(def_for("S2 (5502)", "x"), "power_on_behavior_l1"), {"off", "on", "previous"}) &&
              has_option(find_expose(def_for("S2 (5502)", "x"), "action"), "toggle_s1"), "S2 shapes");
    const Expose* rs = find_expose(def_for("ZigUSB_C6", "x"), "restart_4");
    check(rs && rs->value_min == 1 && rs->value_max == 30, "ZigUSB_C6 restart 1-30 s");
    check(has_options(find_expose(def_for("YNDX-00531", "x"), "operation_mode_1"),
                      {"control_relay", "up_decoupled", "decoupled", "down_decoupled"}) &&
              has_options(find_expose(def_for("YNDX-00531", "x"), "power_type"), {"full", "low", "medium", "high"}) &&
              has_options(find_expose(def_for("YNDX-00537", "x"), "power_type"), {"low", "medium", "high"}) &&
              has_options(find_expose(def_for("YNDX-00538", "x"), "switch_type_2"), {"rocker", "button", "decoupled"}),
          "Yandex setting options");
    check(has_options(find_expose(def_for("YNDX-00531", "x"), "action"),
                      {"on_up", "on_down", "off_up", "off_down", "toggle_up", "toggle_down"}) &&
              has_options(find_expose(def_for("YNDX-00537", "x"), "action"), {"on", "off", "toggle"}),
          "Yandex action values (as published)");
}

const Chan kStatesT6[] = {
    {"TS0002", kUnlisted, 2, "state_l2"}, {"TS0003", kUnlisted, 2, "state_center"}, {"TS0004", kUnlisted, 4, "state_l4"},
    {"TS0006", kUnlisted, 6, "state_l6"}, {"TS0013", kUnlisted, 3, "state_right"}, {"TS0014", kUnlisted, 3, "state_l3"},
    {"TS0108", "_TYZB01_7yidyqxd", 7, "state_l2"}, {"TS0115", kUnlisted, 7, "state_l5"},
    {"E220-KR4N0Z0-HA", "x", 3, "state_l3"}, {"ZG-305Z", "HOBEIAN", 2, "state_l2"},
    {"ZG-301Z-2CH", "HOBEIAN", 2, "state_l2"}, {"ZG-301Z-3CH", "HOBEIAN", 3, "state_l3"},
    {"TS0004", "_TZ3000_nsa76jai", 4, "state_l4"}, {"TS0003", "_TZ3000_vjhcenzo", 1, "state_left"},
    {"TS011F", "_TZ3000_zigisuyh", 2, "state_l2"}, {"TS011F", "_TZ3000_xeumnff9", 2, "state_l2"},
    {"3RDP01072Z", "x", 2, "state_2"}, {"H10", "x", 15, "state_l5"}, {"S2 (5502)", "x", 2, "state_l2"},
    {"HS-SWL300ZB-VNM", "x", 3, "state_3"}, {"ZigUSB_C6", "x", 3, "state_3"}, {"YNDX-00532", "x", 2, "state_2"},
    {"YNDX-00537", "x", 1, "state_1"},
};

void w2_t6_states() {
    std::printf("W2-T6 per-channel state\n");
    check_states(kStatesT6);
}

// m.onOff (genOnOff startUpOnOff 0x4003), per endpoint.
const Chan kPowerOnT6[] = {
    {"3RDP01072Z", "x", 2, "power_on_behavior_2"}, {"ZigUSB_C6", "x", 1, "power_on_behavior_1"},
    {"YNDX-00531", "x", 1, "power_on_behavior_1"}, {"YNDX-00532", "x", 2, "power_on_behavior_2"},
    {"YNDX-00537", "x", 1, "power_on_behavior_1"}, {"YNDX-00538", "x", 2, "power_on_behavior_2"},
};

void w2_t6_power_on_behavior() {
    std::printf("W2-T6 power_on_behavior per channel\n");
    check_power_on(kPowerOnT6);
    // Ubisys S2: fz / tz.power_on_behavior per channel, e.power_on_behavior() offers off / previous / on.
    const PreparedDefinition& s2 = def_for("S2 (5502)", "x");
    check(r_str(dispatch(s2, 0x0006, 2, Report().u8(0x4003, 0x30, 0xFF).span()), "power_on_behavior_l2", "previous") &&
              is_write(encode(s2, "power_on_behavior", str("on")), 0x0006, 0x4003, 0x30, 1),
          "S2 power_on_behavior_l2");
}

// tuya.modernExtend.tuyaOnOff settings on the Tuya-family definitions.
void w2_t6_tuya() {
    std::printf("W2-T6 Tuya on/off settings\n");
    // TS0002 (fallback): powerOnBehavior2 per channel (manuSpecificTuya3 0xD010), switch_type (0xD030),
    // backlightModeOffOn (genOnOff 0x5000), indicatorMode (0x8001) bare, countdown per channel.
    const PreparedDefinition& ts2 = def_for("TS0002", kUnlisted);
    check(r_str(dispatch(ts2, 0xE001, 2, Report().u8(0xD010, 0x30, 1).span()), "power_on_behavior_l2", "on"),
          "TS0002 power_on_behavior_l2");
    const DispatchResult st = dispatch(ts2, 0xE001, 1, Report().u8(0xD030, 0x30, 2).span());
    check(r_str(st, "switch_type", "momentary") && !st.merged.find("switch_type_l1"), "TS0002 switch_type bare");
    const DispatchResult bl = dispatch(ts2, 0x0006, 1, Report().u8(0x5000, 0x30, 1).u8(0x8001, 0x30, 2).span());
    check(r_bool(bl, "backlight_mode", true) && r_str(bl, "indicator_mode", "on/off"),
          "TS0002 backlight_mode / indicator_mode bare");
    check(r_float(dispatch(ts2, 0x0006, 2, Report().u16(0x4001, 0x21, 300).span()), "countdown_l2") == 300,
          "TS0002 countdown_l2");
    check(is_write(encode(ts2, "power_on_behavior", str("previous")), 0xE001, 0xD010, 0x30, 2) &&
              is_write(encode(ts2, "switch_type", str("state")), 0xE001, 0xD030, 0x30, 1) &&
              is_write(encode(ts2, "backlight_mode", str("OFF")), 0x0006, 0x5000, 0x30, 0) &&
              is_write(encode(ts2, "indicator_mode", str("on")), 0x0006, 0x8001, 0x30, 3),
          "TS0002 setting writes");
    const Encoded cd = encode(ts2, "countdown", num(60));
    check(cd.ok && cd.cluster == 0x0006 && cd.frame.size() == 8 && cd.frame[2] == 0x42 && cd.frame[4] == 60,
          "TS0002 countdown -> onWithTimedOff");
    // TS0004 (fallback): powerOnBehavior2 per channel, backlightModeOffOn.
    const PreparedDefinition& ts4 = def_for("TS0004", kUnlisted);
    check(r_str(dispatch(ts4, 0xE001, 3, Report().u8(0xD010, 0x30, 0).span()), "power_on_behavior_l3", "off") &&
              r_bool(dispatch(ts4, 0x0006, 1, Report().u8(0x5000, 0x30, 0).span()), "backlight_mode", false),
          "TS0004 power_on_behavior_l3 / backlight_mode");
    // tuyaOnOff() without endpoints: power_on_behavior (genOnOff moesStartUpOnOff 0x8002) exposed bare.
    for (const auto& [zm, manu, ep] : {std::tuple{"TS0006", kUnlisted, 3}, std::tuple{"TS0115", kUnlisted, 7},
                                       std::tuple{"E220-KR4N0Z0-HA", "x", 2}, std::tuple{"TS0108", "_TYZB01_7yidyqxd", 7},
                                       std::tuple{"TS0013", kUnlisted, 2}, std::tuple{"TS0014", kUnlisted, 4},
                                       std::tuple{"TS0003", "_TZ3000_vjhcenzo", 2}, std::tuple{"ZG-305Z", "HOBEIAN", 2},
                                       std::tuple{"TS011F", "_TZ3000_xeumnff9", 2}}) {
        const PreparedDefinition& d = def_for(zm, manu);
        const DispatchResult r = dispatch(d, 0x0006, static_cast<std::uint8_t>(ep), Report().u8(0x8002, 0x30, 2).span());
        if (!r_str(r, "power_on_behavior", "previous") ||
            !is_write(encode(d, "power_on_behavior", str("on")), 0x0006, 0x8002, 0x30, 1)) {
            std::printf("  %s/%s\n", zm, manu);
            check(false, "power_on_behavior bare (0x8002)");
        }
    }
    // backlightModeOffNormalInverted (TS0013) / LowMediumHigh (TS0014) on genOnOff 0x8001.
    const PreparedDefinition& ts13 = def_for("TS0013", kUnlisted);
    const PreparedDefinition& ts14 = def_for("TS0014", kUnlisted);
    check(r_str(dispatch(ts13, 0x0006, 1, Report().u8(0x8001, 0x30, 2).span()), "backlight_mode", "inverted") &&
              is_write(encode(ts13, "backlight_mode", str("normal")), 0x0006, 0x8001, 0x30, 1) &&
              r_str(dispatch(ts14, 0x0006, 2, Report().u8(0x8001, 0x30, 2).span()), "backlight_mode", "high") &&
              is_write(encode(ts14, "backlight_mode", str("low")), 0x0006, 0x8001, 0x30, 0),
          "TS0013 / TS0014 backlight_mode");
    // HOBEIAN ZG-305Z child_lock (genOnOff 0x8000) bare; ZG-301Z power_outage_memory / switch_type bare.
    const PreparedDefinition& zg5 = def_for("ZG-305Z", "HOBEIAN");
    check(r_bool(dispatch(zg5, 0x0006, 2, Report().u8(0x8000, 0x10, 1).span()), "child_lock", true) &&
              is_write(encode(zg5, "child_lock", str("UNLOCK")), 0x0006, 0x8000, 0x10, 0), "ZG-305Z child_lock");
    const PreparedDefinition& zg2 = def_for("ZG-301Z-2CH", "HOBEIAN");
    check(r_str(dispatch(zg2, 0x0006, 2, Report().u8(0x8002, 0x30, 2).span()), "power_outage_memory", "restore") &&
              r_str(dispatch(zg2, 0xE001, 2, Report().u8(0xD030, 0x30, 0).span()), "switch_type", "toggle") &&
              is_write(encode(zg2, "power_outage_memory", str("off")), 0x0006, 0x8002, 0x30, 0),
          "ZG-301Z-2CH power_outage_memory / switch_type");
    // KES-606US-L4: powerOnBehavior2 per channel, backlightModeOffOn, indicatorMode.
    const PreparedDefinition& kes = def_for("TS0004", "_TZ3000_a37eix1s");
    const DispatchResult kb = dispatch(kes, 0x0006, 1, Report().u8(0x5000, 0x30, 1).u8(0x8001, 0x30, 3).span());
    check(r_str(dispatch(kes, 0xE001, 2, Report().u8(0xD010, 0x30, 2).span()), "power_on_behavior_l2", "previous") &&
              r_bool(kb, "backlight_mode", true) && r_str(kb, "indicator_mode", "on"), "KES-606US-L4 settings");
    // ZIGBEE-B09-UK power_outage_memory; ZMO-606-P2 countdown / indicator / child lock.
    check(r_str(dispatch(def_for("TS011F", "_TZ3000_zigisuyh"), 0x0006, 1, Report().u8(0x8002, 0x30, 0).span()),
                "power_outage_memory", "off"), "ZIGBEE-B09-UK power_outage_memory");
    const PreparedDefinition& zmo = def_for("TS011F", "_TZ3000_xeumnff9");
    const DispatchResult zr = dispatch(zmo, 0x0006, 2, Report().u16(0x4001, 0x21, 90).u8(0x8001, 0x30, 1)
                                                         .u8(0x8000, 0x10, 0).span());
    check(r_float(zr, "countdown_l2") == 90 && r_str(zr, "indicator_mode", "off/on") && r_bool(zr, "child_lock", false),
          "ZMO-606-P2 countdown_l2 / indicator_mode / child_lock");
    // Zemismart TB26: legacy tuya_switch, DP n → state_l<n>, written as a Tuya bool DP.
    for (const auto& [manu, n] : {std::pair{"_TZE200_1n2kyphz", 4}, std::pair{"_TZE200_9mahtqtg", 6}}) {
        const PreparedDefinition& d = def_for("TS0601", manu);
        DecodedMessage msg{};
        msg.family = FrameFamily::TuyaDp; msg.type = MessageType::Command; msg.cluster = "manuSpecificTuya";
        msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1; msg.dst_endpoint = 1;
        InboundApsFrame raw{}; raw.cluster_id = 0xEF00; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
        const std::uint8_t on[] = {1};
        const TuyaDpRecord rec{static_cast<std::uint8_t>(n), 0x01, std::span<const std::uint8_t>(on, 1)};
        const DispatchResult r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), d, raw, test_ctx());
        const char* key = n == 4 ? "state_l4" : "state_l6";
        const Encoded w = encode(d, n == 4 ? "state_l3" : "state_l5", str("ON"));
        check(r_bool(r, key, true) && w.ok && w.cluster == 0xEF00 && w.frame.size() >= 10 &&
                  w.frame[5] == (n == 4 ? 3 : 5) && w.frame[6] == 0x01 && w.frame.back() == 1, "TB26 DP state");
    }
}

// Join-time configure as z2m.
void w2_t6_configure() {
    std::printf("W2-T6 configure\n");
    // Magic packet (tuya.configureMagicPacket / tuyaBase) on every tuyaBase definition.
    for (const auto& [zm, manu] : {std::pair{"TS0002", kUnlisted}, std::pair{"TS0003", kUnlisted},
                                   std::pair{"TS0004", kUnlisted}, std::pair{"TS0006", kUnlisted},
                                   std::pair{"TS0013", kUnlisted}, std::pair{"TS0014", kUnlisted},
                                   std::pair{"TS0108", "_TYZB01_7yidyqxd"}, std::pair{"TS0115", kUnlisted},
                                   std::pair{"E220-KR4N0Z0-HA", "x"}, std::pair{"ZG-305Z", "HOBEIAN"},
                                   std::pair{"ZG-301Z-2CH", "HOBEIAN"}, std::pair{"ZG-301Z-3CH", "HOBEIAN"},
                                   std::pair{"TS0004", "_TZ3000_nsa76jai"}, std::pair{"TS0003", "_TZ3000_vjhcenzo"},
                                   std::pair{"TS011F", "_TZ3000_zigisuyh"}, std::pair{"TS011F", "_TZ3000_xeumnff9"}})
        if (!has_magic_packet(def_for(zm, manu))) { std::printf("  %s/%s\n", zm, manu); check(false, "magic packet"); }
    // genOnOff binds as z2m, no reporting (z2m configures none) and no manuSpecificTuya bind.
    const Cfg kBindOnly[] = {
        {"TS0002", kUnlisted, {1, 2}}, {"TS0004", kUnlisted, {1, 2, 3, 4}}, {"TS0006", kUnlisted, {1, 2, 3, 4, 5, 6}},
        {"TS0013", kUnlisted, {1, 2, 3}}, {"TS0014", kUnlisted, {1, 2, 3, 4}}, {"TS0108", "_TYZB01_7yidyqxd", {1, 7}},
        {"TS0115", kUnlisted, {1, 2, 3, 4, 7}}, {"E220-KR4N0Z0-HA", "x", {1, 2, 3, 4}},
        {"ZG-301Z-3CH", "HOBEIAN", {1, 2, 3}},
    };
    for (const Cfg& c : kBindOnly) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        bool ok = d.reports_count == 0 && !has_bind(d, 1, 0xEF00) && d.bindings_count == c.eps.size();
        for (std::uint8_t ep : c.eps) ok = ok && has_bind(d, ep, 0x0006);
        if (!ok) { std::printf("  %s/%s\n", c.zm, c.manu); check(false, "genOnOff binds, no reporting"); }
    }
    // TS0013 / TS0014 bind in a try/catch (a refused bind does not fail the configure) and force mains.
    for (const char* zm : {"TS0013", "TS0014"}) {
        const PreparedDefinition& d = def_for(zm, kUnlisted);
        check(d.bindings_optional_count == d.bindings_count && d.power_source_override == 0x01,
              "TS0013 / TS0014 optional binds + mains");
    }
    // reporting.onOff {0, 1 h, 0} after the bind: TB25, ZIGBEE-B09-UK, ZG-301Z-2CH.
    const Cfg kOnOffHour[] = {{"TS0003", "_TZ3000_vjhcenzo", {1, 2, 3}}, {"TS011F", "_TZ3000_zigisuyh", {1, 2}},
                              {"ZG-301Z-2CH", "HOBEIAN", {1, 2}}};
    for (const Cfg& c : kOnOffHour) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep, 3600, 0)) { std::printf("  %s ep %u\n", c.manu, ep); check(false, "onOff {0, 1 h, 0}"); }
    }
    // m.onOff configureReporting {0, MAX, 1}: TS0003 (fallback), VSmart, 3RDP01072Z, Yandex relays.
    const Cfg kOnOffMax[] = {{"TS0003", kUnlisted, {1, 2, 3}}, {"HS-SWL200ZB-VNM", "x", {1, 2}},
                             {"HS-SWL300ZB-VNM", "x", {1, 2, 3}}, {"HS-SWL400ZB-VNM", "x", {1, 2, 3, 4}},
                             {"3RDP01072Z", "x", {1, 2}}, {"YNDX-00531", "x", {1}}, {"YNDX-00532", "x", {1, 2}},
                             {"YNDX-00537", "x", {1}}, {"YNDX-00538", "x", {1, 2}}};
    for (const Cfg& c : kOnOffMax) {
        const PreparedDefinition& d = def_for(c.zm, c.manu);
        for (std::uint8_t ep : c.eps)
            if (!onoff_configured(d, ep)) { std::printf("  %s ep %u\n", c.zm, ep); check(false, "onOff {0, MAX, 1}"); }
    }
    // TS0115: reads onOff + moesStartUpOnOff on 1, onOff on 2, 3, 4, 7 after the magic packet.
    const PreparedDefinition& ts115 = def_for("TS0115", kUnlisted);
    bool reads = ts115.config_steps_count == 6;
    for (std::size_t i = 1; reads && i < ts115.config_steps_count; ++i) {
        const ConfigStep& s = ts115.config_steps[i];
        reads = s.op == ConfigStepOp::Read && s.cluster_id == 0x0006 && s.payload[0] == 0x00 &&
                s.payload_len == (s.endpoint == 1 ? 4 : 2);
    }
    check(reads && ts115.config_steps[5].endpoint == 7, "TS0115 configure reads");
    // TB26-4 / TB26-6: genOnOff bind on 1, on 2.. only where the endpoint exists; mains.
    for (const auto& [manu, n] : {std::pair{"_TZE200_1n2kyphz", 4}, std::pair{"_TZE200_9mahtqtg", 6}}) {
        const PreparedDefinition& d = def_for("TS0601", manu);
        bool ok = d.bindings_count == n && !bind_optional(d, find_bind(d, 1, 0x0006)) && d.power_source_override == 0x01;
        for (std::uint8_t ep = 2; ep <= n; ++ep) ok = ok && bind_optional(d, find_bind(d, ep, 0x0006));
        check(ok, "TB26 binds");
    }
    // ZG-305Z: z2m binds nothing; the generated manuSpecificTuya bind is gone.
    check(!has_bind(def_for("ZG-305Z", "HOBEIAN"), 1, 0xEF00), "ZG-305Z no manuSpecificTuya bind");
    // Ubisys H10: thermostats 1-10 (hvacThermostat bind + six reports), switches 11-20 (onOff {0, 1 h, 0}).
    const PreparedDefinition& h10 = def_for("H10", "x");
    for (std::uint8_t ep = 1; ep <= 10; ++ep)
        if (!has_bind(h10, ep, 0x0201) || !report_is(h10, ep, 0x0201, 0x001C, 0x30, 10, 3600, 0) ||
            !report_is(h10, ep, 0x0201, 0x0000, 0x29, 0, 3600, 50) || !report_is(h10, ep, 0x0201, 0x0012, 0x29, 0, 3600, 50) ||
            !report_is(h10, ep, 0x0201, 0x0011, 0x29, 0, 3600, 50) || !report_is(h10, ep, 0x0201, 0x0008, 0x20, 15, 3600, 1) ||
            !report_is(h10, ep, 0x0201, 0x0007, 0x20, 15, 3600, 1)) {
            std::printf("  H10 ep %u\n", ep);
            check(false, "H10 thermostat configure");
        }
    for (std::uint8_t ep = 11; ep <= 20; ++ep)
        if (!onoff_configured(h10, ep, 3600, 0)) { std::printf("  H10 ep %u\n", ep); check(false, "H10 switch configure"); }
    // Ubisys S2: seMetering bound on 5 with instantaneousDemand {5 s, 1 h, 1}; nothing on endpoint 1's metering.
    const PreparedDefinition& s2 = def_for("S2 (5502)", "x");
    check(has_bind(s2, 5, 0x0702) && report_is(s2, 5, 0x0702, 0x0400, 0x2A, 5, 3600, 1) && !has_bind(s2, 1, 0x0702),
          "S2 metering on endpoint 5");
    // 3RDP01072Z meters bound on both outlets (D2: endpoint 0 = every endpoint that lists the cluster).
    const PreparedDefinition& tr = def_for("3RDP01072Z", "x");
    check(has_bind(tr, 0, 0x0B04) && has_bind(tr, 0, 0x0702), "3RDP01072Z meter binds per outlet");
    // ZigUSB_C6: m.onOff / m.temperature configure every endpoint that has the cluster (endpoint-0 rows).
    const PreparedDefinition& zu = def_for("ZigUSB_C6", "x");
    check(has_bind(zu, 0, 0x0006) && report_is(zu, 0, 0x0006, 0x0000, 0x10, 0, 65000, 1) && has_bind(zu, 0, 0x0402) &&
              report_is(zu, 0, 0x0402, 0x0000, 0x29, 10, 3600, 100) && !has_bind(zu, 3, 0x0402),
          "ZigUSB_C6 on/off + temperature configure");
}

DispatchResult manu_report(const char* zm, std::uint16_t cluster, std::uint16_t manu, std::uint8_t ep,
                           std::uint16_t attr, std::uint8_t type, std::uint8_t v) {
    return zcl_report(zm, "x", cluster, ep, Report(manu).u8(attr, type, v));
}

void w2_t6_misc() {
    std::printf("W2-T6 Ubisys / Third Reality / ZigUSB / Yandex\n");
    // Ubisys H10 fz.thermostat per thermostat endpoint (dontMapPIHeatingDemand: demand as reported).
    const DispatchResult th = zcl_report("H10", "x", 0x0201, 3, Report().u16(0x0000, 0x29, 2150).u16(0x0012, 0x29, 2000)
                                                               .u8(0x001C, 0x30, 4).u8(0x001E, 0x30, 3)
                                                               .u8(0x0008, 0x20, 50));
    check(r_float(th, "local_temperature_th3") == 21.5f && r_float(th, "occupied_heating_setpoint_th3") == 20.0f &&
              r_str(th, "system_mode_th3", "heat") && r_str(th, "running_mode_th3", "cool") &&
              r_float(th, "pi_heating_demand_th3") == 50, "H10 thermostat decode per endpoint");
    const PreparedDefinition& h10 = def_for("H10", "x");
    check(is_write(encode(h10, "occupied_heating_setpoint", flt(21.3f)), 0x0201, 0x0012, 0x29, 2150) &&
              is_write(encode(h10, "system_mode", str("cool")), 0x0201, 0x001C, 0x30, 3), "H10 thermostat writes");
    // Ubisys S2 inputs s1 / s2 (endpoints 3 / 4): the action value carries the input.
    const std::uint8_t toggle[] = {0x01, 0x0A, 0x02};
    const std::uint8_t off[] = {0x01, 0x0A, 0x00};
    check(std::strcmp(r_action(dispatch(def_for("S2 (5502)", "x"), 0x0006, 3, toggle)), "toggle_s1") == 0 &&
              std::strcmp(r_action(dispatch(def_for("S2 (5502)", "x"), 0x0006, 4, off)), "off_s2") == 0,
          "S2 actions toggle_s1 / off_s2");
    const DispatchResult sm = dispatch(def_for("S2 (5502)", "x"), 0x0702, 5,
                                       Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span());
    check(sm.merged.find("energy") && !sm.merged.find("energy_5"), "S2 energy bare (multiEndpointSkip)");

    // Third Reality 3RDP01072Z: per-outlet meter (energy divisor 1000), voltage_1, power_factor / 100,
    // red_led_brightness bare, outlet settings per endpoint.
    const DispatchResult en = zcl_report("3RDP01072Z", "x", 0x0702, 2, Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}));
    check(approx(r_float(en, "energy_2"), 12.345f), "3RDP01072Z energy_2 (kWh, divisor 1000)");
    const DispatchResult el = zcl_report("3RDP01072Z", "x", 0x0B04, 1, Report().u16(0x0505, 0x21, 230)
                                                                       .u16(0x0300, 0x21, 50).u8(0x0510, 0x28, 95));
    check(r_float(el, "voltage_1") == 230 && !el.merged.find("voltage") && r_float(el, "ac_frequency_1") == 50 &&
              approx(r_float(el, "power_factor_1"), 0.95f), "3RDP01072Z voltage_1 / ac_frequency_1 / power_factor_1");
    check(r_float(zcl_report("3RDP01072Z", "x", 0x0000, 1, Report().u8(0xFF01, 0x20, 40)), "red_led_brightness") == 40,
          "3RDP01072Z red_led_brightness bare");
    check(r_bool(manu_report("3RDP01072Z", 0xFF03, 0x1407, 2, 0x0050, 0x20, 1), "metering_only_mode_2", true),
          "3RDP01072Z metering_only_mode_2");

    // ZigUSB_C6: restart on endpoint 4 = onWithTimedOff {ctrlbits 0, ontime value × 10, offwaittime 0}.
    const PreparedDefinition& zu = def_for("ZigUSB_C6", "x");
    const Encoded rs = encode(zu, "restart", num(5));
    check(is_cmd(rs, 0x0006, 0x42, {0x00, 50, 0x00, 0x00, 0x00}), "ZigUSB_C6 restart -> onWithTimedOff");
    check(!encode(zu, "restart", num(31)).ok, "ZigUSB_C6 restart range 1-30");
    const DispatchResult zt = zcl_report("ZigUSB_C6", "x", 0x0402, 3, Report().u16(0x0000, 0x29, 2512));
    check(approx(r_float(zt, "temperature"), 25.12f) && !zt.merged.find("temperature_3"), "ZigUSB_C6 temperature bare");
    const DispatchResult zv = zcl_report("ZigUSB_C6", "x", 0x0B04, 1, Report().u16(0x0505, 0x21, 5));
    check(zv.merged.find("voltage_1") && !zv.merged.find("voltage"), "ZigUSB_C6 voltage_1");
    const std::uint8_t ias[] = {0x09, 0x0A, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    const DispatchResult za = dispatch(zu, 0x0500, 1, ias);
    check(r_bool(za, "alarm_1", true) && !za.merged.find("alarm_1_1"), "ZigUSB_C6 alarm_1 bare");

    // Yandex: manuSpecificYandex (0xFC03, code 0x140A) settings decode; written by the cluster's set
    // commands (enumLookupWithSetCommand / binaryWithSetCommand), led_indicator by attribute (m.binary).
    check(r_str(manu_report("YNDX-00531", 0xFC03, 0x140A, 1, 0x0001, 0x30, 2), "operation_mode_1", "decoupled") &&
              r_str(manu_report("YNDX-00531", 0xFC03, 0x140A, 1, 0x0003, 0x30, 3), "power_type", "full") &&
              r_bool(manu_report("YNDX-00531", 0xFC03, 0x140A, 1, 0x0005, 0x10, 1), "led_indicator", true),
          "YNDX_00531 settings decode");
    check(r_str(manu_report("YNDX-00532", 0xFC03, 0x140A, 2, 0x0001, 0x30, 1), "operation_mode_2", "up_decoupled") &&
              r_str(manu_report("YNDX-00538", 0xFC03, 0x140A, 2, 0x0002, 0x30, 1), "switch_type_2", "button") &&
              r_bool(manu_report("YNDX-00538", 0xFC03, 0x140A, 1, 0x0007, 0x10, 1), "interlock", true) &&
              r_str(manu_report("YNDX-00537", 0xFC03, 0x140A, 1, 0x0003, 0x30, 2), "power_type", "low"),
          "Yandex settings per endpoint / bare");
    check(is_manu_cmd(encode(def_for("YNDX-00531", "x"), "operation_mode", str("decoupled")), 0xFC03, 0x140A, 0x01, 2) &&
              is_manu_cmd(encode(def_for("YNDX-00531", "x"), "power_type", str("full")), 0xFC03, 0x140A, 0x03, 3) &&
              is_manu_cmd(encode(def_for("YNDX-00537", "x"), "switch_type", str("decoupled")), 0xFC03, 0x140A, 0x02, 2) &&
              is_manu_cmd(encode(def_for("YNDX-00538", "x"), "interlock", str("ON")), 0xFC03, 0x140A, 0x07, 1) &&
              !encode(def_for("YNDX-00537", "x"), "power_type", str("full")).ok,
          "Yandex set commands");
    check(is_write(encode(def_for("YNDX-00532", "x"), "led_indicator", str("OFF")), 0xFC03, 0x0005, 0x10, 0, 0x140A),
          "YNDX_00532 led_indicator attribute write");
    const std::uint8_t on[] = {0x01, 0x0A, 0x01};
    check(std::strcmp(r_action(dispatch(def_for("YNDX-00531", "x"), 0x0006, 3, on)), "on_up") == 0 &&
              std::strcmp(r_action(dispatch(def_for("YNDX-00532", "x"), 0x0006, 5, toggle)), "toggle_b1_up") == 0 &&
              std::strcmp(r_action(dispatch(def_for("YNDX-00537", "x"), 0x0006, 2, off)), "off") == 0 &&
              std::strcmp(r_action(dispatch(def_for("YNDX-00538", "x"), 0x0006, 4, on)), "on_b2") == 0,
          "Yandex button actions");
}

// ── W2-T6 fix round 1: fingerprints z2m lists that rode on the bare TS0002 / TS0004 ──
// TS0002_basic (15), `_TZ3000_h1ipgkwn` (3) and SA-4W (1) get their own z2m definitions, with z2m's
// onOff reporting; their generated copies were neutered stubs that never matched.
constexpr const char* kTs0002Basic[] = {
    "_TZ3000_01gpyda5", "_TZ3000_bvrlqyj7", "_TZ3000_7ed9cqgi", "_TZ3000_zmy4lslw", "_TZ3000_ruxexjfz",
    "_TZ3000_4xfqlgqo", "_TZ3000_hojntt34", "_TZ3000_eei0ubpy", "_TZ3000_qaa59zqd", "_TZ3000_lmlsduws",
    "_TZ3000_fbjdkph9", "_TZ3000_zbfya6h0", "_TZ3000_hznzbl0x", "_TZ3210_6smingw0", "_TZ3210_jqg2a5yn",
};

void w2_t6_fix1() {
    std::printf("W2-T6 fix round 1: TS0002_basic / _TZ3000_h1ipgkwn / SA-4W\n");
    // tuyaOnOff's per-manufacturer predicates: switchType (all but jqg2a5yn), powerOutageMemory (all but the two
    // _TZ3210_), onOffCountdown (hznzbl0x and the two _TZ3210_), indicator / backlight (the two _TZ3210_).
    const Row kRows[] = {
        {"TS0002", "_TZ3000_qaa59zqd", "TS0002_basic", {{"state_l1", SS}, {"state_l2", SS},
            {"power_outage_memory", SS}, {"switch_type", SS}}},
        // W6-T4 (ledger 245): z2m exposes one bare `countdown` on these three manufacturers.
        {"TS0002", "_TZ3000_hznzbl0x", "TS0002_basic", {{"state_l1", SS}, {"state_l2", SS},
            {"power_outage_memory", SS}, {"switch_type", SS}, {"countdown", SS}}},
        {"TS0002", "_TZ3210_6smingw0", "TS0002_basic", {{"state_l1", SS}, {"state_l2", SS}, {"switch_type", SS},
            {"countdown", SS}, {"indicator_mode", SS}, {"backlight_mode", SS}}},
        {"TS0002", "_TZ3210_jqg2a5yn", "TS0002_basic", {{"state_l1", SS}, {"state_l2", SS}, {"countdown", SS}, {"indicator_mode", SS}, {"backlight_mode", SS}}},
        {"TS0002", "_TZ3000_h1ipgkwn", "_TZ3000_h1ipgkwn", {{"state_l1", SS}, {"state_l2", SS},
            {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}}},
        {"TS0002", "_TZ3000_iwtv2jwo", "_TZ3000_h1ipgkwn", {{"state_l1", SS}, {"state_l2", SS},
            {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}}},
        {"TS0004", "_TZ3210_iymfxdis", "SA-4W", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS},
            {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS},
            {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    };
    check_exposes(kRows);
    const PreparedDefinition& a = def_for("TS0002", "_TZ3000_qaa59zqd");
    const PreparedDefinition& c = def_for("TS0002", "_TZ3210_6smingw0");
    const PreparedDefinition& d = def_for("TS0002", "_TZ3210_jqg2a5yn");
    check(!has_expose(a, "countdown_l1") && !has_expose(a, "backlight_mode") && !has_expose(c, "power_outage_memory") &&
              !has_expose(d, "switch_type") && !has_expose(d, "power_outage_memory"),
          "TS0002_basic per-manufacturer settings");
    // Every TS0002_basic fingerprint: magic packet, genOnOff bind + reporting.onOff {0, 1 h, 0} on 1 and 2.
    for (const char* manu : kTs0002Basic) {
        const PreparedDefinition& b = def_for("TS0002", manu);
        if (!b.model || std::strcmp(b.model, "TS0002_basic") != 0 || !has_magic_packet(b) ||
            !onoff_configured(b, 1, 3600, 0) || !onoff_configured(b, 2, 3600, 0)) {
            std::printf("  %s\n", manu);
            check(false, "TS0002_basic configure");
        }
    }
    // powerOutageMemory: genOnOff 0x8002 {off, on, restore}, bare (z2m exposes it so).
    const DispatchResult pom = dispatch(a, 0x0006, 2, Report().u8(0x8002, 0x30, 2).u8(0xD030, 0x30, 0).span());
    check(r_str(pom, "power_outage_memory", "restore") && !pom.merged.find("power_outage_memory_l2") &&
              is_write(encode(a, "power_outage_memory", str("on")), 0x0006, 0x8002, 0x30, 1),
          "TS0002_basic power_outage_memory");
    check(r_str(dispatch(a, 0xE001, 1, Report().u8(0xD030, 0x30, 1).span()), "switch_type", "state") &&
              r_bool(dispatch(c, 0x0006, 1, Report().u8(0x5000, 0x30, 1).span()), "backlight_mode", true) &&
              r_float(dispatch(c, 0x0006, 2, Report().u16(0x4001, 0x21, 30).span()), "countdown_l2") == 30,
          "TS0002_basic switch_type / backlight_mode / countdown");
    // _TZ3000_h1ipgkwn: m.deviceEndpoints + m.onOff (power_on_behavior per gang on 0x4003), {0, MAX, 1}, no
    // tuyaBase (no magic packet).
    for (const char* manu : {"_TZ3000_h1ipgkwn", "_TZ3000_tas0zemd", "_TZ3000_iwtv2jwo"}) {
        const PreparedDefinition& h = def_for("TS0002", manu);
        if (!h.model || std::strcmp(h.model, "_TZ3000_h1ipgkwn") != 0 || h.config_steps_count != 0 ||
            !onoff_configured(h, 1) || !onoff_configured(h, 2)) {
            std::printf("  %s\n", manu);
            check(false, "_TZ3000_h1ipgkwn configure");
        }
    }
    const Chan kPob[] = {{"TS0002", "_TZ3000_tas0zemd", 2, "power_on_behavior_l2"}};
    check_power_on(kPob);
    // SA-4W: tuyaOnOff({powerOnBehavior, backlightModeOffOn, indicatorMode, onOffCountdown}), {0, 1 h, 0} on 1-4.
    const PreparedDefinition& sa = def_for("TS0004", "_TZ3210_iymfxdis");
    bool sa_cfg = has_magic_packet(sa);
    for (std::uint8_t ep = 1; ep <= 4; ++ep) sa_cfg = sa_cfg && onoff_configured(sa, ep, 3600, 0);
    check(sa_cfg, "SA-4W configure");
    const DispatchResult sr = dispatch(sa, 0x0006, 3, Report().u8(0x8002, 0x30, 0).u8(0x5000, 0x30, 0)
                                                       .u8(0x8001, 0x30, 1).u16(0x4001, 0x21, 10).span());
    check(r_str(sr, "power_on_behavior", "off") && r_bool(sr, "backlight_mode", false) &&
              r_str(sr, "indicator_mode", "off/on") && r_float(sr, "countdown_l3") == 10 &&
              is_write(encode(sa, "power_on_behavior", str("previous")), 0x0006, 0x8002, 0x30, 2),
          "SA-4W settings");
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
    w2_t2_fix1();
    // W2-T3: multi-endpoint devices, vendors Makegood … QA.
    w2_t3_exposes();
    w2_t3_states();
    w2_t3_power_on_behavior();
    w2_t3_configure();
    w2_t3_tuya();
    w2_t3_misc();
    w2_t3_fix1();
    w2_t3_fix2();
    // W2-T4: multi-endpoint devices, vendors QA … Shenzhen Homa.
    w2_t4_exposes();
    w2_t4_states();
    w2_t4_power_on_behavior();
    w2_t4_configure();
    w2_t4_tuya();
    w2_t4_schneider();
    w2_t4_misc();
    w2_t4_fix1();
    // C5D: binds, reporting and decoders the hub supplement used to cover; Tuya query flag.
    c5d_configure();
    c5d_decoders();
    c5d_query_on_configure();
    // W2-T5: multi-endpoint devices, vendors Shinasystem … Terncy; item 0 Develco ZHOT201.
    w2_t5_zhot201();
    w2_t5_exposes();
    w2_t5_states();
    w2_t5_power_on_behavior();
    w2_t5_configure();
    w2_t5_settings();
    w2_t5_actions();
    w2_t5_fix1();
    // W2-T6: multi-endpoint devices, vendors Third Reality … Zemismart; bare Tuya TS000x.
    w2_t6_exposes();
    w2_t6_states();
    w2_t6_power_on_behavior();
    w2_t6_tuya();
    w2_t6_configure();
    w2_t6_misc();
    w2_t6_fix1();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
