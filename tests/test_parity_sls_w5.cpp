// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 5 (recognition): z2m v26.139.0 definitions ZHAC did not
// recognise. Expected identification and exposes come from the z2m oracle
// (zhac-tools/parity/z2m_oracle/z2m_exposes.json), binds / reports from z2m's configure, decode values from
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
const char* model_of(const char* zm, const char* manu) {
    const PreparedDefinition* d = find_definition(zm, manu, all());
    return d && d->model ? d->model : "-";
}
bool resolves(const char* zm, const char* manu, const char* model) {
    const char* m = model_of(zm, manu);
    if (std::strcmp(m, model) == 0) return true;
    std::printf("  %s/%s resolves to %s, not %s\n", zm, manu, m, model);
    return false;
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}
[[maybe_unused]] bool has_expose(const PreparedDefinition& d, const char* name) { return find_expose(d, name) != nullptr; }
bool has_option(const Expose* e, const char* value) {
    for (std::size_t i = 0; e && i < e->enum_count; ++i)
        if (std::strcmp(e->enum_values[i], value) == 0) return true;
    return false;
}

// z2m access bits 1 state / 2 set / 4 get; the hub has no get bit, so state + set means StateSet,
// set alone Set, anything else State.
constexpr Access S = Access::State;
constexpr Access SS = Access::StateSet;
constexpr Access W = Access::Set;
struct Ex { const char* name; Access access; };
// One z2m id (zigbeeModel or fingerprint) that must resolve to `model`, with every oracle expose.
struct Row { const char* zm; const char* manu; const char* model; std::initializer_list<Ex> exposes; };

void check_rows(std::span<const Row> rows) {
    for (const Row& r : rows) {
        if (!resolves(r.zm, r.manu, r.model)) { check(false, "resolves to the z2m model"); continue; }
        const PreparedDefinition& d = def_for(r.zm, r.manu);
        for (const Ex& e : r.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x) { std::printf("  %s: no %s\n", r.model, e.name); check(false, "expose present"); continue; }
            if (x->access != e.access) { std::printf("  %s: %s access\n", r.model, e.name); check(false, "access"); }
        }
        if (d.exposes_count != r.exposes.size()) {
            std::printf("  %s: %u exposes, z2m %u\n", r.model, unsigned(d.exposes_count), unsigned(r.exposes.size()));
            check(false, "expose count = z2m");
        }
    }
}

// Outbound: encode one key through the definition's to_zigbee list.
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::uint8_t endpoint = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    RuntimeContext& ctx = test_ctx();
    std::uint8_t buf[128] = {};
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
Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
Value real(float f)      { Value v{}; v.type = ValueType::Float; v.f = f; return v; }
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
// A cluster-specific command frame [fc tsn cmd payload…] from a to_zigbee converter.
[[maybe_unused]] bool is_cmd(const Encoded& e, std::uint16_t cluster, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload) {
    if (!e.ok || e.cluster != cluster || e.frame.size() != 3 + payload.size() || e.frame[2] != cmd) return false;
    return std::equal(payload.begin(), payload.end(), e.frame.begin() + 3);
}
// A Tuya setData frame [fc tsn 0x00 seq seq dp type len_hi len_lo value…].
bool is_dp(const Encoded& e, std::uint8_t dp, std::uint8_t type, std::initializer_list<std::uint8_t> value) {
    if (!e.ok || e.cluster != 0xEF00 || e.frame.size() != 9 + value.size() || e.frame[2] != 0x00) return false;
    return e.frame[5] == dp && e.frame[6] == type && e.frame[8] == value.size() &&
           std::equal(value.begin(), value.end(), e.frame.begin() + 9);
}

// ── ZCL path ────────────────────────────────────────────────────────
DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster_id, std::uint8_t src_ep,
                        std::span<const std::uint8_t> bytes, std::uint16_t group = 0) {
    InboundApsFrame raw{};
    raw.cluster_id   = cluster_id;
    raw.src_endpoint = src_ep;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.group_id     = group;
    raw.data         = bytes;
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}
DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster_id, std::uint8_t src_ep,
                        std::initializer_list<std::uint8_t> bytes, std::uint16_t group = 0) {
    const std::vector<std::uint8_t> v(bytes);
    return dispatch(def, cluster_id, src_ep, std::span<const std::uint8_t>(v.data(), v.size()), group);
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
// ── Tuya datapoints ─────────────────────────────────────────────────
struct Dp { std::uint8_t dp; std::uint8_t type; std::vector<std::uint8_t> value; };
DispatchResult dispatch_dp(const PreparedDefinition& def, std::initializer_list<Dp> dps) {
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.type = MessageType::Command; msg.cluster = "manuSpecificTuya";
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1; msg.dst_endpoint = 1;
    InboundApsFrame raw{}; raw.cluster_id = 0xEF00; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    std::vector<TuyaDpRecord> recs;
    for (const Dp& d : dps)
        recs.push_back(TuyaDpRecord{d.dp, d.type, std::span<const std::uint8_t>(d.value.data(), d.value.size())});
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs.data(), recs.size()), def, raw, test_ctx());
}
Dp dp_bool(std::uint8_t dp, bool b) { return Dp{dp, 0x01, {std::uint8_t(b ? 1 : 0)}}; }
Dp dp_enum(std::uint8_t dp, std::uint8_t v) { return Dp{dp, 0x04, {v}}; }
Dp dp_num(std::uint8_t dp, std::int32_t v) {
    const std::uint32_t u = static_cast<std::uint32_t>(v);
    return Dp{dp, 0x02, {std::uint8_t(u >> 24), std::uint8_t(u >> 16), std::uint8_t(u >> 8), std::uint8_t(u)}};
}
[[maybe_unused]] Dp dp_raw(std::uint8_t dp, std::uint8_t type, std::initializer_list<std::uint8_t> v) { return Dp{dp, type, v}; }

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
bool r_has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }

// ── Configure ───────────────────────────────────────────────────────
struct CBind { std::uint8_t ep; std::uint16_t cluster; };
struct CRep {
    std::uint8_t ep; std::uint16_t cluster; std::uint16_t attr; std::uint8_t type;
    std::uint16_t min, max; std::uint32_t change;
};
// Exactly z2m's binds and reports (order free).
bool configure_is(const PreparedDefinition& d, std::initializer_list<CBind> binds, std::initializer_list<CRep> reps) {
    bool ok = d.bindings_count == binds.size() && d.reports_count == reps.size();
    for (const CBind& b : binds) {
        bool hit = false;
        for (std::size_t i = 0; i < d.bindings_count; ++i)
            hit |= d.bindings[i].endpoint == b.ep && d.bindings[i].cluster_id == b.cluster;
        if (!hit) std::printf("  %s: no bind %u/0x%04X\n", d.model, b.ep, b.cluster);
        ok &= hit;
    }
    for (const CRep& r : reps) {
        bool hit = false;
        for (std::size_t i = 0; i < d.reports_count; ++i) {
            const ReportingSpec& x = d.reports[i];
            hit |= x.endpoint == r.ep && x.cluster_id == r.cluster && x.attr_id == r.attr && x.attr_type == r.type &&
                   x.min_interval == r.min && x.max_interval == r.max && x.reportable_change == r.change;
        }
        if (!hit) std::printf("  %s: no report %u/0x%04X/0x%04X\n", d.model, r.ep, r.cluster, r.attr);
        ok &= hit;
    }
    if (!ok) std::printf("  %s: %u binds / %u reports\n", d.model, unsigned(d.bindings_count), unsigned(d.reports_count));
    return ok;
}
// The Tuya magic packet (tuya.configureMagicPacket / tuyaBase configure) as config steps.
bool has_magic_packet(const PreparedDefinition& d) {
    return d.config_steps_count >= 1 && d.config_steps[0].op == ConfigStepOp::Read &&
           d.config_steps[0].cluster_id == 0x0000 && d.config_steps[0].payload_len == 12;
}
constexpr CRep kRepBattery{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10};   // m.battery()

// ── W5-T1: 56 z2m definitions ZHAC did not recognise ─────────────────
//
// Every id of each definition resolves to it, with every oracle expose (identify left out: a round class;
// colour composites flattened as ZHAC does: color_x / color_y / hue / saturation).
const Row kRowsT1[] = {
    {"CK-BL702-MWS-01(7016)", "eWeLink", "MG3-5RZ", {{"occupancy", S}, {"occupied_to_unoccupied_delay", SS},
        {"unoccupied_to_occupied_delay", SS}, {"occupancy_sensitivity", SS}}},
    {"CK-TLSR8656-SS5-01(7035)", "eWeLink", "CK-TLSR8656-SS5-01(7035)", {{"battery", S}, {"smoke", S}, {"tamper", S}}},
    {"CK-TLSR8656-Z123SE22DY-01(7035)", "eWeLink", "CK-TLSR8656-SS5-01(7035)",
        {{"battery", S}, {"smoke", S}, {"tamper", S}}},
    {"HC-BPW4-1", "Heimgard", "HC-BPW4-1", {{"battery", S}, {"action", S}}},
    {"JD-SWITCH", "x", "WSZ01", {{"action", S}, {"battery", S}}},
    {"100050060900", "Atlantic", "100050060900", {{"local_temperature", S}, {"occupied_heating_setpoint", SS},
        {"system_mode", SS}, {"occupancy", S}, {"energy", S}}},
    {"100050060900 ", "Atlantic", "100050060900", {{"local_temperature", S}, {"occupied_heating_setpoint", SS},
        {"system_mode", SS}, {"occupancy", S}, {"energy", S}}},
    {"WallDimmerSlave", "Aurora", "AU-A1ZB2WDM-Slave", {{"state_backlight", SS}, {"action", S}}},
    {"TS0603", "_TZE600_wxq8dpha", "VM-Zigbee-S02-0-10V", {{"state_l1", SS}, {"brightness_l1", SS},
        {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS},
        {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS},
        {"switch_type_l1", SS}, {"switch_type_l2", SS}, {"power_on_behavior", SS}}},
    {"lumi.flood.agl02?F?", "LUMI", "SJCGQ12LM-ES", {{"water_leak", S}, {"battery_low", S}}},
    {"TS0601", "_TZE200_jowqowye", "SISWD11-ZB", {{"state", SS}, {"brightness", SS}}},
    {"RGBW light ", "Paulmann Licht GmbH ", "500.54", {{"state", SS}, {"brightness", SS}, {"color_temp", SS},
        {"color_x", SS}, {"color_y", SS}, {"hue", SS}, {"saturation", SS}, {"effect", W}}},
    {"ROM002", "Signify Netherlands B.V.", "9290042970A", {{"device_mode", SS}, {"action", S}}},
    {"MAI-ZTP20F", "Profalux", "MAI-ZTP20F", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"Situo 4 Zigbee", "Somfy", "1800195", {{"battery", S}, {"action", S}}},
    {"Dongle-MP10_ZBRouter", "SONOFF", "Dongle-MP10", {}},
    {"ALCANTARA3", "Acova", "ALCANTARA3", {{"occupied_heating_setpoint", SS}, {"unoccupied_heating_setpoint", SS},
        {"local_temperature", S}, {"system_mode", SS}, {"running_state", S}, {"power_apparent", S}}},
};

// Ids a W5-T1 definition must not take from the definition that has them today.
void w5_t1_recognition() {
    std::printf("W5-T1 recognition\n");
    check_rows(kRowsT1);
    // MG3-5RZ: the HOBEIAN / Tuya radars on the same modelID keep their definitions.
    check(resolves("CK-BL702-MWS-01(7016)", "HOBEIAN", "ZG-205Z/A"), "CK-BL702 HOBEIAN stays ZG-205Z/A");
    check(resolves("CK-BL702-MWS-01(7016)", "_TZE200_crq3r3la", "ZG-205Z/A"), "CK-BL702 crq3r3la stays");
    // Müller Licht: zigbeeModels for every manufacturer; the Lidl / Aldi TS1001 keep theirs.
    check(resolves("ZBT-Remote-ALL-RGBW", "MLI", "MLI-404011/MLI-404049"), "MLI remote by zigbeeModel");
    check(resolves("TS1001", "_TZ3000_bdbb0fon", "MLI-404011/MLI-404049"), "MLI _TZ3000_bdbb0fon");
    check(resolves("TS1001", "_TZ3000_xxxxxxxx", "MLI-404011/MLI-404049"), "TS1001 of another maker -> MLI (z2m)");
    check(resolves("TS1001", "_TYZB01_hww2py6b", "FB21-001"), "Lidl FB21-001 keeps its TS1001");
    check(resolves("TS1001", "_TYZB01_bngwdjsr", "FB20-002"), "Lidl FB20-002 keeps its TS1001");
    check(resolves("TS1001", "_TZ3000_ztrfrcsu", "141L100RC"), "Aldi keeps its TS1001");
    // Paulmann 500.54 by its exact fingerprint (trailing spaces); plain "RGBW light" stays 50049/500.63.
    check(resolves("RGBW light", "Paulmann Licht GmbH", "50049/500.63"), "RGBW light stays 50049/500.63");
    // Profalux: MAI-ZTP20F is its own definition; ZTP20C stays on MAI-ZTP20.
    check(resolves("MAI-ZTP20C", "Profalux", "MAI-ZTP20"), "MAI-ZTP20C stays");
    // Gledopto GL-C-007 / GLEDOPTO: z2m's first fingerprint candidate (endpoint layouts not told apart).
    check(resolves("GL-C-007", "GLEDOPTO", "GL-C-007-1ID"), "GL-C-007 GLEDOPTO -> GL-C-007-1ID");
    // Recognised already (no change): Megaman LC201060 after the hub drops the trailing NUL.
    check(resolves("ZLL-DimmableLight", "Megaman", "LC201060"), "Megaman LC201060 (recognised already)");
}

// Batch A: one or two converters each — eWeLink, Heimgard, J.XUAN, Atlantic, Aurora, Lonsonho, Lumi
// SJCGQ12LM-ES, Mercator, Paulmann, Philips, Profalux, Somfy, SONOFF dongle, Acova.
void w5_t1_batch_a() {
    std::printf("W5-T1 batch A\n");
    // eWeLink MG3-5RZ: msOccupancySensing occupancy + the three ultrasonic settings.
    const PreparedDefinition& mg3 = def_for("CK-BL702-MWS-01(7016)", "eWeLink");
    const DispatchResult m = dispatch(mg3, 0x0406, 1, Report().u8(0x0000, 0x18, 1).u16(0x0020, 0x21, 300)
                                                          .u16(0x0021, 0x21, 5).u8(0x0022, 0x20, 2).span());
    check(r_bool(m, "occupancy", true) && r_float(m, "occupied_to_unoccupied_delay") == 300 &&
          r_float(m, "unoccupied_to_occupied_delay") == 5 && r_str(m, "occupancy_sensitivity", "medium"),
          "MG3-5RZ occupancy + settings");
    check(is_write(encode(mg3, "occupancy_sensitivity", str("high")), 0x0406, 0x0022, 0x20, 3) &&
          is_write(encode(mg3, "occupied_to_unoccupied_delay", num(120)), 0x0406, 0x0020, 0x21, 120) &&
          is_write(encode(mg3, "unoccupied_to_occupied_delay", num(10)), 0x0406, 0x0021, 0x21, 10),
          "MG3-5RZ setting writes");
    check(configure_is(mg3, {}, {}), "MG3-5RZ configures nothing (reporting: false)");

    // eWeLink CK-TLSR8656-SS5-01(7035): smoke from the zone alone, tamper from 0xFC11 0x2000.
    const PreparedDefinition& ck = def_for("CK-TLSR8656-SS5-01(7035)", "eWeLink");
    const DispatchResult cz = dispatch(ck, 0x0500, 1, {0x09, 0x01, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00});
    check(r_bool(cz, "smoke", true) && !r_has(cz, "tamper") && !r_has(cz, "battery_low"),
          "CK-TLSR8656 smoke = alarm_1 only");
    check(r_bool(dispatch(ck, 0x0500, 1, Report().u16(0x0002, 0x19, 0x0000).span()), "smoke", false),
          "CK-TLSR8656 zoneStatus report");
    check(r_bool(dispatch(ck, 0xFC11, 1, Report(0x1286).u8(0x2000, 0x20, 1).span()), "tamper", true),
          "CK-TLSR8656 tamper from 0xFC11");
    check(r_float(dispatch(ck, 0x0001, 1, Report().u8(0x0021, 0x20, 180).span()), "battery") == 90,
          "CK-TLSR8656 battery / 2");
    check(configure_is(ck, {{1, 0x0500}, {1, 0x0001}}, {kRepBattery}), "CK-TLSR8656 configure");

    // Heimgard HC-BPW4-1: command actions per endpoint.
    const PreparedDefinition& hc = def_for("HC-BPW4-1", "x");
    check(r_str(dispatch(hc, 0x0006, 2, {0x01, 0x01, 0x01}), "action", "on_2"), "HC-BPW4-1 on_2");
    check(r_str(dispatch(hc, 0x0008, 1, {0x01, 0x02, 0x02, 0x00, 0x20, 0x0A, 0x00}), "action",
                "brightness_step_up_1"), "HC-BPW4-1 brightness_step_up_1");
    check(has_option(find_expose(hc, "action"), "toggle_2") && has_option(find_expose(hc, "action"), "color_move_1"),
          "HC-BPW4-1 action values");
    check(configure_is(hc, {{1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {1, 0x0008}, {2, 0x0008}, {1, 0x0300},
                            {2, 0x0300}}, {kRepBattery}), "HC-BPW4-1 configure");

    // J.XUAN WSZ01: 0xFE05 attr 1 click mapping.
    const PreparedDefinition& ws = def_for("JD-SWITCH", "x");
    check(r_str(dispatch(ws, 0xFE05, 1, Report().u8(0x0001, 0x20, 2).span()), "action", "double"), "WSZ01 double");
    check(configure_is(ws, {}, {}), "WSZ01 no configure (z2m has none)");

    // Atlantic 100050060900: thermostat, occupancy, energy (divisor 1000 pinned).
    const PreparedDefinition& at = def_for("100050060900", "Atlantic");
    const DispatchResult ta = dispatch(at, 0x0201, 1, Report().u16(0x0000, 0x29, 2150).u16(0x0012, 0x29, 2000)
                                                          .u8(0x001C, 0x30, 4).span());
    check(approx(r_float(ta, "local_temperature"), 21.5f) && approx(r_float(ta, "occupied_heating_setpoint"), 20) &&
          r_str(ta, "system_mode", "heat"), "100050060900 thermostat");
    check(r_bool(dispatch(at, 0x0406, 1, Report().u8(0x0000, 0x18, 1).span()), "occupancy", true),
          "100050060900 occupancy");
    check(approx(r_float(dispatch(at, 0x0702, 1, Report().raw(0x0000, 0x25, {0x34, 0x30, 0, 0, 0, 0}).span()),
                         "energy"), 12.34f), "100050060900 energy Wh / 1000");
    check(is_write(encode(at, "occupied_heating_setpoint", real(21.3f)), 0x0201, 0x0012, 0x29, 2150) &&
          is_write(encode(at, "system_mode", str("off")), 0x0201, 0x001C, 0x30, 0), "100050060900 writes");
    check(configure_is(at, {{1, 0x0201}, {1, 0x0406}, {1, 0x0702}},
                       {{1, 0x0201, 0x0000, 0x29, 0, 3600, 10}, {1, 0x0201, 0x0012, 0x29, 0, 3600, 10},
                        {1, 0x0201, 0x001C, 0x30, 10, 3600, 0}, {1, 0x0406, 0x0000, 0x18, 0, 3600, 0},
                        {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}), "100050060900 configure");

    // Aurora AU-A1ZB2WDM-Slave: backlight relay on endpoint 3, commands from endpoint 2.
    const PreparedDefinition& au = def_for("WallDimmerSlave", "Aurora");
    check(r_bool(dispatch(au, 0x0006, 3, Report().u8(0x0000, 0x10, 1).span()), "state_backlight", true),
          "AU-A1ZB2WDM-Slave state_backlight");
    check(r_str(dispatch(au, 0x0006, 2, {0x01, 0x01, 0x00}), "action", "off_default") &&
          r_str(dispatch(au, 0x0008, 2, {0x01, 0x01, 0x03}), "action", "brightness_stop_default"),
          "AU-A1ZB2WDM-Slave actions");
    check(configure_is(au, {{2, 0x0006}, {2, 0x0008}, {0, 0x0006}}, {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}),
          "AU-A1ZB2WDM-Slave configure");

    // Mercator SISWD11-ZB: DP1 state, DP2 brightness scale0_254to0_1000 (rounded as z2m).
    const PreparedDefinition& sis = def_for("TS0601", "_TZE200_jowqowye");
    const DispatchResult sd = dispatch_dp(sis, {dp_bool(1, true), dp_num(2, 998)});
    check(r_bool(sd, "state", true) && r_float(sd, "brightness") == 253, "SISWD11-ZB state / brightness");
    check(is_dp(encode(sis, "brightness", num(127)), 2, 0x02, {0, 0, 0x01, 0xF4}) &&
          is_dp(encode(sis, "state", flag(false)), 1, 0x01, {0}), "SISWD11-ZB writes");
    check(has_magic_packet(sis), "SISWD11-ZB magic packet");

    // Lonsonho VM-Zigbee-S02-0-10V: the datapoints, two channels on one endpoint.
    const PreparedDefinition& vm = def_for("TS0603", "_TZE600_wxq8dpha");
    const DispatchResult vd = dispatch_dp(vm, {dp_bool(7, true), dp_enum(10, 2), dp_enum(14, 2), dp_num(3, 100),
                                               dp_num(6, 30), dp_num(8, 500)});
    check(r_bool(vd, "state_l2", true) && r_str(vd, "switch_type_l2", "state") &&
          r_str(vd, "power_on_behavior", "previous") && r_float(vd, "min_brightness_l1") == 25 &&
          r_float(vd, "countdown_l1") == 30 && r_float(vd, "brightness_l2") == 127, "VM-Zigbee-S02 decode");
    check(is_dp(encode(vm, "switch_type_l1", str("toggle")), 4, 0x04, {1}) &&
          is_dp(encode(vm, "countdown_l2", num(60)), 12, 0x02, {0, 0, 0, 60}) &&
          is_dp(encode(vm, "brightness_l1", num(254)), 2, 0x02, {0, 0, 0x03, 0xE8}), "VM-Zigbee-S02 writes");
    check(has_magic_packet(vm) && configure_is(vm, {}, {}), "VM-Zigbee-S02 configure");

    // Lumi SJCGQ12LM-ES: water_leak + battery_low, no tamper; zoneStatus reports too.
    const DispatchResult lz = dispatch(def_for("lumi.flood.agl02?F?", "LUMI"), 0x0500, 1,
                                       Report().u16(0x0002, 0x19, 0x000D).span());
    check(r_bool(lz, "water_leak", true) && r_bool(lz, "battery_low", true) && !r_has(lz, "tamper"),
          "SJCGQ12LM-ES zone report");

    // Paulmann 500.54: enhanced hue writes, colour loop effect.
    const PreparedDefinition& pm = def_for("RGBW light ", "Paulmann Licht GmbH ");
    const Encoded hs = encode(pm, "color_hs", str("120,50"));
    check(hs.ok && hs.cluster == 0x0300 && hs.frame.size() > 2 && hs.frame[2] == 0x43, "500.54 enhanced hue write");
    check(encode(pm, "effect", str("colorloop")).ok && encode(pm, "effect", str("blink")).ok, "500.54 effects");
    check(r_bool(dispatch(pm, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "state", true), "500.54 state");
    check(configure_is(pm, {}, {}), "500.54 no binds (m.light configureReporting false)");

    // Philips 9290042970A: hueNotification button / type, device_mode on genBasic 0x0034 (Signify).
    const PreparedDefinition& rom = def_for("ROM002", "Signify Netherlands B.V.");
    check(r_str(dispatch(rom, 0xFC00, 1, {0x1D, 0x0B, 0x10, 0x01, 0x00, 0x02, 0x00, 0x30, 0x00, 0x01, 0x00, 0x08,
                                          0x00}), "action", "right_hold"), "9290042970A right_hold");
    check(r_str(dispatch(rom, 0xFC00, 1, {0x1D, 0x0B, 0x10, 0x01, 0x00, 0x01, 0x00, 0x30, 0x00, 0x02, 0x00, 0x08,
                                          0x00}), "action", "left_press_release"), "9290042970A left_press_release");
    check(r_str(dispatch(rom, 0x0000, 1, Report(0x100B).u8(0x0034, 0x30, 2).span()), "device_mode", "dual_rocker"),
          "9290042970A device_mode read");
    check(is_write(encode(rom, "device_mode", str("dual_push_button")), 0x0000, 0x0034, 0x30, 3, 0x100B),
          "9290042970A device_mode write");
    check(r_str(dispatch(rom, 0x0008, 1, {0x01, 0x01, 0x01, 0x00, 0x32}), "action", "brightness_move_up"),
          "9290042970A brightness_move_up");
    check(configure_is(rom, {{1, 0x0006}, {1, 0xFC00}}, {}) && rom.config_steps_count == 1 &&
          rom.config_steps[0].op == ConfigStepOp::Write && rom.config_steps[0].attr_id == 0x0034 &&
          rom.config_steps[0].manu_code == 0x100B && rom.config_steps[0].payload[0] == 0,
          "9290042970A configure binds + device_mode 0 write");

    // Profalux MAI-ZTP20F: genLevelCtrl move / stop groupcasts, battery from voltage 2200..3100 mV.
    const PreparedDefinition& pf = def_for("MAI-ZTP20F", "Profalux");
    check(r_str(dispatch(pf, 0x0008, 1, {0x01, 0x01, 0x01, 0x01, 0x32}, 0x1234), "action", "down") &&
          r_str(dispatch(pf, 0x0008, 1, {0x01, 0x01, 0x05, 0x00, 0x32}, 0x1234), "action", "up") &&
          r_str(dispatch(pf, 0x0008, 1, {0x01, 0x01, 0x07}, 0x1234), "action", "stop"), "MAI-ZTP20F actions");
    const DispatchResult pb = dispatch(pf, 0x0001, 1, Report().u8(0x0020, 0x20, 29).span());
    check(r_float(pb, "voltage") == 2900 && r_float(pb, "battery") == 78, "MAI-ZTP20F battery from voltage");
    check(pf.power_source_override == 0x03 && configure_is(pf, {}, {}), "MAI-ZTP20F battery powered, no reporting");

    // Somfy 1800195: on/off and cover commands per channel.
    const PreparedDefinition& so = def_for("Situo 4 Zigbee", "Somfy");
    check(r_str(dispatch(so, 0x0102, 3, {0x01, 0x01, 0x00}), "action", "open_3") &&
          r_str(dispatch(so, 0x0006, 4, {0x01, 0x01, 0x02}), "action", "toggle_4"), "1800195 actions");
    check(configure_is(so, {{1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {1, 0x0102},
                            {2, 0x0102}, {3, 0x0102}, {4, 0x0102}}, {kRepBattery}), "1800195 configure");

    // SONOFF Dongle-MP10: router identity, mains powered.
    const PreparedDefinition& dg = def_for("Dongle-MP10_ZBRouter", "SONOFF");
    check(dg.power_source_override == 0x01 && configure_is(dg, {}, {}), "Dongle-MP10 mains, no configure");

    // Acova ALCANTARA3: unoccupied setpoint, running state, apparent power.
    const PreparedDefinition& ac = def_for("ALCANTARA3", "Acova");
    const DispatchResult aa = dispatch(ac, 0x0201, 1, Report().u16(0x0014, 0x29, 1850).u16(0x0029, 0x19, 1).span());
    check(approx(r_float(aa, "unoccupied_heating_setpoint"), 18.5f) && r_str(aa, "running_state", "heat"),
          "ALCANTARA3 unoccupied setpoint / running state");
    check(r_float(dispatch(ac, 0x0B04, 1, Report().u16(0x050F, 0x21, 1500).span()), "power_apparent") == 1500,
          "ALCANTARA3 power_apparent");
    check(is_write(encode(ac, "unoccupied_heating_setpoint", real(18.2f)), 0x0201, 0x0014, 0x29, 1800),
          "ALCANTARA3 unoccupied write rounded to 0.5");
    check(configure_is(ac, {{1, 0x0001}, {1, 0x0201}, {1, 0x0B04}},
                       {{1, 0x0201, 0x0000, 0x29, 0, 3600, 10}, {1, 0x0201, 0x0029, 0x19, 0, 3600, 0},
                        {1, 0x0201, 0x0012, 0x29, 0, 3600, 10}, {1, 0x0201, 0x0014, 0x29, 0, 3600, 10},
                        {1, 0x0B04, 0x050F, 0x21, 5, 3600, 1}}), "ALCANTARA3 configure");
}

}  // namespace

int main() {
    std::printf("== SLS z2m parity, wave 5 ==\n");
    // W5-T1: 56 z2m definitions ZHAC did not recognise.
    w5_t1_recognition();
    w5_t1_batch_a();
    if (g_failures) { std::printf("%d failure(s)\n", g_failures); return 1; }
    std::printf("all wave-5 checks passed\n");
    return 0;
}
