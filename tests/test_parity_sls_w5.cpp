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
#include "definitions/tuya/extend.hpp"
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
#include "zhc/runtime/json_text.hpp"
#include "zhc/runtime/poll.hpp"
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
bool is_cmd(const Encoded& e, std::uint16_t cluster, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload) {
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
Dp dp_raw(std::uint8_t dp, std::uint8_t type, std::initializer_list<std::uint8_t> v) { return Dp{dp, type, v}; }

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
// The Tuya magic packet (tuya.configureMagicPacket / tuyaBase configure) goes out exactly once: from the ConfigureFn
// (tuya_base_configure() / magic_packet(), which send it since Task 11) or from the first config step, never from both.
bool has_magic_packet(const PreparedDefinition& d) {
    const bool step = d.config_steps_count >= 1 && d.config_steps[0].op == ConfigStepOp::Read &&
                      d.config_steps[0].cluster_id == 0x0000 && d.config_steps[0].payload_len == 12;
    const bool fn = d.configure == ::zhc::tuya::extend::tuya_base_configure() || d.configure == ::zhc::tuya::extend::magic_packet();
    return step != fn;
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
    // Gledopto GL-C-007 / GLEDOPTO: z2m tells GL-C-007-1ID / -2ID / GL-C-008-2ID apart by endpoint layout, which the
    // library's matching cannot carry; R14 stands: nothing rather than a wrong definition (fix round 2, I-B).
    check(!find_definition("GL-C-007", "GLEDOPTO", all()), "GL-C-007 GLEDOPTO resolves to nothing (R14)");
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

// Batch B: Tuya datapoint devices — Manhot, Gluon, Intelbras, Moes ZM7LT3.
#define MH03_COMMON {"child_lock", SS}, {"backlight_switch", SS}, {"backlight_lightness", SS}, \
    {"displayoff_delay", SS}, {"relay_status", SS}, {"light_mode", SS}, {"on_color", SS}, {"off_color", SS}
#define MH03_GANG(n) {"state_l" #n, SS}, {"countdown_" #n, SS}, {"sw" #n "_name", SS}
#define MH03_PRESS {"press_on_fun", SS}, {"press_off_fun", SS}
#define ZM7LT3_PHASE(n) {"voltage_l" #n, S}, {"current_l" #n, S}, {"power_l" #n, S}, {"power_reactive_l" #n, S}, \
    {"power_apparent_l" #n, S}, {"power_factor_l" #n, S}
#define ZM7LT3_EXPOSES {{"energy", S}, {"produced_energy", S}, {"combined_energy", S}, {"power", S}, \
    {"power_reactive", S}, {"power_apparent", S}, {"ac_frequency", S}, {"power_factor", S}, ZM7LT3_PHASE(1), \
    ZM7LT3_PHASE(2), ZM7LT3_PHASE(3), {"alarm_status", S}, {"over_current_threshold", SS}, \
    {"over_voltage_threshold", SS}, {"under_voltage_threshold", SS}, {"clear_energy", W}, {"refresh_measurements", W}}
#define ST001_EXPOSES {{"local_temperature", S}, {"system_mode", SS}, {"fan_mode", SS}, \
    {"current_heating_setpoint", SS}, {"preset", SS}, {"local_temperature_calibration", SS}, {"child_lock", SS}, \
    {"min_temperature", SS}, {"max_temperature", SS}, {"deadzone_temperature", SS}, {"schedule_text", SS}}
#define BL82_EXPOSES {{"battery", S}, {"state", SS}, {"position", SS}, {"motor_direction", SS}, {"auto_power", SS}}
const Row kRowsT1b[] = {
    {"TS0601", "_TZE284_7qc2wlqr", "BL82-TYZ1", BL82_EXPOSES},
    {"TS0601", "_TZE2841000000_7qc2wlqr", "BL82-TYZ1", BL82_EXPOSES},
    {"TS0601", "_TZE284_ncc7uahd", "MH03-1Z-OLED", {MH03_GANG(1), MH03_COMMON}},
    {"TS0601", "_TZE28C1000000_ncc7uahd", "MH03-1Z-OLED", {MH03_GANG(1), MH03_COMMON}},
    {"TS0601", "_TZE284_dnhhp8ew", "MH03-2Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_dnhhp8ew", "MH03-2Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_59dz7ioi", "MH03-3Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_59dz7ioi", "MH03-3Z-OLED",
        {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_esnu2jxv", "MH03-4Z-OLED",
        {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_esnu2jxv", "MH03-4Z-OLED",
        {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_zykra2yj", "MH03-6Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_zykra2yj", "MH03-6Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_wkvfb2ld", "MH03-6Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_wkvfb2ld", "MH03-6Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_hwv3by9k", "MH03-8Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_GANG(7), MH03_GANG(8), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_hwv3by9k", "MH03-8Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_GANG(7), MH03_GANG(8), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE284_4ngwn2pj", "MH03-8Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_GANG(7), MH03_GANG(8), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE28C1000000_4ngwn2pj", "MH03-8Z-OLED", {MH03_GANG(1), MH03_GANG(2), MH03_GANG(3), MH03_GANG(4),
        MH03_GANG(5), MH03_GANG(6), MH03_GANG(7), MH03_GANG(8), MH03_COMMON, MH03_PRESS}},
    {"TS0601", "_TZE200_d2nady2a", "ST001", ST001_EXPOSES},
    {"TS0601", "_TZE204_d2nady2a", "ST001", ST001_EXPOSES},
    // Intelbras IFR 7001: identity only, the encrypted session protocol deferred (see the definition).
    {"TY0A01", "_TYST12_snr3p274", "IFR 7001", {}},
    {"TS0601", "_TZE284_cf4b5ktf", "ZM7LT3", ZM7LT3_EXPOSES},
    {"TS0601", "_TZE28C1000000_cf4b5ktf", "ZM7LT3", ZM7LT3_EXPOSES},
};

bool state_alarm_settings(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (std::strcmp(key, "alarm_settings_raw") != 0) return false;
    std::snprintf(out, cap, "%s", "010100200301010E040100A0");
    return true;
}

void w5_t1_batch_b() {
    std::printf("W5-T1 batch B\n");
    check_rows(kRowsT1b);

    // Manhot MH03-2Z-OLED: relays, timers, colours, names, long-press channel.
    const PreparedDefinition& m2 = def_for("TS0601", "_TZE284_dnhhp8ew");
    const DispatchResult r2 = dispatch_dp(m2, {dp_bool(2, true), dp_num(8, 120), dp_enum(102, 7),
        dp_raw(107, 0x03, {'H', 'a', 'l', 'l'}), dp_enum(118, 2), dp_bool(105, true), dp_num(101, 60),
        dp_enum(14, 2), dp_enum(15, 1)});
    check(r_bool(r2, "state_l2", true) && r_float(r2, "countdown_2") == 120 && r_str(r2, "on_color", "cold_white") &&
          r_str(r2, "sw2_name", "Hall") && r_str(r2, "press_on_fun", "press_switch_2") &&
          r_bool(r2, "child_lock", true) && r_float(r2, "backlight_lightness") == 60 &&
          r_str(r2, "relay_status", "memory") && r_str(r2, "light_mode", "relay"), "MH03-2Z decode");
    check(is_dp(encode(m2, "sw1_name", str("Kitchen")), 106, 0x03, {'K', 'i', 't', 'c', 'h', 'e', 'n'}) &&
          is_dp(encode(m2, "on_color", str("blue")), 102, 0x04, {4}) &&
          is_dp(encode(m2, "state_l1", str("ON")), 1, 0x01, {1}) &&
          is_dp(encode(m2, "press_off_fun", str("press_switch_1")), 119, 0x04, {1}), "MH03-2Z writes");
    check(find_expose(m2, "press_on_fun") && find_expose(m2, "press_on_fun")->enum_count == 3, "MH03-2Z press values");
    check(has_magic_packet(m2) && configure_is(m2, {}, {}), "MH03-2Z configure");
    // MH03-8Z-OLED: channels 7 / 8 on their own datapoints.
    const PreparedDefinition& m8 = def_for("TS0601", "_TZE284_4ngwn2pj");
    const DispatchResult r8 = dispatch_dp(m8, {dp_bool(114, true), dp_num(117, 30), dp_raw(113, 0x03, {'B'}),
                                               dp_enum(119, 8)});
    check(r_bool(r8, "state_l7", true) && r_float(r8, "countdown_8") == 30 && r_str(r8, "sw8_name", "B") &&
          r_str(r8, "press_off_fun", "press_switch_8"), "MH03-8Z channels 7 / 8");
    check(is_dp(encode(m8, "state_l8", flag(true)), 115, 0x01, {1}) &&
          is_dp(encode(m8, "countdown_7", num(5)), 116, 0x02, {0, 0, 0, 5}), "MH03-8Z channel 7 / 8 writes");

    // Manhot BL82-TYZ1: DP2 position also publishes state; DP3 position alone.
    const PreparedDefinition& bl = def_for("TS0601", "_TZE284_7qc2wlqr");
    check(r_str(dispatch_dp(bl, {dp_num(2, 0)}), "state", "CLOSE") &&
          r_str(dispatch_dp(bl, {dp_num(2, 40)}), "state", "OPEN") &&
          r_float(dispatch_dp(bl, {dp_num(2, 40)}), "position") == 40, "BL82-TYZ1 DP2 position + state");
    const DispatchResult b3 = dispatch_dp(bl, {dp_num(3, 55), dp_enum(5, 1), dp_num(13, 80), dp_bool(6, true)});
    check(r_float(b3, "position") == 55 && !r_has(b3, "state") && r_str(b3, "motor_direction", "reversed") &&
          r_float(b3, "battery") == 80 && r_bool(b3, "auto_power", true), "BL82-TYZ1 decode");
    check(r_str(dispatch_dp(bl, {dp_enum(1, 1)}), "state", "STOP"), "BL82-TYZ1 state STOP");
    check(is_dp(encode(bl, "position", num(30)), 2, 0x02, {0, 0, 0, 30}) &&
          is_dp(encode(bl, "state", str("CLOSE")), 1, 0x04, {2}) &&
          is_dp(encode(bl, "motor_direction", str("normal")), 5, 0x04, {0}), "BL82-TYZ1 writes");

    // Gluon ST001: power + mode -> system_mode, schedule text both ways.
    const PreparedDefinition& gl = def_for("TS0601", "_TZE200_d2nady2a");
    check(r_str(dispatch_dp(gl, {dp_enum(2, 1)}), "system_mode", "heat") &&
          r_str(dispatch_dp(gl, {dp_bool(1, false)}), "system_mode", "off") &&
          r_str(dispatch_dp(gl, {dp_bool(1, true)}), "system_mode", "cool"), "ST001 system_mode");
    const DispatchResult gd = dispatch_dp(gl, {dp_num(24, 235), dp_num(27, -3), dp_bool(103, true),
        dp_bool(40, true), dp_enum(49, 3), dp_num(16, 22), dp_num(102, 2), dp_num(26, 10), dp_num(19, 35)});
    check(approx(r_float(gd, "local_temperature"), 23.5f) && r_float(gd, "local_temperature_calibration") == -3 &&
          r_str(gd, "preset", "manual") && r_bool(gd, "child_lock", true) && r_str(gd, "fan_mode", "auto") &&
          r_float(gd, "current_heating_setpoint") == 22 && r_float(gd, "deadzone_temperature") == 2 &&
          r_float(gd, "min_temperature") == 10 && r_float(gd, "max_temperature") == 35, "ST001 decode");
    const DispatchResult gs = dispatch_dp(gl, {dp_raw(101, 0x00, {6, 0, 40, 11, 30, 41, 13, 30, 44, 17, 30, 46,
        6, 0, 48, 12, 0, 46, 14, 30, 44, 17, 30, 42, 6, 0, 38, 12, 30, 40, 14, 30, 42, 18, 30, 40})});
    const char* kSched = "06:00/20 11:30/20.5 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 "
                         "12:30/20 14:30/21 18:30/20";
    check(r_str(gs, "schedule_text", kSched) && r_str(gs, "schedule", kSched), "ST001 schedule text");
    check(is_dp(encode(gl, "schedule_text", str(kSched)), 101, 0x00, {6, 0, 40, 11, 30, 41, 13, 30, 44, 17, 30, 46,
        6, 0, 48, 12, 0, 46, 14, 30, 44, 17, 30, 42, 6, 0, 38, 12, 30, 40, 14, 30, 42, 18, 30, 40}),
          "ST001 schedule_text write");
    check(!encode(gl, "schedule_text", str("06:00/20 11:30/21")).ok, "ST001 schedule_text needs 12 segments");
    // z2m sends two dataRequests (W6-H3 fix 6, F5-3): DP1 on here; DP2 in the next frame (checked in w6_h3).
    check(is_dp(encode(gl, "system_mode", str("heat")), 1, 0x01, {1}), "ST001 system_mode heat = DP1 on (frame 0)");
    check(is_dp(encode(gl, "system_mode", str("off")), 1, 0x01, {0}), "ST001 system_mode off = DP1 off");
    check(is_dp(encode(gl, "preset", str("manual")), 103, 0x01, {1}) &&
          is_dp(encode(gl, "child_lock", str("LOCK")), 40, 0x01, {1}) &&
          is_dp(encode(gl, "current_heating_setpoint", num(21)), 16, 0x02, {0, 0, 0, 21}), "ST001 writes");
    check(gl.tuya_time_start == 1 && has_magic_packet(gl), "ST001 time from 1970, magic packet");

    // Intelbras IFR 7001: its encrypted frames are claimed, never published as raw datapoints.
    const DispatchResult ib = dispatch_dp(def_for("TY0A01", "_TYST12_snr3p274"), {dp_num(5, 7)});
    check(ib.any_matched && ib.merged.count == 0, "IFR 7001 ciphertext swallowed");

    // Moes ZM7LT3: phase blobs, alarm status, alarm settings, buttons, threshold writes.
    const PreparedDefinition& zm = def_for("TS0601", "_TZE284_cf4b5ktf");
    const DispatchResult zp = dispatch_dp(zm, {dp_raw(6, 0x00, {0x02, 0x0F, 0x09, 0x10, 0x00, 0x13, 0x88, 0x00, 0x04,
        0x4C, 0x00, 0x00, 0xC8, 0x00, 0x04, 0xB0, 0x5C, 0x02})});
    check(approx(r_float(zp, "voltage_l1"), 232) && approx(r_float(zp, "current_l1"), 5) &&
          approx(r_float(zp, "power_l1"), -1100) && approx(r_float(zp, "power_reactive_l1"), 200) &&
          approx(r_float(zp, "power_apparent_l1"), 1200) && approx(r_float(zp, "power_factor_l1"), 0.92f),
          "ZM7LT3 phase L1");
    check(!dispatch_dp(zm, {dp_raw(8, 0x00, {0x01, 0x0F})}).merged.find("voltage_l3"), "ZM7LT3 wrong phase shape");
    check(r_str(dispatch_dp(zm, {dp_raw(10, 0x05, {0x0D})}), "alarm_status",
                "over_current_alarm, over_voltage_alarm, under_voltage_alarm") &&
          r_str(dispatch_dp(zm, {dp_raw(10, 0x05, {0x00})}), "alarm_status", "normal") &&
          r_str(dispatch_dp(zm, {dp_raw(10, 0x05, {0x12})}), "alarm_status", "unknown_fault_bits_0x12"),
          "ZM7LT3 alarm_status");
    const DispatchResult za = dispatch_dp(zm, {dp_raw(17, 0x00, {0x01, 0x01, 0x00, 0x20, 0x03, 0x01, 0x01, 0x0E,
        0x04, 0x01, 0x00, 0xA0})});
    check(r_float(za, "over_current_threshold") == 32 && r_float(za, "over_voltage_threshold") == 270 &&
          r_float(za, "under_voltage_threshold") == 160 && r_str(za, "alarm_settings_raw", "010100200301010E040100A0"),
          "ZM7LT3 alarm settings");
    const DispatchResult ze = dispatch_dp(zm, {dp_num(1, 12345), dp_num(49, 5002), dp_num(53, 98), dp_num(9, 1500)});
    check(approx(r_float(ze, "energy"), 123.45f) && approx(r_float(ze, "ac_frequency"), 50.02f) &&
          approx(r_float(ze, "power_factor"), 0.98f) && r_float(ze, "power") == 1500, "ZM7LT3 totals");
    check(is_dp(encode(zm, "clear_energy", str("press")), 20, 0x01, {1}) &&
          is_dp(encode(zm, "refresh_measurements", str("press")), 44, 0x04, {1}) &&
          !encode(zm, "clear_energy", str("x")).ok, "ZM7LT3 buttons");
    check(!encode(zm, "over_current_threshold", num(40)).ok, "ZM7LT3 threshold refused before a DP17 report");
    {
        RuntimeContext& ctx = test_ctx();
        ctx.state_text = state_alarm_settings;
        std::uint8_t buf[64] = {};
        std::size_t n = 0;
        const TzConverter* oc = nullptr;
        for (std::size_t i = 0; i < zm.to_zigbee_count; ++i)
            if (zm.to_zigbee[i]->key && std::strcmp(zm.to_zigbee[i]->key, "over_voltage_threshold") == 0) oc = zm.to_zigbee[i];
        const bool ok = oc && oc->fn("over_voltage_threshold", num(250), *oc, zm, ctx, std::span<std::uint8_t>(buf), n);
        const std::uint8_t want[] = {17, 0x00, 0, 12, 0x01, 0x01, 0x00, 0x20, 0x03, 0x01, 0x00, 0xFA, 0x04, 0x01, 0x00, 0xA0};
        check(ok && n == 9 + 12 && std::memcmp(buf + 5, want, sizeof(want)) == 0, "ZM7LT3 over_voltage write rewrites its record");
        n = 0;
        check(oc && !oc->fn("over_voltage_threshold", num(301), *oc, zm, ctx, std::span<std::uint8_t>(buf), n),
              "ZM7LT3 threshold out of range refused");
    }
    check(zm.tuya_query_on_configure && has_magic_packet(zm), "ZM7LT3 queries on configure");
}

// Batch C: MySmartHouse DC meters, Shelly BLU + Gen4.
#define S4_INPUT(sw) {"switch_type_" sw, SS}, {"momentary_toggle_binding_" sw, SS}   // switch_type: RPC write (W6-H)
#define S4EM_CH(n) {"power_" n, S}, {"voltage_" n, S}, {"ac_frequency_" n, S}, {"current_" n, S}, {"energy_" n, S}, \
    {"produced_energy_" n, S}
#define BLU_LIGHT {"battery", S}, {"light_level", S}, {"dark_threshold", SS}, {"bright_threshold", SS}
const Row kRowsT1c[] = {
    {"msh.ina226", "x", "msh.ina226", {{"power_l2", S}, {"voltage_l2", S}, {"current_l2", S}, {"l4_l4", S}}},
    {"msh.ina226m", "x", "msh.ina226m",
        {{"power_l2", S}, {"voltage_l2", S}, {"current_l2", S}, {"temperature_l5", S}, {"l4_l4", S}}},
    {"msh.pzem.dc", "x", "msh.pzem.dc", {{"val1_l2", S}, {"val2_l2", S}, {"val3_l2", S}, {"val5_l2", S}, {"l5", S}}},
    {"BLU DoorWindow ZB", "Shelly", "SBDW-103C", {{"contact", S}, {"handle_position", S}, {"battery_low", S}, BLU_LIGHT}},
    {"BLU Motion ZB", "Shelly", "SBMO-103Z",
        {{"occupancy", S}, {"battery_low", S}, BLU_LIGHT, {"motion_sensitivity", SS}}},
    {"1L", "Shelly", "S4SW-0A1X1EUL", {{"action", S}, S4_INPUT("sw1"), S4_INPUT("sw2"), {"state", SS}}},
    {"I4", "Shelly", "S4SN-0A24X",
        {{"action", S}, S4_INPUT("sw1"), S4_INPUT("sw2"), S4_INPUT("sw3"), S4_INPUT("sw4")}},
    {"Dimmer 0-1/10", "Shelly", "S4DM-0010WW", {{"state", SS}, {"brightness", SS}, {"effect", W},
        {"power_on_behavior", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}, {"action", S}}},
    {"EM", "Shelly", "S4EM-002CXCEU", {{"state_1", SS}, S4EM_CH("2"), S4EM_CH("3")}},
};

void w5_t1_batch_c() {
    std::printf("W5-T1 batch C\n");
    check_rows(kRowsT1c);

    // MySmartHouse msh.ina226 / ina226m: DC meter on endpoint 2, uptime on 4, CPU temperature on 5.
    const PreparedDefinition& ina = def_for("msh.ina226", "x");
    const DispatchResult iv = dispatch(ina, 0x0B04, 2, Report().u16(0x0100, 0x29, 1234).u16(0x0106, 0x29, 56).span());
    check(r_float(iv, "voltage_l2") == 1234 && r_float(iv, "power_l2") == 56 && !r_has(iv, "voltage"),
          "msh.ina226 DC voltage / power on l2");
    check(r_float(dispatch(ina, 0x000C, 4, Report().raw(0x0055, 0x39, {0x00, 0x00, 0x61, 0x45}).span()), "l4_l4") == 3600,
          "msh.ina226 uptime l4_l4");
    check(configure_is(ina, {}, {}), "msh.ina226 configure (none, as z2m)");
    const PreparedDefinition& inm = def_for("msh.ina226m", "x");
    check(approx(r_float(dispatch(inm, 0x0402, 5, Report().u16(0x0000, 0x29, 2345).span()), "temperature_l5"), 23.45f),
          "msh.ina226m temperature_l5");
    check(configure_is(inm, {{4, 0x000C}, {5, 0x0402}},
                       {{4, 0x000C, 0x0055, 0x39, 1, 10, 0x41200000u}, {5, 0x0402, 0x0000, 0x29, 10, 3600, 100}}),
          "msh.ina226m configure");
    // msh.pzem.dc: ptvo analog input with its description "<unit>,<device id>".
    const PreparedDefinition& pz = def_for("msh.pzem.dc", "x");
    const DispatchResult pv = dispatch(pz, 0x000C, 2, Report().raw(0x0055, 0x39, {0xA4, 0x70, 0x45, 0x41})
        .raw(0x001C, 0x42, {6, '1', ',', 'p', 'z', 'e', 'm'}).span());
    check(approx(r_float(pv, "val1_l2"), 12.3f, 0.001f) && r_str(pv, "device_l2", "pzem") &&
          approx(r_float(pv, "l2"), 12.34f, 0.001f), "msh.pzem.dc val1_l2 from the description");
    check(r_float(dispatch(pz, 0x000C, 5, Report().raw(0x0055, 0x39, {0x00, 0x00, 0xC8, 0x42}).span()), "l5") == 100,
          "msh.pzem.dc l5 uptime");

    // Shelly SBDW-103C / SBMO-103Z: light level with thresholds, motion + sensitivity.
    const PreparedDefinition& dw = def_for("BLU DoorWindow ZB", "Shelly");
    const DispatchResult ll = dispatch(dw, 0xFC21, 1, Report(0x1490).u8(0x0000, 0x20, 2)
        .raw(0x0001, 0x22, {0x10, 0x27, 0x00}).span());
    check(r_str(ll, "light_level", "bright") && r_float(ll, "dark_threshold") == 10000, "SBDW-103C light level");
    check(is_write(encode(dw, "dark_threshold", num(500)), 0xFC21, 0x0001, 0x22, 500, 0x1490) &&
          is_write(encode(dw, "bright_threshold", num(65535)), 0xFC21, 0x0002, 0x22, 65535, 0x1490),
          "SBDW-103C threshold writes");
    const DispatchResult hp = dispatch(dw, 0x0500, 1, Report().u16(0x0002, 0x19, 0x0003).span());
    check(r_str(hp, "handle_position", "open") && r_bool(hp, "contact", false), "SBDW-103C handle position");
    check(configure_is(dw, {{1, 0x0001}, {1, 0xFC21}},
                       {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}, {1, 0xFC21, 0x0000, 0x20, 60, 900, 0}}),
          "SBDW-103C configure");
    const PreparedDefinition& mo = def_for("BLU Motion ZB", "Shelly");
    const DispatchResult mz = dispatch(mo, 0x0500, 1, {0x09, 0x01, 0x00, 0x09, 0x00, 0x00, 0x01, 0x00, 0x00});
    check(r_bool(mz, "occupancy", true) && r_bool(mz, "battery_low", true) && !r_has(mz, "tamper"), "SBMO-103Z motion");
    check(r_str(dispatch(mo, 0x0500, 1, Report().u8(0x0013, 0x20, 3).span()), "motion_sensitivity", "high") &&
          is_write(encode(mo, "motion_sensitivity", str("low")), 0x0500, 0x0013, 0x20, 1), "SBMO-103Z sensitivity");
    check(configure_is(mo, {{1, 0x0001}, {1, 0xFC21}},
                       {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}, {1, 0xFC21, 0x0000, 0x20, 60, 900, 0}}),
          "SBMO-103Z configure");

    // Shelly S4SW-0A1X1EUL ("1L"): inputs on endpoints 2 / 3, relay on 1.
    const PreparedDefinition& l1 = def_for("1L", "Shelly");
    check(r_str(dispatch(l1, 0x0006, 2, {0x01, 0x07, 0x01}), "action", "input_1_on") &&
          r_str(dispatch(l1, 0x0006, 3, {0x01, 0x07, 0x02}), "action", "input_2_toggle") &&
          r_str(dispatch(l1, 0x0005, 3, {0x01, 0x07, 0x05, 0x00, 0x00, 0x02}), "action", "input_2_double") &&
          r_str(dispatch(l1, 0x0005, 2, {0x01, 0x07, 0x05, 0x00, 0x00, 0x0B}), "action", "input_1_hold"),
          "S4SW-0A1X1EUL input actions");
    check(r_bool(dispatch(l1, 0x0007, 2, Report().u8(0x0010, 0x30, 2).span()), "momentary_toggle_binding_sw1", true) &&
          r_bool(dispatch(l1, 0x0007, 3, Report().u8(0x0010, 0x30, 0).span()), "momentary_toggle_binding_sw2", false) &&
          r_str(dispatch(l1, 0x0007, 3, Report().u8(0x0000, 0x30, 1).span()), "switch_type_sw2", "momentary"),
          "S4SW-0A1X1EUL input settings");
    check(r_bool(dispatch(l1, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "state", true), "S4SW-0A1X1EUL state");
    check(is_write(encode(l1, "momentary_toggle_binding", str("ON")), 0x0007, 0x0010, 0x30, 2) &&
          is_write(encode(l1, "momentary_toggle_binding", flag(false)), 0x0007, 0x0010, 0x30, 0),
          "S4SW-0A1X1EUL momentary_toggle_binding write");
    check(encode(l1, "switch_type", str("toggle")).ok, "S4SW-0A1X1EUL switch_type written through Shelly RPC (W6-H)");
    check(configure_is(l1, {{0, 0x0006}, {2, 0x0006}, {2, 0x0005}, {3, 0x0006}, {3, 0x0005}},
                       {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}) && l1.bindings_optional_count == 4 &&
          l1.config_steps_count == 1, "S4SW-0A1X1EUL configure");
    // S4SN-0A24X ("I4"): four inputs on endpoints 1–4.
    const PreparedDefinition& i4 = def_for("I4", "Shelly");
    check(r_str(dispatch(i4, 0x0006, 4, {0x01, 0x07, 0x00}), "action", "input_4_off") &&
          r_str(dispatch(i4, 0x0005, 1, {0x01, 0x07, 0x05, 0x00, 0x00, 0x03}), "action", "input_1_triple") &&
          r_str(dispatch(i4, 0x0007, 3, Report().u8(0x0000, 0x30, 0).span()), "switch_type_sw3", "toggle"),
          "S4SN-0A24X inputs");
    check(i4.bindings_count == 8 && i4.bindings_optional_count == 8 && i4.reports_count == 0, "S4SN-0A24X configure");
    // S4DM-0010WW: light on endpoint 1 under z2m's exposed names, actions from 2–4, meter bare.
    const PreparedDefinition& dm = def_for("Dimmer 0-1/10", "Shelly");
    const DispatchResult dl = dispatch(dm, 0x0008, 1, Report().u8(0x0000, 0x20, 128).span());
    check(r_float(dl, "brightness") == 128 && !r_has(dl, "brightness_1"), "S4DM-0010WW brightness bare");
    check(r_str(dispatch(dm, 0x0006, 3, {0x01, 0x07, 0x02}), "action", "toggle_3") &&
          r_str(dispatch(dm, 0x0102, 4, {0x01, 0x07, 0x00}), "action", "open_4"), "S4DM-0010WW command actions");
    check(r_float(dispatch(dm, 0x0B04, 1, Report().u16(0x050B, 0x29, 42).span()), "power") == 42, "S4DM-0010WW power");
    check(is_write(encode(dm, "power_on_behavior", str("previous")), 0x0006, 0x4003, 0x30, 0xFF), "S4DM-0010WW pob write");
    check(dm.reports_count == 4 && dm.config_steps_count == 4 && dm.bindings_count == 7, "S4DM-0010WW configure");
    // S4EM-002CXCEU: relay state_1, channels 2 / 3.
    const PreparedDefinition& em = def_for("EM", "Shelly");
    const DispatchResult e3 = dispatch(em, 0x0B04, 3, Report().u16(0x0505, 0x21, 230).u16(0x0300, 0x21, 50).span());
    check(r_float(e3, "voltage_3") == 230 && r_float(e3, "ac_frequency_3") == 50, "S4EM-002CXCEU channel 3");
    check(r_bool(dispatch(em, 0x0006, 1, Report().u8(0x0000, 0x10, 0).span()), "state_1", false), "S4EM-002CXCEU state_1");
    check(r_float(dispatch(em, 0x0702, 2, Report().raw(0x0001, 0x25, {0x64, 0, 0, 0, 0, 0}).span()), "produced_energy_2")
              == 100, "S4EM-002CXCEU produced_energy_2");
    check(em.reports_count == 7 && em.config_steps_count == 5, "S4EM-002CXCEU configure");
}

// Batch D: MultIR, PushOk, Salus, Heiman.
#define HEIMAN_COMMON {"fault_state", S}, {"muted", S}, {"trigger_selftest", W}, {"temporary_mute", SS}, \
    {"heartbeat_indicator", SS}, {"interconnectable", S}
const Row kRowsT1d[] = {
    {"MIR-SR100", "x", "MIR-SR100", {{"warning", W}, {"state", SS}, {"alarm", S}, {"tamper", S}}},
    {"POK018", "x", "POK018", {{"status", S}, {"num_tracks", S}, {"track", W}, {"volume", W}, {"battery", S},
        {"voltage", S}}},
    {"SQ610RFNH", "x", "SQ610RFNH", {{"current_heating_setpoint", SS}, {"local_temperature", S}, {"system_mode", SS},
        {"running_state", S}, {"humidity", S}, {"battery", S}, {"child_lock", SS}}},
    {"SQ610NH", "x", "SQ610NH", {{"current_heating_setpoint", SS}, {"local_temperature", S}, {"system_mode", SS},
        {"running_state", S}, {"humidity", S}, {"child_lock", SS}}},
    {"S1-M", "HEIMAN", "S1-M", {{"battery", S}, {"temperature", S}, {"humidity", S}, {"smoke", S}, {"battery_low", S},
        {"test", S}, {"alarm_state", S}, HEIMAN_COMMON, {"smoke_level", S}, {"smoke_unit", S},
        {"chamber_contamination", S}, {"link_available", S}, {"siren_for_automation_only", SS},
        {"shielding_sensor_detection", SS}, {"temperature_offset", SS}, {"humidity_offset", SS},
        {"reported_packages", S}, {"rejoin_count", S}, {"reboot_count", S}}},
    {"C1-M", "HEIMAN", "C1-M", {{"battery", S}, {"temperature", S}, {"carbon_monoxide", S}, {"battery_low", S},
        {"test", S}, {"co", S}, {"endoflife", S}, {"alarm_state", S}, {"preheating", S}, HEIMAN_COMMON,
        {"siren_for_automation_only", SS}, {"temperature_offset", SS}, {"link_available", S},
        {"reported_packages", S}, {"rejoin_count", S}, {"reboot_count", S}}},
};

void w5_t1_batch_d() {
    std::printf("W5-T1 batch D\n");
    check_rows(kRowsT1d);

    // MultIR MIR-SR100: startWarning with its own defaults, alarm + tamper.
    const PreparedDefinition& sr = def_for("MIR-SR100", "x");
    check(is_cmd(encode(sr, "warning", flag(true)), 0x0502, 0x00, {0x31, 10, 0, 0, 2}) &&
          is_cmd(encode(sr, "warning", str("burglar,high,ON,60,5")), 0x0502, 0x00, {0x16, 60, 0, 50, 2}) &&
          is_cmd(encode(sr, "warning", flag(false)), 0x0502, 0x00, {0x01, 0, 0, 0, 2}) &&
          is_cmd(encode(sr, "warning", num(30)), 0x0502, 0x00, {0x31, 30, 0, 0, 2}) &&
          !encode(sr, "warning", str("loud")).ok, "MIR-SR100 warning");
    const DispatchResult sa = dispatch(sr, 0x0500, 1, {0x09, 0x01, 0x00, 0x05, 0x00, 0x00, 0x01, 0x00, 0x00});
    check(r_bool(sa, "alarm", true) && r_bool(sa, "tamper", true), "MIR-SR100 alarm / tamper");
    check(configure_is(sr, {{0, 0x0006}}, {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}), "MIR-SR100 configure");

    // PushOk POK018: status / track count, track write.
    const PreparedDefinition& mp = def_for("POK018", "x");
    check(r_str(dispatch(mp, 0x0012, 1, Report().raw(0x0055, 0x21, {2, 0}).span()), "status", "playing") &&
          r_float(dispatch(mp, 0x0014, 1, Report().raw(0x0055, 0x21, {17, 0}).span()), "num_tracks") == 17,
          "POK018 status / num_tracks");
    check(is_cmd(encode(mp, "track", num(5)), 0x0006, 0x42, {0x00, 5, 0, 7, 0}) &&
          is_cmd(encode(mp, "track", num(300)), 0x0006, 0x42, {0x00, 255, 0, 7, 0}) &&
          is_cmd(encode(mp, "track", real(2.6f)), 0x0006, 0x42, {0x00, 3, 0, 7, 0}), "POK018 track write");
    check(configure_is(mp, {}, {}) && mp.config_steps_count == 2, "POK018 configure (reads only)");

    // Salus SQ610RFNH: an iT600 status record.
    const PreparedDefinition& sq = def_for("SQ610RFNH", "x");
    std::vector<std::uint8_t> rec(50, 0);
    rec[0] = 0x71; rec[3] = 2; rec[4] = 0x21; rec[5] = 0x45; rec[9] = 0x20; rec[10] = 0x50; rec[15] = 3; rec[17] = 1;
    rec[23] = 1; rec[24] = 0x48; rec[49] = 3;
    std::vector<std::uint8_t> fr{0x1D, 0x78, 0x10, 0x05, 0x31};
    fr.insert(fr.end(), rec.begin(), rec.end());
    const DispatchResult sv = dispatch(sq, 0xFC00, 9, std::span<const std::uint8_t>(fr.data(), fr.size()));
    check(approx(r_float(sv, "local_temperature"), 21.45f) && approx(r_float(sv, "current_heating_setpoint"), 20.5f) &&
          r_str(sv, "system_mode", "cool") && r_str(sv, "running_state", "heat") && r_bool(sv, "child_lock", true) &&
          r_float(sv, "humidity") == 48 && r_float(sv, "battery") == 50, "SQ610RFNH status record");
    fr[5 + 4] = 0x12; fr[5 + 5] = 0x34; fr[5 + 3] = 7; fr[5 + 49] = 9;
    const DispatchResult sp = dispatch(sq, 0xFC00, 9, std::span<const std::uint8_t>(fr.data(), fr.size()));
    check(!r_has(sp, "local_temperature") && r_str(sp, "system_mode", "off") && !r_has(sp, "battery"),
          "SQ610RFNH placeholder 12.34 / off / no battery for index 9");
    fr[5 + 49] = 3;
    check(!r_has(dispatch(def_for("SQ610NH", "x"), 0xFC00, 9, std::span<const std::uint8_t>(fr.data(), fr.size())),
                 "battery"), "SQ610NH publishes no battery");
    const Encoded wl = encode(sq, "child_lock", str("LOCK"));
    check(wl.ok && wl.cluster == 0xFC00 && wl.frame.size() == 9 + 13 && wl.frame[0] == 0x1D && wl.frame[1] == 0x78 &&
          wl.frame[2] == 0x10 && wl.frame[4] == 0x32 && wl.frame[6] == 'B' && wl.frame[7] == '0' && wl.frame[8] == '3' &&
          wl.frame[11] == 0x41, "SQ610RFNH child_lock write");
    const Encoded ws = encode(sq, "current_heating_setpoint", real(21.5f));
    check(ws.ok && ws.frame.size() == 10 && ws.frame[6] == 'B' && ws.frame[7] == '3' && ws.frame[8] == '4' &&
          ws.frame[9] == 43 + 0x20, "SQ610RFNH setpoint write (heat)");
    // z2m tzLocal.it600_system_mode (salus_controls.ts:168): off -> B20 7; the write is no longer deferred (access round 2026-12-14; z2m's frames: test_parity_tuya access_t4)
    const Encoded wm = encode(sq, "system_mode", str("off"));
    check(wm.ok && wm.frame.size() == 10 && wm.frame[6] == 'B' && wm.frame[7] == '2' && wm.frame[8] == '0' && wm.frame[9] == 7, "SQ610RFNH system_mode off writes B20 7 (z2m it600_system_mode)");
    check(!encode(sq, "system_mode", str("auto")).ok, "SQ610RFNH system_mode: a word z2m's list does not carry is refused");

    // Heiman S1-M / C1-M.
    const PreparedDefinition& s1 = def_for("S1-M", "HEIMAN");
    const DispatchResult hs = dispatch(s1, 0xFC90, 1, Report(0x120B).u16(0x0002, 0x21, 0x0005).u16(0x0009, 0x19, 0x0022)
        .u8(0x0016, 0x20, 150).u8(0x0018, 0x20, 1).u8(0x0017, 0x20, 2).u8(0x1007, 0x20, 3).u8(0x0012, 0x30, 1)
        .u16(0x100D, 0x29, 0xFF9C).u16(0x0019, 0x21, 7).u8(0x0013, 0x30, 2).u8(0x0008, 0x20, 1).span());
    check(r_str(hs, "fault_state", "fault | short_circuit_fault") && r_str(hs, "muted", "alarm_muted | warning_muted") &&
          approx(r_float(hs, "smoke_level"), 1.5f) && r_str(hs, "smoke_unit", "%ft OBS") &&
          r_str(hs, "chamber_contamination", "medium_contamination") && r_str(hs, "link_available", "gas_active") &&
          r_bool(hs, "interconnectable", true) && r_str(hs, "siren_for_automation_only", "smoke_siren") &&
          approx(r_float(hs, "temperature_offset"), -1.0f) && r_float(hs, "reboot_count") == 7 &&
          r_str(hs, "alarm_state", "alarmed") && r_bool(hs, "temporary_mute", true), "S1-M heimanClusterSpecial");
    const DispatchResult hz = dispatch(s1, 0x0500, 1, {0x09, 0x01, 0x00, 0x09, 0x01, 0x00, 0x01, 0x00, 0x00});
    check(r_bool(hz, "smoke", true) && r_bool(hz, "battery_low", true) && r_bool(hz, "test", true), "S1-M smoke zone");
    check(is_write(encode(s1, "temperature_offset", real(1.5f)), 0xFC90, 0x100D, 0x29, 150, 0x120B) &&
          is_write(encode(s1, "siren_for_automation_only", str("co_siren")), 0xFC90, 0x0012, 0x30, 2, 0x120B) &&
          is_write(encode(s1, "shielding_sensor_detection", num(10)), 0xFC90, 0x002D, 0x21, 10, 0x120B) &&
          is_write(encode(s1, "temporary_mute", flag(true)), 0xFC90, 0x0008, 0x20, 1, 0x120B) &&
          is_cmd(encode(s1, "trigger_selftest", str("test")), 0x0500, 0x02, {0x01, 0x01}), "S1-M writes");
    check(configure_is(s1, {{1, 0x0001}, {1, 0xFC90}, {0, 0x0402}, {0, 0x0405}},
                       {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}, {0, 0x0402, 0x0000, 0x29, 10, 3600, 200},
                        {0, 0x0405, 0x0000, 0x21, 10, 3600, 500}}), "S1-M configure");
    const PreparedDefinition& c1 = def_for("C1-M", "HEIMAN");
    check(approx(r_float(dispatch(c1, 0x040C, 1, Report().raw(0x0000, 0x39, {0xAC, 0xC5, 0x27, 0x37}).span()), "co"),
                 10.0f, 0.01f), "C1-M co ppm");
    const DispatchResult cs = dispatch(c1, 0xFC90, 1, Report(0x120B).u8(0x0006, 0x30, 1).u8(0x0000, 0x30, 1)
        .u8(0x0013, 0x30, 2).span());
    check(r_str(cs, "endoflife", "expires_soon") && r_str(cs, "preheating", "preheating") &&
          r_str(cs, "alarm_state", "warning_alarm"), "C1-M heimanClusterSpecial");
    check(r_bool(dispatch(c1, 0x0500, 1, {0x09, 0x01, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00}), "carbon_monoxide", true),
          "C1-M carbon_monoxide");
    check(configure_is(c1, {{1, 0x0001}, {1, 0xFC90}, {0, 0x0402}, {0, 0x040C}},
                       {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}, {0, 0x0402, 0x0000, 0x29, 10, 3600, 100},
                        {0, 0x040C, 0x0000, 0x39, 1, 14400, 0x3727C5ACu}}), "C1-M configure");
}

// Batch E: Slacky-DIY + Svetomaniya.
const Row kRowsT1e[] = {
    {"TS0201-z2C-SlD", "Slacky-DIY", "TS0201-LCD-SlD", {{"battery", S}, {"voltage", S}, {"temperature", S},
        {"humidity", S}, {"temperature_offset", SS}, {"humidity_offset", SS}, {"read_interval", SS},
        {"enabling_repeat_command", SS}, {"enabling_temperature_control", SS}, {"low_temperature", SS},
        {"high_temperature", SS}, {"temperature_actions_1", SS}, {"enabling_humidity_control", SS},
        {"low_humidity", SS}, {"high_humidity", SS}, {"humidity_actions_2", SS}}},
    {"Router-ZG-807Z-SlD", "Slacky-DIY", "Router-ZG-807Z-SlD", {{"battery", S}, {"voltage", S}, {"battery_low", S},
        {"uptime_time", S}, {"tx_power", SS}, {"switch_actions", SS}}},
};

// FreePad / Ledron: every per-button expose, checked by pattern (z2m lists 141 for the 20-button pad).
bool keypad_ok(const char* zm, const char* model, unsigned buttons, bool freepad) {
    const PreparedDefinition& d = def_for(zm, "Slacky-DIY");
    if (!d.model || std::strcmp(d.model, model) != 0) { std::printf("  %s -> %s\n", zm, d.model ? d.model : "-"); return false; }
    bool ok = find_expose(d, "battery") && find_expose(d, "battery")->access == S &&
              find_expose(d, "action") && find_expose(d, "action")->access == S;
    const char* const fp[] = { "switch_actions_", "switch_type_", "scene_id_", "group_id_", "min_level_", "max_level_" };
    const char* const ld[] = { "min_level_", "max_level_", "night_level_" };
    const char* const* names = freepad ? fp : ld;
    const unsigned n_names = freepad ? sizeof(fp) / sizeof(fp[0]) : sizeof(ld) / sizeof(ld[0]);
    for (unsigned i = 0; i < n_names; ++i)
        for (unsigned b = 1; b <= buttons; ++b) {
            char k[32];
            std::snprintf(k, sizeof(k), "%s%u", names[i], b);
            const Expose* e = find_expose(d, k);
            if (!e || e->access != SS) { std::printf("  %s: %s missing / access\n", model, k); ok = false; }
        }
    ok &= d.exposes_count == 2 + n_names * buttons;
    return ok;
}

void w5_t1_batch_e() {
    std::printf("W5-T1 batch E\n");
    check_rows(kRowsT1e);
    check(keypad_ok("FreePad-08K-SlD", "FreePad-08K-SlD", 8, true) && keypad_ok("FreePad-12K-SlD", "FreePad-12K-SlD", 12, true) &&
          keypad_ok("FreePad-20K-SlD", "FreePad-20K-SlD", 20, true) &&
          keypad_ok("Ledron-YK-16-Mod", "Ledron-YK-16-Mod", 8, false), "FreePad / Ledron exposes");

    // TS0201-LCD-SlD: custom settings on the measurement clusters, actions per endpoint.
    const PreparedDefinition& lcd = def_for("TS0201-z2C-SlD", "Slacky-DIY");
    const DispatchResult lt = dispatch(lcd, 0x0402, 1, Report().u16(0x0000, 0x29, 2150).u16(0xF001, 0x29, 0xFFCE)
        .u16(0xF000, 0x21, 30).u8(0xF002, 0x10, 1).u16(0xF004, 0x29, 2500).span());
    check(approx(r_float(lt, "temperature"), 21.5f) && approx(r_float(lt, "temperature_offset"), -0.5f) &&
          r_float(lt, "read_interval") == 30 && r_bool(lt, "enabling_temperature_control", true) &&
          approx(r_float(lt, "high_temperature"), 25.0f) && !r_has(lt, "temperature_1"), "TS0201-LCD-SlD temperature side");
    check(approx(r_float(dispatch(lcd, 0x0405, 1, Report().u16(0xF007, 0x29, 4000).span()), "low_humidity"), 40.0f),
          "TS0201-LCD-SlD low_humidity");
    check(r_str(dispatch(lcd, 0x0007, 1, Report().u8(0x0010, 0x30, 1).span()), "temperature_actions_1", "cool") &&
          r_str(dispatch(lcd, 0x0007, 2, Report().u8(0x0010, 0x30, 1).span()), "humidity_actions_2", "dry") &&
          !r_has(dispatch(lcd, 0x0007, 2, Report().u8(0x0010, 0x30, 1).span()), "temperature_actions_2"),
          "TS0201-LCD-SlD actions per endpoint");
    check(is_write(encode(lcd, "temperature_offset", real(-1.5f)), 0x0402, 0xF001, 0x29, 0xFF6A) &&
          is_write(encode(lcd, "humidity_actions", str("wet")), 0x0007, 0x0010, 0x30, 0) &&
          is_write(encode(lcd, "enabling_repeat_command", flag(true)), 0x0402, 0xF009, 0x10, 1), "TS0201-LCD-SlD writes");
    check(configure_is(lcd, {{0, 0x0001}, {0, 0x0402}, {0, 0x0405}},
                       {{0, 0x0001, 0x0021, 0x20, 3600, 21600, 0}, {0, 0x0001, 0x0020, 0x20, 3600, 21600, 0},
                        {0, 0x0402, 0x0000, 0x29, 10, 3600, 10}, {0, 0x0405, 0x0000, 0x21, 10, 3600, 10}}),
          "TS0201-LCD-SlD configure");

    // Router-ZG-807Z-SlD.
    const PreparedDefinition& rt = def_for("Router-ZG-807Z-SlD", "Slacky-DIY");
    check(r_str(dispatch(rt, 0xFF65, 1, Report(0x6565).u8(0x0000, 0x30, 2).span()), "tx_power", "10 dBm") &&
          r_float(dispatch(rt, 0x000A, 1, Report().raw(0x0000, 0xE2, {0x10, 0x0E, 0, 0}).span()), "uptime_time") == 3600 &&
          r_bool(dispatch(rt, 0x0001, 1, Report().raw(0x003E, 0x1B, {0x01, 0, 0, 0}).span()), "battery_low", true),
          "Router-ZG-807Z-SlD decode");
    check(is_write(encode(rt, "tx_power", str("5 dBm")), 0xFF65, 0x0000, 0x30, 1, 0x6565) &&
          is_write(encode(rt, "switch_actions", str("off_on")), 0x0007, 0x0010, 0x30, 1), "Router-ZG-807Z-SlD writes");
    check(configure_is(rt, {{0, 0x0001}, {0, 0x000A}},
                       {{0, 0x0001, 0x0021, 0x20, 5, 3600, 0}, {0, 0x0001, 0x0020, 0x20, 5, 3600, 0},
                        {0, 0x0001, 0x003E, 0x1B, 0, 3600, 0}, {0, 0x000A, 0x0000, 0xE2, 60, 3600, 15}}),
          "Router-ZG-807Z-SlD configure");

    // FreePad-12K-SlD: local action, settings per button, writes.
    const PreparedDefinition& fp = def_for("FreePad-12K-SlD", "Slacky-DIY");
    check(r_str(dispatch(fp, 0x0012, 11, Report().raw(0x0055, 0x21, {2, 0}).span()), "action", "double_11") &&
          r_str(dispatch(fp, 0x0012, 3, Report().raw(0x0055, 0x21, {255, 0}).span()), "action", "release_3") &&
          r_str(dispatch(fp, 0x0006, 4, {0x01, 0x07, 0x02}), "action", "toggle_4"), "FreePad-12K-SlD actions");
    check(r_str(dispatch(fp, 0x0007, 5, Report().u8(0xF000, 0x30, 9).span()), "switch_type_5", "scene") &&
          r_float(dispatch(fp, 0x0005, 12, Report().u16(0xF001, 0x21, 300).span()), "group_id_12") == 300 &&
          r_float(dispatch(fp, 0x0008, 2, Report().u8(0x0003, 0x20, 200).span()), "max_level_2") == 200,
          "FreePad-12K-SlD settings");
    check(is_write(encode(fp, "switch_type", str("brightness_level_up")), 0x0007, 0xF000, 0x30, 4) &&
          is_write(encode(fp, "group_id", num(1234)), 0x0005, 0xF001, 0x21, 1234), "FreePad-12K-SlD writes");
    check(fp.bindings_count == 1 + 5 * 12 && fp.bindings_optional_count == 5 * 12 && fp.reports_count == 1 &&
          fp.reports[0].max_interval == 14400, "FreePad-12K-SlD configure");
    const PreparedDefinition& ld = def_for("Ledron-YK-16-Mod", "x");
    check(r_float(dispatch(ld, 0x0008, 6, Report().u8(0xF000, 0x20, 15).span()), "night_level_6") == 15 &&
          is_write(encode(ld, "night_level", num(5)), 0x0008, 0xF000, 0x20, 5) &&
          r_str(dispatch(ld, 0x0008, 2, {0x01, 0x07, 0x01, 0x00, 0x20}), "action", "brightness_move_up_2") &&
          ld.bindings_count == 1 + 3 * 8, "Ledron-YK-16-Mod");
}

// Batch F: Namron 4512795, NodOn SEM-4-3-20, SONOFF TRV-ZBT.
bool all_exposed(const PreparedDefinition& d, std::initializer_list<Ex> ex) {
    bool ok = d.exposes_count == ex.size();
    for (const Ex& e : ex) {
        const Expose* x = find_expose(d, e.name);
        if (!x || x->access != e.access) { std::printf("  %s: %s missing / access\n", d.model, e.name); ok = false; }
    }
    if (d.exposes_count != ex.size()) std::printf("  %s: %u exposes, want %zu\n", d.model, unsigned(d.exposes_count), ex.size());
    return ok;
}

void w5_t1_batch_f() {
    std::printf("W5-T1 batch F\n");
    // Namron 4512795 (+ white label 4512796).
    const PreparedDefinition& nm = def_for("4512795", "Namron AS");
    check(nm.model && std::strcmp(nm.model, "4512795") == 0 && std::strcmp(def_for("4512796", "Namron AS").model, "4512795") == 0,
          "Namron 4512795 / 4512796 identification");
    check(all_exposed(nm, {{"local_temperature", S}, {"local_temperature_calibration", SS},
        {"occupied_heating_setpoint", SS}, {"system_mode", SS}, {"running_state", S}, {"state", SS}, {"humidity", S},
        {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}, {"preset", SS}, {"fault", S}, {"child_lock", SS},
        {"system_lock", SS}, {"window_open_check", SS}, {"window_open", S}, {"frost_protection", SS}, {"auto_time", SS},
        {"adaptive_function", SS}, {"idle_screen", SS}, {"schedule", SS}, {"work_days", SS}, {"sensor_mode", SS},
        {"schedule_snooze", SS}, {"control_mode", SS}, {"theme", SS}, {"floor_protection_type", SS},
        {"floor_sensor_type", SS}, {"external_sensor_type", SS}, {"floor_sensor_brand", SS}, {"external_sensor_brand", SS},
        {"floor_sensor_resistance", SS}, {"external_sensor_resistance", SS}, {"home_temperature", SS},
        {"away_temperature", SS}, {"sleep_temperature", SS}, {"holiday_temperature", SS},
        {"floor_temperature_limit", SS}, {"hysteresis", SS}, {"temperature_lower_limit", SS},
        {"temperature_upper_limit", SS}, {"frost_protection_temperature", SS}, {"active_backlight", SS},
        {"idle_backlight", SS}, {"screen_on_time", SS}, {"regulator_cycle", SS}, {"regulator_percentage", SS},
        {"curing_time", SS}}), "Namron 4512795 exposes");
    const DispatchResult nt = dispatch(nm, 0x0201, 1, Report().u16(0x0000, 0x29, 2134).u8(0x001C, 0x30, 2)
        .u8(0x8002, 0x10, 1).u8(0x8004, 0x30, 1).u16(0x8039, 0x29, 215).u16(0x8013, 0x29, 1250).u8(0x802B, 0x20, 70)
        .u8(0x8006, 0x18, 0x40).u8(0x803E, 0x30, 1).u8(0x8037, 0x30, 255).span());
    check(approx(r_float(nt, "local_temperature"), 21.34f) && r_str(nt, "preset", "away") &&
          r_bool(nt, "window_open", true) && r_str(nt, "sensor_mode", "floor") &&
          approx(r_float(nt, "home_temperature"), 21.5f) && approx(r_float(nt, "holiday_temperature"), 12.5f) &&
          approx(r_float(nt, "frost_protection_temperature"), 7.0f) && r_str(nt, "fault", "overheat") &&
          r_bool(nt, "system_lock", true) && r_str(nt, "floor_sensor_type", "no_sensor"), "Namron 4512795 hvacThermostat");
    const DispatchResult no = dispatch(nm, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span());
    check(r_bool(no, "state", true) && r_str(no, "system_mode", "heat"), "Namron 4512795 onOff -> state + system_mode");
    check(is_cmd(encode(nm, "system_mode", str("off")), 0x0006, 0x00, {}) &&
          is_write(encode(nm, "away_temperature", real(16.5f)), 0x0201, 0x8036, 0x29, 165) &&
          is_write(encode(nm, "temperature_upper_limit", real(28.0f)), 0x0201, 0x0004, 0x29, 2800) &&
          is_write(encode(nm, "work_days", str("6+1")), 0x0201, 0x8003, 0x30, 1) &&
          is_write(encode(nm, "auto_time", str("ON")), 0x0201, 0x8022, 0x10, 1) &&
          is_write(encode(nm, "preset", str("sleep")), 0x0201, 0x001C, 0x30, 3) &&
          is_write(encode(nm, "child_lock", str("LOCK")), 0x0204, 0x0001, 0x30, 1), "Namron 4512795 writes");
    check(configure_is(nm, {{0, 0x0201}, {0, 0x0006}},
                       {{0, 0x0201, 0x0000, 0x29, 30, 3600, 10}, {0, 0x0201, 0x0012, 0x29, 0, 3600, 10},
                        {0, 0x0201, 0x001C, 0x30, 0, 3600, 0}, {0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}),
          "Namron 4512795 configure");

    // NodOn SEM-4-3-20.
    const PreparedDefinition& sem = def_for("SEM-4-3-20_120A", "NodOn");
    check(sem.model && std::strcmp(sem.model, "SEM-4-3-20") == 0 &&
          std::strcmp(def_for("SEM-4-3-20_70A", "NodOn").model, "SEM-4-3-20") == 0 && sem.exposes_count == 31,
          "NodOn SEM-4-3-20 identification + 31 exposes");
    const DispatchResult st = dispatch(sem, 0x0B04, 1, Report().raw(0x0304, 0x2B, {0x10, 0x27, 0, 0})
        .raw(0x0306, 0x23, {0x20, 0x4E, 0, 0}).u16(0x0905, 0x21, 231).span());
    check(r_float(st, "total_active_power") == 10000 && r_float(st, "total_apparent_power") == 20000 &&
          r_float(st, "voltage_phase_b") == 231, "NodOn SEM-4-3-20 totals + phase B");
    check(r_float(dispatch(sem, 0x0702, 1, Report().raw(0x0103, 0x25, {0x64, 0, 0, 0, 0, 0}).span()),
                  "produced_energy_tier_2") == 100, "NodOn SEM-4-3-20 tier energy");
    check(is_cmd(encode(sem, "energy_reset", str("reset")), 0x0000, 0x00, {}) && !encode(sem, "energy_reset", str("x")).ok,
          "NodOn SEM-4-3-20 energy_reset");
    check(sem.bindings_count == 2 && sem.reports_count == 30 && sem.config_steps_count == 5, "NodOn SEM-4-3-20 configure");

    // SONOFF TRV-ZBT.
    const PreparedDefinition& trv = def_for("TRV-ZBT", "SONOFF");
    // Its exposes: w5_t1_fix1_trv (fix round 1 ported the rest but the history).
    const DispatchResult tc = dispatch(trv, 0xFC11, 1, Report().raw(0x0010, 0x23, {0x05, 0x00, 0x02, 0x0A})
        .u8(0x0021, 0x20, 2).u8(0x0000, 0x10, 1).u16(0x6002, 0x29, 700).u8(0x600E, 0x20, 3).u16(0x6011, 0x29, 0xFFC4)
        .u8(0x6013, 0x30, 2).u8(0x601C, 0x20, 30).u8(0x6037, 0x20, 1).span());
    check(r_str(tc, "fault_status", "temperature_sensor_issue_detected, battery_too_low_please_replace_the_batteries") &&
          r_str(tc, "screen_direction", "180") && r_bool(tc, "child_lock", true) &&
          approx(r_float(tc, "frost_protection_temperature"), 7.0f) &&
          r_str(tc, "temperature_sensor_select", "remote_temperature") && approx(r_float(tc, "temperature_accuracy"), -0.6f) &&
          r_bool(tc, "smart_temperature_control", true) && r_str(tc, "low_battery_valve_state", "open_30") &&
          r_str(tc, "motor_travel_calibration_status", "fail"), "TRV-ZBT customSonoffTrvzbt");
    check(r_str(dispatch(trv, 0xFC11, 1, Report().raw(0x0010, 0x23, {0, 0, 2, 0x0A}).span()), "fault_status", "none") &&
          r_str(dispatch(trv, 0xFC11, 1, Report().raw(0x0010, 0x23, {0x40, 0, 2, 0x0A}).span()), "fault_status", "unknown"),
          "TRV-ZBT fault_status none / unknown");
    check(is_write(encode(trv, "external_temperature_input", real(21.3f)), 0xFC11, 0x600D, 0x29, 2130) &&
          is_write(encode(trv, "smart_temperature_control", str("OFF")), 0xFC11, 0x6013, 0x30, 1) &&
          is_write(encode(trv, "screen_direction", str("270")), 0xFC11, 0x0021, 0x20, 3) &&
          is_write(encode(trv, "temperature_sensor_select", str("remote_temperature")), 0xFC11, 0x600E, 0x20, 1),
          "TRV-ZBT writes");
    check(configure_is(trv, {{1, 0x0201}, {0, 0x0001}},
                       {{1, 0x0201, 0x0000, 0x29, 0, 3600, 50}, {1, 0x0201, 0x0012, 0x29, 0, 3600, 10},
                        {1, 0x0201, 0x001C, 0x30, 10, 3600, 0}, {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}),
          "TRV-ZBT configure");
}

// Batch G: Aqara ACN002 / FP400, Futurehome Charge.
void w5_t1_batch_g() {
    std::printf("W5-T1 batch G\n");
    const PreparedDefinition& wc = def_for("aqara.toilet.acn002", "Aqara");
    check(wc.model && std::strcmp(wc.model, "ACN002") == 0 &&
          std::strcmp(def_for("lumi.sen_gas.hrcn01", "LUMI").model, "ACN002") == 0, "ACN002 identification");
    check(all_exposed(wc, {{"lid_switch", SS}, {"seat_switch", SS}, {"night_light", SS}, {"seat_temp", SS},
        {"cleaning_mode", SS}, {"water_temp", SS}, {"water_pressure", SS}, {"nozzle_position", SS}, {"dryer_temp", SS},
        {"nozzle_clean", SS}, {"occupancy_status", S}, {"stop_button", W}, {"flush_big", W}, {"flush_small", W},
        {"foam_shield", W}, {"pre_mist_switch", SS}, {"auto_foam_on_sit", SS}, {"auto_foam_on_leave", SS},
        {"child_seat_mode", SS}, {"foot_sensor_switch", SS}, {"auto_flush_after_leave", SS}, {"beeper_switch", SS}}),
          "ACN002 exposes");
    check(r_bool(dispatch(wc, 0xFCC0, 1, Report(0x115F).raw(0xFFF1, 0x41, {9, 0x00, 0x02, 0x05, 0x04, 0x03, 0x00, 0x55,
                                                                           0x01, 0x01}).span()), "lid_switch", true) &&
          r_str(dispatch(wc, 0xFCC0, 1, Report(0x115F).raw(0xFFF1, 0x41, {12, 0x00, 0x02, 0x05, 0x0E, 0x35, 0x00, 0x55,
                                                                          0x04, 0, 0, 0, 0x05}).span()), "dryer_temp", "Mid_High") &&
          r_bool(dispatch(wc, 0xFCC0, 1, Report(0x115F).raw(0xFFF1, 0x41, {9, 0x00, 0x02, 0x05, 0x04, 0x22, 0x00, 0x55,
                                                                           0x01, 0x00}).span()), "beeper_switch", true),
          "ACN002 decode");
    const Encoded wt = encode(wc, "water_temp", str("temp_37c"));
    check(wt.ok && wt.cluster == 0xFCC0 && wt.frame.size() == 9 + 12 && wt.frame[0] == 0x04 && wt.frame[1] == 0x5F &&
          wt.frame[2] == 0x11 && wt.frame[5] == 0xF1 && wt.frame[6] == 0xFF && wt.frame[7] == 0x41 && wt.frame[8] == 12 &&
          wt.frame[12] == 0x0E && wt.frame[13] == 0x32 && wt.frame[16] == 4 && wt.frame[20] == 4, "ACN002 water_temp write");
    const Encoded fl = encode(wc, "flush_big", str("FLUSH"));
    check(fl.ok && fl.frame.size() == 9 + 9 && fl.frame[12] == 0x04 && fl.frame[13] == 0x07 && fl.frame[17] == 1 &&
          !encode(wc, "occupancy_status", flag(true)).ok, "ACN002 flush / read-only occupancy");
    check(wc.bindings_count == 0 && wc.config_steps_count == 1, "ACN002 configure (read only, no 0xFCC0 bind)");

    const PreparedDefinition& fp = def_for("lumi.models.4447_8295", "Aqara");
    check(fp.model && std::strcmp(fp.model, "FP400") == 0 &&
          r_bool(dispatch(fp, 0x0406, 1, Report().u8(0x0000, 0x18, 1).span()), "occupancy_1", true) &&
          r_bool(dispatch(fp, 0x0406, 5, Report().u8(0x0000, 0x18, 0).span()), "occupancy_5", false) &&
          r_has(dispatch(fp, 0x0400, 2, Report().u16(0x0000, 0x21, 30001).span()), "illuminance_2"), "FP400 occupancy / light");
    check(configure_is(fp, {{1, 0x0406}, {2, 0x0400}},
                       {{1, 0x0406, 0x0000, 0x18, 0, 3600, 0}, {2, 0x0400, 0x0000, 0x21, 10, 3600, 5}}), "FP400 configure");

    const PreparedDefinition& ch = def_for("Charge", "Futurehome AS");
    check(all_exposed(ch, {{"status", S}, {"charging_start", W}, {"charging_stop", W}, {"charging_pause", W},
        {"setpoint_charging_current", SS}, {"auto_charge", SS}, {"plug_locked_permanently", SS}, {"state", SS},
        {"charging_current_limit", SS}, {"session_energy", S}, {"energy_meter_start", S}, {"energy_meter_now", S},
        {"charging_duration", S}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}, {"voltage_phase_b", S},
        {"voltage_phase_c", S}, {"current_phase_b", S}, {"current_phase_c", S}, {"is_charging", S},
        {"is_plug_connected", S}, {"plug_lock_state", S}, {"charging_start_datetime", S}, {"charging_end_datetime", S},
        {"connected_start_datetime", S}, {"connected_end_datetime", S}}),
          "Charge exposes (the four datetimes since W6-T7c3)");
    const DispatchResult cs = dispatch(ch, 0x001B, 1, Report(0x133D).u8(0xEF09, 0x20, 2)
        .raw(0xEF03, 0x23, {0x10, 0x27, 0, 0}).raw(0xEF04, 0x23, {0x2C, 0x4C, 0, 0})
        .raw(0xEF01, 0x23, {100, 0, 0, 0}).raw(0xEF02, 0x23, {0x2C, 0x01, 0, 0}).span());
    check(r_str(cs, "status", "plugged_in_charging") && r_bool(cs, "is_charging", true) &&
          r_bool(cs, "is_plug_connected", true) && approx(r_float(cs, "energy_meter_start"), 10.0f) &&
          approx(r_float(cs, "energy_meter_now"), 19.5f) && approx(r_float(cs, "session_energy"), 9.5f) &&
          r_float(cs, "charging_duration") == 200, "Charge session");
    check(r_bool(dispatch(ch, 0x0101, 1, Report().u8(0x0000, 0x30, 1).u8(0x0025, 0x30, 2).span()), "plug_lock_state", true) &&
          r_bool(dispatch(ch, 0x0101, 1, Report().u8(0x0025, 0x30, 2).span()), "plug_locked_permanently", true) &&
          r_float(dispatch(ch, 0x0B04, 1, Report().raw(0x0304, 0x2B, {0xE8, 0x03, 0, 0}).span()), "power") == 1000,
          "Charge lock / power");
    check(approx(r_float(dispatch(ch, 0x0702, 1, Report().raw(0x0000, 0x25, {0x10, 0x27, 0, 0, 0, 0}).span()), "energy"), 10.0f),
          "Charge energy pinned / 1000");
    check(is_cmd(encode(ch, "charging_pause", str("pause")), 0x001B, 0x00, {3}) &&
          is_cmd(encode(ch, "state", str("UNLOCK")), 0x0101, 0x01, {0x00}) &&
          is_write(encode(ch, "auto_charge", str("ON")), 0x001B, 0xEF0C, 0x20, 1, 0x133D) &&
          is_write(encode(ch, "plug_locked_permanently", str("LOCK")), 0x0101, 0x0025, 0x30, 2, 0x133D), "Charge writes");
    const Encoded sp = encode(ch, "setpoint_charging_current", num(16));
    check(sp.ok && sp.cluster == 0x000D && sp.frame[1] == 0x3D && sp.frame[2] == 0x13 && sp.frame[7] == 0x39, "Charge setpoint write");
    check(ch.bindings_count == 4 && ch.reports_count == 14, "Charge configure");
}

// ── W5-T2: 55 more z2m definitions ZHAC did not recognise ───────────
//
// Same conventions as W5-T1 (identify left out; colour composites flattened to color_x / color_y / hue /
// saturation, level_config to its features).
std::uint32_t fbits(float f) { std::uint32_t u; std::memcpy(&u, &f, 4); return u; }
// One read step (cluster, attribute ids in order, manufacturer code) among a definition's config steps.
bool has_read(const PreparedDefinition& d, std::uint16_t cluster, std::initializer_list<std::uint16_t> attrs,
              std::uint16_t manu = 0) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cluster || s.manu_code != manu ||
            s.payload_len != attrs.size() * 2) continue;
        bool same = true; std::size_t k = 0;
        for (std::uint16_t a : attrs) { same &= s.payload[k] == (a & 0xFF) && s.payload[k + 1] == (a >> 8); k += 2; }
        if (same) return true;
    }
    std::printf("  %s: no read 0x%04X\n", d.model, cluster);
    return false;
}
// A cluster-specific command frame with a manufacturer code [fc manu lo hi tsn cmd payload…] (server to client).
std::vector<std::uint8_t> manu_cmd(std::uint16_t manu, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload) {
    std::vector<std::uint8_t> v{0x1D, std::uint8_t(manu & 0xFF), std::uint8_t(manu >> 8), 0x0B, cmd};
    v.insert(v.end(), payload); return v;
}

#define LIGHT_HS(l) {"state_" l, SS}, {"brightness_" l, SS}, {"hue_" l, SS}, {"saturation_" l, SS}, \
    {"effect_" l, W}, {"power_on_behavior_" l, SS}
#define ADU_CT {"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS}, {"effect", W}
#define ADU_COLOR ADU_CT, {"color_x", SS}, {"color_y", SS}, {"hue", SS}, {"saturation", SS}
#define STREDA_BUTTON {"battery", S}, {"voltage", S}, {"battery_low", S}, {"action", S}
const Row kRowsT2A[] = {
    {"BN0-S-03/PW", "TKHTechnology", "BN0-S-03/PW", {STREDA_BUTTON}},
    {"BN0-T-03/PW", "TKHTechnology", "BN0-T-03/PW", {STREDA_BUTTON}},
    {"BN1-1-03/PW", "TKHTechnology", "BN1-1-03/PW", {LIGHT_HS("led")}},
    {"BN3-110-03/PW", "TKHTechnology", "BN3-110-03/PW", {LIGHT_HS("led")}},
    {"DF3-11R-03/PW", "TKHTechnology", "DF3-11R-03/PW", {LIGHT_HS("led"), LIGHT_HS("led_2")}},
    {"BN1-C-03/PW", "TKHTechnology", "BN1-C-03/PW", {{"state_outlet", SS}, LIGHT_HS("led"), LIGHT_HS("led_2")}},
    {"HN1-CW-4-03/PW", "TKHTechnology", "BN1-C-03/PW", {{"state_outlet", SS}, LIGHT_HS("led"), LIGHT_HS("led_2")}},
    {"SN2-E-03/PW", "TKHTechnology", "SN2-E-03/PW", {{"state_dimmer", SS}, {"brightness_dimmer", SS},
        {"on_off_transition_time_dimmer", SS}, {"on_transition_time_dimmer", SS}, {"off_transition_time_dimmer", SS},
        {"execute_if_off_dimmer", SS}, {"on_level_dimmer", SS}, {"current_level_startup_dimmer", SS},
        {"effect_dimmer", W}, LIGHT_HS("led"), LIGHT_HS("led_2")}},
    {"SN3-1TB5-03/PW", "TKHTechnology", "SN3-1TB5-03/PW", {{"doorbell", W}, {"state_socket", SS}, {"state_light", SS},
        LIGHT_HS("led"), {"action", S}}},
    {"HNB-W-1TB5-03/PW", "TKHTechnology", "SN3-1TB5-03/PW", {{"doorbell", W}, {"state_socket", SS},
        {"state_light", SS}, LIGHT_HS("led"), {"action", S}}},
    {"SN3-1TB5K-03/PW", "TKHTechnology", "SN3-1TB5K-03/PW", {{"doorbell", W}, {"state_socket", SS},
        {"state_light", SS}, LIGHT_HS("led"), {"action", S}}},
    {"HNB-W-1TB5K-03/PW", "TKHTechnology", "SN3-1TB5K-03/PW", {{"doorbell", W}, {"state_socket", SS},
        {"state_light", SS}, LIGHT_HS("led"), {"action", S}}},
    {"AD-DL4CT3001", "AduroSmart ERIA", "AD-DL4CT3001", {ADU_CT}},
    {"AD-DL4CTW3001", "ERIA", "AD-DL4CT3001", {ADU_CT}},
    {"AD-DL6CT3001", "AduroSmart Eria", "AD-DL6CT3001", {ADU_CT}},
    {"AD-DL6CTW3001", "AduroSmart ERIA", "AD-DL6CT3001", {ADU_CT}},
    {"AD-FLMCT3001", "ERIA", "AD-FLMCT3001", {ADU_CT}},
    {"AD-DL4RGBW3001", "AduroSmart ERIA", "AD-DL4RGBW3001", {ADU_COLOR}},
    {"AD-DL6RGBW3001", "AduroSmart Eria", "AD-DL6RGBW3001", {ADU_COLOR}},
    {"Extended Color WS Strip V1.0", "ERIA", "Extended Color WS Strip V1.0", {ADU_COLOR}},
    {"AD-GU10RGB3001", "AduroSmart ERIA", "AD-GU10RGB3001", {ADU_COLOR}},
    {"AD-GU10RGBW3001", "ERIA", "AD-GU10RGB3001", {ADU_COLOR}},
    {"CSW_81909", "AduroSmart ERIA", "81910", {{"x_axis", S}, {"y_axis", S}, {"z_axis", S}, {"battery", S},
        {"temperature", S}, {"humidity", S}, {"contact", S}}},
    {"TS0222", "_TZ3000_kky16aay", "TS0222_temperature_humidity", {{"battery", S}, {"temperature", S},
        {"humidity", S}, {"illuminance", S}}},
    {"TS0222", "_TZE204_myd45weu", "TS0222_temperature_humidity", {{"battery", S}, {"temperature", S},
        {"humidity", S}, {"illuminance", S}}},
    {"TS0222", "_TZ3000_ceplrhnu", "TS0222_temperature_humidity", {{"battery", S}, {"temperature", S},
        {"humidity", S}, {"illuminance", S}}},
    {"TS0222", "_TZ3000_8uxxzz4b", "TS0222_light", {{"battery", S}, {"illuminance", S}}},
    {"TS0222", "_TZ3000_9kbbfeho", "TS0222_light", {{"battery", S}, {"illuminance", S}}},
    {"TS0222", "_TZ3000_l6rsaipj", "TS0222_light", {{"battery", S}, {"illuminance", S}}},
    {"TS0222", "_TZ3000_t9qqxn70", "THE01860A", {{"battery", S}, {"temperature", S}, {"humidity", S},
        {"illuminance", S}}},
    {"TS0222", "_TZ3000_j6adk9id", "TS0222_solar_light", {{"illuminance", S}, {"battery", S}}},
    {"3RMS26Z", "Third Reality, Inc", "3RMS26Z", {{"occupancy", S}, {"tamper", S}, {"battery", S},
        {"illuminance", S}, {"sensitivity", SS}, {"cooldown", SS}, {"led_indicator", SS}}},
    {"AirCube", "StuckAtPrototype", "AirCube", {{"temperature", S}, {"humidity", S}, {"eco2", S}, {"voc", S},
        {"aqi", S}, {"brightness", SS}, {"co2", S}, {"illuminance", S}}},
    {"Co019", "Develco Products A/S", "Co019", {{"state", SS}, {"power", S}, {"voltage", S}, {"current", S},
        {"energy", S}}},
    {"TH05-z", "Tuya", "TH05-z", {{"temperature", S}, {"humidity", S}, {"enable_display", SS},
        {"temperature_display_mode", SS}, {"comfort_smiley", SS}, {"comfort_temperature_min", SS},
        {"comfort_temperature_max", SS}, {"comfort_humidity_min", SS}, {"comfort_humidity_max", SS},
        {"temperature_calibration", SS}, {"humidity_calibration", SS}, {"measurement_interval", SS},
        {"battery", S}, {"voltage", S}}},
    {"CK-TLSR8656-SS5-01(7037)", "eWeLink", "CK-TLSR8656-SS5-01(7037)", {{"battery", S}, {"voltage", S},
        {"carbon_monoxide", S}, {"co", S}}},
    {"CK-TLSR8656-Z123SE24DY-01(7037)", "eWeLink", "CK-TLSR8656-SS5-01(7037)", {{"battery", S}, {"voltage", S},
        {"carbon_monoxide", S}, {"co", S}}},
    {"SNZB-03PR2", "SONOFF", "SNZB-03PR2", {{"occupancy", S}, {"illuminance", S}, {"battery", S},
        {"pir_occupied_to_unoccupied_delay", SS}, {"illumination_compensation_offset", SS}}},
};
#undef LIGHT_HS
#undef ADU_CT
#undef ADU_COLOR
#undef STREDA_BUTTON

void w5_t2_batch_a() {
    std::printf("W5-T2 batch A\n");
    check_rows(kRowsT2A);
    // The seven neutered TS0222 stubs are gone; the TS0601 soil sensor keeps _TZE204_myd45weu.
    check(resolves("TS0601", "_TZE204_myd45weu", "TS0601_soil"), "TS0601 _TZE204_myd45weu stays TS0601_soil");
    check(resolves("TS0222", "_TZ3000_do6txrcw", "TS0222"), "TS0222 light sensor keeps its fingerprints");

    // STREDA: rocker presses as genMultistateInput presentValue, the action postfixed with the endpoint name.
    const PreparedDefinition& s1 = def_for("BN0-S-03/PW", "TKHTechnology");
    const PreparedDefinition& s2 = def_for("BN0-T-03/PW", "TKHTechnology");
    check(r_str(dispatch(s1, 0x0012, 3, Report().u16(0x0055, 0x21, 11).span()), "action", "single_down_button_1") &&
          r_str(dispatch(s2, 0x0012, 4, Report().u16(0x0055, 0x21, 4).span()), "action", "hold_up_button_2") &&
          !r_has(dispatch(s2, 0x0012, 4, Report().u16(0x0055, 0x21, 5).span()), "action"), "STREDA rocker actions");
    const Expose* sa = find_expose(s2, "action");
    check(sa && sa->enum_count == 16 && has_option(sa, "release_down_button_2") && has_option(sa, "single_up_button_1"),
          "STREDA BN0-T action values");
    const DispatchResult sb = dispatch(s1, 0x0001, 1, Report().u8(0x0020, 0x20, 29).u8(0x0035, 0x18, 1).span());
    check(r_float(sb, "voltage") == 2900 && r_float(sb, "battery") == 42 && r_bool(sb, "battery_low", true),
          "STREDA battery 3V_2100 + battery_low from batteryAlarmMask");
    check(r_float(dispatch(s1, 0x0001, 1, Report().u8(0x0020, 0x20, 25).span()), "battery") == 8,
          "STREDA battery 2500 mV -> 8 %");
    check(configure_is(s1, {{1, 0x0001}}, {kRepBattery}), "STREDA BN0-S configure");
    const PreparedDefinition& sl = def_for("BN1-1-03/PW", "TKHTechnology");
    check(r_bool(dispatch(sl, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_led", true) &&
          r_has(dispatch(sl, 0x0300, 2, Report().u8(0x0001, 0x20, 200).span()), "saturation_led") &&
          configure_is(sl, {}, {}), "STREDA indicator LED");
    const Expose* le = find_expose(sl, "effect_led");
    check(le && has_option(le, "colorloop") && le->enum_count == 8, "STREDA LED effect with colorloop");
    const PreparedDefinition& co = def_for("BN1-C-03/PW", "TKHTechnology");
    check(r_bool(dispatch(co, 0x0006, 3, Report().u8(0x0000, 0x10, 0).span()), "state_outlet", false) &&
          configure_is(co, {{0, 0x0006}}, {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}), "STREDA BN1-C outlet");
    const PreparedDefinition& dm = def_for("SN2-E-03/PW", "TKHTechnology");
    check(r_float(dispatch(dm, 0x0008, 3, Report().u8(0x0011, 0x20, 128).span()), "on_level_dimmer") == 128,
          "STREDA SN2-E level_config on_level");
    const PreparedDefinition& db = def_for("SN3-1TB5K-03/PW", "TKHTechnology");
    const Encoded ring = encode(db, "doorbell", str("ring"));
    check(is_cmd(ring, 0x0006, 0x01, {}) && ring.endpoint == 6, "STREDA doorbell -> genOnOff on, endpoint 6");
    check(r_str(dispatch(db, 0x0012, 8, Report().u16(0x0055, 0x21, 1).span()), "action", "single_up_doorbell_button") &&
          r_str(dispatch(db, 0x0012, 5, Report().u16(0x0055, 0x21, 12).span()), "action", "double_down_button_2"),
          "STREDA SN3-1TB5K buttons + doorbell button");
    check(r_bool(dispatch(db, 0x0006, 7, Report().u8(0x0000, 0x10, 1).span()), "state_light", true) &&
          configure_is(db, {{0, 0x0006}}, {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1}}), "STREDA SN3-1TB5K relays");

    // AduroSmart lights: m.light without configure binds; effect with colorloop on the colour ones.
    const PreparedDefinition& act = def_for("AD-DL4CT3001", "AduroSmart ERIA");
    const Expose* ae = find_expose(act, "effect");
    const Expose* ac = find_expose(act, "color_temp");
    check(ae && ae->enum_count == 6 && ac && ac->value_min == 153 && ac->value_max == 500 && configure_is(act, {}, {}),
          "AduroSmart CT light effect / range / configure");
    const PreparedDefinition& acl = def_for("AD-GU10RGB3001", "ERIA");
    check(has_option(find_expose(acl, "effect"), "stop_colorloop") &&
          r_has(dispatch(acl, 0x0300, 1, Report().u16(0x0003, 0x21, 30000).span()), "color_x"), "AduroSmart colour light");
    // 81910: accelerometer command (0xFCC1, code 4653), IAS contact, temperature / humidity.
    const PreparedDefinition& mc = def_for("CSW_81909", "AduroSmart Eria");
    const std::vector<std::uint8_t> acc = manu_cmd(4653, 0x0A, {0x00, 0x00, 0x29, 0xE8, 0x03, 0x01, 0x00, 0x29, 0x18,
                                                                0xFC, 0x02, 0x00, 0x29, 0x00, 0x10});
    const DispatchResult ax = dispatch(mc, 0xFCC1, 1, std::span<const std::uint8_t>(acc.data(), acc.size()));
    check(r_float(ax, "x_axis") == 245 && r_float(ax, "y_axis") == -244 && r_float(ax, "z_axis") == 1001,
          "81910 accelerometer");
    check(r_bool(dispatch(mc, 0x0500, 1, {0x19, 0x0C, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}), "contact", false),
          "81910 contact (alarm_1 open)");
    check(configure_is(mc, {{1, 0xFCC1}, {0, 0x0001}, {0, 0x0402}, {0, 0x0405}, {0, 0x0500}},
                       {{0, 0x0001, 0x0021, 0x20, 3600, 65000, 2}, {0, 0x0402, 0x0000, 0x29, 10, 3600, 100},
                        {0, 0x0405, 0x0000, 0x21, 10, 3600, 100}}), "81910 configure");

    // Tuya TS0222.
    const PreparedDefinition& th = def_for("TS0222", "_TZ3000_kky16aay");
    check(approx(r_float(dispatch(th, 0x0405, 1, Report().u16(0x0000, 0x21, 650).span()), "humidity"), 65.0f) &&
          approx(r_float(dispatch(def_for("TS0222", "_TZ3000_t9qqxn70"), 0x0405, 1,
                                  Report().u16(0x0000, 0x21, 6500).span()), "humidity"), 65.0f),
          "TS0222 humidity x10 (TS0222_humidity) / THE01860A plain");
    check(has_magic_packet(th) && configure_is(th, {{0, 0x0400}}, {{0, 0x0400, 0x0000, 0x21, 10, 3600, 5}}),
          "TS0222_temperature_humidity configure");
    const PreparedDefinition& sol = def_for("TS0222", "_TZ3000_j6adk9id");
    check(has_magic_packet(sol) && configure_is(sol, {{0, 0x0400}, {0, 0x0001}},
                                                {{0, 0x0400, 0x0000, 0x21, 10, 3600, 5},
                                                 {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}),
          "TS0222_solar_light configure");
    check(th.white_labels_count == 1 && def_for("TS0222", "_TZ3000_9kbbfeho").white_labels_count == 1,
          "TS0222 white labels QT-07S / ZSS-QT-LS-C");

    // Third Reality 3RMS26Z.
    const PreparedDefinition& tr = def_for("3RMS26Z", "Third Reality, Inc");
    const DispatchResult tz = dispatch(tr, 0x0500, 1, {0x19, 0x0C, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00});
    check(r_bool(tz, "occupancy", true) && r_bool(tz, "tamper", true), "3RMS26Z IAS occupancy + tamper");
    const DispatchResult tc = dispatch(tr, 0xFF01, 1, Report(0x1407).u8(0x0000, 0x20, 3).u16(0x0001, 0x21, 120)
        .u8(0x0002, 0x20, 1).span());
    check(r_float(tc, "sensitivity") == 3 && r_float(tc, "cooldown") == 120 && r_bool(tc, "led_indicator", true),
          "3RMS26Z settings");
    check(is_write(encode(tr, "cooldown", num(60)), 0xFF01, 0x0001, 0x21, 60, 0x1407) &&
          is_write(encode(tr, "led_indicator", str("OFF")), 0xFF01, 0x0002, 0x20, 0, 0x1407) &&
          is_write(encode(tr, "sensitivity", num(5)), 0xFF01, 0x0000, 0x20, 5, 0x1407), "3RMS26Z writes");
    check(tr.power_source_override == 0x03 && has_read(tr, 0xFF01, {0x0000, 0x0001, 0x0002}, 0x1407) &&
          configure_is(tr, {{0, 0x0001}, {0, 0x0400}},
                       {{0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}, {0, 0x0400, 0x0000, 0x21, 10, 3600, 5}}),
          "3RMS26Z configure");

    // StuckAtPrototype AirCube.
    const PreparedDefinition& cube = def_for("AirCube", "StuckAtPrototype");
    const DispatchResult cq = dispatch(cube, 0xFC01, 1, Report().u16(0x0000, 0x21, 450).u16(0x0001, 0x21, 120)
        .u16(0x0002, 0x21, 55).span());
    check(r_float(cq, "eco2") == 450 && r_float(cq, "voc") == 120 && r_float(cq, "aqi") == 55, "AirCube air quality");
    check(approx(r_float(dispatch(cube, 0x000D, 1, Report().raw(0x0055, 0x39, {0, 0, 0x20, 0x42}).span()),
                         "brightness"), 40.0f), "AirCube brightness");
    check(is_write(encode(cube, "brightness", num(75)), 0x000D, 0x0055, 0x39, fbits(75.0f)), "AirCube brightness write");
    check(configure_is(cube, {{0, 0x0402}, {0, 0x0405}, {0, 0xFC01}, {0, 0x000D}, {0, 0x040D}, {0, 0x0400}},
                       {{0, 0x0402, 0x0000, 0x29, 10, 60, 50}, {0, 0x0405, 0x0000, 0x21, 10, 60, 100},
                        {0, 0xFC01, 0x0000, 0x21, 10, 60, 50}, {0, 0xFC01, 0x0001, 0x21, 10, 60, 10},
                        {0, 0xFC01, 0x0002, 0x21, 10, 60, 5}, {0, 0x000D, 0x0055, 0x39, 10, 60, fbits(5.0f)},
                        {0, 0x040D, 0x0000, 0x39, 10, 3600, fbits(0.00005f)},
                        {0, 0x0400, 0x0000, 0x21, 10, 3600, 5}}) && cube.bindings_optional_count == 2,
          "AirCube configure (CO2 / illuminance optional)");

    // Develco Co019.
    const PreparedDefinition& dv = def_for("Co019", "Develco Products A/S");
    check(r_bool(dispatch(dv, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state", true) &&
          dv.white_labels_count == 1 && dv.bindings_count == 3 && dv.reports_count == 5, "Co019 relay + meter");

    // TH05-z (ZigbeeTLc).
    const PreparedDefinition& tl = def_for("TH05-z", "Tuya");
    const DispatchResult tu = dispatch(tl, 0x0204, 1, Report().u8(0x0106, 0x30, 0).u8(0x0000, 0x30, 1)
        .u16(0x0102, 0x29, 2000).u8(0x0107, 0x20, 10).u16(0x0104, 0x21, 4000).u8(0x0002, 0x30, 1).span());
    check(r_bool(tu, "enable_display", true) && r_str(tu, "temperature_display_mode", "fahrenheit") &&
          approx(r_float(tu, "comfort_temperature_min"), 20.0f) && r_float(tu, "measurement_interval") == 10 &&
          approx(r_float(tu, "comfort_humidity_min"), 40.0f) && r_bool(tu, "comfort_smiley", false),
          "TH05-z hvacUserInterfaceCfg");
    check(is_write(encode(tl, "comfort_temperature_max", real(25.5f)), 0x0204, 0x0103, 0x29, 2550), "TH05-z write");
    check(configure_is(tl, {{0, 0x0402}, {0, 0x0405}, {0, 0x0001}},
                       {{0, 0x0402, 0x0000, 0x29, 10, 3600, 10}, {0, 0x0405, 0x0000, 0x21, 10, 3600, 100},
                        {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}) &&
          has_read(tl, 0x0204, {0x0106, 0x0000, 0x0002, 0x0102, 0x0103, 0x0104, 0x0105, 0x0100, 0x0101, 0x0107}),
          "TH05-z configure");

    // eWeLink CO sensor (7037).
    const PreparedDefinition& cs = def_for("CK-TLSR8656-SS5-01(7037)", "eWeLink");
    check(r_bool(dispatch(cs, 0x0500, 1, {0x19, 0x0C, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}), "carbon_monoxide", true) &&
          approx(r_float(dispatch(cs, 0x040C, 1, Report().raw(0x0000, 0x39, {0, 0, 0x0C, 0x42}).span()), "co"), 35.0f),
          "7037 CO alarm + level");
    check(configure_is(cs, {{0, 0x0001}, {1, 0x040C}, {1, 0x0500}, {0, 0x0020}},
                       {{0, 0x0001, 0x0021, 0x20, 3600, 7200, 2}, {0, 0x0001, 0x0020, 0x20, 3600, 7200, 100}}) &&
          has_read(cs, 0x040C, {0x0000}), "7037 configure");

    // SONOFF SNZB-03PR2.
    const PreparedDefinition& pr = def_for("SNZB-03PR2", "SONOFF");
    check(r_float(dispatch(pr, 0x0406, 1, Report().u16(0x0010, 0x21, 30).span()), "pir_occupied_to_unoccupied_delay") == 30 &&
          r_float(dispatch(pr, 0xFC11, 1, Report().u16(0x2018, 0x29, 0xFF9C).span()),
                  "illumination_compensation_offset") == -100, "SNZB-03PR2 settings");
    check(is_write(encode(pr, "pir_occupied_to_unoccupied_delay", num(45)), 0x0406, 0x0010, 0x21, 45) &&
          is_write(encode(pr, "illumination_compensation_offset", num(200)), 0xFC11, 0x2018, 0x29, 200),
          "SNZB-03PR2 writes");
    check(configure_is(pr, {{0, 0x0001}}, {{0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}) &&
          has_read(pr, 0x0406, {0x0010}) && has_read(pr, 0xFC11, {0x2018}), "SNZB-03PR2 configure");
}

// Batch B: Sunricher, TERNCY, Candeo, DiY (ELECRAM / MakeDIY / AirWick), DAEWOO, DEVI, easyiot, EFEKTA, Ubisys.
#define DALI(n) {"state_l" #n, SS}, {"brightness_l" #n, SS}, {"color_temp_l" #n, SS}
#define WS07(n) {"operation_mode_l" #n, SS}, {"wireless_led_status_l" #n, SS}, {"led_feedback_mode_l" #n, SS}, \
    {"state_l" #n, SS}, {"power_on_behavior_l" #n, SS}
#define AIRWICK_DAY(d) {"program_" d "_enabled", SS}, {"program_" d "_start", SS}, {"program_" d "_end", SS}, \
    {"program_" d "_interval_min", SS}
const Row kRowsT2B[] = {
    {"HK-ZRC-K12&RS-TL", "Sunricher", "SR-ZG9002KR12-Z4", {{"battery", S}, {"action", S}}},
    {"Light", "Sunricher", "SR-2421-Z2D8C", {DALI(1), DALI(2), DALI(3), DALI(4), DALI(5), DALI(6), DALI(7), DALI(8)}},
    {"TERNCY-WS07-D3", "Xiaoyan", "TERNCY-WS07-D3", {WS07(1), WS07(2), WS07(3), {"action", S},
        {"action_duration", S}}},
    {"C-RFZB-HUB", "Candeo", "C-RFZB-HUB", {{"action", S}}},
    {"Ramses_esp32c6", "ELECRAM", "Ramses_esp32c6", {}},
    {"MD-GATE-ZB1", "MakeDIY", "MD-GATE-ZB1", {{"pulse", W}, {"pulse_duration", SS}, {"gate_state", S},
        {"sensor_mode", SS}, {"closed", S}, {"open", S}}},
    {"AirWick_nRF52840", "DiY", "AirWick_nRF52840", {{"spray", W}, {"mode", S}, {"schedule_info", S}, {"battery_v", S},
        {"battery", S}, {"spray_duration_ms", SS}, {"auto_interval_min", SS}, AIRWICK_DAY("mon"), AIRWICK_DAY("tue"),
        AIRWICK_DAY("wed"), AIRWICK_DAY("thu"), AIRWICK_DAY("fri"), AIRWICK_DAY("sat"), AIRWICK_DAY("sun"),
        {"timezone_hours", SS}, {"spray_count", S}, {"reset_counter", W}, {"last_spray_reason", S},
        {"last_spray_time", S}, {"next_spray_time", S}, {"time_valid", S}}},
    {"TS0601", "_TZE200_rt5dklro", "WKE502Z", {{"arm_mode", S}, {"armed", SS}, {"sos_alarm", S}, {"battery", S},
        {"tamper", S}, {"user_id", S}, {"last_added_user_code", S}, {"admin_code", SS}, {"arm_delay_time", SS},
        {"beep_sound_enabled", SS}, {"arm_delay_beep_sound", SS}, {"quick_home_enabled", SS},
        {"quick_arm_enabled", SS}, {"quick_disarm_enabled", SS}, {"quick_sos_enabled", SS}, {"action", S}}},
    {"devi_f", "Danfoss", "140F1170", {{"local_temperature", S}, {"occupied_heating_setpoint", SS},
        {"system_mode", SS}, {"running_state", S}, {"local_temperature_calibration", SS}, {"floor_temperature", S},
        {"room_temperature", S}, {"keypad_lockout", SS}}},
    {"ZB-RS232", "easyiot", "ZB-RS232", {{"last_received_command", S}, {"send_command", W}, {"rs232_config", W}}},
    {"ZB-24GMS02", "easyiot", "ZB-24GMS02", {{"occupancy", S}, {"detection_range", SS}, {"pir_u2o_delay", SS},
        {"ultrasonic_o2u_delay", SS}, {"ultrasonic_u2o_delay", SS}, {"auto_calibration", W},
        {"auto_calibration_progress", S}, {"work_mode", W}}},
    {"EFEKTA_TDS_Monitor", "EfektaLab", "EFEKTA_TDS_Monitor", {{"temperature", S}, {"tds", S}, {"salinity", S},
        {"sg", S}, {"ec", S}, {"osmotic_pressure", S}, {"osmotic_pressure_engineering", S}, {"water_type", SS},
        {"tds_coefficient", SS}, {"reading_interval", SS}, {"tds_offset", SS}, {"tx_radio_power", SS}}},
    {"LD6", "ubisys", "LD6", {{"state", SS}, {"brightness", SS}, {"color_temp", SS}, {"color_temp_startup", SS},
        {"color_x", SS}, {"color_y", SS}, {"effect", W}, {"power_on_behavior", SS}, {"ballast_minimum_level", SS},
        {"ballast_maximum_level", SS}, {"action", S}}},
};
#undef DALI
#undef WS07
#undef AIRWICK_DAY

void w5_t2_batch_b() {
    std::printf("W5-T2 batch B\n");
    check_rows(kRowsT2B);
    check(std::strcmp(model_of("C4-Zigbee", ""), "-") == 0, "C4-SR260 not ported (hub limits, see report)");

    // Sunricher SR-ZG9002KR12-Z4: only the group copy of a command (z2m sunricherSrZG9002kr12z4GroupOnly).
    const PreparedDefinition& kr = def_for("HK-ZRC-K12&RS-TL", "Sunricher");
    const DispatchResult ks = dispatch(kr, 0x0008, 1, {0x01, 0x0A, 0x02, 0x00, 0x20, 0x05, 0x00}, 353);
    check(r_str(ks, "action", "brightness_step_up") && r_float(ks, "action_group") == 353 &&
          !r_has(dispatch(kr, 0x0008, 1, {0x01, 0x0B, 0x02, 0x00, 0x20, 0x05, 0x00}), "action"),
          "KR12-Z4 step, group copy only");
    const DispatchResult kc = dispatch(kr, 0x0300, 1, {0x01, 0x0C, 0x4C, 0x01, 0x0A, 0x00, 0x64, 0x00, 0, 0, 0, 0}, 354);
    check(r_str(kc, "action", "color_temperature_step_down") && r_float(kc, "action_step_size") == 10 &&
          approx(r_float(kc, "action_transition_time"), 1.0f), "KR12-Z4 colour temperature step");
    check(r_str(dispatch(kr, 0x0300, 1, {0x01, 0x0D, 0x02, 0x01, 0x05, 0x0A}, 354), "action", "hue_step_up") &&
          r_str(dispatch(kr, 0x0102, 1, {0x01, 0x0E, 0x01}, 355), "action", "curtain_close") &&
          r_str(dispatch(kr, 0x0005, 1, {0x01, 0x0F, 0x05, 0x61, 0x01, 0x03}, 356), "action", "recall_3"),
          "KR12-Z4 hue step / cover / scene recall");
    check(configure_is(kr, {{0, 0x0006}, {0, 0x0008}, {0, 0x0300}, {0, 0x0102}, {0, 0x0001}, {0, 0x0005}},
                       {{0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}), "KR12-Z4 configure");
    // SR-2421-Z2D8C DALI controller.
    const PreparedDefinition& dali = def_for("Light", "Sunricher");
    check(r_bool(dispatch(dali, 0x0006, 5, Report().u8(0x0000, 0x10, 1).span()), "state_l5", true) &&
          configure_is(dali, {{0, 0x0006}, {0, 0x0008}, {0, 0x0300}}, {}) && has_read(dali, 0x0006, {0x0000}),
          "SR-2421-Z2D8C channel + configure");
    check(std::strcmp(model_of("Light", "Other"), "SR-2421-Z2D8C") != 0, "Light of another maker is not the DALI controller");
    // TERNCY-WS07-D3.
    const PreparedDefinition& ws = def_for("TERNCY-WS07-D3", "Xiaoyan");
    check(r_str(dispatch(ws, 0xFCCC, 2, {0x0D, 0x28, 0x12, 0x01, 0x00, 0x00, 0x02}), "action", "double_l2") &&
          configure_is(ws, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}},
                       {{1, 0x0006, 0x0000, 0x10, 0, 65000, 1}, {2, 0x0006, 0x0000, 0x10, 0, 65000, 1},
                        {3, 0x0006, 0x0000, 0x10, 0, 65000, 1}}), "TERNCY-WS07-D3 action + configure");
    // Candeo C-RFZB-HUB: z2m's default option (single only) publishes a single press per onOff report.
    const PreparedDefinition& rf = def_for("C-RFZB-HUB", "Candeo");
    check(r_str(dispatch(rf, 0x0006, 3, Report().u8(0x0000, 0x10, 1).span()), "action", "button_3_single_pressed") &&
          find_expose(rf, "action")->enum_count == 50, "C-RFZB-HUB single press");
    // ELECRAM: nativeMode on endpoint 10.
    const PreparedDefinition& ra = def_for("Ramses_esp32c6", "ELECRAM");
    check(ra.config_steps_count == 1 && ra.config_steps[0].op == ConfigStepOp::Cmd && ra.config_steps[0].endpoint == 10 &&
          ra.config_steps[0].cluster_id == 0xFC01 && ra.config_steps[0].cmd_id == 0x03 &&
          ra.config_steps[0].payload_len == 1 && ra.config_steps[0].payload[0] == 1, "Ramses nativeMode configure");
    // MakeDIY MD-GATE-ZB1.
    const PreparedDefinition& gate = def_for("MD-GATE-ZB1", "MakeDIY");
    const DispatchResult gc = dispatch(gate, 0x000F, 2, Report().u8(0x0055, 0x10, 1).span());
    check(r_bool(gc, "closed", true) && r_str(gc, "gate_state", "closed") &&
          r_str(dispatch(gate, 0x000F, 2, Report().u8(0x0055, 0x10, 0).span()), "gate_state", "open") &&
          r_bool(dispatch(gate, 0x000F, 3, Report().u8(0x0055, 0x10, 1).span()), "open", true), "MD-GATE contacts");
    const Encoded gp = encode(gate, "pulse", str("PRESS"));
    const Encoded gd = encode(gate, "pulse_duration", num(500));
    check(is_cmd(gp, 0x0006, 0x01, {}) && gp.endpoint == 1 && !encode(gate, "pulse", str("x")).ok &&
          is_write(gd, 0x000D, 0x0055, 0x39, fbits(500.0f)) && gd.endpoint == 4 && !encode(gate, "pulse_duration", num(1001)).ok,
          "MD-GATE writes");
    check(configure_is(gate, {{2, 0x000F}, {3, 0x000F}},
                       {{2, 0x000F, 0x0055, 0x10, 0, 65535, 0}, {3, 0x000F, 0x0055, 0x10, 0, 65535, 0},
                        {4, 0x000D, 0x0055, 0x39, 0, 65535, fbits(100.0f)}, {1, 0x0006, 0x0000, 0x10, 0, 65535, 0},
                        {5, 0x0006, 0x0000, 0x10, 0, 65535, 0}}), "MD-GATE configure");
    // AirWick.
    const PreparedDefinition& aw = def_for("AirWick_nRF52840", "DiY");
    const DispatchResult aa = dispatch(aw, 0xFC00, 10, Report().u8(0x0000, 0x30, 1).u16(0x0011, 0x21, 3900)
        .u16(0x0022, 0x21, 450).raw(0x0009, 0xE2, {0x40, 0x2F, 0x07, 0x2F}).u8(0x000B, 0x10, 0).u8(0x0008, 0x20, 2)
        .u8(0x0020, 0x10, 1).u16(0x0006, 0x29, 120).span());
    check(r_str(aa, "mode", "AUTO") && r_has(aa, "schedule_info") && approx(r_float(aa, "battery"), 60.0f) &&
          approx(r_float(aa, "battery_v"), 3.9f) && r_str(aa, "program_mon_start", "07:30") &&
          r_str(aa, "last_spray_time", "01.01.2025 00:40") && r_bool(aa, "time_valid", false) &&
          r_str(aa, "last_spray_reason", "Button") && r_bool(aa, "program_mon_enabled", true) &&
          approx(r_float(aa, "timezone_hours"), 2.0f), "AirWick decode");
    const Encoded as = encode(aw, "spray", str("SPRAY"));
    check(is_cmd(as, 0x0006, 0x01, {}) && is_write(encode(aw, "program_tue_end", str("22:05")), 0xFC00, 0x002B, 0x21, 1325) &&
          !encode(aw, "program_tue_end", str("25:00")).ok &&
          is_write(encode(aw, "reset_counter", str("RESET")), 0xFC00, 0x000E, 0x10, 1) &&
          is_write(encode(aw, "timezone_hours", real(2.5f)), 0xFC00, 0x0006, 0x29, 150), "AirWick writes");
    check(aw.power_source_override == 0x03, "AirWick battery");
    // DAEWOO WKE502Z.
    const PreparedDefinition& kp = def_for("TS0601", "_TZE200_rt5dklro");
    const DispatchResult ka = dispatch_dp(kp, {dp_enum(27, 0)});
    check(r_str(ka, "action", "arm_away") && r_bool(ka, "armed", true) &&
          r_bool(dispatch_dp(kp, {dp_enum(29, 0)}), "sos_alarm", true) &&
          r_bool(dispatch_dp(kp, {dp_enum(26, 0)}), "sos_alarm", false) &&
          r_bool(dispatch_dp(kp, {dp_bool(104, true)}), "beep_sound_enabled", true) &&
          r_str(dispatch_dp(kp, {dp_num(112, 5)}), "user_id", "5") &&
          r_float(dispatch_dp(kp, {dp_num(3, 80)}), "battery") == 80, "WKE502Z decode");
    // F3b: `armed` is z2m's `to: v => v ? 1 : 0` (daewoo.ts:107, a number: a value datapoint, type 2), no longer the boolean one.
    check(is_dp(encode(kp, "armed", flag(true)), 23, 0x02, {0, 0, 0, 1}) && is_dp(encode(kp, "arm_delay_time", num(30)), 103, 0x02, {0, 0, 0, 30}) &&
          is_dp(encode(kp, "quick_sos_enabled", str("ON")), 110, 0x01, {1}), "WKE502Z writes");
    check(has_magic_packet(kp) && kp.config_steps_count == 2 && kp.config_steps[1].op == ConfigStepOp::Cmd &&
          kp.config_steps[1].cluster_id == 0xEF00 && kp.config_steps[1].payload[2] == 101, "WKE502Z hub mode at configure");
    // DEVI 140F1170.
    const PreparedDefinition& dv = def_for("devi_f", "Danfoss");
    const DispatchResult dt = dispatch(dv, 0x0201, 1, Report().u16(0x0000, 0x29, 2150).u16(0x0012, 0x29, 2000).span());
    check(approx(r_float(dt, "floor_temperature"), 21.5f) && r_str(dt, "running_state", "idle") &&
          approx(r_float(dispatch(dv, 0x0402, 1, Report().u16(0x0000, 0x29, 2300).span()), "room_temperature"), 23.0f),
          "DEVI floor / running / room temperature");
    check(configure_is(dv, {{1, 0x0201}, {1, 0x0204}, {1, 0x0402}},
                       {{1, 0x0201, 0x0000, 0x29, 0, 3600, 10}, {1, 0x0201, 0x0012, 0x29, 0, 3600, 10},
                        {1, 0x0204, 0x0001, 0x30, 10, 3600, 0}, {1, 0x0402, 0x0000, 0x29, 10, 3600, 100}}) &&
          has_read(dv, 0x0201, {0x0000, 0x0012, 0x001C, 0x0015, 0x0016}) && has_read(dv, 0x0204, {0x0001}),
          "DEVI configure");
    // easyiot.
    const PreparedDefinition& rs = def_for("ZB-RS232", "easyiot");
    check(r_str(dispatch(rs, 0x0704, 1, {0x09, 0x0C, 0x01, 0x00, 0x00, 0xDE, 0xAD}), "last_received_command", "dead") &&
          is_cmd(encode(rs, "send_command", str("0102ff")), 0x0704, 0x02, {0x00, 0x00, 0x01, 0x02, 0xFF}) &&
          is_cmd(encode(rs, "rs232_config", str("{\"baud_rate\":\"9600\"}")), 0x0704, 0x02,
                 {0x01, 0x00, 0x01, 0x02, 0x04, 0x23, 0x80, 0x25, 0, 0}) &&
          is_cmd(encode(rs, "rs232_config", str("{\"stop_bits\":\"1.5\"}")), 0x0704, 0x02,
                 {0x01, 0x00, 0x09, 0x02, 0x01, 0x30, 0x01}) &&
          !encode(rs, "send_command", str("0g")).ok, "ZB-RS232");
    const PreparedDefinition& rd = def_for("ZB-24GMS02", "easyiot");
    check(r_bool(dispatch(rd, 0x0406, 1, Report().u8(0x0000, 0x18, 1).span()), "occupancy", true) &&
          r_float(dispatch(rd, 0x0704, 1, {0x09, 0x0C, 0x01, 0x01, 0x00, 0x03, 0x06, 0x01, 0x20, 50}),
                  "auto_calibration_progress") == 50, "ZB-24GMS02 decode");
    check(is_cmd(encode(rd, "detection_range", real(2.5f)), 0x0704, 0x02, {0x01, 0x00, 0x07, 0x06, 0x01, 0x20, 25}) &&
          is_write(encode(rd, "work_mode", str("radarOnly")), 0x0406, 0xFE01, 0x30, 2) &&
          is_write(encode(rd, "pir_u2o_delay", num(30)), 0x0406, 0x0011, 0x21, 30) &&
          is_cmd(encode(rd, "auto_calibration", str("{\"motion_coef\":50}")), 0x0704, 0x02,
                 {0x01, 0x00, 0x01, 0x06, 0x06, 0x4C, 50, 0, 30, 0, 30, 0}), "ZB-24GMS02 writes");
    // EFEKTA TDS.
    const PreparedDefinition& tds = def_for("EFEKTA_TDS_Monitor", "EfektaLab");
    const DispatchResult te = dispatch(tds, 0x0000, 1, Report().raw(0x0555, 0x39, {0x00, 0x00, 0xF7, 0x42})
        .u8(0x055C, 0x20, 1).u16(0x0557, 0x21, 640).span());
    check(approx(r_float(te, "tds"), 123.5f) && r_str(te, "water_type", "Sea Water") && r_str(te, "tds_coefficient", "640") &&
          approx(r_float(dispatch(tds, 0x0403, 1, Report().u16(0x0571, 0x29, 1234).span()), "osmotic_pressure_engineering"),
                 12.34f), "EFEKTA TDS decode");
    check(is_write(encode(tds, "tx_radio_power", str("19dbm")), 0x0000, 0x0236, 0x28, 19) &&
          is_write(encode(tds, "tds_offset", real(1.5f)), 0x0000, 0x0556, 0x39, fbits(1.5f)), "EFEKTA TDS writes");
    check(tds.bindings_count == 3 && tds.reports_count == 7, "EFEKTA TDS configure");
    // Ubisys LD6.
    const PreparedDefinition& ld = def_for("LD6", "ubisys");
    check(r_float(dispatch(ld, 0x0301, 1, Report().u8(0x0010, 0x20, 5).span()), "ballast_minimum_level") == 5 &&
          r_str(dispatch(ld, 0x0006, 2, {0x01, 0x10, 0x01}), "action", "on_s1") &&
          r_str(dispatch(ld, 0x0008, 4, {0x01, 0x11, 0x02, 0x01, 0x20, 0x05, 0x00}), "action", "brightness_step_down_s3") &&
          is_write(encode(ld, "ballast_maximum_level", num(200)), 0x0301, 0x0011, 0x20, 200), "LD6 ballast / inputs");
    check(configure_is(ld, {{1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {2, 0x0008}, {3, 0x0008},
                            {4, 0x0008}, {2, 0x0005}, {3, 0x0005}, {4, 0x0005}},
                       {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}, {1, 0x0008, 0x0000, 0x20, 1, 3600, 1}}) &&
          has_read(ld, 0x0301, {0x0010, 0x0011}), "LD6 configure");
}


// Batch C: SONOFF.
#define TRV_ZBL {"occupied_heating_setpoint", SS}, {"local_temperature", S}, {"local_temperature_calibration", SS}, \
    {"system_mode", SS}, {"running_state", S}, {"battery", S}, {"fault_status", S}, {"screen_orientation", SS}, \
    {"child_lock", SS}, {"open_window", SS}, {"frost_protection_temperature", SS}, {"temperature_sensor_select", SS}, \
    {"external_temperature_input", SS}, {"idle_steps", S}, {"closing_steps", S}, {"valve_opening_limit_voltage", S}, \
    {"valve_closing_limit_voltage", S}, {"valve_motor_running_voltage", S}, {"heating_valve_position", SS}, \
    {"idle_valve_position", SS}, {"temperature_accuracy", SS}, {"smart_temperature_control", SS}, \
    {"low_battery_valve_state", SS}, {"heat_percentage_hour", S}, {"valve_travel_calibration", SS}, \
    {"motor_travel_calibration_status", S}, {"temporary_mode_mode", SS}, {"temporary_mode_duration", SS}, \
    {"temporary_mode_target_temperature", SS}, {"schedule_active_group", SS}, {"schedule_group_to_edit", SS}, \
    {"weekly_schedule_sunday", SS}, {"weekly_schedule_monday", SS}, {"weekly_schedule_tuesday", SS}, \
    {"weekly_schedule_wednesday", SS}, {"weekly_schedule_thursday", SS}, {"weekly_schedule_friday", SS}, \
    {"weekly_schedule_saturday", SS}, {"remote_temperature_linkage", SS}, {"remote_setpoint_temperature", SS}, \
    {"open_window_detected", S}
// W6-T7c3: power_protector / inching_control_set / detach_relay_mode are z2m's objects (were flat keys).
#define PROTECTOR {"power_protector", SS}
#define INCHING {"inching_control_set", W}
#define PROTECT {"outlet_control_protect", SS}, {"ac_current_max_overload_enable", SS}, \
    {"ac_current_max_overload", SS}, {"ac_voltage_max_overload_enable", SS}, {"ac_voltage_max_overload", SS}, \
    {"ac_power_max_overload_enable", SS}, {"ac_power_max_overload", SS}
#define METER {"power", S}, {"current", S}, {"voltage", S}
#define OUTPUT {"output_energy_today", S}, {"output_energy_month", S}, {"total_output_energy", S}
// SWV-ZF2 irrigation_schedule_status_<ep> (one object since W6-T7c3) and z2m's actual_irrigation_amount_<ep>.
#define SCHED_STATUS(ep) {"irrigation_schedule_status_" ep, S}, {"actual_irrigation_amount_" ep, S}
// SWV-ZF2 irrigation_plan_report_<ep> (one object, state; W6-T7b4), the plan write is one object (C10 phase B) kept as
// state as z2m.
#define PLAN(ep) {"irrigation_plan_report_" ep, S}, \
    {"irrigation_plan_settings_" ep, SS}, {"irrigation_plan_remove_" ep, W}, {"irrigation_plan_removed_report_" ep, S}
const Row kRowsT2C[] = {
    {"TRV-ZBL", "SONOFF", "TRV-ZBL", {TRV_ZBL}},
    {"BASIC-ZB1GSP", "SONOFF", "BASIC-ZB1GSP", {{"state", SS}, {"power_on_behavior", SS}, {"network_indicator", SS},
        METER, {"energy_today", S}, {"energy_month", S}, {"energy_yesterday", S}, {"total_energy", S}, OUTPUT,
        PROTECT, INCHING, {"clear_history", W}}},
    {"S61SZBTPB", "SONOFF", "S61SZBTPB", {{"state", SS}, {"power_on_behavior", SS}, {"network_indicator", SS}, METER,
        {"total_energy_consumption", S}, {"energy_today", S}, {"energy_month", S}, {"energy_yesterday", S}, PROTECT,
        INCHING, {"clear_history", W}}},
    {"MINI-ZB1GSP", "SONOFF", "MINI-ZB1GSP", {{"state", SS}, {"power_on_behavior", SS}, {"network_indicator", SS},
        {"turbo_mode", SS}, {"delayed_power_on_state", SS}, {"delayed_power_on_time", SS},
        {"external_trigger_mode", SS}, {"detach_relay_mode", SS}, METER, {"frequency", S}, {"today_runtime", S},
        {"lifetime", S}, {"energy_today", S}, {"energy_month", S}, {"total_energy", S}, OUTPUT,
        {"device_overheated", S}, {"metering_communication_error", S}, {"overload_protection", S}, {"action", S},
        INCHING, PROTECTOR}},
    {"MINI-ZB1GP", "SONOFF", "MINI-ZB1GP", {{"network_indicator", SS}, {"turbo_mode", SS}, METER,
        {"energy_today", S}, {"energy_month", S}, {"total_energy", S}, OUTPUT, {"metering_communication_error", S},
        {"overload_protection", S}, PROTECTOR}},
    {"SNZB-09P", "SONOFF", "SNZB-09P", {{"power_supply_mode", S}, {"battery", S}, {"alarm_sound_enable", SS},
        {"alarm_light_enable", SS}, {"tamper", S}, {"alarm_sound_type", SS}, {"alarm_volume_level", SS},
        {"alarm_duration", SS}, {"siren_on", W}}},
    {"SNZB-06P24", "SONOFF", "SNZB-06P24", {{"illuminance", S}, {"occupancy", S}, {"pir_o_to_u_delay", SS},
        {"enable_occupancy_zone_1", SS}, {"enable_occupancy_zone_2", SS}, {"enable_occupancy_zone_3", SS},
        {"enable_occupancy_zone_4", SS}, {"enable_occupancy_zone_5", SS}, {"enable_occupancy_zone_6", SS},
        {"enable_occupancy_zone_7", SS}, {"illuminance_calibration", SS}, {"radar_sensitivity", SS},
        {"spatial_learning", W}, {"spatial_learning_state", S}}},
    {"TP-WGZBA", "SONOFF", "TP-WGZBA", {{"occupied_heating_setpoint", SS}, {"local_temperature", S},
        {"local_temperature_calibration", SS}, {"system_mode", SS}, {"running_state", S}, {"child_lock", SS},
        {"open_window", SS}, {"frost_protection_temperature", SS}, {"hydronic_underfloor_heating_relay_output", SS},
        {"boiler_dry_contact_output", SS}, {"ntc_temperature", S}, {"ntc_sensor_status", S},
        {"ntc_overheat_protection", SS}, {"ntc_overheat_protection_temperature", SS}, {"radar_detection", SS},
        {"radar_sensitivity", SS}, {"radar_do_not_disturb", SS}, {"standby_brightness", SS},
        {"active_brightness", SS}, {"night_mode", SS}, {"night_brightness", SS}, {"bluetooth_pairing", SS},
        {"hysteresis_low", SS}, {"hysteresis_high", SS}, {"radar_do_not_disturb_period", SS},
        {"night_mode_period", SS}, {"open_window_detected", S}, {"factory_reset", W}, {"temporary_mode_mode", SS},
        {"temporary_mode_duration", SS}, {"temporary_mode_target_temperature", SS},
        {"temperature_sensor_select", SS}, {"external_temperature_input", SS}, {"schedule_active_group", SS},
        {"schedule_group_to_edit", SS}, {"weekly_schedule_sunday", SS}, {"weekly_schedule_monday", SS},
        {"weekly_schedule_tuesday", SS}, {"weekly_schedule_wednesday", SS}, {"weekly_schedule_thursday", SS},
        {"weekly_schedule_friday", SS}, {"weekly_schedule_saturday", SS}}},
    {"SWV-ZF2", "SONOFF", "SWV-ZF2", {{"flow", S}, {"battery", S}, {"state_1", SS}, {"state_2", SS},
        {"child_lock", SS}, {"valve_abnormal_state", S}, {"real_time_irrigation_duration_1", S},
        {"real_time_irrigation_duration_2", S}, {"real_time_irrigation_volume", S}, {"hour_irrigation_duration_1", S},
        {"hour_irrigation_duration_2", S}, {"hour_irrigation_volume", S}, {"water_flow_unit", SS},
        {"irrigation_duration", SS}, {"irrigation_mode", SS}, {"irrigation_amount", SS}, {"fail_safe", SS},
        {"seasonal_watering_adjustment", SS}, {"valve_alarm_settings", SS}, SCHED_STATUS("1"), SCHED_STATUS("2"),
        {"rain_delay", W}, {"rain_delay_end_datetime", S}, PLAN("1"), PLAN("2"),
        // Legacy firmware (< 1.0.9) shows it (sonoff.ts:5694: manualDefaultSettings(true) hides it from the dummy device the oracle
        // is made of and from newer firmware); the hub does not know the firmware, as for the SWV-ZFE (SONOFF + MiBoxer parity task 6).
        {"irrigation_amount_unit", SS}}},
};
#undef SCHED_STATUS
#undef PLAN
#undef TRV_ZBL
#undef INCHING
#undef PROTECTOR
#undef PROTECT
#undef METER
#undef OUTPUT

void w5_t2_batch_c() {
    std::printf("W5-T2 batch C\n");
    check_rows(kRowsT2C);
    // Id moves (fix round 1, I1): before W5-T2 the hub's substring pass gave these ids the shorter model's
    // definition; they now resolve exactly, as in z2m.
    check(std::strcmp(model_of("SNZB-03PR2", "SONOFF"), "SNZB-03P") != 0 &&
          std::strcmp(model_of("MINI-ZB1GSP", "SONOFF"), "MINI-ZB1GS") != 0 &&
          std::strcmp(model_of("SNZB-06P24", "SONOFF"), "SNZB-06P") != 0 &&
          std::strcmp(model_of("SNZB-03P", "SONOFF"), "SNZB-03P") == 0 &&
          std::strcmp(model_of("MINI-ZB1GS", "SONOFF"), "MINI-ZB1GS") == 0 &&
          std::strcmp(model_of("SNZB-06P", "SONOFF"), "SNZB-06P") == 0, "SONOFF ids moved off the substring pass");
    // TRV-ZBL: the TRV-ZBT converters + screen_orientation.
    const PreparedDefinition& zbl = def_for("TRV-ZBL", "SONOFF");
    check(r_str(dispatch(zbl, 0xFC11, 1, Report().u8(0x0021, 0x20, 2).span()), "screen_orientation", "flipped") &&
          is_write(encode(zbl, "screen_orientation", str("standard")), 0xFC11, 0x0021, 0x20, 0) &&
          approx(r_float(dispatch(zbl, 0xFC11, 1, Report().u16(0x6002, 0x29, 750).span()),
                         "frost_protection_temperature"), 7.5f), "TRV-ZBL screen orientation / frost");
    check(configure_is(zbl, {{0, 0x0201}}, {{0, 0x0201, 0x0000, 0x29, 0, 3600, 50}, {0, 0x0201, 0x0012, 0x29, 0, 3600, 10},
                                            {0, 0x0201, 0x001C, 0x30, 10, 3600, 0}}) &&
          has_read(zbl, 0xFC11, {0x0000, 0x0010, 0x0021, 0x6000, 0x6002, 0x6003, 0x6004}), "TRV-ZBL configure");
    // BASIC-ZB1GSP: current 0 unless the relay is known ON (z2m meta.state); signed power; protections.
    const PreparedDefinition& basic = def_for("BASIC-ZB1GSP", "SONOFF");
    const DispatchResult bm = dispatch(basic, 0xFC11, 1, Report().raw(0x7004, 0x23, {0xDC, 0x05, 0, 0})
                                                            .raw(0x7006, 0x23, {0x18, 0xFC, 0xFF, 0xFF})
                                                            .raw(0x7009, 0x23, {0xE8, 0x03, 0, 0}).span());
    check(r_float(bm, "current") == 0 && approx(r_float(bm, "power"), -1.0f) && approx(r_float(bm, "energy_today"), 1.0f),
          "BASIC-ZB1GSP meter values");
    check(r_bool(dispatch(basic, 0xFC11, 1, Report().u8(0x700C, 0x20, 1).span()), "ac_current_max_overload_enable", true) &&
          is_write(encode(basic, "ac_current_max_overload", real(10)), 0xFC11, 0x700D, 0x23, 10000) &&
          is_write(encode(basic, "outlet_control_protect", flag(true)), 0xFC11, 0x7007, 0x20, 1),
          "BASIC-ZB1GSP protections");
    check(configure_is(basic, {{1, 0x0006}, {1, 0xFC11}, {1, 0x0702}},
                       {{1, 0xFC11, 0x700A, 0x23, 60, 3600, 50}, {1, 0xFC11, 0x700B, 0x23, 60, 3600, 50},
                        {1, 0xFC11, 0x7009, 0x23, 60, 3600, 50}, {1, 0xFC11, 0x701E, 0x23, 60, 3600, 50},
                        {1, 0xFC11, 0x7006, 0x23, 10, 65000, 0}, {1, 0xFC11, 0x7004, 0x23, 10, 65000, 2},
                        {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}) &&   // reporting.currentSummDelivered (W6-T3b)
          has_read(basic, 0xFC11, {0x7004, 0x7005, 0x7006, 0x7003, 0x7007, 0x701E}), "BASIC-ZB1GSP configure");
    const PreparedDefinition& s61 = def_for("S61SZBTPB", "SONOFF");
    // sonoff.ts:14187: currentSummDelivered x multiplier / divisor, fallbacks 1 / 1000 (Task 4 of the SONOFF / MiBoxer round:
    // the raw 100 was published as 100, about 1000 times too large).
    check(approx(r_float(dispatch(s61, 0x0702, 1, Report().raw(0x0000, 0x25, {100, 0, 0, 0, 0, 0}).span()),
                         "total_energy_consumption"), 0.1f) &&
          configure_is(s61, {{1, 0x0006}, {1, 0xFC11}, {1, 0x0702}},
                       {{1, 0x0006, 0x0000, 0x10, 0, 65000, 1}, {1, 0xFC11, 0x700A, 0x23, 60, 3600, 50},
                        {1, 0xFC11, 0x700B, 0x23, 60, 3600, 50}, {1, 0xFC11, 0x7009, 0x23, 60, 3600, 50},
                        {1, 0xFC11, 0x701E, 0x23, 60, 3600, 50}, {1, 0xFC11, 0x7006, 0x23, 10, 65000, 0},
                        {1, 0xFC11, 0x7004, 0x23, 10, 65000, 2},
                        {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}), "S61SZBTPB metering / configure");
    // MINI-ZB1GSP / MINI-ZB1GP: fault code TLV, detach event action, current without gating.
    const PreparedDefinition& mini = def_for("MINI-ZB1GSP", "SONOFF");
    const DispatchResult mf = dispatch(mini, 0xFC11, 1, Report().raw(0x0010, 0x23, {0x05, 0x00, 0x02, 0x07}).span());
    check(r_bool(mf, "device_overheated", true) && r_bool(mf, "metering_communication_error", false) &&
          r_bool(mf, "overload_protection", true) &&
          !r_has(dispatch(mini, 0xFC11, 1, Report().raw(0x0010, 0x23, {0x05, 0x00, 0x04, 0x07}).span()),
                 "overload_protection"), "MINI-ZB1GSP fault code");
    check(r_str(dispatch(mini, 0xFC11, 1, Report().u8(0x0028, 0x20, 2).span()), "action", "double_click") &&
          approx(r_float(dispatch(mini, 0xFC11, 1, Report().raw(0x7004, 0x23, {0xDC, 0x05, 0, 0}).span()), "current"), 1.5f) &&
          r_bool(dispatch(mini, 0xFC11, 1, Report().u8(0x0014, 0x10, 1).span()), "delayed_power_on_state", true) &&
          is_write(encode(mini, "detach_relay_mode", str("{\"detach_relay_outlet1\":true}")), 0xFC11, 0x0019, 0x18, 1),
          "MINI-ZB1GSP action / current / delayed power-on / detach");
    // m.onOff(configureReporting: true) reports onOff {MIN, MAX, 1} (the definition only binds and reads faultCode).
    check(configure_is(mini, {{1, 0x0006}, {1, 0xFC11}}, {{1, 0x0006, 0x0000, 0x10, 0, 65000, 1}}) &&
              has_read(mini, 0xFC11, {0x0010, 0x7016}), "MINI-ZB1GSP configure");
    const PreparedDefinition& minigp = def_for("MINI-ZB1GP", "SONOFF");
    const DispatchResult gf = dispatch(minigp, 0xFC11, 1, Report().raw(0x0010, 0x23, {0x07, 0x00, 0x02, 0x07}).span());
    check(!r_has(gf, "device_overheated") && r_bool(gf, "metering_communication_error", true), "MINI-ZB1GP fault code");
    // SNZB-09P.
    const PreparedDefinition& siren = def_for("SNZB-09P", "SONOFF");
    check(r_float(dispatch(siren, 0x0001, 1, Report().u8(0x0021, 0x20, 120).span()), "battery") == 60 &&
          !r_has(dispatch(siren, 0x0001, 1, Report().u8(0x0021, 0x20, 255).span()), "battery") &&
          r_str(dispatch(siren, 0xFC11, 1, Report().u8(0x0024, 0x30, 1).span()), "power_supply_mode", "external") &&
          r_str(dispatch(siren, 0xFC11, 1, Report().u8(0x2023, 0x30, 5).span()), "alarm_sound_type", "siren_warning") &&
          r_bool(dispatch(siren, 0xFC11, 1, Report().u8(0x2000, 0x20, 1).span()), "tamper", true),
          "SNZB-09P decode");
    check(is_write(encode(siren, "alarm_volume_level", str("max")), 0xFC11, 0x2024, 0x30, 3) &&
          is_write(encode(siren, "alarm_duration", num(60)), 0xFC11, 0x2025, 0x21, 60) &&
          configure_is(siren, {{1, 0xFC11}, {0, 0x0001}}, {{0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}) &&
          has_read(siren, 0xFC11, {0x2000}, 0x1286), "SNZB-09P writes / configure");
    // SNZB-06P24.
    const PreparedDefinition& p24 = def_for("SNZB-06P24", "SONOFF");
    const DispatchResult zr = dispatch(p24, 0xFC11, 1, Report().u16(0x2016, 0x19, 0x0006).span());
    check(r_bool(zr, "enable_occupancy_zone_1", true) && r_bool(zr, "enable_occupancy_zone_2", true) &&
          r_bool(zr, "enable_occupancy_zone_3", false) &&
          is_write(encode(p24, "enable_occupancy_zone_3", flag(true)), 0xFC11, 0x2016, 0x19, 0x0008) &&
          is_write(encode(p24, "enable_occupancy_zone_1", flag(true)), 0xFC11, 0x2016, 0x19, 0x0003),
          "SNZB-06P24 zones");
    check(r_float(dispatch(p24, 0xFC11, 1, Report().raw(0x2021, 0x28, {0xFE}).span()), "radar_sensitivity") == -2 &&
          is_write(encode(p24, "pir_o_to_u_delay", num(30)), 0x0406, 0x0010, 0x21, 30) &&
          is_write(encode(p24, "illuminance_calibration", real(-50)), 0xFC11, 0x2018, 0x29, 0xFFCE) &&
          configure_is(p24, {{1, 0x0001}, {1, 0x0500}}, {}) && has_read(p24, 0x0406, {0x0010}) &&
          has_read(p24, 0xFC11, {0x2016}), "SNZB-06P24 settings / configure");
    // TP-WGZBA.
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    const DispatchResult rl = dispatch(panel, 0xFC11, 1, Report().u8(0x6028, 0x18, 0x02).span());
    check(r_str(rl, "hydronic_underfloor_heating_relay_output", "normally_open_no") &&
          r_str(rl, "boiler_dry_contact_output", "normally_closed_nc") &&
          is_write(encode(panel, "boiler_dry_contact_output", str("normally_closed_nc")), 0xFC11, 0x6028, 0x18, 2),
          "TP-WGZBA relay outputs");
    const DispatchResult nf = dispatch(panel, 0xFC11, 1, Report().raw(0x6031, 0x29, {0x00, 0x81}).span());
    const DispatchResult nt = dispatch(panel, 0xFC11, 1, Report().raw(0x6031, 0x29, {0xC4, 0x09}).span());
    check(r_str(nf, "ntc_sensor_status", "not_connected") && !r_has(nf, "ntc_temperature") &&
          r_str(nt, "ntc_sensor_status", "ok") && approx(r_float(nt, "ntc_temperature"), 25.0f), "TP-WGZBA NTC");
    check(is_write(encode(panel, "bluetooth_pairing", str("start")), 0xFC11, 0x0029, 0x20, 1) &&
          is_write(encode(panel, "frost_protection_temperature", real(7.5f)), 0xFC11, 0x6002, 0x29, 750) &&
          r_str(dispatch(panel, 0xFC11, 1, Report().u8(0x6020, 0x20, 2).span()), "radar_sensitivity", "high") &&
          configure_is(panel, {{1, 0x0201}}, {}) && has_read(panel, 0x0201, {0x0010}), "TP-WGZBA settings / configure");
    // SWV-ZF2.
    const PreparedDefinition& swv = def_for("SWV-ZF2", "SONOFF");
    check(r_bool(dispatch(swv, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_2", true), "SWV-ZF2 state_2");
    check(approx(r_float(dispatch(swv, 0x0404, 1, Report().u16(0x0000, 0x21, 25).span()), "flow"), 2.5f) &&
          !r_has(dispatch(swv, 0x0404, 1, Report().u16(0x0000, 0x21, 0xFFFF).span()), "flow"), "SWV-ZF2 flow");
    check(r_str(dispatch(swv, 0xFC11, 1, Report().u8(0x500C, 0x20, 0x0A).span()), "valve_abnormal_state",
                "water_leakage,fail_safe_channel_1") &&
          r_str(dispatch(swv, 0xFC11, 1, Report().u8(0x500C, 0x20, 0).span()), "valve_abnormal_state", "normal"),
          "SWV-ZF2 decode");
    check(r_float(dispatch(swv, 0xFC11, 2, Report().raw(0x5006, 0x23, {60, 0, 0, 0}).span()),
                  "real_time_irrigation_duration_2") == 60 &&
          r_float(dispatch(swv, 0xFC11, 1, Report().raw(0x5007, 0x23, {5, 0, 0, 0}).span()),
                  "real_time_irrigation_volume") == 5 &&
          is_write(encode(swv, "child_lock", str("LOCK")), 0xFC11, 0x0000, 0x10, 1) &&
          configure_is(swv, {{1, 0x0006}, {2, 0x0006}, {0, 0x0020}, {0, 0x0404}, {0, 0x0001}},
                       {{0, 0x0404, 0x0000, 0x21, 10, 3600, 1}, {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}) &&
          has_read(swv, 0xFC11, {0x500C, 0x5021, 0x501D, 0x501E, 0x5020}), "SWV-ZF2 irrigation / configure");
}

// Batch D: Sprut.device Neptun.Smart.
#define WIRE(n) {"type_wire_" #n, SS}, {"zone_assignment_wire_" #n, SS}, {"status_wire_" #n, S}, \
    {"wired_sensor_count_wire_" #n, S}
#define METER(n) {"summation_delivered_meter_" #n, S}, {"multiplier_meter_" #n, S}, {"divisor_meter_" #n, S}
const Row kRowsT2D[] = {
    {"Neptun.Smart", "Sprut.device", "Neptun.Smart", {{"modbus_address", SS}, {"uart_baud_rate", SS},
        {"wireless_sensor_pairing", SS}, {"child_lock", SS}, {"zone_count", SS}, {"close_valves_if_sensor_lost", SS},
        {"switch_relay_on_alarm", SS}, {"switch_relay_on_valve_closing", SS}, {"rf_sensor_count", S},
        {"wired_sensor_feedback", SS}, {"count_wired_sensors", SS}, {"alarm_duration", SS}, {"error_code", S},
        {"valve_1_status", S}, {"valve_2_status", S}, {"valve_3_status", S}, {"valve_4_status", S},
        {"floor_washing_mode", SS}, {"state_valve_group_1", SS}, {"state_valve_group_2", SS}, WIRE(1), WIRE(2),
        WIRE(3), WIRE(4), {"water_leak_both_zones", S}, {"water_leak_zone_1", S}, {"water_leak_zone_2", S},
        {"water_leak_wire_1", S}, {"water_leak_wire_2", S}, {"water_leak_wire_3", S}, {"water_leak_wire_4", S},
        {"water_leak", S}, METER(1), METER(2), METER(3), METER(4)}},
};
#undef WIRE
#undef METER

void w5_t2_batch_d() {
    std::printf("W5-T2 batch D\n");
    check_rows(kRowsT2D);
    const PreparedDefinition& nep = def_for("Neptun.Smart", "Sprut.device");
    check(r_bool(dispatch(nep, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_valve_group_1", true) &&
          r_bool(dispatch(nep, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "floor_washing_mode", true) &&
          r_bool(dispatch(nep, 0x0006, 2, Report().u8(0x0000, 0x10, 0).span()), "floor_washing_mode", false),
          "Neptun.Smart valve groups / floor washing");
    check(r_str(dispatch(nep, 0x0416, 8, Report().u8(0x6600, 0x20, 1).span()), "type_wire_2",
                "Button (falling edge trigger)") &&
          r_str(dispatch(nep, 0x0416, 8, Report().u8(0x6602, 0x20, 3).span()), "status_wire_2", "Short circuit") &&
          r_bool(dispatch(nep, 0x6604, 5, Report().u8(0x6602, 0x10, 1).span()), "water_leak_zone_1", true) &&
          r_bool(dispatch(nep, 0x0500, 1, {0x09, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}),
                 "water_leak", true), "Neptun.Smart wires / leaks");
    check(r_str(dispatch(nep, 0x0415, 1, Report().u8(0x6610, 0x20, 3).span()), "valve_1_status", "Valve stuck") &&
          r_str(dispatch(nep, 0x0415, 1, Report().u8(0x6604, 0x20, 2).span()), "switch_relay_on_alarm",
                "On second zone alarm") &&
          r_str(dispatch(nep, 0x6600, 1, Report().raw(0x6601, 0x2B, {0x80, 0x25, 0, 0}).span()), "uart_baud_rate", "9600") &&
          r_float(dispatch(nep, 0x0702, 12, Report().raw(0x0000, 0x25, {7, 0, 0, 0, 0, 0}).span()),
                  "summation_delivered_meter_2") == 7, "Neptun.Smart controller / meters");
    check(is_write(encode(nep, "zone_count", str("Dual-zone")), 0x0415, 0x6601, 0x20, 2, 0x6666) &&
          is_write(encode(nep, "uart_baud_rate", str("19200")), 0x6600, 0x6601, 0x2B, 19200, 0x6666),
          "Neptun.Smart controller writes");
    check(is_write(encode(nep, "type", str("Water leak sensor")), 0x0416, 0x6600, 0x20, 0, 0x6666),
          "Neptun.Smart wire type write");
    check(is_write(encode(nep, "floor_washing_mode", flag(true)), 0x0006, 0x0000, 0x10, 1) &&
          is_write(encode(nep, "alarm_duration", num(30)), 0x0415, 0x6609, 0x21, 30, 0x6666), "Neptun.Smart writes");
    // z2m m.onOff (twice): bind + report onOff {0, MAX, 1} on every endpoint with genOnOff (endpoint-0 rows).
    check(configure_is(nep, {{0, 0x0006}, {11, 0x0702}, {12, 0x0702}, {13, 0x0702}, {14, 0x0702}},
                       {{0, 0x0006, 0x0000, 0x10, 0, 65000, 1},
                        {11, 0x0702, 0x0000, 0x25, 5, 3600, 1}, {11, 0x0702, 0x0301, 0x22, 5, 3600, 1},
                        {11, 0x0702, 0x0302, 0x22, 5, 3600, 1}, {12, 0x0702, 0x0000, 0x25, 5, 3600, 1},
                        {12, 0x0702, 0x0301, 0x22, 5, 3600, 1}, {12, 0x0702, 0x0302, 0x22, 5, 3600, 1},
                        {13, 0x0702, 0x0000, 0x25, 5, 3600, 1}, {13, 0x0702, 0x0301, 0x22, 5, 3600, 1},
                        {13, 0x0702, 0x0302, 0x22, 5, 3600, 1}, {14, 0x0702, 0x0000, 0x25, 5, 3600, 1},
                        {14, 0x0702, 0x0301, 0x22, 5, 3600, 1}, {14, 0x0702, 0x0302, 0x22, 5, 3600, 1}}),
          "Neptun.Smart configure");
}
// ── W5-T1 fix round 1 (phase B) ────────────────────────────────────
// A frame decoded without the dispatch assert: false when the decoder refuses it.
bool decode_only(std::uint16_t cluster, const std::vector<std::uint8_t>& bytes, DecodedMessage& msg) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(bytes.data(), bytes.size());
    return decode_frame(raw, {}, msg);
}
// The report-config types both hub encoders accept (zhac-wired-core
// components/esp_zigbee_backend/esp_zb_zcl_frame.h change_width; zhac-components
// components/zigbee_mgr/zcl_commands.cpp zigbee_zcl_configure_report): a row of any other type
// fails, and a mandatory row aborts the whole configure.
bool hub_encodes_report_type(std::uint8_t t) {
    return t == 0x10 || (t >= 0x18 && t <= 0x1F) || t == 0x30 || t == 0x31 || (t >= 0x20 && t <= 0x2F) ||
           t == 0x38 || t == 0x39 || t == 0x3A || (t >= 0xE0 && t <= 0xE2);
}

void w5_t1_fix1() {
    std::printf("W5-T1 fix round 1\n");
    // Guard: every report row in the registry has a type the hub can send.
    unsigned bad = 0;
    for (const PreparedDefinition* d : registries())
        for (std::size_t i = 0; d && i < d->reports_count; ++i)
            if (!hub_encodes_report_type(d->reports[i].attr_type)) {
                std::printf("  %s: report 0x%04X/0x%04X type 0x%02X not hub-encodable\n", d->model,
                            unsigned(d->reports[i].cluster_id), unsigned(d->reports[i].attr_id),
                            unsigned(d->reports[i].attr_type));
                ++bad;
            }
    check(bad == 0, "every report row type is one the hub encoders accept");

    // M1: the decoder's fixed lengths for the time / id / IEEE / key types — the attribute after each decodes.
    struct T { std::uint8_t type; std::uint8_t len; };
    const T kTypes[] = { {0xE0, 4}, {0xE1, 4}, {0xE2, 4}, {0xE8, 2}, {0xE9, 2}, {0xEA, 4}, {0xF0, 8}, {0xF1, 16} };
    for (const T& t : kTypes) {
        std::vector<std::uint8_t> rep{0x18, 0x01, 0x0A, 0x00, 0x00, t.type};
        std::vector<std::uint8_t> rsp{0x18, 0x01, 0x01, 0x00, 0x00, 0x00, t.type};
        for (std::uint8_t i = 0; i < t.len; ++i) { rep.push_back(std::uint8_t(0x11 + i)); rsp.push_back(std::uint8_t(0x11 + i)); }
        rep.insert(rep.end(), {0x01, 0x00, 0x20, 0x07});
        rsp.insert(rsp.end(), {0x01, 0x00, 0x00, 0x20, 0x07});
        DecodedMessage a{}, b{};
        const bool ra = decode_only(0x000A, rep, a), rb = decode_only(0x000A, rsp, b);
        const Value* va = a.payload.find("1");
        const Value* vb = b.payload.find("1");
        char what[64];
        std::snprintf(what, sizeof(what), "decoder type 0x%02X is %u bytes (report + read response)", t.type, t.len);
        check(ra && rb && va && va->type == ValueType::Uint && va->u == 7 && vb && vb->type == ValueType::Uint &&
              vb->u == 7, what);
    }
    {
        std::vector<std::uint8_t> cut{0x18, 0x01, 0x0A, 0x00, 0x00, 0xF1};
        for (int i = 0; i < 10; ++i) cut.push_back(0xAA);   // 10 of the key's 16 bytes
        DecodedMessage m{};
        const bool r = decode_only(0x000A, cut, m);
        check(!r || !m.payload.find("0"), "a truncated security key is not decoded");
    }
    {
        DecodedMessage m{};
        const std::vector<std::uint8_t> arr{0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x20, 0x02, 0x00, 0x05, 0x06,
                                            0x01, 0x00, 0x4C, 0x02, 0x00, 0x41, 0x02, 0xAA, 0xBB, 0x10, 0x01,
                                            0x02, 0x00, 0x20, 0x07};
        const bool r = decode_only(0x000A, arr, m);
        const Value* a = m.payload.find("0");
        const Value* st = m.payload.find("1");
        const Value* after = m.payload.find("2");
        check(r && a && a->type == ValueType::BytesRef && a->bytes.size() == 5 && st &&
              st->type == ValueType::BytesRef && st->bytes.size() == 8 && after && after->u == 7,
              "decoder array / structure lengths");
        DecodedMessage c{};
        const std::vector<std::uint8_t> cut{0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x20, 0x05, 0x00, 0x01};
        check(!decode_only(0x000A, cut, c) || !c.payload.find("0"), "a truncated array is not decoded");
    }
    // Fix round 2, I-A: collections from the radio are bounded (nesting depth, empty elements, counts).
    {
        std::vector<std::uint8_t> deep{0x18, 0x01, 0x0A, 0x00, 0x00, 0x48};
        for (int i = 0; i < 80; ++i) deep.insert(deep.end(), {0x48, 0x01, 0x00});
        deep.insert(deep.end(), {0x20, 0x01, 0x00, 0x07});
        DecodedMessage a{}, b{}, c{}, d{}, e{}, f{};
        check(!decode_only(0x000A, deep, a) || !a.payload.find("0"), "decoder refuses an array nested 80 deep");
        std::vector<std::uint8_t> four{0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x48, 0x01, 0x00, 0x4C, 0x01, 0x00,
                                       0x01, 0x00, 0x48, 0x20, 0x01, 0x00, 0x07};   // array > array > struct > array
        check(decode_only(0x000A, four, b) && b.payload.find("0"), "decoder keeps four levels");
        check(!decode_only(0x000A, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x00, 0xFE, 0xFF}, c) || !c.payload.find("0"),
              "decoder refuses 0xFFFE no-data elements");
        check(!decode_only(0x000A, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x20, 0x10, 0x00, 0x01, 0x02}, d) ||
              !d.payload.find("0"), "decoder refuses a count past the frame");
        check(!decode_only(0x000A, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x4C, 0xFF, 0x00, 0x20, 0x01}, e) ||
              !e.payload.find("0"), "decoder refuses a structure count past the frame");
        check(!decode_only(0x000A, {0x18, 0x01, 0x0A, 0x00, 0x00, 0x48, 0x41, 0x01, 0x00, 0x05, 0x61}, f) ||
              !f.payload.find("0"), "decoder refuses an element cut mid-way");
    }
    // The battery decoder no longer reads batteryAlarmMask (0x0035) as the alarm state.
    const PreparedDefinition& rt = def_for("Router-ZG-807Z-SlD", "Slacky-DIY");
    check(!r_has(dispatch(rt, 0x0001, 1, Report().u8(0x0035, 0x18, 0x01).span()), "battery_low"),
          "batteryAlarmMask 0x0035 is not battery_low");

    // M2: Heiman bits z2m does not name publish "normal".
    const PreparedDefinition& s1 = def_for("S1-M", "HEIMAN");
    const DispatchResult hu = dispatch(s1, 0xFC90, 1, Report(0x120B).u16(0x0002, 0x21, 0x0010).u16(0x0009, 0x19, 0x0040).span());
    check(r_str(hu, "fault_state", "normal") && r_str(hu, "muted", "normal"), "Heiman unknown bits -> normal");
}

// W5-T1 fix round 1 (phase B) — I4: SONOFF TRV-ZBT and Aqara FP400 private protocols.
struct Kept { const char* key; const char* text; };
std::vector<Kept> g_kept;
bool kept_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const Kept& k : g_kept)
        if (std::strcmp(k.key, key) == 0) { std::snprintf(out, cap, "%s", k.text); return true; }
    return false;
}
struct Sent { std::uint8_t ep; std::uint16_t cluster; std::uint8_t cmd; std::vector<std::uint8_t> body;
              std::uint16_t manu; std::uint8_t kind; };   // kind: 'c' command, 'r' read, 'b' bind, 'p' report
std::vector<Sent> g_sent;
bool sent_cmd(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p,
              std::uint8_t n, std::uint8_t, std::uint16_t manu, std::uint8_t) {
    g_sent.push_back({ep, cl, cmd, {p, p + n}, manu, 'c'}); return true; }
bool sent_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n,
               std::uint16_t manu) { g_sent.push_back({ep, cl, 0, {ids, ids + 2 * n}, manu, 'r'}); return true; }
bool sent_bind(std::uint16_t, std::uint8_t ep, std::uint16_t cl) { g_sent.push_back({ep, cl, 0, {}, 0, 'b'}); return true; }
bool sent_report(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint8_t type,
                 std::uint16_t mn, std::uint16_t mx, std::uint32_t ch, std::uint16_t manu) {
    g_sent.push_back({ep, cl, 0, {std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type, std::uint8_t(mn & 0xFF),
                                  std::uint8_t(mn >> 8), std::uint8_t(mx & 0xFF), std::uint8_t(mx >> 8),
                                  std::uint8_t(ch)}, manu, 'p'});
    return true;
}
RuntimeStore<4> g_fix_store;
WallClockFn g_wall_clock = nullptr;   // the host clock a test sets (test_ctx() hands out a fresh context per call)
std::uint8_t g_tz_endpoint = 0;       // the endpoint the hub's sender names for a labelled key
RuntimeContext& fix_ctx() {
    RuntimeContext& ctx = test_ctx();
    ctx.wall_clock = g_wall_clock;
    ctx.tz_endpoint = g_tz_endpoint;
    ctx.state_text = kept_text;
    ctx.configure_cmd = sent_cmd;
    ctx.configure_read = sent_read;
    ctx.configure_bind = sent_bind;
    ctx.configure_report = sent_report;
    ctx.store = &g_fix_store;
    ctx.store_get = &RuntimeStore<4>::get;
    ctx.device_index = 1;
    return ctx;
}
Encoded encode_kept(const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    RuntimeContext& ctx = fix_ctx();
    std::uint8_t buf[64] = {};   // the hub's frame buffer
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || (c->key && std::strcmp(c->key, key) != 0)) continue;
        std::size_t n = 0;
        if (c->fn(key, v, *c, def, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n) && n) {
            e.ok = true; e.cluster = c->cluster_id; e.endpoint = c->endpoint;
            e.frame.assign(buf, buf + n);
            return e;
        }
    }
    return e;
}
DispatchResult dispatch_kept(const PreparedDefinition& def, std::uint16_t cluster_id, std::uint8_t src_ep,
                             const std::vector<std::uint8_t>& bytes) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster_id; raw.src_endpoint = src_ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(bytes.data(), bytes.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) return DispatchResult{};
    return dispatch_from_zigbee(msg, {}, def, raw, fix_ctx());
}
bool frame_is(const Encoded& e, std::uint16_t cluster, std::initializer_list<std::uint8_t> want) {
    // The whole frame with the sequence number (always 0 from the library) included.
    return e.ok && e.cluster == cluster && e.frame.size() == want.size() && std::equal(want.begin(), want.end(), e.frame.begin());
}

void w5_t1_fix1_trv() {
    std::printf("W5-T1 fix round 1: TRV-ZBT\n");
    const PreparedDefinition& trv = def_for("TRV-ZBT", "SONOFF");
    check(all_exposed(trv, {{"occupied_heating_setpoint", SS}, {"local_temperature", S},
        {"local_temperature_calibration", SS}, {"system_mode", SS}, {"running_state", S}, {"battery", S},
        {"fault_status", S}, {"screen_direction", SS}, {"child_lock", SS}, {"open_window", SS},
        {"frost_protection_temperature", SS}, {"temperature_sensor_select", SS}, {"external_temperature_input", SS},
        {"idle_steps", S}, {"closing_steps", S}, {"valve_opening_limit_voltage", S}, {"valve_closing_limit_voltage", S},
        {"valve_motor_running_voltage", S}, {"heating_valve_position", SS}, {"idle_valve_position", SS},
        {"temperature_accuracy", SS}, {"smart_temperature_control", SS}, {"temporary_mode_mode", SS},
        {"temporary_mode_duration", SS}, {"temporary_mode_target_temperature", SS}, {"low_battery_valve_state", SS},
        {"schedule_active_group", SS}, {"schedule_group_to_edit", SS}, {"weekly_schedule_sunday", SS},
        {"weekly_schedule_monday", SS}, {"weekly_schedule_tuesday", SS}, {"weekly_schedule_wednesday", SS},
        {"weekly_schedule_thursday", SS}, {"weekly_schedule_friday", SS}, {"weekly_schedule_saturday", SS},
        {"remote_temperature_linkage", SS}, {"remote_setpoint_temperature", SS}, {"open_window_detected", S},
        {"heat_percentage_hour", S}, {"valve_travel_calibration", SS}, {"motor_travel_calibration_status", S},
        {"bluetooth_pairing", W}, {"bluetooth_pairing_status", S}}), "TRV-ZBT exposes (all but the history)");

    // Temporary mode: the report with the kept state; a set writes time, temperature, mode in one frame.
    g_kept = {};
    const DispatchResult tm = dispatch_kept(trv, 0xFC11, 1, Report().u8(0x6014, 0x20, 1)
        .raw(0x6015, 0x23, {0x08, 0x07, 0, 0}).u16(0x6016, 0x29, 2150).v);
    check(r_str(tm, "temporary_mode_mode", "timer") && approx(r_float(tm, "temporary_mode_duration"), 30) &&
          approx(r_float(tm, "temporary_mode_target_temperature"), 21.5f), "TRV-ZBT temporary mode report");
    g_kept = {{"temporary_mode_mode", "boost"}};
    const DispatchResult tb = dispatch_kept(trv, 0xFC11, 1, Report().raw(0x6015, 0x23, {0x20, 0x1C, 0, 0}).v);
    check(r_str(tb, "temporary_mode_mode", "boost") && approx(r_float(tb, "temporary_mode_duration"), 120) &&
          approx(r_float(tb, "temporary_mode_target_temperature"), 30), "TRV-ZBT boost report keeps 30 °C");
    g_kept = {};
    check(frame_is(encode_kept(trv, "temporary_mode_mode", str("timer")), 0xFC11,
                   {0x10, 0, 0x02, 0x15, 0x60, 0x23, 0x2C, 0x01, 0, 0, 0x16, 0x60, 0x29, 0xB8, 0x0B, 0x14, 0x60, 0x20, 0x01}),
          "TRV-ZBT timer: time, temperature, mode in one write");
    g_kept = {{"temporary_mode_mode", "boost"}, {"temporary_mode_duration", "600"}};
    check(frame_is(encode_kept(trv, "temporary_mode_target_temperature", real(22)), 0xFC11,
                   {0x10, 0, 0x02, 0x15, 0x60, 0x23, 0x30, 0x2A, 0, 0, 0x16, 0x60, 0x29, 0xB8, 0x0B, 0x14, 0x60, 0x20, 0x00}),
          "TRV-ZBT boost: at most 180 min, 30 °C");
    g_kept = {};
    check(is_write(encode_kept(trv, "temporary_mode_mode", str("disabled")), 0xFC11, 0x6014, 0x20, 0xFF) &&
          !encode_kept(trv, "temporary_mode_duration", num(1441)).ok, "TRV-ZBT temporary mode off / range");

    // Weekly schedule.
    check(is_cmd(encode_kept(trv, "weekly_schedule_monday", str("06:00/21 00:00/18")), 0xFC11, 0x13,
                 {0x01, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x00, 0x08, 0x07, 0x68, 0x01, 0x34, 0x08}),
          "TRV-ZBT schedule write (sorted, group 1)");
    g_kept = {{"schedule_group_to_edit", "3"}};
    check(is_cmd(encode_kept(trv, "weekly_schedule_sunday", str("00:00/20.5")), 0xFC11, 0x13,
                 {0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, 0x00, 0x02, 0x08}), "TRV-ZBT schedule write (group 3)");
    g_kept = {};
    check(!encode_kept(trv, "weekly_schedule_monday", str("01:00/20")).ok &&
          !encode_kept(trv, "weekly_schedule_monday", str("00:00/31")).ok &&
          !encode_kept(trv, "weekly_schedule_monday", str("00:00/20 24:00/20")).ok, "TRV-ZBT bad schedules refused");
    check(is_cmd(encode_kept(trv, "schedule_group_to_edit", str("3")), 0xFC11, 0x13, {0x01, 0x00, 0x02}) &&
          is_write(encode_kept(trv, "schedule_active_group", str("2")), 0xFC11, 0x601D, 0x20, 1),
          "TRV-ZBT schedule group select / activate");
    std::vector<std::uint8_t> rsp{0x19, 0x01, 0x13, 0x01, 0x00, 0x00, 0x02, 0x22, 0x01,
                                  0x68, 0x01, 0x34, 0x08, 0x00, 0x00, 0x08, 0x07};
    const DispatchResult sr = dispatch_kept(trv, 0xFC11, 1, rsp);
    check(r_str(sr, "weekly_schedule_monday", "00:00/18 06:00/21") &&
          r_str(sr, "weekly_schedule_friday", "00:00/18 06:00/21") && r_str(sr, "schedule_group_to_edit", "1") &&
          !r_has(sr, "weekly_schedule_sunday"), "TRV-ZBT schedule read response");
    g_kept = {{"schedule_group_to_edit", "2"}};
    check(!r_has(dispatch_kept(trv, 0xFC11, 1, rsp), "weekly_schedule_monday"), "TRV-ZBT other group not mirrored");
    g_kept = {};
    g_sent.clear();
    const std::vector<std::uint8_t> active{0x18, 0x01, 0x01, 0x1D, 0x60, 0x00, 0x20, 0x02};   // read response, group 3
    const DispatchResult ag = dispatch_kept(trv, 0xFC11, 1, active);
    check(r_str(ag, "schedule_active_group", "3") && r_str(ag, "schedule_group_to_edit", "3") && g_sent.empty(),
          "TRV-ZBT active group read outside configure asks for nothing (m5)");
    // At configure (trvzbtReadScheduleOnConfigure): a Callback step marks the read, its answer asks once.
    bool marked = false;
    for (std::size_t i = 0; i < trv.config_steps_count; ++i)
        if (trv.config_steps[i].op == ConfigStepOp::Callback && trv.config_callbacks &&
            trv.config_steps[i].cmd_id < trv.config_callbacks_count)
            marked = trv.config_callbacks[trv.config_steps[i].cmd_id](0, 1, fix_ctx());
    dispatch_kept(trv, 0xFC11, 1, active);
    dispatch_kept(trv, 0xFC11, 1, active);
    check(marked && g_sent.size() == 1 && g_sent[0].cmd == 0x13 &&
          g_sent[0].body == std::vector<std::uint8_t>{0x01, 0x00, 0x02}, "TRV-ZBT configure asks for the schedule once");

    // Remote temperature linkage + open window (ZCL arrays).
    const DispatchResult rl = dispatch_kept(trv, 0xFC11, 1, Report().raw(0x601E, 0x48,
        {0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x01, 0xD0, 0x07}).v);
    check(r_bool(rl, "remote_temperature_linkage", true) && approx(r_float(rl, "remote_setpoint_temperature"), 20),
          "TRV-ZBT remote linkage report");
    check(r_bool(dispatch_kept(trv, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x20, 0x03, 0x00, 0x00, 0x01, 0x01}).v),
                 "open_window_detected", true) &&
          !r_has(dispatch_kept(trv, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x20, 0x03, 0x00, 0x01, 0x01, 0x01}).v),
                 "open_window_detected"), "TRV-ZBT open window detected");
    g_kept = {{"remote_setpoint_temperature", "21.5"}};
    check(frame_is(encode_kept(trv, "remote_temperature_linkage", str("OFF")), 0xFC11,
                   {0x10, 0, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x00, 0x66, 0x08}),
          "TRV-ZBT linkage OFF");
    g_kept = {{"remote_temperature_linkage", "1"}};
    check(frame_is(encode_kept(trv, "remote_setpoint_temperature", real(19)), 0xFC11,
                   {0x10, 0, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x01, 0x6C, 0x07}),
          "TRV-ZBT remote setpoint with linkage on");
    // z2m sends nothing for ON and for a setpoint while unlinked (state only); the hub has no frame-less write.
    g_kept = {{"remote_setpoint_temperature", "21.5"}};
    check(!encode_kept(trv, "remote_temperature_linkage", str("ON")).ok, "TRV-ZBT linkage ON sends nothing (m4)");
    g_kept = {{"remote_temperature_linkage", "0"}};
    check(!encode_kept(trv, "remote_setpoint_temperature", real(19)).ok, "TRV-ZBT setpoint while unlinked sends nothing");
    g_kept = {};
    check(!encode_kept(trv, "remote_setpoint_temperature", real(19)).ok, "TRV-ZBT setpoint, linkage unknown: nothing");

    // Bluetooth pairing.
    check(is_cmd(encode_kept(trv, "bluetooth_pairing", str("stop")), 0xFC11, 0x10, {0x03, 0x01, 0x02}) &&
          !encode_kept(trv, "bluetooth_pairing", str("x")).ok, "TRV-ZBT bluetooth pairing");
    check(r_str(dispatch_kept(trv, 0xFC11, 1, {0x19, 0x01, 0x10, 0x03, 0x00}), "bluetooth_pairing_status", "success") &&
          r_str(dispatch_kept(trv, 0xFC11, 1, {0x09, 0x01, 0x10, 0x03, 0x05}), "bluetooth_pairing_status", "fail"),
          "TRV-ZBT bluetooth pairing status");
    check(has_read(trv, 0xFC11, {0x6014, 0x6015, 0x6016, 0x601D, 0x601E}) && has_read(trv, 0x0001, {0x0021}),
          "TRV-ZBT configure reads");
}

void w5_t1_fix1_fp400() {
    std::printf("W5-T1 fix round 1: FP400\n");
    constexpr std::uint16_t L = 0x115F;
    const PreparedDefinition& fp = def_for("lumi.models.4447_8295", "Aqara");
#define FPZ(base, a) {base "_3", a}, {base "_4", a}, {base "_5", a}, {base "_6", a}, {base "_7", a}, {base "_8", a}, \
    {base "_9", a}, {base "_10", a}
    check(all_exposed(fp, {{"occupancy_1", S}, {"illuminance_2", S}, {"installation_mode", SS},
        {"side_installation", SS}, {"installation_height", SS}, {"human_count_enabled", SS}, {"ai_high_precision", SS},
        {"ai_adaptive_sensitivity", SS}, {"ai_entry_exit_recognition", SS}, {"ai_interference_recognition", SS},
        {"coordinate_reverse", SS}, {"detection_direction", SS}, {"proximity_distance", SS},
        {"presence_sensitivity", SS}, {"absence_timeout", SS}, {"installation_status", S}, {"installation_angle", S},
        {"installation_height_min", S}, {"installation_height_max", S}, {"human_count", S}, {"activity_state", S},
        {"minimum", S}, {"maximum", S}, {"default", S}, {"entry_exit_mask_hex", SS}, {"interference_mask_hex", SS},
        {"edge_mask_hex", SS}, {"spatial_learning", W}, {"native_zones", S}, {"native_zone", W}, {"native_zone_remove", W},
        FPZ("zone_id", S), FPZ("occupancy", S), FPZ("human_count", S), FPZ("presence_sensitivity", SS),
        FPZ("absence_timeout", SS)}), "FP400 exposes (all but targets / identify)");
#undef FPZ
    // Settings (endpoint 1 only).
    std::vector<std::uint8_t> mask{0x41, 40};
    for (int i = 0; i < 40; ++i) mask.push_back(std::uint8_t(i == 0 ? 0xAB : 0));
    Report set(L);
    set.u8(0x0000, 0x30, 2).u8(0x0023, 0x10, 1).u16(0x0004, 0x21, 2400).u8(0x0007, 0x30, 5).u8(0x002E, 0x30, 1);
    set.v.insert(set.v.end(), {0x12, 0x00});
    set.v.insert(set.v.end(), mask.begin(), mask.end());
    const DispatchResult st = dispatch_kept(fp, 0xFC0A, 1, set.v);
    check(r_str(st, "installation_mode", "ceiling") && r_bool(st, "human_count_enabled", true) &&
          r_float(st, "installation_height") == 2400 && r_str(st, "installation_status", "top_facing_down") &&
          r_str(st, "detection_direction", "left_right") &&
          r_str(st, "entry_exit_mask_hex", "ab000000000000000000000000000000000000000000000000000000000000000000000000000000"),
          "FP400 settings");
    check(!r_has(dispatch_kept(fp, 0xFC0A, 3, Report(L).u8(0x0000, 0x30, 2).v), "installation_mode") &&
          !r_has(dispatch_kept(fp, 0xFC0A, 3, Report(L).u8(0x0000, 0x30, 2).v), "installation_mode_3"),
          "FP400 settings from the room only");
    check(is_write(encode_kept(fp, "installation_mode", str("wall")), 0xFC0A, 0x0000, 0x30, 1, L) &&
          is_write(encode_kept(fp, "ai_high_precision", str("ON")), 0xFC0A, 0x0029, 0x10, 1, L) &&
          is_write(encode_kept(fp, "installation_height", num(2600)), 0xFC0A, 0x0004, 0x21, 2600, L) &&
          is_write(encode_kept(fp, "presence_sensitivity", str("high")), 0x0080, 0x0000, 0x20, 2) &&
          is_write(encode_kept(fp, "absence_timeout", num(30)), 0x0406, 0x0003, 0x21, 30), "FP400 setting writes");
    const std::string hex = "ff" + std::string(78, '0');
    const Encoded mw = encode_kept(fp, "edge_mask_hex", str(hex.c_str()));
    check(mw.ok && mw.cluster == 0xFC0A && mw.endpoint == 1 && mw.frame.size() == 9 + 40 && mw.frame[0] == 0x14 &&
          mw.frame[4] == 0x02 && mw.frame[5] == 0x14 && mw.frame[7] == 0x41 && mw.frame[8] == 40 && mw.frame[9] == 0xFF,
          "FP400 mask write");
    check(!encode_kept(fp, "edge_mask_hex", str("ff")).ok, "FP400 short mask refused");
    check(frame_is(encode_kept(fp, "spatial_learning", str("start")), 0xFC0A, {0x05, 0x5F, 0x11, 0, 0x03}) &&
          frame_is(encode_kept(fp, "native_zone_remove", num(3)), 0xFC0A, {0x15, 0x5F, 0x11, 0, 0x08, 0x03}),
          "FP400 learning / zone remove");
    // Diagnostics, room and zone values.
    const DispatchResult dg = dispatch_kept(fp, 0xFC0B, 1, Report(L).u16(0x0002, 0x21, 2).v);
    check(r_float(dg, "human_count") == 2, "FP400 room human_count");
    check(r_str(dispatch_kept(fp, 0xFC0C, 1, Report(L).u8(0x0007, 0x30, 2).v), "activity_state", "still"),
          "FP400 activity_state");
    const DispatchResult zn = dispatch_kept(fp, 0xFC0B, 6, Report(L).u8(0x0001, 0x20, 2).u16(0x0002, 0x21, 1).v);
    check(r_float(zn, "zone_id_6") == 2 && r_float(zn, "human_count_6") == 1, "FP400 zone id / people");
    check(r_str(dispatch_kept(fp, 0x0080, 8, Report().u8(0x0000, 0x20, 1).v), "presence_sensitivity_8", "medium") &&
          r_float(dispatch_kept(fp, 0x0406, 5, Report().u16(0x0003, 0x21, 45).v), "absence_timeout_5") == 45,
          "FP400 zone sensitivity / timeout");
    const DispatchResult bd = dispatch_kept(fp, 0x0406, 1, Report().raw(0x0004, 0x4C,
        {0x03, 0x00, 0x21, 0x0A, 0x00, 0x21, 0x2C, 0x01, 0x21, 0x1E, 0x00}).v);
    check(r_float(bd, "minimum") == 10 && r_float(bd, "maximum") == 300 && r_float(bd, "default") == 30,
          "FP400 absence_timeout_bounds");
    // 0x8A attribute-sync frames.
    check(r_bool(dispatch_kept(fp, 0x0406, 4, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x00, 0x00, 0x18, 0x01}), "occupancy_4", true) &&
          r_bool(dispatch_kept(fp, 0x0406, 1, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x00, 0x00, 0x18, 0x01}), "occupancy_1", true) &&
          r_float(dispatch_kept(fp, 0xFC0B, 1, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x02, 0x00, 0x21, 0x03, 0x00}), "human_count") == 3 &&
          r_str(dispatch_kept(fp, 0xFC0C, 1, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x07, 0x00, 0x30, 0x01}), "activity_state", "active") &&
          r_has(dispatch_kept(fp, 0x0400, 2, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x00, 0x00, 0x21, 0x31, 0x75}), "illuminance_2"),
          "FP400 attribute-sync frames");
    check(!r_has(dispatch_kept(fp, 0x0406, 4, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x00, 0x00, 0x20, 0x01}), "occupancy_4") &&
          !r_has(dispatch_kept(fp, 0x0406, 4, {0x1C, 0x5F, 0x11, 0x01, 0x8A, 0x00, 0x00, 0x18, 0x01, 0x05, 0x00, 0x20, 0x01}),
                 "occupancy_4"), "FP400 sync frame with an unknown record ignored");
    // Zone discovery: childEndpointList; the next fp400_zones call shares the reporting entries (C10 phase B fix 1:
    // nothing is sent from the receive path).
    g_sent.clear();
    g_fix_store = {};   // the shared / listed zones live in the runtime store (C10 phase B)
    dispatch_kept(fp, 0xFC0B, 1, {0x1C, 0x5F, 0x11, 0x01, 0x01, 0x00, 0x00, 0x00, 0x48, 0x20, 0x02, 0x00, 0x03, 0x05});
    check(g_sent.empty(), "FP400 childEndpointList answer: nothing sent from the receive path");
    fp.config_callbacks[2](0, 1, fix_ctx());   // fp400_zones
    bool bound3 = false, rep5 = false;
    for (const Sent& s : g_sent) {
        bound3 |= s.kind == 'b' && s.ep == 3 && s.cluster == 0x0406;
        rep5 |= s.kind == 'p' && s.ep == 5 && s.cluster == 0x0406 && s.body[2] == 0x18 && s.body[5] == 0x10 && s.body[6] == 0x0E;
    }
    check(bound3 && rep5 && g_sent.size() == 5 && g_sent[4].kind == 'r' && g_sent[4].cluster == 0xFC0A,
          "FP400 zone endpoints bound and reported, then the zone list read");
    // Native zones: updateZone first, as z2m (the append after a refusal: test_reply_path.cpp, C9).
    const std::string zone = std::string("{\"zone_id\":2,\"mask_hex\":\"") + hex + "\",\"enabled\":false}";
    const Encoded zu = encode_kept(fp, "native_zone", str(zone.c_str()));
    check(zu.ok && zu.frame.size() == 5 + 50 && zu.frame[0] == 0x15 && zu.frame[4] == 0x06 && zu.frame[5] == 0x04 &&
          zu.frame[7] == 0x20 && zu.frame[8] == 2 && zu.frame[9] == 0x30 && zu.frame[11] == 0x41 && zu.frame[12] == 40 &&
          zu.frame[13] == 0xFF && zu.frame[53] == 0x10 && zu.frame[54] == 0, "FP400 native_zone sends updateZone");
    check(!encode_kept(fp, "native_zone", str("{\"zone_id\":9,\"mask_hex\":\"00\"}")).ok, "FP400 bad zone refused");
    g_sent.clear();
    dispatch_kept(fp, 0xFC0A, 1, {0x1D, 0x5F, 0x11, 0x01, 0x07, 0x00});   // updateZoneResponse success
    check(g_sent.size() == 1 && g_sent[0].kind == 'r' && g_sent[0].cluster == 0xFC0A && g_sent[0].manu == L,
          "FP400 zone list read after a change");
    // Configure.
    check(configure_is(fp, {{1, 0x0406}, {2, 0x0400}},
                       {{1, 0x0406, 0x0000, 0x18, 0, 3600, 0}, {2, 0x0400, 0x0000, 0x21, 10, 3600, 5}}) &&
          has_read(fp, 0xFC0B, {0x0000}, L) && has_read(fp, 0xFC0B, {0x0002}, L) && has_read(fp, 0xFC0C, {0x0007}, L) &&
          has_read(fp, 0x0080, {0x0000}), "FP400 configure");
    bool wrote = false;
    for (std::size_t i = 0; i < fp.config_steps_count; ++i)
        wrote |= fp.config_steps[i].op == ConfigStepOp::Write && fp.config_steps[i].cluster_id == 0xFCC0 &&
                 fp.config_steps[i].manu_code == L;
    check(wrote, "FP400 pairing write 0xFCC0/0x00A0");
}


// W5-T2 fix round 1 (I3): eWeLink commands, TP-WGZBA structures, SNZB-09P siren, TRV-ZBL = TRV-ZBT protocol.
void w5_t2_fix1() {
    std::printf("W5-T2 fix round 1\n");
    const PreparedDefinition& basic = def_for("BASIC-ZB1GSP", "SONOFF");
    // inching_control_set (one object since W6-T7c3): protocolData 0x01 (code 0x1286) [01 17 07 80 mode ch time_lo
    // time_hi 00 00 xor]; w6_t7c3_sonoff_composites checks the object forms.
    g_kept = {};
    check(frame_is(encode_kept(basic, "inching_control_set", str("{\"inching_time\":10}")), 0xFC11,
                   {0x05, 0x86, 0x12, 0x00, 0x01, 0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x14, 0x00, 0x00, 0x00, 0x04}),
          "BASIC-ZB1GSP inching time (enabled, mode ON by default)");
    g_kept = {{"inching_control_set", "{\"inching_control\":\"DISABLE\",\"inching_time\":10}"}};
    check(frame_is(encode_kept(basic, "inching_control_set", str("{\"inching_mode\":\"OFF\"}")), 0xFC11,
                   {0x05, 0x86, 0x12, 0x00, 0x01, 0x01, 0x17, 0x07, 0x80, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x85}),
          "BASIC-ZB1GSP inching mode with kept control / time");
    g_kept = {};
    check(!encode_kept(basic, "inching_control_set", str("{\"inching_time\":3600}")).ok &&
          encode_kept(def_for("MINI-ZB1GSP", "SONOFF"), "inching_control_set", str("{\"inching_time\":3600}")).ok &&
          frame_is(encode_kept(basic, "clear_history", str("clear")), 0xFC11, {0x01, 0x00, 0x0C, 0x02, 0x01, 0x00}) &&
          !encode_kept(basic, "clear_history", str("x")).ok, "inching ranges / clear_history");
    // SNZB-06P24 spatial learning.
    const PreparedDefinition& p24 = def_for("SNZB-06P24", "SONOFF");
    const Encoded sl = encode_kept(p24, "spatial_learning", str("start_learning"));
    check(sl.ok && sl.cluster == 0xFC11 && sl.frame.size() == 12 && sl.frame[0] == 0x01 && sl.frame[2] == 0x04 &&
          sl.frame[3] == 0x00 && !encode_kept(p24, "spatial_learning", str("stop")).ok, "SNZB-06P24 spatial learning");
    check(r_str(dispatch_kept(p24, 0xFC11, 1, {0x09, 0x01, 0x04, 0x02, 1, 2, 3, 4, 5, 6, 7, 8, 0x00, 0x00}),
                "spatial_learning_state", "Clear") &&
          r_str(dispatch_kept(p24, 0xFC11, 1, {0x09, 0x01, 0x04, 0x02, 1, 2, 3, 4, 5, 6, 7, 8, 0x01, 0x03}),
                "spatial_learning_state", "Failed") &&
          r_str(dispatch_kept(p24, 0xFC11, 1, {0x09, 0x01, 0x04, 0x01, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8}),
                "spatial_learning_state", "Learning"), "SNZB-06P24 spatial learning state");
    // SNZB-09P siren_on: alertCommand 0x0F [0] = on, [1] = off; alarmStatus / alert events report it.
    const PreparedDefinition& siren = def_for("SNZB-09P", "SONOFF");
    check(frame_is(encode_kept(siren, "siren_on", str("ON")), 0xFC11, {0x11, 0x00, 0x0F, 0x00}) &&
          frame_is(encode_kept(siren, "siren_on", flag(false)), 0xFC11, {0x11, 0x00, 0x0F, 0x01}) &&
          r_bool(dispatch_kept(siren, 0xFC11, 1, Report().u8(0x202E, 0x20, 2).v), "siren_on", true) &&
          r_bool(dispatch_kept(siren, 0xFC11, 1, {0x09, 0x01, 0x0F, 0x04, 0x00}), "siren_on", false),
          "SNZB-09P siren_on");
    // TP-WGZBA: hysteresis and periods (ZCL structures), open window, factory reset.
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    const DispatchResult hy = dispatch_kept(panel, 0xFC11, 1,
        Report().raw(0x601F, 0x4C, {0x02, 0x00, 0x29, 0x38, 0xFF, 0x29, 0xC8, 0x00}).v);
    check(approx(r_float(hy, "hysteresis_low"), -2.0f) && approx(r_float(hy, "hysteresis_high"), 2.0f),
          "TP-WGZBA hysteresis report");
    g_kept = {};
    check(frame_is(encode_kept(panel, "hysteresis_low", real(-1.4f)), 0xFC11,
                   {0x10, 0x00, 0x02, 0x1F, 0x60, 0x4C, 0x02, 0x00, 0x29, 0x74, 0xFF, 0x29, 0xC8, 0x00}) &&
          !encode_kept(panel, "hysteresis_low", real(0.2f)).ok && !encode_kept(panel, "hysteresis_high", real(3)).ok,
          "TP-WGZBA hysteresis write (other from default 2)");
    g_kept = {{"hysteresis_low", "-1"}};
    check(frame_is(encode_kept(panel, "hysteresis_high", real(1.2f)), 0xFC11,
                   {0x10, 0x00, 0x02, 0x1F, 0x60, 0x4C, 0x02, 0x00, 0x29, 0x9C, 0xFF, 0x29, 0x78, 0x00}),
          "TP-WGZBA hysteresis write (other kept)");
    g_kept = {};
    check(r_str(dispatch_kept(panel, 0xFC11, 1,
                              Report().raw(0x6022, 0x4C, {0x02, 0x00, 0x21, 0x68, 0x01, 0x21, 0xE0, 0x01}).v),
                "radar_do_not_disturb_period", "06:00-08:00") &&
          frame_is(encode_kept(panel, "night_mode_period", str("22:30-07:15")), 0xFC11,
                   {0x10, 0x00, 0x02, 0x27, 0x60, 0x4C, 0x02, 0x00, 0x21, 0x46, 0x05, 0x21, 0xB3, 0x01}) &&
          !encode_kept(panel, "night_mode_period", str("25:00-01:00")).ok, "TP-WGZBA periods");
    check(r_bool(dispatch_kept(panel, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x20, 0x03, 0x00, 0x00, 0x01, 0x01}).v),
                 "open_window_detected", true) &&
          frame_is(encode_kept(panel, "factory_reset", str("reset")), 0x0000, {0x11, 0x00, 0x00}),
          "TP-WGZBA open window / factory reset");
    // TRV-ZBL runs TRV-ZBT's temporary mode, schedule and linkage converters.
    const PreparedDefinition& zbl = def_for("TRV-ZBL", "SONOFF");
    check(frame_is(encode_kept(zbl, "temporary_mode_mode", str("timer")), 0xFC11,
                   {0x10, 0, 0x02, 0x15, 0x60, 0x23, 0x2C, 0x01, 0, 0, 0x16, 0x60, 0x29, 0xB8, 0x0B, 0x14, 0x60, 0x20, 0x01}) &&
          is_cmd(encode_kept(zbl, "weekly_schedule_monday", str("06:00/21 00:00/18")), 0xFC11, 0x13,
                 {0x01, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x00, 0x08, 0x07, 0x68, 0x01, 0x34, 0x08}) &&
          r_bool(dispatch_kept(zbl, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x20, 0x03, 0x00, 0x00, 0x01, 0x01}).v),
                 "open_window_detected", true), "TRV-ZBL temporary mode / schedule / open window");
}

// W5-T2 fix round 2.
std::uint32_t g_now_ms = 0;
void w5_t2_fix2() {
    std::printf("W5-T2 fix round 2\n");
    // TRV-ZBL asks for its weekly schedule at configure, as TRV-ZBT (trvzbtReadScheduleOnConfigure).
    const PreparedDefinition& zbl = def_for("TRV-ZBL", "SONOFF");
    bool callback_before_read = false;
    for (std::size_t i = 0; i + 1 < zbl.config_steps_count; ++i) {
        const ConfigStep& c = zbl.config_steps[i];
        const ConfigStep& r = zbl.config_steps[i + 1];
        if (c.op != ConfigStepOp::Callback || r.op != ConfigStepOp::Read || !zbl.config_callbacks ||
            c.cmd_id >= zbl.config_callbacks_count) continue;
        for (std::size_t k = 0; k + 1 < r.payload_len; k += 2)
            if (r.payload[k] == 0x1D && r.payload[k + 1] == 0x60)
                callback_before_read = zbl.config_callbacks[c.cmd_id](0, 1, fix_ctx());
    }
    g_kept = {};
    g_sent.clear();
    const std::vector<std::uint8_t> active{0x18, 0x01, 0x01, 0x1D, 0x60, 0x00, 0x20, 0x01};   // group 2
    dispatch_kept(zbl, 0xFC11, 1, active);
    dispatch_kept(zbl, 0xFC11, 1, active);
    check(callback_before_read && g_sent.size() == 1 && g_sent[0].cmd == 0x13 &&
          g_sent[0].body == std::vector<std::uint8_t>{0x01, 0x00, 0x01}, "TRV-ZBL configure asks for the schedule once");
    // An empty array (count 0) of any element type, 0x00 included, is a whole attribute: the next one decodes.
    check(r_bool(dispatch_kept(zbl, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x00, 0x00, 0x00}).u8(0x0000, 0x10, 1).v),
                 "child_lock", true) &&
          r_bool(dispatch_kept(zbl, 0xFC11, 1, Report().raw(0x6030, 0x48, {0x42, 0x00, 0x00}).u8(0x0000, 0x10, 0).v),
                 "child_lock", false), "empty arrays do not drop the frame");
    // Sunricher KR12-Z4 on / off: the group copy only, the first frame of a burst (300 ms) publishes on_<ep> /
    // off_<ep> with action_group; power_on / power_off need the burst's size after the window (a timer: hub limit).
    const PreparedDefinition& kr = def_for("HK-ZRC-K12&RS-TL", "Sunricher");
    auto press = [&kr](std::uint8_t ep, std::vector<std::uint8_t> bytes, std::uint16_t group) {
        InboundApsFrame raw{};
        raw.cluster_id = 0x0006; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.group_id = group;
        raw.data = std::span<const std::uint8_t>(bytes.data(), bytes.size());
        DecodedMessage msg{};
        if (!decode_frame(raw, {}, msg)) return DispatchResult{};
        RuntimeContext& ctx = fix_ctx();
        ctx.now_ms = [] { return g_now_ms; };
        return dispatch_from_zigbee(msg, {}, kr, raw, ctx);
    };
    g_now_ms = 1000;
    const DispatchResult k1 = press(2, {0x01, 0x20, 0x01}, 354);
    g_now_ms = 1050;
    const DispatchResult k2 = press(3, {0x01, 0x21, 0x01}, 354);
    const DispatchResult k3 = press(2, {0x01, 0x22, 0x01}, 0);
    g_now_ms = 2000;
    const DispatchResult k4 = press(1, {0x01, 0x23, 0x00}, 353);
    check(r_str(k1, "action", "on_2") && r_float(k1, "action_group") == 354 && !r_has(k2, "action") &&
          !r_has(k3, "action") && r_str(k4, "action", "off_1"), "KR12-Z4 on / off: first group copy of a burst");
    fix_ctx().now_ms = nullptr;
    // TP-WGZBA temporary mode (setTemporaryMode 0x11) and remote temperature source (0x601E array).
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    g_kept = {};
    check(frame_is(encode_kept(panel, "temporary_mode_mode", str("timer")), 0xFC11,
                   {0x11, 0x00, 0x11, 0x02, 0x2C, 0x01, 0x00, 0x00, 0xB8, 0x0B}) &&
          frame_is(encode_kept(panel, "temporary_mode_mode", str("disabled")), 0xFC11,
                   {0x11, 0x00, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00}), "TP-WGZBA temporary mode command");
    g_kept = {{"temporary_mode_mode", "boost"}, {"temporary_mode_duration", "600"}};
    check(frame_is(encode_kept(panel, "temporary_mode_target_temperature", real(22)), 0xFC11,
                   {0x11, 0x00, 0x11, 0x01, 0x30, 0x2A, 0x00, 0x00, 0xB8, 0x0B}), "TP-WGZBA boost: 180 min, 30 °C");
    g_kept = {{"temporary_mode_mode", "disabled"}};
    check(!encode_kept(panel, "temporary_mode_duration", num(30)).ok, "TP-WGZBA: duration while disabled is state only");
    g_kept = {};
    check(r_str(dispatch_kept(panel, 0xFC11, 1, {0x09, 0x01, 0x11, 0x00, 0x02, 0, 0, 0, 0}), "temporary_mode_mode",
                "timer") &&
          !r_has(dispatch_kept(panel, 0xFC11, 1, {0x09, 0x01, 0x11, 0x01, 0x02, 0, 0, 0, 0}), "temporary_mode_mode") &&
          r_str(dispatch_kept(panel, 0xFC11, 1, Report().u8(0x6014, 0x20, 0).v), "temporary_mode_mode", "boost"),
          "TP-WGZBA temporary mode answer / report");
    const DispatchResult rs = dispatch_kept(panel, 0xFC11, 1, Report().raw(0x601E, 0x48,
        {0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x01, 0xD0, 0x07}).v);
    check(r_str(rs, "temperature_sensor_select", "remote_temperature") &&
          approx(r_float(rs, "external_temperature_input"), 20.0f) &&
          r_str(dispatch_kept(panel, 0xFC11, 1, Report().raw(0x601E, 0x48, {0x20, 0x03, 0x00, 0x00, 0x00, 0x00}).v),
                "temperature_sensor_select", "local_temperature"), "TP-WGZBA remote source report");
    check(frame_is(encode_kept(panel, "external_temperature_input", real(21.5f)), 0xFC11,
                   {0x10, 0, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x01, 0x66, 0x08}) &&
          !encode_kept(panel, "temperature_sensor_select", str("remote_temperature")).ok &&
          frame_is(encode_kept(panel, "temperature_sensor_select", str("local_temperature")), 0xFC11,
                   {0x10, 0, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00}),
          "TP-WGZBA remote source writes");
}

// W5-T2b: SONOFF library work split out of the fix loop.
void w5_t2b() {
    std::printf("W5-T2b\n");
    // MINI power_protector (localFastSceneConfiguration 0x7016, ARRAY of uint8, scene type 2), flattened.
    const PreparedDefinition& mini = def_for("MINI-ZB1GSP", "SONOFF");
    const std::vector<std::uint8_t> scene = Report().raw(0x7016, 0x48, {0x20, 0x19, 0x00, 0x00, 0x01, 0x01, 0x02, 0x14,
        0x01, 0x10, 0x27, 0x00, 0x00, 0x80, 0x84, 0x1E, 0x00, 0x01, 0x90, 0xD0, 0x03, 0x80, 0xA0, 0x86, 0x01, 0x00,
        0x00, 0x01}).v;
    const DispatchResult pp = dispatch_kept(mini, 0xFC11, 1, scene);
    // W6-T7c3: one power_protector object (w6_t7c3_sonoff_composites checks it whole).
    const Value* ppo = pp.merged.find("power_protector");
    check(ppo && ppo->type == ValueType::StringRef && std::strstr(ppo->str, "\"max_current_protect\":10,") &&
          std::strstr(ppo->str, "\"external_switch_only_recovery\":true,\"auto_recovery\":false}"),
          "MINI-ZB1GSP power_protector report");
    const DispatchResult ppg = dispatch_kept(def_for("MINI-ZB1GP", "SONOFF"), 0xFC11, 1, scene);
    const Value* ppgo = ppg.merged.find("power_protector");
    check(ppgo && ppgo->type == ValueType::StringRef && !std::strstr(ppgo->str, "auto_recovery") &&
          std::strstr(ppgo->str, "\"max_power_protect\":2000,"), "MINI-ZB1GP power_protector without the switch fields");
    check(frame_is(encode_kept(mini, "power_protector", str("{\"max_current_protect\":12,\"max_power_protect\":2000,"
                   "\"max_voltage_protect_enabled\":true,\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,"
                   "\"min_voltage_protect\":100,\"external_switch_only_recovery\":true,\"auto_recovery\":false}")), 0xFC11,
                   {0x10, 0x00, 0x02, 0x16, 0x70, 0x48, 0x20, 0x19, 0x00, 0x00, 0x01, 0x01, 0x02, 0x14, 0x01, 0xE0, 0x2E,
                    0x00, 0x00, 0x80, 0x84, 0x1E, 0x00, 0x01, 0x90, 0xD0, 0x03, 0x80, 0xA0, 0x86, 0x01, 0x00, 0x00,
                    0x01}) &&
          !encode_kept(mini, "power_protector", str("{\"max_current_protect\":12}")).ok,
          "MINI-ZB1GSP power_protector write (every field, as z2m)");
    g_kept = {};
}

// W5-T2c batch 1: TP-WGZBA weekly schedule (tpWgzbaWeeklySchedule = TRV-ZBT's scheduleGroup protocol).
void w5_t2c_panel() {
    std::printf("W5-T2c TP-WGZBA weekly schedule\n");
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    g_kept = {{"schedule_group_to_edit", "2"}};
    check(is_cmd(encode_kept(panel, "weekly_schedule_monday", str("06:00/22 00:00/20")), 0xFC11, 0x13,
                 {0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x00, 0x00, 0xD0, 0x07, 0x68, 0x01, 0x98, 0x08}) &&
          is_cmd(encode_kept(panel, "schedule_group_to_edit", str("3")), 0xFC11, 0x13, {0x01, 0x00, 0x02}) &&
          is_write(encode_kept(panel, "schedule_active_group", str("1")), 0xFC11, 0x601D, 0x20, 0),
          "TP-WGZBA schedule writes");
    g_kept = {};
    const DispatchResult sr = dispatch_kept(panel, 0xFC11, 1, {0x19, 0x01, 0x13, 0x01, 0x00, 0x00, 0x02, 0x41, 0x01,
                                                               0x00, 0x00, 0xD0, 0x07, 0x68, 0x01, 0x98, 0x08});
    check(r_str(sr, "weekly_schedule_sunday", "00:00/20 06:00/22") &&
          r_str(sr, "weekly_schedule_saturday", "00:00/20 06:00/22") && !r_has(sr, "weekly_schedule_monday"),
          "TP-WGZBA schedule read response");
    g_sent.clear();
    bool marked = false;
    for (std::size_t i = 0; i + 1 < panel.config_steps_count; ++i) {
        const ConfigStep& c = panel.config_steps[i];
        const ConfigStep& r = panel.config_steps[i + 1];
        if (c.op != ConfigStepOp::Callback || r.op != ConfigStepOp::Read || !panel.config_callbacks ||
            c.cmd_id >= panel.config_callbacks_count) continue;
        for (std::size_t k = 0; k + 1 < r.payload_len; k += 2)
            if (r.payload[k] == 0x1D && r.payload[k + 1] == 0x60)
                marked = panel.config_callbacks[c.cmd_id](0, 1, fix_ctx());
    }
    const std::vector<std::uint8_t> active{0x18, 0x01, 0x01, 0x1D, 0x60, 0x00, 0x20, 0x01};   // group 2
    const DispatchResult ag = dispatch_kept(panel, 0xFC11, 1, active);
    dispatch_kept(panel, 0xFC11, 1, active);
    check(marked && r_str(ag, "schedule_active_group", "2") && r_str(ag, "schedule_group_to_edit", "2") &&
          g_sent.size() == 1 && g_sent[0].cmd == 0x13 && g_sent[0].body == std::vector<std::uint8_t>{0x01, 0x00, 0x01},
          "TP-WGZBA configure reads the active group and asks for its schedule once");
}

// W5-T2c batch 2: SWV-ZF2 settings attributes (water_flow_unit 0x5021, manual defaults 0x501D, seasonal
// adjustment 0x501E, valve alarm settings 0x5020); arrays of uint8 written whole, the other fields kept.
void w5_t2c_valve_settings() {
    std::printf("W5-T2c SWV-ZF2 settings\n");
    const PreparedDefinition& swv = def_for("SWV-ZF2", "SONOFF");
    const Expose* dur = find_expose(swv, "real_time_irrigation_duration_1");
    check(dur && dur->unit && std::strcmp(dur->unit, "min") == 0 && has_read(swv, 0xFC11, {0x500C, 0x5021, 0x501D, 0x501E, 0x5020}),
          "SWV-ZF2 durations in min; configure reads the abnormal state, flow unit and the three settings arrays");
    g_kept = {{"water_flow_unit", "liter"}, {"irrigation_amount", "10"}};
    const DispatchResult wu = dispatch_kept(swv, 0xFC11, 1, Report().u8(0x5021, 0x20, 2).v);
    check(r_str(wu, "water_flow_unit", "imperial_gallon") && approx(r_float(wu, "irrigation_amount"), 2),
          "SWV-ZF2 water_flow_unit report converts the manual amount");
    check(is_write(encode_kept(swv, "water_flow_unit", str("us_gallon")), 0xFC11, 0x5021, 0x20, 1),
          "SWV-ZF2 water_flow_unit write");
    g_kept = {};
    check(!encode_kept(swv, "water_flow_unit", str("liter")).ok, "SWV-ZF2 water_flow_unit refused on legacy firmware");
    // A frame with both 0x5021 and 0x501D publishes irrigation_amount once (the 0x501D value).
    g_kept = {{"water_flow_unit", "liter"}, {"irrigation_amount", "10"}};
    const DispatchResult both = dispatch_kept(swv, 0xFC11, 1, Report().u8(0x5021, 0x20, 0).raw(0x501D, 0x48, {0x20,
        0x0C, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x1E}).v);
    int amounts = 0;
    for (std::uint8_t i = 0; i < both.merged.count; ++i)
        amounts += both.merged.items[i].key && std::strcmp(both.merged.items[i].key, "irrigation_amount") == 0;
    check(amounts == 1 && approx(r_float(both, "irrigation_amount"), 100), "SWV-ZF2 irrigation_amount published once");
    // Legacy firmware: the manual defaults' unit is kept as z2m's irrigation_amount_unit and written back.
    g_kept = {};
    const DispatchResult lg = dispatch_kept(swv, 0xFC11, 1, Report().raw(0x501D, 0x48, {0x20, 0x0C, 0x00, 0x00, 0x00,
        0x0A, 0x00, 0x05, 0x00, 0x0A, 0x00, 0x00, 0x64, 0x00, 0x1E}).v);
    check(r_str(lg, "irrigation_amount_unit", "us_gallon") && approx(r_float(lg, "irrigation_amount"), 100), "SWV-ZF2 legacy amount unit kept");
    g_kept = {{"irrigation_amount_unit", "us_gallon"}, {"irrigation_mode", "duration"}, {"irrigation_amount", "100"},
              {"fail_safe", "30"}};
    check(frame_is(encode_kept(swv, "irrigation_duration", num(5)), 0xFC11,
                   {0x10, 0x00, 0x02, 0x1D, 0x50, 0x48, 0x20, 0x0C, 0x00, 0x00, 0x00, 0x05, 0x00, 0x05, 0x00, 0x0A,
                    0x00, 0x00, 0x64, 0x00, 0x1E}), "SWV-ZF2 manual defaults write keeps the valve's US gallon");
    g_kept = {{"water_flow_unit", "us_gallon"}};
    const DispatchResult md = dispatch_kept(swv, 0xFC11, 1, Report().raw(0x501D, 0x48, {0x20, 0x0C, 0x00, 0x01, 0x00,
        0x0A, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x1E}).v);
    check(approx(r_float(md, "irrigation_duration"), 5) && r_str(md, "irrigation_mode", "capacity") &&
          approx(r_float(md, "irrigation_amount"), 26) && approx(r_float(md, "fail_safe"), 30) &&
          !r_has(md, "irrigation_amount_unit"),
          "SWV-ZF2 manual defaults report (amount in the flow unit)");
    g_kept = {{"water_flow_unit", "liter"}, {"irrigation_mode", "capacity"}, {"irrigation_amount", "50"},
              {"fail_safe", "15"}, {"irrigation_duration", "10"}};
    check(frame_is(encode_kept(swv, "irrigation_duration", num(20)), 0xFC11,
                   {0x10, 0x00, 0x02, 0x1D, 0x50, 0x48, 0x20, 0x0C, 0x00, 0x01, 0x00, 0x14, 0x00, 0x14, 0x00, 0x0A,
                    0x01, 0x00, 0x32, 0x00, 0x0F}) &&
          !encode_kept(swv, "irrigation_mode", str("bogus")).ok && !encode_kept(swv, "irrigation_duration", real(2.5f)).ok,
          "SWV-ZF2 manual defaults write");
    g_kept = {{"water_flow_unit", "liter"}, {"irrigation_mode", "capacity"}, {"irrigation_amount", "50"}};
    check(!encode_kept(swv, "fail_safe", num(5)).ok, "SWV-ZF2 manual defaults write refused while a value is unknown");
    // W6-T7c3: seasonal_watering_adjustment / valve_alarm_settings are z2m's objects (w6_t7c3_swv checks them whole).
    const DispatchResult sw = dispatch_kept(swv, 0xFC11, 1, Report().raw(0x501E, 0x48, {0x20, 0x0C, 0x00, 10, 20, 5,
        10, 10, 10, 10, 10, 10, 10, 10, 12}).v);
    const Value* swo = sw.merged.find("seasonal_watering_adjustment");
    check(swo && swo->type == ValueType::StringRef && std::strstr(swo->str, "\"february\":2,\"march\":0.5,") &&
          std::strstr(swo->str, "\"december\":1.2}") && !r_has(sw, "january"), "SWV-ZF2 seasonal adjustment report");
    g_kept = {{"seasonal_watering_adjustment", "{\"january\":2}"}};
    check(frame_is(encode_kept(swv, "seasonal_watering_adjustment", str("{\"march\":1.5,\"april\":5}")), 0xFC11,
                   {0x10, 0x00, 0x02, 0x1E, 0x50, 0x48, 0x20, 0x0C, 0x00, 20, 10, 15, 20, 10, 10, 10, 10, 10, 10, 10, 10}),
          "SWV-ZF2 seasonal adjustment write (kept month, others 1, clamped)");
    const DispatchResult al = dispatch_kept(swv, 0xFC11, 1, Report().raw(0x5020, 0x48, {0x20, 0x04, 0x00, 0x0B, 5, 2, 0}).v);
    const Value* alo = al.merged.find("valve_alarm_settings");
    check(alo && alo->type == ValueType::StringRef && std::strstr(alo->str, "\"enable_alarm_water_leak\":true") &&
          std::strstr(alo->str, "\"alarm_water_leak_duration\":2}"), "SWV-ZF2 valve alarm report");
    g_kept = {{"valve_alarm_settings", "{\"enable_alarm_water_shortage\":true,\"alarm_water_shortage_duration\":5,"
               "\"alarm_water_leak_duration\":2}"}};
    check(frame_is(encode_kept(swv, "valve_alarm_settings", str("{\"enable_water_shortage_auto_close\":true}")), 0xFC11,
                   {0x10, 0x00, 0x02, 0x20, 0x50, 0x48, 0x20, 0x04, 0x00, 0x09, 5, 2, 0}), "SWV-ZF2 valve alarm write");
    g_kept = {};
}

// W5-T2c batch 3: SWV-ZF2 irrigation schedule status (0x501F per endpoint), rain delay (command 0x08) and its end
// time (0x5014). Device times are seconds since 2000-01-01 local; the host here is UTC+1 without DST.
bool clock_utc1(TimeAttrs& t) {
    t = TimeAttrs{};
    t.time = 850030200 - 3600;   // 2026-12-08 07:30 local
    t.time_zone = 3600;
    t.local_time = 850030200;
    return true;
}
void w5_t2c_valve_status() {
    std::printf("W5-T2c SWV-ZF2 schedule status / rain delay\n");
    const PreparedDefinition& swv = def_for("SWV-ZF2", "SONOFF");
    g_wall_clock = clock_utc1;
    const DispatchResult rn = dispatch_kept(swv, 0xFC11, 2, Report().raw(0x501F, 0x48, {0x20, 0x15, 0x00, 0x02, 0x03,
        0x00, 0x01, 0x32, 0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x32, 0xAA, 0x6C, 0x20, 0x01, 0x00, 0x64, 0x00,
        0x32}).v);
    // W6-T7c3: one irrigation_schedule_status_<ep> object (w6_t7c3_swv checks it whole).
    const Value* rno = rn.merged.find("irrigation_schedule_status_2");
    check(rno && rno->type == ValueType::StringRef && std::strstr(rno->str, "\"schedule_status\":\"running\"") &&
          std::strstr(rno->str, "\"start_time\":\"2026-12-08T06:00:00+01:00\"") &&
          std::strstr(rno->str, "\"actual_irrigation_amount\":50}") && approx(r_float(rn, "actual_irrigation_amount_2"), 50),
          "SWV-ZF2 schedule status (running)");
    const DispatchResult sb = dispatch_kept(swv, 0xFC11, 1, Report().raw(0x501F, 0x48, {0x20, 0x0F, 0x00, 0x00, 0x01,
        0x01, 0x07, 0x32, 0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x00, 0x00, 0x0A}).v);
    const Value* sbo = sb.merged.find("irrigation_schedule_status_1");
    check(sbo && sbo->type == ValueType::StringRef && std::strstr(sbo->str, "\"schedule_status\":\"start\"") &&
          std::strstr(sbo->str, "\"actual_end_time\":null") && !r_has(sb, "actual_irrigation_amount_1"),
          "SWV-ZF2 schedule status (start)");
    check(r_str(dispatch_kept(swv, 0xFC11, 1, Report().raw(0x5014, 0x23, {0x80, 0x18, 0xAD, 0x32}).v),
                "rain_delay_end_datetime", "2026-12-10T08:00:00+01:00") &&
          r_str(dispatch_kept(swv, 0xFC11, 1, Report().raw(0x5014, 0x23, {0, 0, 0, 0}).v), "rain_delay_end_datetime", ""),
          "SWV-ZF2 rain delay end");
    // A uint64 rainDelayEndDatetime (the attribute is UINT32) is not decoded: no year past the text buffer.
    check(!r_has(dispatch_kept(swv, 0xFC11, 1, Report().raw(0x5014, 0x27, {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0F}).v),
                 "rain_delay_end_datetime"), "SWV-ZF2 rain delay end: uint64 → not decoded");
    check(frame_is(encode_kept(swv, "rain_delay", str("2026-12-10T07:00:00Z")), 0xFC11,
                   {0x11, 0x00, 0x08, 0x32, 0xAD, 0x18, 0x80}) &&
          frame_is(encode_kept(swv, "rain_delay", str("2026-12-10T09:00:00+02:00")), 0xFC11,
                   {0x11, 0x00, 0x08, 0x32, 0xAD, 0x18, 0x80}) &&
          frame_is(encode_kept(swv, "rain_delay", str("0")), 0xFC11, {0x11, 0x00, 0x08, 0, 0, 0, 0}) &&
          !encode_kept(swv, "rain_delay", str("2026-12-10T07:00:00")).ok, "SWV-ZF2 rain delay command");
    g_wall_clock = nullptr;
    const DispatchResult nc = dispatch_kept(swv, 0xFC11, 2, Report().raw(0x501F, 0x48, {0x20, 0x15, 0x00, 0x02, 0x03,
        0x00, 0x01, 0x32, 0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x32, 0xAA, 0x6C, 0x20, 0x01, 0x00, 0x64, 0x00,
        0x32}).v);
    const Value* nco = nc.merged.find("irrigation_schedule_status_2");
    check(nco && nco->type == ValueType::StringRef && !std::strstr(nco->str, "start_time") &&
          !encode_kept(swv, "rain_delay", str("2026-12-10T07:00:00Z")).ok &&
          encode_kept(swv, "rain_delay", str("0")).ok, "SWV-ZF2 no wall clock: no times, no dated rain delay");
}

// W5-T2c batch 4: SWV-ZF2 irrigation plans — irrigationPlanReport 0x09 / irrigationPlanSettings 0x06 as one flat
// state-only set per outlet since fix round 1, irrigationPlanRemove 0x07, irrigationPlanRemovedReport 0x0A.
void w5_t2c_valve_plans() {
    std::printf("W5-T2c SWV-ZF2 irrigation plans\n");
    const PreparedDefinition& swv = def_for("SWV-ZF2", "SONOFF");
    g_wall_clock = clock_utc1;
    const DispatchResult pr = dispatch_kept(swv, 0xFC11, 1, {0x19, 0x01, 0x09, 0x02, 0x01, 0x03, 0x41, 0x32, 0xAA, 0x05,
        0x00, 0x01, 0x00, 0x00, 0x5B, 0x68, 0x00, 0x1E, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x0F, 0x6B, 0x17,
        0xD5, 0x20});
    // W6-T7b4: z2m's irrigation_plan_report_1 object (was flat irrigation_plan_<field>_1 keys).
    check(r_str(pr, "irrigation_plan_report_1",
                "\x1D{\"plan_index\":2,\"enable_state\":true,\"loop_type_mode\":\"weekdays\",\"loop_type_interval_days\":0,"
                "\"loop_type_week_days\":{\"sunday\":true,\"monday\":false,\"tuesday\":false,\"wednesday\":false,"
                "\"thursday\":false,\"friday\":false,\"saturday\":true},\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\","
                "\"irrigation_mode\":\"capacity\",\"irrigation_total_duration\":30,\"irrigation_duration\":5,"
                "\"interval_duration\":10,\"irrigation_amount_unit\":\"liter\",\"irrigation_amount\":100,\"fail_safe\":15,"
                "\"create_datetime\":\"2026-12-08T11:00:00+01:00\"}") &&
          !pr.merged.find("irrigation_plan_index_1"), "SWV-ZF2 irrigation plan report");
    // W5-T2c fix round 1 (I1): plans are state only until C10 phase B (one object = z2m's atomic composite).
    g_tz_endpoint = 2;
    g_kept = {{"irrigation_plan_index_2", "1"}, {"irrigation_plan_enable_state_2", "1"},
              {"irrigation_plan_loop_type_mode_2", "day_interval"}, {"irrigation_plan_loop_type_interval_days_2", "3"},
              {"irrigation_plan_enable_date_2", "2026-12-08"}, {"irrigation_plan_start_time_2", "06:30"},
              {"irrigation_plan_mode_2", "duration"}, {"irrigation_plan_total_duration_2", "30"},
              {"irrigation_plan_duration_2", "5"}, {"irrigation_plan_interval_duration_2", "10"},
              {"irrigation_plan_amount_2", "100"}, {"irrigation_plan_fail_safe_2", "15"},
              {"irrigation_plan_create_datetime_2", "2026-12-08T11:00:00+01:00"}};
    bool any_plan_writer = false;
    for (const char* k : {"irrigation_plan_index", "irrigation_plan_enable_state", "irrigation_plan_start_time",
                          "irrigation_plan_enable_date", "irrigation_plan_amount", "irrigation_plan_create_datetime"})
        any_plan_writer |= encode_kept(swv, k, str("07:00")).ok || encode_kept(swv, k, num(1)).ok;
    check(!any_plan_writer, "SWV-ZF2 plan fields are state only (no partial plan is sent)");
    g_wall_clock = nullptr;
    g_tz_endpoint = 2;
    check(frame_is(encode_kept(swv, "irrigation_plan_remove", num(3)), 0xFC11, {0x11, 0x00, 0x07, 0x03}) &&
          approx(r_float(dispatch_kept(swv, 0xFC11, 2, {0x19, 0x02, 0x0A, 0x04}), "irrigation_plan_removed_report_2"), 4),
          "SWV-ZF2 irrigation plan remove / removed report");
    g_tz_endpoint = 0;
}

// W5-T2c fix round 1: carried SONOFF items (W5-T2b I1 MINI configure read, TRV-ZBL remote source on 0x601E,
// TP-WGZBA schedule request without a 0x601D answer).
void w5_t2c_fix1() {
    std::printf("W5-T2c fix round 1\n");
    check(has_read(def_for("MINI-ZB1GSP", "SONOFF"), 0xFC11, {0x0010, 0x7016}) &&
          has_read(def_for("MINI-ZB1GP", "SONOFF"), 0xFC11, {0x0010, 0x7016}), "MINI configure reads power_protector");
    const PreparedDefinition& zbl = def_for("TRV-ZBL", "SONOFF");
    g_kept = {};
    check(frame_is(encode_kept(zbl, "temperature_sensor_select", str("local_temperature")), 0xFC11,
                   {0x10, 0, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00}),
          "TRV-ZBL temperature_sensor_select is the 0x601E array write");
    const DispatchResult rs = dispatch_kept(zbl, 0xFC11, 1, Report().raw(0x601E, 0x48,
        {0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x01, 0xD0, 0x07}).v);
    check(r_str(rs, "temperature_sensor_select", "remote_temperature") &&
          approx(r_float(rs, "external_temperature_input"), 20.0f), "TRV-ZBL remote source report");
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    const ConfigStep* mark = nullptr;
    for (std::size_t i = 0; i + 1 < panel.config_steps_count && !mark; ++i)
        if (panel.config_steps[i].op == ConfigStepOp::Callback) mark = &panel.config_steps[i];
    const ConfigStep& last = panel.config_steps[panel.config_steps_count - 1];
    bool ok = mark && last.op == ConfigStepOp::Callback && panel.config_callbacks &&
              last.cmd_id < panel.config_callbacks_count && mark->cmd_id < panel.config_callbacks_count;
    if (ok) {
        g_sent.clear();
        panel.config_callbacks[mark->cmd_id](0, 1, fix_ctx());
        panel.config_callbacks[last.cmd_id](0, 1, fix_ctx());
        ok = g_sent.size() == 1 && g_sent[0].cmd == 0x13 && g_sent[0].body == std::vector<std::uint8_t>{0x01, 0x00, 0x00};
        g_sent.clear();
        panel.config_callbacks[mark->cmd_id](0, 1, fix_ctx());
        dispatch_kept(panel, 0xFC11, 1, {0x18, 0x01, 0x01, 0x1D, 0x60, 0x00, 0x20, 0x01});
        panel.config_callbacks[last.cmd_id](0, 1, fix_ctx());
        ok = ok && g_sent.size() == 1 && g_sent[0].body == std::vector<std::uint8_t>{0x01, 0x00, 0x01};
    }
    check(ok, "TP-WGZBA asks for the schedule once, also when 0x601D does not answer");
    g_sent.clear();
}

// W5-T2c fix round 2 (sonoff-fix1-review N1, N2, N4, N8).
bool g_sleep_answers = false;   // the TP-WGZBA 0x601D answer (group 3) arrives while configure waits
void sleep_with_answer(std::uint16_t) {
    if (g_sleep_answers)
        dispatch_kept(def_for("TP-WGZBA", "SONOFF"), 0xFC11, 1, {0x18, 0x07, 0x01, 0x1D, 0x60, 0x00, 0x20, 0x02});
}
std::vector<std::vector<std::uint8_t>> schedule_requests() {
    std::vector<std::vector<std::uint8_t>> r;
    for (const Sent& x : g_sent) if (x.kind == 'c' && x.cluster == 0xFC11 && x.cmd == 0x13) r.push_back(x.body);
    return r;
}
// Every 0xFC11 converter's own output for one frame, before the dispatch merges duplicate keys.
int raw_key_count(const PreparedDefinition& def, const std::vector<std::uint8_t>& bytes, const char* key) {
    DecodedMessage msg{};
    if (!decode_only(0xFC11, bytes, msg)) return -1;
    int n = 0;
    for (std::size_t i = 0; i < def.from_zigbee_count; ++i) {
        const FzConverter* c = def.from_zigbee[i];
        if (!c || c->family != FrameFamily::Zcl || !c->cluster || std::strcmp(c->cluster, "manuSpecificWoolley") != 0 ||
            !(c->type_mask & type_bit(msg.type))) continue;
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        c->fn.zcl_fn(msg, *c, def, fix_ctx(), out);
        for (std::uint8_t k = 0; k < out.count; ++k) n += std::strcmp(out.items[k].key, key) == 0;
    }
    return n;
}
void w5_t2c_fix2() {
    std::printf("W5-T2c fix round 2\n");
    // N1: through run_configure, the 0x601D answer arriving after the read steps (during the configure's wait).
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    g_kept = {};
    g_sent.clear();
    g_sleep_answers = true;
    RuntimeContext& c1 = fix_ctx();
    c1.configure_sleep = sleep_with_answer;
    const bool ran1 = run_configure(panel, c1);
    const auto r1 = schedule_requests();
    g_sent.clear();
    g_sleep_answers = false;
    RuntimeContext& c2 = fix_ctx();
    c2.configure_sleep = sleep_with_answer;
    const bool ran2 = run_configure(panel, c2);
    const auto r2 = schedule_requests();
    check(ran1 && r1.size() == 1 && r1[0] == std::vector<std::uint8_t>{0x01, 0x00, 0x02} && ran2 && r2.size() == 1 &&
          r2[0] == std::vector<std::uint8_t>{0x01, 0x00, 0x00},
          "TP-WGZBA configure: the active group's schedule after the answer, group 1 only without one");
    g_sent.clear();
    // N2: the configure answer carries 0x5021 and 0x501D; the amount converts to the frame's own flow unit.
    const PreparedDefinition& swv = def_for("SWV-ZF2", "SONOFF");
    g_kept = {};
    const DispatchResult fa = dispatch_kept(swv, 0xFC11, 1, Report().u8(0x5021, 0x20, 0).raw(0x501D, 0x48, {0x20,
        0x0C, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x05, 0x00, 0x0A, 0x00, 0x00, 0x64, 0x00, 0x1E}).v);
    check(r_str(fa, "water_flow_unit", "liter") && approx(r_float(fa, "irrigation_amount"), 379) &&
          !r_has(fa, "irrigation_amount_unit"), "SWV-ZF2 first answer: amount in the frame's flow unit");
    // N4: one irrigation_amount from the converters (the 0x5021 conversion skips a frame that carries 0x501D).
    g_kept = {{"water_flow_unit", "us_gallon"}, {"irrigation_amount", "10"}};
    check(raw_key_count(swv, Report().u8(0x5021, 0x20, 0).raw(0x501D, 0x48, {0x20, 0x0C, 0x00, 0x01, 0x00, 0x0A, 0x00,
              0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x1E}).v, "irrigation_amount") == 1 &&
          raw_key_count(swv, Report().u8(0x5021, 0x20, 0).v, "irrigation_amount") == 1,
          "SWV-ZF2 irrigation_amount once per frame (converted only without 0x501D)");
    g_kept = {};
    // N8: MINI power_protector from the configure read's answer (read response, status 0), GSP and GP.
    const std::vector<std::uint8_t> rsp{0x18, 0x02, 0x01, 0x16, 0x70, 0x00, 0x48, 0x20, 0x19, 0x00, 0x00, 0x01, 0x01,
        0x02, 0x14, 0x01, 0x10, 0x27, 0x00, 0x00, 0x80, 0x84, 0x1E, 0x00, 0x01, 0x90, 0xD0, 0x03, 0x80, 0xA0, 0x86, 0x01,
        0x00, 0x00, 0x01};
    // The object text lives in the converter's buffer until the next frame (the hub copies it at once): read each
    // result before the next dispatch.
    const DispatchResult gsp = dispatch_kept(def_for("MINI-ZB1GSP", "SONOFF"), 0xFC11, 1, rsp);
    const Value* gspo = gsp.merged.find("power_protector");
    const bool gsp_ok = gspo && gspo->type == ValueType::StringRef && std::strstr(gspo->str, "\"auto_recovery\":false}");
    const DispatchResult gp = dispatch_kept(def_for("MINI-ZB1GP", "SONOFF"), 0xFC11, 1, rsp);
    const Value* gpo = gp.merged.find("power_protector");
    check(gsp_ok && gpo &&
          gpo->type == ValueType::StringRef && std::strstr(gpo->str, "\"max_power_protect\":2000,") &&
          !std::strstr(gpo->str, "auto_recovery"),
          "MINI power_protector read response (GSP, GP)");
}

// ── W5-T3: 191 ids of 126 z2m definitions ZHAC recognised only in part ─
//
// Each id lands on the definition ZHAC uses for the z2m model's other ids (its "sibling" id): that very
// definition (a z2m zigbeeModel matches whatever the manufacturer: an any-manufacturer fingerprint row on the
// gated definition, W6-T1 — before, an ungated twin definition with the same behaviour). Ids are in the hub's form (zigbee_copy_text / zigbee_copy_model_id: cut at the
// first NUL, a control byte or an invalid UTF-8 byte -> '?', a NUL-led model id keeps its bytes). A null
// manufacturer = a z2m zigbeeModel id. Rows marked "=" resolved before W5-T3 (worklist false alarms) and stay
// pinned. Deferred, not in the tables: the Gledopto endpoint-layout fingerprints (W5-T1 ruling I-B, W6 class
// item) and Trust ZYCT-202's all-NUL model id (the hub keeps it as "", which matches nothing).
struct Lands { const char* zm; const char* manu; const char* sib_zm; const char* sib_manu; };
void check_lands(std::span<const Lands> rows) {
    for (const Lands& r : rows) {
        const PreparedDefinition* d = find_definition(r.zm, r.manu, all());
        const PreparedDefinition* s = find_definition(r.sib_zm, r.sib_manu, all());
        if (d && s && d == s) continue;
        std::printf("  %s/%s -> %s, its z2m sibling %s/%s -> %s\n", r.zm, r.manu ? r.manu : "-", d ? d->model : "-",
                    r.sib_zm, r.sib_manu ? r.sib_manu : "-", s ? s->model : "-");
        check(false, "id lands on the z2m model's definition");
    }
}
constexpr std::initializer_list<Ex> kExDimmablePlug = {{"state", SS}, {"brightness", SS}, {"effect", W}};

// Batch A: eWeLink, Heiman, IKEA, Immax, JAVIS, Lincukoo, Lonsonho, Moes, Müller Licht, Namron, NEO, ORVIBO,
// Philips, RTX, Siterwell, Skydance, Slacky-DIY, Trust, AduroSmart, YSRSAI (+ the rows of other vendors whose
// ids sit in these registries).
const Lands kLandsT3a[] = {
    {"CK-BL702-ROUTER-01(7018)", nullptr, "TS0207", "_TZ3000_hgm6k8ku"},  // CK-BL702-ROUTER-01(7018)
    {"HS807Z", nullptr, "TS0207", "_TZ3000_hgm6k8ku"},  // CK-BL702-ROUTER-01(7018)
    {"TS0601", "_TZE28C1000000_gt5al3bl", "TS0601", "_TZE284_gt5al3bl"},  // = GL-SPI-206P
    {"CO_V15", nullptr, "TS0212", "_TYZB01_wpmo3ja3"},  // HS1CA-M
    {"CO_YDLV10", nullptr, "TS0212", "_TYZB01_wpmo3ja3"},  // HS1CA-M
    {"CO_V16", nullptr, "TS0212", "_TYZB01_wpmo3ja3"},  // HS1CA-M
    {"1ccaa94c49a84abaa9e38687913947ba", nullptr, "TS0212", "_TYZB01_wpmo3ja3"},  // HS1CA-M
    {"CO_CTPG", nullptr, "TS0212", "_TYZB01_wpmo3ja3"},  // HS1CA-M
    {"WarningDevice", nullptr, "TS0216", "_TYZB01_8scntis1"},  // HS2WD-E
    {"WarningDevice-EF-3.0", nullptr, "TS0216", "_TYZB01_8scntis1"},  // HS2WD-E
    {"TRADFRI bulb E27 WS?opal 980lm", nullptr, "TRADFRI bulb E27 WS opal 980lm", nullptr},  // LED1545G12
    {"TRADFRI bulb E27 WS?clear 950lm", nullptr, "TRADFRI bulb E27 WS clear 950lm", nullptr},  // LED1546G12
    {"?TRADFRI bulb GU10 WW 345lm", nullptr, "TRADFRI bulb GU10 WW 345lm", nullptr},  // = LED2104R3
    {"\\u001TRADFRI bulb GU10 WW 345lm", nullptr, "TRADFRI bulb GU10 WW 345lm", nullptr},  // = LED2104R3
    {"?TRADFRI bulb GU10 WW 345lm8", nullptr, "TRADFRI bulb GU10 WW 345lm", nullptr},  // = LED2104R3
    {"losfena", nullptr, "TS0601", "_TZE200_wlosfena"},  // 07703L
    {"TS0601", "_TZE28C1000000_v5xjyphj", "TS0601", "_TZE200_vrjkcam9"},  // = PF-PM02D-TYZ
    {"JAVISSENSOR", nullptr, "TS0601", "_TZE200_lgstepha"},  // JS-MC-SENSOR-ZB
    {"JZ-ZB-005", nullptr, "TS011F", "_TZ3000_air9m6af"},  // = WP33-EU/WP34-EU
    {"E220-KR5N0Z0-HA", nullptr, "TS011F", "_TZ3000_air9m6af"},  // = WP33-EU/WP34-EU
    {"TS0601", "_TZE2841000000_ajhu0zqb", "TS0601", "_TZE284_ajhu0zqb"},  // = SZW08
    {"TS0601", "_TZE28C1000000_lw5ny7tp", "TS0601", "_TZE204_lw5ny7tp"},  // = SZLR08
    {"TS0601", "_TZE2841000000_9ovska9w", "TS0601", "_TZE284_9ovska9w"},  // = SZLM04U
    {"TS0601", "_TZE2841000000_bquwrqh1", "TS0601", "_TZE284_bquwrqh1"},  // = SZLM04U
    {"TS0601", "_TZE28C1000000_sndkanfr", "TS0601", "_TZE284_sndkanfr"},  // = SZLMR10
    {"TS0601", "_TZE28C1000000_bjf8qum1", "TS0601", "_TZE204_bjf8qum1"},  // = SZLMR10
    {"TS0601", "_TZE284_pislt0wa", "TS0601", "_TZE284_gw05grph"},  // CZF02
    {"TS0601", "_TZE2841000000_gw05grph", "TS0601", "_TZE284_gw05grph"},  // = CZF02
    {"TS0601", "_TZE2841000000_chcnj5st", "TS0601", "_TZE284_chcnj5st"},  // = CZF02
    {"TS0601", "_TZE2841000000_pislt0wa", "TS0601", "_TZE284_gw05grph"},  // CZF02
    {"TS0601", "_TZE2841000000_rs62zxk8", "TS0601", "_TZE284_rs62zxk8"},  // = SZT04
    {"TS0601", "_TZE2841000000_4dosadbh", "TS0601", "_TZE284_4dosadbh"},  // = SZT04
    {"TS0601", "_TZE2841000000_mpzuabwk", "TS0601", "_TZE284_mpzuabwk"},  // = SZT04
    {"TS0601", "_TZE28C1000000_khoqss0a", "TS0601", "_TZE204_khoqss0a"},  // = SZR07
    {"TS0601", "_TZE28C1000000_b8vxct9l", "TS0601", "_TZE204_b8vxct9l"},  // = SZLR08T
    {"TS0601", "_TZE2841000000_vbgmewta", "TS0601", "_TZE284_vbgmewta"},  // = W04-Z10T
    {"TS0601", "_TZE2841000000_iunyuzwe", "TS0601", "_TZE284_iunyuzwe"},  // = W04-Z10T
    {"TS0601", "_TZE284_7trh4ihp", "TS0601", "_TZE284_aghfucwi"},  // TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE2841000000_aghfucwi", "TS0601", "_TZE284_aghfucwi"},  // = TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE2841000000_2qx7sivb", "TS0601", "_TZE284_2qx7sivb"},  // = TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE2841000000_8sejxcue", "TS0601", "_TZE284_8sejxcue"},  // = TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE2841000000_7trh4ihp", "TS0601", "_TZE284_aghfucwi"},  // TS0601_vibration_alarm_sensor
    {"TS0601", "_TZE2841000000_hqys6frs", "TS0601", "_TZE284_hqys6frs"},  // = R12LM-Z10T
    {"TS0601", "_TZE28C1000000_hyt4iucb", "TS0601", "_TZE204_hyt4iucb"},  // = E02C-Z10T
    {"TS0601", "_TZE28C1000000_isvlaage", "TS0601", "_TZE204_isvlaage"},  // = EZC04
    {"TS0601", "_TZE28C1000000_fpwtjlfh", "TS0601", "_TZE204_fpwtjlfh"},  // = EZCP04
    {"TS0601", "_TZE28C1000000_ra9zfiwr", "TS0601", "_TZE204_ra9zfiwr"},  // = E04CF-Z10T
    {"TS0601", "_TZE28C1000000_l4daccga", "TS0601", "_TZE204_l4daccga"},  // = A08-Z10T
    {"TS0601", "_TZE2841000000_zzm83zpz", "TS0601", "_TZE284_zzm83zpz"},  // = R12LM-Z11T
    {"ZB-RGBCW", nullptr, "ZB-CL01", "eWeLight"},  // ZB-RGBCW
    {"lumi.sensor_86sw2.es1", nullptr, "lumi.sensor_86sw2", nullptr},  // = WXKG02LM_rev1
    {"TS0601", "_TZE28C1000000_goecjd1t", "TS0601", "_TZE204_goecjd1t"},  // = ZWPM16
    {"TS0601", "_TZE28C1000000_jtbgusdc", "TS0601", "_TZE204_o9gyszw2"},  // = ZDMS16-2
    {"TS0601", "_TZE204_aaeaifez", "TS0601", "_TZE284_aaeaifez"},  // ZWT100
    {"TS0601", "_TZE28C1000000_aaeaifez", "TS0601", "_TZE284_aaeaifez"},  // = ZWT100
    {"Mill Wi-Fi Panel Heater Gen4", nullptr, "Panel gen4", nullptr},  // = Mill-gen-4
    {"Mill International", nullptr, "Mill InternationalThrea", nullptr},  // = MFTWIFI
    {"TS0601", "_TZE200_vawy74yh", "TS0601", "_TZE204_vawy74yh"},  // ZSS-HM-SSD01
    {"TS0601", "_TZE28C1000000_2fnssffc", "TS0601", "_TZE284_2fnssffc"},  // = ZM6LT1
    {"switch01", "MLI", "tint Smart Switch", "MLI"},  // = 404021
    {"tint-Remote-white", nullptr, "Remote Control", "MLI"},  // 404022/404049C
    {"4566700", nullptr, "4566700", nullptr},  // 4566700 (renamed W6-T7c)
    {"4566701", nullptr, "4566700", nullptr},  // 4566700 (renamed W6-T7c)
    {"0yu2xgi", nullptr, "TS0601", "_TZE200_d0yu2xgi"},  // NAS-AB02B0
    {"1blo2bj", nullptr, "TS0601", "_TZE204_t1blo2bj"},  // NAS-AB02B2
    {"lrfgpny", nullptr, "TS0601", "_TZE204_t1blo2bj"},  // NAS-AB02B2
    {"q76rtoa9", nullptr, "TS0601", "_TZE204_t1blo2bj"},  // NAS-AB02B2
    {"TS0601", "_TZE2841000000_nlrfgpny", "TS0601", "_TZE284_nlrfgpny"},  // = NAS-AB06B2
    {"TS0601", "_TZE204_4fblxpma", "TS0601", "_TZE204_rzrrjkz2"},  // NAS-WV03B
    {"TS0601", "_TZE284_4fblxpma", "TS0601", "_TZE204_rzrrjkz2"},  // NAS-WV03B
    {"TS0601", "_TZE28C1000000_1youk3hj", "TS0601", "_TZE284_1youk3hj"},  // = NAS-PS10B2
    {"TS0601", "_TZE2841000000_sonkaxrd", "TS0601", "_TZE284_sonkaxrd"},  // = E12
    {"TS0601", "_TZE2841000000_n4ttsck2", "TS0601", "_TZE284_n4ttsck2"},  // = 288WZ
    {"f58591161f344ccea242688a6de7d25d", nullptr, "f3be30b8c43c44da85aac622e5b56111", nullptr},  // T40W3Z_v2
    {"7099930PH", nullptr, "LLC006", nullptr},  // 7099930PH
    {"TS0601", "_TZE284_qtnjuoae", "TS0601", "_TZE200_akjefhj5"},  // ZVG1
    {"TS0601", "_TZE204_qtnjuoae", "TS0601", "_TZE200_akjefhj5"},  // ZVG1
    {"ivfvd7h", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"eaxp72v", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"kfvq6avy", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"fvq6avy", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"zk78ptr", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"4yfvweb", nullptr, "TS0601", "_TZE200_zivfvd7h"},  // GS361A-H04
    {"TS0601", "_TZE204_zhiqbr7l", "TS0601", "_TZE200_mde0utnv"},  // WZ5_rgbcct
    {"TSM1-SlD", nullptr, "TSM1-0025-SlD", nullptr},  // TSM1-SlD
    {"VMS_ADUROLIGHT", "Trust International B.V.", "VMS_ADUROLIGHT", "Trust International B.V."},  // = ZPIR-8000
    {"CSW_ADUROLIGHT", "Trust International B.V.", "CSW_ADUROLIGHT", "Trust International B.V."},  // = ZCTS-808
    {"TS0601", "_TZE28C1000000_6fk3gewc", "TS0601", "_TZE204_6fk3gewc"},  // = PCI E
    {"ONOFF_METER_RELAY", "ERIA", "ONOFF_METER_RELAY", "AduroSmart ERIA"},  // 83839
    {"ONOFF_METER_RELAY", "AduroSmart Eria", "ONOFF_METER_RELAY", "AduroSmart ERIA"},  // 83839
    {"ZB-CL03", nullptr, "ZB-CL01", "YSRSAI"},  // YSR-MINI-01_rgbcct
    {"FB56-ZCW20FB1.2", nullptr, "ZB-CL01", "YSRSAI"},  // YSR-MINI-01_rgbcct
    {"TS0601", "_TZE28C1000000_e4pf6l87", "TS0601", "_TZE284_e4pf6l87"},  // = ZMS-206EU-3
    {"TS0601", "_TZE28C1000000_a2teqi5u", "TS0601", "_TZE284_a2teqi5u"},  // = ZMS-208US-2
    {"TS0601", "_TZE28C1000000_xvywzhmi", "TS0601", "_TZE284_xvywzhmi"},  // = ZMS-208US-3
    {"TS0601", "_TZE2841000000_3mzb0sdz", "TS0601", "_TZE284_3mzb0sdz"},  // = ZM16B
    // = z2m lists eWeLi\x01\x00\x10 (the hub keeps "eWeLi?"): ZB-RGBCW, not Kurvia's ZB-CL01.
    {"ZB-CL01", "eWeLi?", "ZB-CL01", "eWeLight"},
};
const Row kRowsT3a[] = {
    // 81860 (ERIA Dimmable Plug US) ported: BDP3001 / ERIA moves off 81855 (z2m gives 81855 only the
    // "AduroSmart ERIA" / "AduroSmart Eria" ids).
    {"BDP3001", "ERIA", "81860", kExDimmablePlug},
    {"BDP3", "ERIA", "81860", kExDimmablePlug},
};
void w5_t3_batch_a() {
    std::printf("W5-T3 batch A\n");
    check_lands(kLandsT3a);
    check_rows(kRowsT3a);
    check(resolves("BDP3001", "AduroSmart ERIA", "81855"), "81855 keeps its own ids");
    const PreparedDefinition& plug = def_for("BDP3", "ERIA");
    check(configure_is(plug, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 300, 1}}),
          "81860 binds genOnOff and reports onOff {0, 300, 1} (adurosmart.extend.onOffReporting)");
    check(r_bool(dispatch(plug, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "state", true), "81860 state");
    check(approx(r_float(dispatch(plug, 0x0008, 1, Report().u8(0x0000, 0x20, 200).span()), "brightness"), 200),
          "81860 brightness");
    check(is_cmd(encode(plug, "effect", str("blink")), 0x0003, 0x40, {0x00, 0x00}), "81860 effect = identify blink");
}

// Batch B: HOBEIAN / AOYAN / Loginovo / COOLO / Arteco / Excellux / GIEX / Nova Digital (tuya registry, own model ids).
const Lands kLandsT3b[] = {
    {"TS0601", "_TZE200_cq8lu23i", "ZG-204ZE", nullptr},  // ZG-204ZE
    {"TS0601", "_TZE200_4pm4pekt", "ZG-204ZE", nullptr},  // ZG-204ZE
    {"ZG-204ZM", nullptr, "TS0601", "_TZE200_2aaelwxk"},  // ZG-204ZM
    {"AY205Z", nullptr, "TS0601", "_TZE200_2aaelwxk"},  // ZG-204ZM
    {"ZG-204ZQ", nullptr, "TS0601", "_TZE200_p9zbdqgs"},  // ZG-204ZQ
    {"ZG-204ZH", nullptr, "TS0601", "_TZE200_vuqzj1ej"},  // ZG-204ZH
    {"AY208Z", nullptr, "TS0601", "_TZE200_vuqzj1ej"},  // ZG-204ZH
    {"ZG-302ZM", nullptr, "TS0601", "_TZE200_kccdzaeo"},  // ZG-302ZM
    {"ZG-302ZL", nullptr, "TS0601", "_TZE200_khzbklyh"},  // ZG-302ZL
    {"ZG-303Z", nullptr, "TS0601", "_TZE200_npj9bug3"},  // CS-201Z
    {"AY-303Z", nullptr, "TS0601", "_TZE200_npj9bug3"},  // CS-201Z
    {"AY-302Z", nullptr, "TS0601", "_TZE200_npj9bug3"},  // CS-201Z
    {"ZG-102ZM", nullptr, "TS0601", "_TZE200_wzk0x7fq"},  // ZG-102ZM
    {"AY02SZ", nullptr, "TS0601", "_TZE200_wzk0x7fq"},  // ZG-102ZM
    {"AY204T", nullptr, "TS0601", "_TZE200_uli8wasj"},  // ZG-204ZV
    {"ZG-225Z", nullptr, "TS0601", "_TZE200_8isdky6j"},  // ZG-225Z
    {"ZG-102ZL", nullptr, "TS0601", "_TZE200_pay2byax"},  // ZG-102ZL
    {"ZG-227Z", nullptr, "TS0601", "_TZE200_qoy0ekbd"},  // ZG-227ZL
    {"ZG-227ZL", nullptr, "TS0601", "_TZE200_qoy0ekbd"},  // ZG-227ZL
    {"AY201Z", nullptr, "TS0601", "_TZE200_qoy0ekbd"},  // ZG-227ZL
    {"AY301Z-2CH", nullptr, "AY301Z-2CH", "AOYAN"},  // AY301Z-2CH
    {"ZG-101Z", nullptr, "TS0601", "_TZE200_nojsjtj2"},  // ZG-101Z
    {"TS0601", "_TZE284_n41i9jyt", "TS0601", "_TZE284_8zizsafo"},  // GX03
    {"TS0601", "_TZ3210_emqmwtym", "5rta89nj", nullptr},  // EPJ-ZB
    {"ZS-304Z", nullptr, "TS0601", "_TZE284_k7p2q5d9"},  // ZS-300Z
    {"TS0601", "_TZE2841000000_0ints6wl", "TS0601", "_TZE284_0ints6wl"},  // = ZS-300Z
    {"ZP-301Z", "B3876M9", "ZP-301Z", "_TZE284_d4h8j2n6"},  // ZP-301Z
    {"Excellux", "NTCHT02", "Excellux", "NTCHT01"},  // ZG-105NTH
    {"Excellux", "NTCHT03", "Excellux", "NTCHT01"},  // ZG-105NTH
    // z2m v26.139.0 gives _TZE200_y8jijhba to ZG-204ZE (hobeian.ts), not ZG-204ZV: moved.
    {"TS0601", "_TZE200_y8jijhba", "ZG-204ZE", nullptr},
};
void w5_t3_batch_b() {
    std::printf("W5-T3 batch B\n");
    check_lands(kLandsT3b);
    // Moves toward z2m's model (re-interview): the plain model ids fell through to a shorter id by substring.
    check(resolves("ZG-204ZM", nullptr, "ZG-204ZM") && resolves("ZG-204ZQ", nullptr, "ZG-204ZQ") &&
          resolves("ZG-204ZH", nullptr, "ZG-204ZH"), "ZG-204ZM / ZQ / ZH no longer ZG-204Z");
    check(resolves("ZG-102ZM", nullptr, "ZG-102ZM") && resolves("ZG-102ZL", nullptr, "ZG-102ZL"),
          "ZG-102ZM / ZL no longer ZG-102ZA");
    check(resolves("TS0601", "_TZE200_y8jijhba", "ZG-204ZE"), "_TZE200_y8jijhba is ZG-204ZE");
    check(resolves("ZG-204ZV", "HOBEIAN", "ZG-204ZV") && resolves("TS0601", "_TZE200_uli8wasj", "ZG-204ZV"),
          "ZG-204ZV keeps its own ids");
    // Nova Digital EPJ-ZB: the match-only stub became the z2m definition (TS0601 / _TZ3210_emqmwtym lands on it).
    const Row epj[] = {{"5rta89nj", "Nova Digital", "EPJ-ZB", {{"battery", S}, {"state", SS}, {"position", SS},
        {"charge_state", S}, {"manual_mode", SS}, {"fault", S}, {"countdown", SS}, {"motor_direction", SS},
        {"slow_mode", SS}, {"fixed_window_sash", SS}, {"window_detection", S}}}};
    check_rows(epj);
    const PreparedDefinition& w = def_for("TS0601", "_TZ3210_emqmwtym");
    check(has_magic_packet(w), "EPJ-ZB tuyaBase magic packet");
    const DispatchResult a = dispatch_dp(w, {dp_enum(102, 1), dp_num(104, 0), dp_enum(105, 1), dp_enum(107, 2),
                                            dp_num(108, 30), dp_enum(109, 1), dp_enum(110, 1), dp_enum(114, 2)});
    check(r_str(a, "state", "CLOSE") && approx(r_float(a, "position"), 0) && r_bool(a, "charge_state", true) &&
          r_str(a, "fault", "Fault") && approx(r_float(a, "countdown"), 30) && r_str(a, "motor_direction", "left") &&
          r_bool(a, "slow_mode", true) && r_str(a, "window_detection", "Pending"), "EPJ-ZB enum datapoints");
    const DispatchResult b = dispatch_dp(w, {dp_num(102, 2), dp_num(106, 1), dp_enum(110, 0), dp_num(112, 1)});
    check(r_str(b, "state", "STOP") && r_str(b, "manual_mode", "Disable") && r_bool(b, "slow_mode", false) &&
          r_str(b, "fixed_window_sash", "Up"), "EPJ-ZB value datapoints");
    // z2m trueFalse1 / onOffEnumOn1 compare valueOf(): a value datapoint reads the same as an enum one.
    check(r_bool(dispatch_dp(w, {dp_num(105, 1)}), "charge_state", true) &&
          r_bool(dispatch_dp(w, {dp_num(105, 0)}), "charge_state", false), "EPJ-ZB charge_state from a value datapoint");
    check(r_bool(dispatch_dp(w, {dp_num(110, 0)}), "slow_mode", false) &&
          r_bool(dispatch_dp(w, {dp_num(110, 1)}), "slow_mode", true), "EPJ-ZB slow_mode from a value datapoint");
    check(r_str(dispatch_dp(w, {dp_num(104, 40)}), "state", "OPEN"), "EPJ-ZB position > 0 = OPEN");
    // sendData (0x04): [fc tsn 0x04 seq seq dp type len_hi len_lo value]
    const auto sent = [&](const char* key, const Value& v, std::uint8_t dp, std::uint8_t type,
                          std::initializer_list<std::uint8_t> val) {
        Encoded e = encode(w, key, v);
        if (e.ok && e.frame.size() > 2 && e.frame[2] == 0x04) e.frame[2] = 0x00; else return false;
        return is_dp(e, dp, type, val);
    };
    check(sent("state", str("OPEN"), 102, 0x02, {0, 0, 0, 0}) && sent("position", num(55), 104, 0x02, {0, 0, 0, 55}) &&
          sent("motor_direction", str("right"), 109, 0x02, {0, 0, 0, 0}) &&
          sent("slow_mode", flag(true), 110, 0x04, {1}) && sent("slow_mode", str("OFF"), 110, 0x04, {0}) &&
          sent("fixed_window_sash", str("Down"), 112, 0x02, {0, 0, 0, 0}),
          "EPJ-ZB writes with sendData, lookups as value datapoints, slow_mode as enum");
}

// Batch C: Tuya TS0601 ids (old _TYST11_ module ids, legacy prefixes, z2m zigbeeModels of TS0601 definitions) and
// WHD02, ported here: its 22 TS0001 / TS000F ids sat on the generic TS0001 / TS000F definitions and its own
// generated stub (Gen__TZ3000_hktqahrq) could never match.
const Lands kLandsT3c[] = {
    {"TS0601", "_TZE204_hewlydpz", "TS0601", "_TZE204_7ytnacie"},  // TS0601_4gang_7ytnacie
    {"TS0601", "_TZE284_ksz749x8", "TS0601", "_TZE204_ksz749x8"},  // TS0601_temperature_humidity_sensor_2
    {"TS0601", "_TZE28C1000000_chbyv06x", "TS0601", "_TZE284_chbyv06x"},  // = TS0601_gas_sensor_2
    {"TS0601", "_TZE2841000000_nhgdf6qr", "TS0601", "_TZE284_nhgdf6qr"},  // = TS0601_soil_3
    {"TS0601", "_TZE2841000000_tgrzpqf4", "TS0601", "_TZE284_tgrzpqf4"},  // = TS0601_soil_3
    {"TS0601", "_TZE2841000000_nt4pquef", "TS0601", "_TZE284_nt4pquef"},  // = SGS02Z
    {"TS0601", "_TZE200_itp8dt7f", "TS0601", "_TZE200_ip2akl4w"},  // TS0601_dimmer_1_gang_1
    {"TS0601", "_TZE28C1000000_68utemio", "TS0601", "_TZE284_68utemio"},  // = TS0601_dimmer_1_gang_1
    {"isltm67", "_TYST11_pisltm67", "TS0601", "_TZE200_pisltm67"},  // S-LUX-ZB
    {"qnazj70", nullptr, "TS0601", "_TZE200_js3mgbjb"},  // TS0601_switch
    {"kjintbl", nullptr, "TS0601", "_TZE200_js3mgbjb"},  // TS0601_switch
    {"TS0601", "_TZE28C1000000_lbhh5o6z", "TS0601", "_TZE284_lbhh5o6z"},  // = TS0601_switch_4_gang_1
    {"TS0601", "_TZE28C1000000_gxbdnfrh", "TS0601", "_TZE204_gxbdnfrh"},  // = TS0601_switch_6_gang
    {"owvfni3", nullptr, "TS0601", "_TZE200_cowvfni3"},  // TS0601_cover_1; the _TYST11_cowvfni3 modules share cowvfni3's state enums (W6-H5 fix 1)
    {"u1rkty3", nullptr, "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"aabybja", nullptr, "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"mcdj3aq", nullptr, "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"TS0601", "_TZE28C1000000_vvvtcehj", "TS0601", "_TZE204_vvvtcehj"},  // = TS0601_cover_1
    {"TS0601", "_TZE200_m6lwazh9", "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"TS0601", "_TZE200_swlgvdlh", "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"TS0601", "_TZE200_2jwrgrro", "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"zo2pocs", "_TYST11_fzo2pocs", "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"dank5zs", "_TYST11_udank5zs", "TS0601", "_TZE200_5zbp6j0u"},  // TS0601_cover_1
    {"TS0601", "_TZE28C1000000_alh14edn", "TS0601", "_TZE204_r0jdjrvi"},  // TS0601_cover_8
    {"TS0601", "_TZE28C1000000_twybxdzl", "TS0601", "_TZE284_twybxdzl"},  // = ZF24
    {"TS0601", "_TZE28C1000000_hgeqeyuv", "TS0601", "_TZE284_hgeqeyuv"},  // = ZF24
    {"TS0601", "_TZE28C1000000_pzm3wab5", "TS0601", "_TZE284_pzm3wab5"},  // = ZF24
    {"TS0601", "_TZE2841000000_2gi1hy8s", "TS0601", "_TZE284_2gi1hy8s"},  // = MB60L-ZG-ZT-TY
    {"kud7u2l", nullptr, "TS0601", "_TZE200_ckud7u2l"},  // TS0601_thermostat
    {"TS0601", "_TZE284_n73badib", "TS0601", "_TZE200_nw1r9hp6"},  // TS0601_cover_3
    {"TS0601", "_TZE2841000000_hodyryli", "TS0601", "_TZE284_hodyryli"},  // = ZT08
    {"v90ladg", "_TYST11_wv90ladg", "TS0601", "_TZE200_wv90ladg"},  // HT-08
    {"dpplnsn", "_TYST11_2dpplnsn", "TS0601", "_TZE200_2dpplnsn"},  // HT-10
    {"TS0601", "_TZE2841000000_rccxox8p", "TS0601", "_TZE284_rccxox8p"},  // = PA-44Z
    {"TS0601", "_TZE284_qvzsq3s2", "TS0601", "_TZE200_m9skfctm"},  // PA-44Z
    {"5p1vj8r", nullptr, "TS0601", "_TZE200_t5p1vj8r"},  // TS0601_smoke_4
    {"TS0601", "_TZE284_aoah6bv8", "TS0601", "_TZE284_6ycgarab"},  // TS0601_smoke_co
    {"TS0601", "_TZE2841000000_6ycgarab", "TS0601", "_TZE284_6ycgarab"},  // = TS0601_smoke_co
    {"TS0601", "_TZE28C1000000_cjbofhxw", "TS0601", "_TZE284_cjbofhxw"},  // = PJ-MGW1203
    {"TS0601", "_TZE28C1000000_cvub6xbb", "TS0601", "_TZE284_cvub6xbb"},  // = TGM50-ZB
    {"TS0601", "_TZE28C1000000_fwondbzy", "TS0601", "_TZE200_ikvncluo"},  // = TS0601_smart_human_presence_sensor_1
    {"TS0601", "_TZE200_osmxri8y", "TS0601", "_TZE200_zyrdrmno"},  // ZB-Sm
    {"?B", "_TZE200_f1pvdgoh", "TS0601", "_TZE200_f1pvdgoh"},  // TS0601_pir
    {"TS0601", "_TZE2841000000_bw4ayyeh", "TS0601", "_TZE284_bw4ayyeh"},  // = ZD24_Presence_Sensor
    {"TS0601", "_TZE28C1000000_z5jz7wpo", "TS0601", "_TZE200_r32ctezx"},  // TS0601_fan_switch
    {"TS0601", "_TZE28C1000000_ac0fhfiq", "TS0601", "_TZE284_ac0fhfiq"},  // = TS0601_bidirectional_energy meter
    {"TS0601", "TZE204_7sjncirf", "TS0601", "_TZE200_7sjncirf"},  // TS0601_switch_10
    {"TS0601", "_TZE284_nvodulvi", "TS0601", "_TZE200_nvodulvi"},  // M9-zigbee-SL
    {"TS0601", "_TZE28C1000000_81yrt3lo", "TS0601", "_TZE284_81yrt3lo"},  // = PJ-1203A
    {"TS0601", "_TZE2841000000_zm8zpwas", "TS0601", "_TZE284_zm8zpwas"},  // = ZPV-01
    {"TS0601", "_TZE284_kv1nvirl", "TS0601", "_TZE284_q22avxbv"},  // TOQCB2-80
    {"TS0601", "_TZE2841000000_kyyu8rbj", "TS0601", "_TZE284_kyyu8rbj"},  // = ME201WZ
    {"TS0601", "_TZE2841000000_8se38w3c", "TS0601", "_TZE284_8se38w3c"},  // = TZ-ZT01_GA4
    {"TS0601", "_TZE2841000000_hdml1aav", "TS0601", "_TZE284_hdml1aav"},  // = ZS-300TF
};
constexpr const char* kWhd02Ts0001[] = {
    "_TZ3000_hktqahrq", "_TZ3000_q6a3tepg", "_TZ3000_skueekg3", "_TZ3000_npzfdcof", "_TZ3000_5ng23zjs",
    "_TZ3000_rmjr4ufz", "_TZ3000_v7gnj3ad", "_TZ3000_3a9beq8a", "_TZ3000_ark8nv4y", "_TZ3000_mx3vgyea",
    "_TZ3000_fdxihpp7", "_TZ3000_qsp2pwtf", "_TZ3000_kycczpw8", "_TZ3000_46t1rvdu", "_TZ3000_bhcpnvud",
    "_TZ3000_i9oy2rdq" };
constexpr const char* kWhd02Ts000f[] = {
    "_TZ3000_hktqahrq", "_TZ3000_m9af2l6g", "_TZ3000_mx3vgyea", "_TZ3000_skueekg3", "_TZ3000_dlhhrhs8",
    "_TZ3000_fdxihpp7" };
constexpr std::initializer_list<Ex> kExWhd02 = {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS},
                                                {"switch_type", SS}};
const Row kRowsT3c[] = {
    {"AY301Z", "AOYAN", "WHD02", kExWhd02},
    {"AY301Z", "Tuya", "WHD02", kExWhd02},
};
void w5_t3_batch_c() {
    std::printf("W5-T3 batch C\n");
    check_lands(kLandsT3c);
    check_rows(kRowsT3c);
    bool all = true;
    for (const char* m : kWhd02Ts0001) all &= resolves("TS0001", m, "WHD02");
    for (const char* m : kWhd02Ts000f) all &= resolves("TS000F", m, "WHD02");
    check(all, "WHD02: z2m's 22 TS0001 / TS000F ids (moved off the generic TS0001 / TS000F)");
    check(resolves("TS0001", "_TZ3000_zzzzzzzz", "TS0001") && resolves("TS000F", "_TZ3000_zzzzzzzz", "TS000F"),
          "the generic TS0001 / TS000F keep the rest");
    const PreparedDefinition& w = def_for("TS0001", "_TZ3000_hktqahrq");
    check(has_magic_packet(w) && configure_is(w, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}),
          "WHD02 configure: magic packet, bind genOnOff, reporting.onOff");
    check(r_bool(dispatch(w, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "state", true), "WHD02 state");
    check(approx(r_float(dispatch(w, 0x0006, 1, Report().u16(0x4001, 0x21, 30).span()), "countdown"), 30),
          "WHD02 countdown (onTime)");
    check(r_str(dispatch(w, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_on_behavior", "previous"),
          "WHD02 power_on_behavior (0x8002)");
    check(r_str(dispatch(w, 0xE001, 1, Report().u8(0xD030, 0x30, 2).span()), "switch_type", "momentary"),
          "WHD02 switch_type (0xE001 0xD030)");
    const Encoded cd = encode(w, "countdown", num(60));
    check(cd.ok && cd.cluster == 0x0006 && cd.frame.size() >= 6 && cd.frame[2] == 0x42 && cd.frame[4] == 60 &&
          cd.frame[5] == 0, "WHD02 countdown -> onWithTimedOff 60");
    check(is_write(encode(w, "switch_type", str("state")), 0xE001, 0xD030, 0x30, 1), "WHD02 switch_type write");
}

// ── W5-T4 batch A: TS0002 / TS0003 / TS0004 / TS0013 fall-through fingerprints ──
//
// 69 z2m fingerprints of 15 z2m definitions fell to the bare TS0002 / TS0003 / TS0004 / TS0013 definitions
// (their generated copies were neutered stubs). Rows: z2m's exposes evaluated per fingerprint (z2m.cjs with
// the fingerprint's manufacturer); inching_control_set left out (Tuya inchingSwitch class item, W6).
const Row kRowsT4A[] = {
    {"TS0002", "_TZ3000_aaifmpuq", "TS0002_power", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS0002", "_TZ3000_irrmjcgi", "TS0002_power", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS0002", "_TZ3000_huvxrx4i", "TS0002_power", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS0002", "_TZ3000_pxfjrzyj", "TS0002_power", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS0002", "_TZ3000_hopb2kjm", "TS0002_power", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}}},
    {"TS0002", "_TZ3000_fisb3ajo", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_5gey1ohx", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_mufwv0ry", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_54hjn4vs", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_aa5t61rh", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_in5qxhtt", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_ogpla3lh", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_i9w5mehz", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_mtnpt6ws", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_sjb7pafq", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0002", "_TZ3000_dershnvx", "TS0002_limited", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_rhkfbfcv", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_empogkya", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_lubfc1t5", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_lsunm46z", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_v4l4b0lp", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_uilitwsy", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_66fekqhh", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_ok0ggpk7", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_aknpkt02", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3210_xfbmf71h", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3210_ok0ggpk7", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_nwidmc4n", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_pfc7i3kt", "TS0003_switch_3_gang_with_backlight", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_type", SS}}},
    {"TS0003", "_TZ3000_fawk5xjv", "NFZB-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_bvij6kod", "NFZB-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_aracgljk", "NFZB-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3210_fawk5xjv", "NFZB-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3210_aracgljk", "NFZB-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_dyzkbcip", "Mercurio-3", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_4o16jdca", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_odzoiovu", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_f6pgzqob", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_hbic3ka3", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_lvhy15ix", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_mhhxxjrs", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_iv4eq7eh", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3210_aksyshpw", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0003", "_TZ3000_bu47m8pv", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    // Task 58: + the inching controls z2m shows for this one manufacturer (tuya.ts:10190 inchingSwitch predicate, lib/tuya.ts:907-933); the old row listed the other nine ids' 9 exposes.
    {"TS0003", "_TZ3000_mzcp0of6", "TS0003_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}}},
    {"TS0003", "_TZ3000_pf7swkqp", "TS0003_switch_module_3", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"switch_type", SS}}},
    {"TS0003", "_TZ3000_ly9apzky", "TS0003_switch_module_3", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_outage_memory", SS}, {"switch_type", SS}}},
    {"TS0003", "_TZ3000_ju82pu2b", "TW-03", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}}},
    {"TS0003", "_TZ3000_vsasbzkf", "TS0003_switch_module_1", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_nnwehhst", "TS0003_switch_module_1", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"backlight_mode", SS}}},
    {"TS0004", "_TZ3000_ltt60asa", "TS0004_switch_module", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0004", "_TZ3000_mmkbptmx", "TS0004_switch_module", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0004", "_TZ3000_liygxtcq", "TS0004_switch_module", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0013", "_TZ3000_ypgri8yz", "TS0013_switch_module", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_center", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0013", "_TZ3000_sznawwyw", "TS0013_switch_module", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_center", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0013", "_TZ3000_avotanj3", "TS0013_switch_module", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_center", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0013", "_TZ3000_t7ugva7q", "TS0013_switch_module", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_center", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0004", "_TZ3000_ncb6mkx8", "TS0004_fan_light_switch", {{"state_lights", SS}, {"state_low", SS}, {"state_medium", SS}, {"state_high", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_pv4puuxi", "TS0003_switch_3_gang", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_avky2mvc", "TS0003_switch_3_gang", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_785olaiq", "TS0003_switch_3_gang", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_qxcnwv26", "TS0003_switch_3_gang", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}, {"backlight_mode", SS}}},
    {"TS0003", "_TZ3000_3hjasqun", "TS0003_switch_3_gang", {{"state_left", SS}, {"state_center", SS}, {"state_right", SS}, {"power_on_behavior_left", SS}, {"power_on_behavior_center", SS}, {"power_on_behavior_right", SS}, {"backlight_mode", SS}}},
    {"TS0004", "_TZ3000_5ajpkyq6", "TS0004_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0004", "_TZ3000_knoj8lpk", "TS0004_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0004", "_TZ3000_3n2minvf", "TS0004_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0004", "_TZ3210_wts1g2oh", "TS0004_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    // Task 58: + the inching controls z2m shows for this one manufacturer (tuya.ts:22383 inchingSwitch predicate).
    {"TS0004", "_TZ3000_tyg4yiat", "TS0004_switch_module_2", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}, {"inching_control_4", W}, {"inching_time_4", W}}},
    {"TS0003", "_TZ3000_g9chy2ib", "TS0003_3_gang_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}}},
};

void w5_t4_batch_a() {
    std::printf("W5-T4 batch A\n");
    check_rows(kRowsT4A);
    // Configure = z2m: magic packet + genOnOff binds per gang, no reporting (TS0002_power: meter rows).
    const PreparedDefinition& pw = def_for("TS0002", "_TZ3000_aaifmpuq");
    check(has_magic_packet(pw) && configure_is(pw, {{1, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0006}},
        {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50},
         {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}), "TS0002_power configure");
    const PreparedDefinition& li = def_for("TS0002", "_TZ3000_mtnpt6ws");
    check(has_magic_packet(li) && configure_is(li, {{1, 0x0006}, {2, 0x0006}}, {}), "TS0002_limited configure");
    const PreparedDefinition& bl = def_for("TS0003", "_TZ3000_nwidmc4n");
    check(has_magic_packet(bl) && configure_is(bl, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}}, {}),
          "TS0003_switch_3_gang_with_backlight configure");
    const PreparedDefinition& me = def_for("TS0003", "_TZ3000_dyzkbcip");
    check(has_magic_packet(me) && configure_is(me, {}, {}), "Mercurio-3 configure: magic packet only");
    const PreparedDefinition& tm = def_for("TS0013", "_TZ3000_ypgri8yz");
    check(has_magic_packet(tm) && configure_is(tm, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}}, {}) &&
          tm.bindings_optional_count == 3 && tm.power_source_override == 0x01,
          "TS0013_switch_module configure (binds in try / catch) + forcePowerSource mains");
    const PreparedDefinition& fl = def_for("TS0004", "_TZ3000_ncb6mkx8");
    check(has_magic_packet(fl) && configure_is(fl, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}}, {}),
          "TS0004_fan_light_switch configure");

    // TS0002_power: meter keys bare (multiEndpointSkip); acCurrentDivisor 1000 / metering divisor 100 pinned.
    {
        const DispatchResult e = dispatch(pw, 0x0B04, 1,
            Report().u16(0x0505, 0x21, 231).u16(0x0508, 0x21, 1234).u16(0x050B, 0x29, 100).span());
        check(approx(r_float(e, "voltage"), 231) && approx(r_float(e, "current"), 1.23f) &&
              approx(r_float(e, "power"), 100), "TS0002_power voltage / current (/ 1000) / power bare");
        const DispatchResult m = dispatch(pw, 0x0702, 1, Report().raw(0x0000, 0x25, {0x39, 0x30, 0, 0, 0, 0}).span());
        check(approx(r_float(m, "energy"), 123.45f), "TS0002_power energy (/ 100) bare");
        check(r_str(dispatch(pw, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_on_behavior", "previous"),
              "TS0002_power power_on_behavior bare (0x8002)");
        check(r_float(dispatch(pw, 0x0006, 2, Report().u16(0x4001, 0x21, 60).span()), "countdown_l2") == 60,
              "TS0002_power countdown_l2");
        check(is_write(encode(pw, "power_on_behavior", str("on")), 0x0006, 0x8002, 0x30, 1),
              "TS0002_power power_on_behavior write");
    }
    // TS0002_limited: power_on_behavior per gang (0xE001 / 0xD010), switch type / indicator / backlight bare.
    {
        check(r_str(dispatch(li, 0xE001, 2, Report().u8(0xD010, 0x30, 1).span()), "power_on_behavior_l2", "on"),
              "TS0002_limited power_on_behavior_l2");
        check(r_str(dispatch(li, 0xE001, 1, Report().u8(0xD030, 0x30, 2).span()), "switch_type", "momentary"),
              "TS0002_limited switch_type bare");
        check(r_str(dispatch(li, 0x0006, 1, Report().u8(0x8001, 0x30, 3).span()), "indicator_mode", "on"),
              "TS0002_limited indicator_mode bare");
        check(r_bool(dispatch(li, 0x0006, 1, Report().u8(0x5000, 0x30, 1).span()), "backlight_mode", true),
              "TS0002_limited backlight_mode bare");
        check(r_bool(dispatch(li, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_l2", true),
              "TS0002_limited state_l2");
        check(is_write(encode(li, "power_on_behavior", str("previous")), 0xE001, 0xD010, 0x30, 2),
              "TS0002_limited power_on_behavior write");
    }
    // TS0003_switch_3_gang_with_backlight: z2m exposes one bare countdown (onOffCountdown is a predicate).
    {
        const PreparedDefinition& b1 = def_for("TS0003", "_TZ3000_rhkfbfcv");
        const DispatchResult c = dispatch(b1, 0x0006, 2, Report().u16(0x4001, 0x21, 60).span());
        check(r_float(c, "countdown") == 60 && !r_has(c, "countdown_l2"), "TS0003 backlight countdown bare");
        check(is_cmd(encode(b1, "countdown", num(30)), 0x0006, 0x42, {0x00, 30, 0, 30, 0}),
              "TS0003 backlight countdown write (onWithTimedOff)");
        check(r_str(dispatch(bl, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_outage_memory", "restore"),
              "TS0003 backlight power_outage_memory bare (_TZ3000_nwidmc4n)");
        check(is_write(encode(bl, "power_outage_memory", str("off")), 0x0006, 0x8002, 0x30, 0),
              "TS0003 backlight power_outage_memory write");
    }
    // left / center / right gangs (TS0013_switch_module, TS0003_switch_3_gang).
    check(r_bool(dispatch(tm, 0x0006, 3, Report().u8(0x0000, 0x10, 1).span()), "state_right", true),
          "TS0013_switch_module state_right");
    check(r_str(dispatch(def_for("TS0003", "_TZ3000_pv4puuxi"), 0xE001, 2, Report().u8(0xD010, 0x30, 2).span()),
                "power_on_behavior_center", "previous"), "TS0003_switch_3_gang power_on_behavior_center");
    // TS0004_fan_light_switch: lights 1, high 2, low 3, medium 4; own backlight_mode labels on 0x8001.
    check(r_bool(dispatch(fl, 0x0006, 4, Report().u8(0x0000, 0x10, 1).span()), "state_medium", true),
          "TS0004_fan_light_switch state_medium (endpoint 4)");
    check(r_str(dispatch(fl, 0x0006, 1, Report().u8(0x8001, 0x30, 2).span()), "backlight_mode", "red_on_blue_off"),
          "TS0004_fan_light_switch backlight_mode decode");
    check(is_write(encode(fl, "backlight_mode", str("pink_on_blue_off")), 0x0006, 0x8001, 0x30, 3),
          "TS0004_fan_light_switch backlight_mode write");
}

// ── W5-T4 batch B: named identity fixes ─────────────────────────────
//
// lumi.light.cwopcn03 → z2m XDD13LM (was ZNLDP14LM, which z2m v26.139.0 does not have); lumi.switch.l0acn1 →
// z2m DLKZMK12LM (was SSM-U02); TS0601 / _TZE28C1000000_gxbdnfrh already lands on TS0601_switch_6_gang's
// definition (the twin pass) — guarded here.
const Row kRowsT4B[] = {
    {"lumi.light.cwopcn03", "LUMI", "XDD13LM", {{"state", SS}, {"brightness", SS}, {"color_temp", SS},
        {"power_outage_count", S}, {"device_temperature", S}, {"power_outage_memory", SS}}},
    {"lumi.switch.l0acn1", "LUMI", "DLKZMK12LM", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS}}},
    {"lumi.switch.l0agl1", "LUMI", "SSM-U02", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS},
        {"power_outage_count", S}, {"device_temperature", S}}},
};

void w5_t4_batch_b() {
    std::printf("W5-T4 batch B\n");
    check_rows(kRowsT4B);
    // XDD13LM: lumiLight colorTempRange [175, 370].
    const PreparedDefinition& x = def_for("lumi.light.cwopcn03", "LUMI");
    const Expose* ct = find_expose(x, "color_temp");
    check(ct && ct->value_min == 175 && ct->value_max == 370, "XDD13LM color_temp 175 … 370");
    // lumi_specific heartbeat (0xFCC0 0x00F7) tag 100: z2m's default branch publishes the light's / relay's state.
    auto hb100 = [](const PreparedDefinition& d) {
        Report r(0x115F);
        r.raw(0x00F7, 0x41, {0x03, 0x64, 0x20, 0x01});
        return dispatch(d, 0xFCC0, 1, r.span());
    };
    check(r_bool(hb100(x), "state", true), "XDD13LM heartbeat tag 100 → state");
    const PreparedDefinition& dl = def_for("lumi.switch.l0acn1", "LUMI");
    check(r_bool(hb100(dl), "state", true), "DLKZMK12LM heartbeat tag 100 → state");
    check(r_bool(hb100(def_for("lumi.switch.l0agl1", "LUMI")), "state", true), "SSM-U02 heartbeat tag 100 → state");
    // DLKZMK12LM configure = SSM-U02's (bind genOnOff, onOff {0, 1 h, 0}), mains power source.
    check(configure_is(dl, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}) && dl.power_source_override == 0x01,
          "DLKZMK12LM configure + forcePowerSource");
    check(r_bool(dispatch(dl, 0x0006, 1, Report().u8(0x0000, 0x10, 1).span()), "state", true), "DLKZMK12LM state");
    // gxbdnfrh: both z2m ids on one definition with TS0601_switch_6_gang's 14 exposes.
    const PreparedDefinition& g1 = def_for("TS0601", "_TZE204_gxbdnfrh");
    const PreparedDefinition& g2 = def_for("TS0601", "_TZE28C1000000_gxbdnfrh");
    bool ok = &g1 == &g2 && g1.exposes_count == 14;
    for (const char* k : {"state_l1", "state_l6", "power_on_behavior", "indicator_mode", "countdown_l1", "countdown_l6"})
        ok &= has_expose(g1, k);
    check(ok, "_TZE28C1000000_gxbdnfrh on the _TZE204_gxbdnfrh (TS0601_switch_6_gang) definition");
}

// ── W5-T4 batch D: 1-gang / no-neutral / repeater fall-through fingerprints (neutered-stub class sweep) ──
//
// z2m fingerprints whose only ZHAC copy was a neutered stub, so they fell to the bare TS0001 / TS0011 /
// TS0012 / TS0207 definitions. Rows: z2m exposes per fingerprint (inching_control_set left out, W6).
const Row kRowsT4D[] = {
    {"TS0001", "_TZ3000_xkap8wtb", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_qnejhcsu", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_x3ewpzyr", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_mkhkxx1p", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_kqvb5akv", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_q8r0bbvy", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_g92baclx", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_qlai3277", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_qaabwu5c", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_qorepo2x", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_ikuxinvo", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_hzlsaltw", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_jsfzkftc", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_0ghwhypc", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_1adss9de", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_x8mbwtsz", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_iktiy8ue", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_zojh9vz7", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_gsat0axs", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_olo5jhjk", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_ahvrgyac", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_g5pzotdr", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_tgddllx4", "TS0001_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"switch_type", SS}, {"power_outage_memory", SS}}},
    {"TS0001", "_TZ3000_tqlv4ug4", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3210_tqlv4ug4", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_gjrubzje", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_tygpxwqa", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_4rbqgcuv", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_veu2v775", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_prits6g4", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3210_9hbau615", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_qamj2vnn", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_n6fqajob", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_9il3ag1z", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    // Task 58: + the inching controls z2m shows for this one manufacturer (tuya.ts:10344 inchingSwitch predicate).
    {"TS0001", "_TZ3000_afgzktgb", "TS0001_switch_module", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}}},
    {"TS0001", "_TZ3000_xfxpoxe0", "TS0001_switch_module", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_bmqxalil", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_w1tcofu8", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_ma3mhpx2", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_wijoqjk1", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_djhsq2ff", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_5rpu3r0d", "TS0001_switch_1_gang", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_bbebkwjk", "TS0001_switch_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_myaaknbq", "TS0001_switch_module_1", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_cpozgbrx", "TS0001_switch_module_1", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_drc9tuqb", "TS0001_switch_module_1", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_hk5bqzvk", "TS0001_switch_module_1", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_gbshwgag", "TS0001_switch_module_2", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_blhvsaqf", "TS0001_switch_module_2", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3000_qvmiyxuk", "TS0001_1_gang_switch", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}}},
    {"TS0001", "_TZ3000_65ajyxua", "FZB-1", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}}},
    {"TS0001", "_TZ3000_qq9ahj6z", "FZB-1", {{"state", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"inching_control_1", W}, {"inching_time_1", W}}},
    {"TS0011", "_TZ3000_qmi1cfuq", "TS0011_switch_module", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0011", "_TZ3000_txpirhfq", "TS0011_switch_module", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0011", "_TZ3000_ji4araar", "TS0011_switch_module", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0011", "_TZ3000_tw4ztbp4", "TS0011_switch_module", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0012", "_TZ3000_jl7qyupf", "TS0012_switch_module", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0012", "_TZ3000_nPGIPl5D", "TS0012_switch_module", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0012", "_TZ3000_kpatq5pq", "TS0012_switch_module", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0012", "_TZ3000_ljhbw1c9", "TS0012_switch_module", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0012", "_TZ3000_4zf0crgo", "TS0012_switch_module", {{"state_left", SS}, {"state_right", SS}, {"countdown_left", SS}, {"countdown_right", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS0001", "_TZ3000_pgq7ormg", "_TZ3000_pgq7ormg", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"switch_type", SS}, {"indicator_mode", SS}}},
    {"TS0001", "_TZ3210_fhx7lk3d", "CMA30651", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}}},
    {"TS0207", "_TZ3000_m0vaazab", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_ufttklsz", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_nkkl7uzv", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_misw04hq", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_nlsszmzl", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_gszjt2xx", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_wlquqiiz", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_5k5vh43t", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_kxlmv9ag", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_wmlc9p9z", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_shopg9ss", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_r80pzsb9", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_sgpbz53b", "TS0207_repeater", {}},
    {"TS0001", "_TZ3000_n0lphcok", "TS0207_repeater", {}},
    {"TS0207", "_TZ3000_n0lphcok", "TS0207_repeater", {}},
    {"TS0001", "_TZ3000_wn65ixz9", "TS0207_repeater", {}},
    {"TS0001", "_TZ3000_trdx8uxs", "TS0207_repeater", {}},
    {"TS0001", "_TZ3000_gdsvhfao", "TS0207_repeater", {}},
};

void w5_t4_batch_d() {
    std::printf("W5-T4 batch D\n");
    check_rows(kRowsT4D);
    // TS0001_power: z2m reporting branch, divisors pinned; _TZ3000_tgddllx4 binds genOnOff only and is polled.
    const PreparedDefinition& p = def_for("TS0001", "_TZ3000_qnejhcsu");
    check(has_magic_packet(p) && configure_is(p, {{1, 0x0006}, {1, 0x0B04}, {1, 0x0702}},
        {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50},
         {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}) && p.meter_poll == 0,
          "TS0001_power configure");
    const PreparedDefinition& pp = def_for("TS0001", "_TZ3000_tgddllx4");
    check(has_magic_packet(pp) && configure_is(pp, {{1, 0x0006}}, {}) &&
          pp.meter_poll == (kMeterPollElectrical | kMeterPollMetering), "TS0001_power _TZ3000_tgddllx4 polled");
    check(approx(r_float(dispatch(p, 0x0B04, 1, Report().u16(0x0508, 0x21, 2500).span()), "current"), 2.5f),
          "TS0001_power current / 1000");
    check(r_str(dispatch(p, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_outage_memory", "restore"),
          "TS0001_power power_outage_memory decode");
    check(is_write(encode(p, "power_outage_memory", str("on")), 0x0006, 0x8002, 0x30, 1),
          "TS0001_power power_outage_memory write");
    // TS0001_switch_module: bare countdown + power_outage_memory + switch_type.
    const PreparedDefinition& sm = def_for("TS0001", "_TZ3000_tqlv4ug4");
    check(has_magic_packet(sm) && configure_is(sm, {{1, 0x0006}}, {}), "TS0001_switch_module configure");
    check(r_float(dispatch(sm, 0x0006, 1, Report().u16(0x4001, 0x21, 90).span()), "countdown") == 90,
          "TS0001_switch_module countdown");
    // power_on_behavior: TS0001_switch_1_gang 0xE001 / 0xD010 (powerOnBehavior2), TS0001_switch_module_1 0x8002.
    check(r_str(dispatch(def_for("TS0001", "_TZ3000_bmqxalil"), 0xE001, 1, Report().u8(0xD010, 0x30, 2).span()),
                "power_on_behavior", "previous"), "TS0001_switch_1_gang power_on_behavior (0xD010)");
    check(r_str(dispatch(def_for("TS0001", "_TZ3000_myaaknbq"), 0x0006, 1, Report().u8(0x8002, 0x30, 1).span()),
                "power_on_behavior", "on"), "TS0001_switch_module_1 power_on_behavior (0x8002)");
    // No-neutral modules: mains power source; TS0012 left / right.
    const PreparedDefinition& t11 = def_for("TS0011", "_TZ3000_qmi1cfuq");
    check(t11.power_source_override == 0x01 && configure_is(t11, {{1, 0x0006}}, {}), "TS0011_switch_module mains");
    const PreparedDefinition& t12 = def_for("TS0012", "_TZ3000_jl7qyupf");
    check(t12.power_source_override == 0x01 && configure_is(t12, {{1, 0x0006}, {2, 0x0006}}, {}),
          "TS0012_switch_module mains + binds");
    check(r_bool(dispatch(t12, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_right", true),
          "TS0012_switch_module state_right");
    // TS0207_repeater: nothing to expose or configure (TS0207 and TS0001 ids).
    const PreparedDefinition& rp = def_for("TS0001", "_TZ3000_wn65ixz9");
    check(rp.exposes_count == 0 && rp.config_steps_count == 0 && rp.bindings_count == 0,
          "TS0207_repeater: no exposes, no configure");
}

// ── W5-T4 batch E: Livolo TI0001 (what the library can do of z2m's livolo.ts) ──
//
// z2m TI0001: fz livolo_switch_state (genOnOff onOff bits → state_left / state_right), livolo_switch_state_raw
// (old devices: [7C D2 15 D8 00 …] status in data[15]), livolo_new_switch_state_4gang (data[10] == 7 → data[14],
// data[10] == 13 → data[13]); no binds. Variant detection, prevent_disconnect and the 300 s poll are deferred
// (hub capabilities, see the W5-T4 report).
DispatchResult livolo_raw(const PreparedDefinition& def, std::initializer_list<std::uint8_t> bytes) {
    const std::vector<std::uint8_t> v(bytes);
    InboundApsFrame raw{};
    raw.cluster_id = 0x0001; raw.src_endpoint = 6; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(v.data(), v.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "Livolo raw frame decodes"); return DispatchResult{}; }
    msg.cluster = "genPowerCfg";
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}

void w5_t4_batch_e() {
    std::printf("W5-T4 batch E\n");
    const PreparedDefinition& ti = def_for("TI0001          ", "LIVOLO");
    check(ti.bindings_count == 0 && ti.reports_count == 0, "TI0001: no binds (z2m has no configure besides the poll)");
    // 4-gang report type 13: status in data[13].
    const DispatchResult n = livolo_raw(ti, {0x7A, 0xD1, 199, 147, 3, 24, 0, 75, 18, 0, 13, 1, 6, 0x0A, 0, 11});
    check(r_bool(n, "state_left", false) && r_bool(n, "state_right", true) && r_bool(n, "state_bottom_left", false) &&
          r_bool(n, "state_bottom_right", true), "TI0001 4-gang status, report type 13 (data[13])");
    // Old devices: malformed header 7C D2 15 D8 00, status in data[15].
    const DispatchResult o = livolo_raw(ti, {0x7C, 0xD2, 0x15, 0xD8, 0x00, 199, 147, 3, 24, 0, 75, 18, 0, 19, 7, 0x02});
    check(r_bool(o, "state_left", false) && r_bool(o, "state_right", true), "TI0001 old-device status (data[15])");
    // genOnOff onOff as a bit mask.
    const DispatchResult f = dispatch(ti, 0x0006, 6, Report().u8(0x0000, 0x20, 3).span());
    check(r_bool(f, "state_left", true) && r_bool(f, "state_right", true), "TI0001 genOnOff onOff bits → left / right");
}

// ── W5-T4 batch F: TS011F outlet / plug fall-through fingerprints (neutered-stub class sweep) ──
const Row kRowsT4F[] = {
    {"TS011F", "_TZ3000_mvn6jl7x", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_raviyuvk", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TYZB01_hlla45kx", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_92qd4sqa", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_zwaadvus", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_k6fvknrr", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_6s5dc9lx", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_helyqdvs", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_rgpqqmbj", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_8nyaanzb", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_iy2c3n6p", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_46vasa5h", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_qlmnxmac", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_sgb0xhwn", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_ph1joc22", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_sgb0xhwn", "TS011F_2_gang_wall", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_hyfvrar3", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_v1pdxuqq", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_8a833yls", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_bfn1w0mm", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_nzkqcvvs", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_rtcrrvia", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_ysiog9xi", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_o1jzcxou", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_nhqka112", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_uyrhiafs", "TS011F_plug_2", {{"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_3zofvcaa", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_pvlvoxvt", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_lqb7lcq9", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_lqb7lcq9", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_urjf5u18", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3210_8n4dn1ne", "TS011F_2_gang_2_usb_wall", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_8fdayfch", "TS011F_1", {{"state", SS}, {"power_on_behavior", SS}}},
    {"TS011F", "_TZ3000_1hwjutgo", "TS011F_1", {{"state", SS}, {"power_on_behavior", SS}}},
    {"TS011F", "_TZ3000_lnggrqqi", "TS011F_1", {{"state", SS}, {"power_on_behavior", SS}}},
    {"TS011F", "_TZ3000_tvuarksa", "TS011F_1", {{"state", SS}, {"power_on_behavior", SS}}},
    {"TS011F", "_TZ3000_rqbjepe8", "TS011F_4", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_uwkja6z1", "TS011F_4", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_in5s3wn1", "TS011F_switch_5_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"state_l5", SS}, {"power_outage_memory", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_wbloefbf", "TS011F_switch_5_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"state_l5", SS}, {"power_outage_memory", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_dlug3kbc", "TS011F_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_9tg32trw", "TS011F_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_outage_memory", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_wxtp7c5y", "TS011F_wall_outlet", {{"state", SS}, {"power_on_behavior", SS}, {"child_lock", SS}}},
    {"TS011F", "_TYZB01_mtunwanm", "TS011F_wall_outlet", {{"state", SS}, {"power_on_behavior", SS}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_oiymh3qu", "TS011F_socket_module", {{"state", SS}, {"power_on_behavior", SS}}},
};

void w5_t4_batch_f() {
    std::printf("W5-T4 batch F\n");
    check_rows(kRowsT4F);
    // Configure: tuyaBase's magic packet everywhere; binds / onOff reports as each z2m configure.
    const PreparedDefinition& wall = def_for("TS011F", "_TZ3000_mvn6jl7x");
    check(has_magic_packet(wall) && configure_is(wall, {}, {}), "TS011F_2_gang_wall configure: magic packet only");
    const PreparedDefinition& usb = def_for("TS011F", "_TZ3000_3zofvcaa");
    check(has_magic_packet(usb) && configure_is(usb, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}},
        {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}, {2, 0x0006, 0x0000, 0x10, 0, 3600, 0},
         {3, 0x0006, 0x0000, 0x10, 0, 3600, 0}, {4, 0x0006, 0x0000, 0x10, 0, 3600, 0}}),
          "TS011F_2_gang_2_usb_wall configure");
    const PreparedDefinition& p2 = def_for("TS011F", "_TZ3000_hyfvrar3");
    check(has_magic_packet(p2) && configure_is(p2, {{1, 0x0006}}, {}), "TS011F_plug_2 configure");
    const PreparedDefinition& sk = def_for("TS011F", "_TZ3000_oiymh3qu");
    check(has_magic_packet(sk) && configure_is(sk, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}),
          "TS011F_socket_module configure");
    const PreparedDefinition& f4 = def_for("TS011F", "_TZ3000_rqbjepe8");
    check(has_magic_packet(f4) && configure_is(f4, {}, {}) && f4.meter_poll == kMeterPollElectrical,
          "TS011F_4: no binds, electrical measurement polled");
    // Decodes / writes.
    check(r_str(dispatch(wall, 0x0006, 1, Report().u8(0x8001, 0x30, 2).span()), "backlight_mode", "high"),
          "TS011F_2_gang_wall backlight_mode high");
    check(is_write(encode(wall, "backlight_mode", str("medium")), 0x0006, 0x8001, 0x30, 1),
          "TS011F_2_gang_wall backlight_mode write");
    check(r_bool(dispatch(wall, 0x0006, 1, Report().u8(0x8000, 0x10, 1).span()), "child_lock", true),
          "TS011F_2_gang_wall child_lock bare");
    check(r_str(dispatch(wall, 0x0006, 2, Report().u8(0x8002, 0x30, 2).span()), "power_on_behavior", "previous"),
          "TS011F_2_gang_wall power_on_behavior bare (multiEndpointSkip)");
    check(approx(r_float(dispatch(f4, 0x0B04, 1, Report().u16(0x0508, 0x21, 1500).span()), "current"), 1.5f),
          "TS011F_4 current / 1000 bare");
    check(r_str(dispatch(f4, 0x0006, 1, Report().u8(0x8002, 0x30, 0).span()), "power_outage_memory", "off"),
          "TS011F_4 power_outage_memory");
    check(r_bool(dispatch(def_for("TS011F", "_TZ3000_in5s3wn1"), 0x0006, 5, Report().u8(0x0000, 0x10, 1).span()),
                 "state_l5", true), "TS011F_switch_5_gang state_l5");
    check(r_float(dispatch(def_for("TS011F", "_TZ3000_dlug3kbc"), 0x0006, 3, Report().u16(0x4001, 0x21, 5).span()),
                  "countdown_l3") == 5, "TS011F_3_gang countdown_l3");
}
// ── W5-T5: remaining fall-through families ───────────────────────────
//
// Same method as W5-T4: rows are z2m's own per-fingerprint exposes (z2m.cjs, exposes evaluated with each
// fingerprint's manufacturer name); every id must resolve to z2m's model with exactly those exposes.
// Ids added to an existing definition: resolution + z2m's exposes present (the count is that definition's own).
void check_rows_present(std::span<const Row> rows) {
    for (const Row& r : rows) {
        if (!resolves(r.zm, r.manu, r.model)) { check(false, "resolves to the z2m model"); continue; }
        const PreparedDefinition& d = def_for(r.zm, r.manu);
        for (const Ex& e : r.exposes) {
            const Expose* x = find_expose(d, e.name);
            if (!x || x->access != e.access) { std::printf("  %s: %s\n", r.model, e.name); check(false, "expose present"); }
        }
    }
}

// Batch A — IAS / scene remotes.
const Row kRowsT5A[] = {
    {"TS0215A", "_TZ3000_4fsgukof", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_wr2ucaj9", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_zsh6uat3", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_tj4pwzzm", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_2izubafb", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_pkfazisv", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_0dumfk2z", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_ssp0maqm", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_p3fph1go", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_9r5jaajv", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_nxdziqzc", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_irwuzilv", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_gjiggmio", "TS0215A_sos", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_p6ju8myv", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_0zrccfgx", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_fsiepnrh", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_ug1vtuzn", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_eo3dttwe", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_jwcixnrz", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_u2bbagu4", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0215A", "_TZ3000_8utxxtzr", "TS0215A_remote", {{"battery", S}, {"action", S}}},
    {"TS0041", "_TZ3000_fa9mlvja", "IH-K663", {{"battery", S}, {"voltage", S}, {"action", S}}},
    {"TS004F", "_TZ3000_r0o2dahu", "TS004F_6_button", {{"battery", S}, {"operation_mode", SS}, {"action", S}}},
    {"TS004F", "_TZ3000_g9g2xnch", "YSR-MINI-Z", {{"battery", S}, {"operation_mode", SS}, {"action", S}}},
    {"TS004F", "_TZ3000_pcqjmcud", "YSR-MINI-Z", {{"battery", S}, {"operation_mode", SS}, {"action", S}}},
};
const Row kRowsT5AAdded[] = {
    {"TS004F", "_TZ3000_1fqpj6qz", "ERS-10TZBVK-AA", {{"battery", S}, {"operation_mode", SS}, {"action", S}}},
    {"TS004F", "_TZ3000_wc3gjyp3", "ERS-10TZBVB-AA", {{"battery", S}, {"operation_mode", SS}, {"action", S}}},
    {"TS0043", "_TZ3000_sj7jbgks", "ZT-B-EU3", {{"battery", S}, {"action", S}}},
};

void w5_t5_batch_a() {
    std::printf("W5-T5 batch A\n");
    check_rows(kRowsT5A);
    check_rows_present(kRowsT5AAdded);
    const PreparedDefinition& sos = def_for("TS0215A", "_TZ3000_0dumfk2z");
    check(!has_magic_packet(sos) && configure_is(sos, {{1, 0x0001}, {1, 0x000A}, {1, 0x0000}, {1, 0x0501}, {1, 0x0500}},
        {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0}, {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0}}),
          "TS0215A_sos configure: 5 binds, battery % + voltage reports");
    const PreparedDefinition& rem = def_for("TS0215A", "_TZ3000_p6ju8myv");
    check(!has_magic_packet(rem) && configure_is(rem, {{1, 0x0001}, {1, 0x000A}, {1, 0x0000}, {1, 0x0501}, {1, 0x0500}}, {}),
          "TS0215A_remote configure: 5 binds, no reports");
    const PreparedDefinition& ih = def_for("TS0041", "_TZ3000_fa9mlvja");
    check(has_magic_packet(ih) && configure_is(ih, {}, {}), "IH-K663 configure: magic packet only");
    const PreparedDefinition& b6 = def_for("TS004F", "_TZ3000_r0o2dahu");
    check(has_magic_packet(b6) && configure_is(b6, {{1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006},
        {5, 0x0006}, {6, 0x0006}}, {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0}}) && b6.bindings_optional_count == 5,
          "TS004F_6_button configure: genOnOff binds on 2-6 optional");
    check(b6.config_steps_count >= 2 && b6.config_steps[1].op == ConfigStepOp::Write && b6.config_steps[1].attr_id == 0x8004 &&
          b6.config_steps[1].payload && b6.config_steps[1].payload[0] == 1, "TS004F_6_button configure writes operation mode event");
    const PreparedDefinition& ysr = def_for("TS004F", "_TZ3000_g9g2xnch");
    check(has_magic_packet(ysr) && configure_is(ysr, {{1, 0x0001}, {1, 0x0006}}, {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0}}) &&
          ysr.config_steps_count >= 2 && ysr.config_steps[1].op == ConfigStepOp::Write, "YSR-MINI-Z configure");
    // Decodes (z2m fz.command_emergency / command_arm / tuya on_off_action / operation_mode / command_on).
    check(r_str(dispatch(sos, 0x0501, 1, {0x01, 0x21, 0x02}), "action", "emergency"), "TS0215A_sos emergency");
    const DispatchResult arm = dispatch(rem, 0x0501, 1, {0x01, 0x22, 0x00, 0x03, 0x00, 0x00});
    check(r_str(arm, "action", "arm_all_zones") && r_float(arm, "action_zone") == 0, "TS0215A_remote arm_all_zones");
    check(r_str(dispatch(rem, 0x0501, 1, {0x01, 0x23, 0x02}), "action", "emergency"), "TS0215A_remote emergency");
    check(r_float(dispatch(sos, 0x0001, 1, Report().u8(0x0021, 0x20, 200).span()), "battery") == 100, "TS0215A_sos battery");
    check(r_str(dispatch(ih, 0x0006, 1, {0x01, 0x24, 0xFD, 0x02}), "action", "hold"), "IH-K663 hold, no button prefix");
    check(r_str(dispatch(b6, 0x0006, 3, {0x01, 0x25, 0xFD, 0x01}), "action", "3_double"), "TS004F_6_button 3_double");
    check(r_str(dispatch(b6, 0x0006, 1, {0x01, 0x26, 0x01}), "action", "on"), "TS004F_6_button command on: bare on");
    check(r_str(dispatch(b6, 0x0006, 1, Report().u8(0x8004, 0x30, 1).span()), "operation_mode", "event"),
          "TS004F_6_button operation_mode");
    check(is_write(encode(b6, "operation_mode", str("command")), 0x0006, 0x8004, 0x30, 0), "TS004F_6_button operation_mode write");
    check(r_str(dispatch(ysr, 0x0006, 4, {0x01, 0x27, 0xFD, 0x00}), "action", "4_single"), "YSR-MINI-Z 4_single");
    check(r_str(dispatch(ysr, 0x0006, 1, {0x01, 0x28, 0x00}), "action", "off"), "YSR-MINI-Z command off: bare off");
    check(r_str(dispatch(ysr, 0x0300, 1, {0x01, 0x29, 0x4C, 0x01, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}), "action",
                "color_temperature_step_up"), "YSR-MINI-Z color_temperature_step_up");
    check(r_str(dispatch(ysr, 0x0008, 1, {0x01, 0x2A, 0x03}), "action", "brightness_stop"), "YSR-MINI-Z brightness_stop");
}
// Batch B — TS0726 switches with scenes.
const Row kRowsT5B[] = {
    {"TS0726", "_TZ3002_l8bfzlcd", "TS0726_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"switch_mode", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_ovbvmhiq", "TS0726_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"switch_mode", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_wowrpxxu", "TS0726_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"switch_mode", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_1s0vfmtv", "TS0726_2_gang", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_gdwja9a7", "TS0726_2_gang", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_u7d3nes3", "TS0726_2_gang", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_icoxotza", "TS0726_2_gang", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"indicator_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_lcjsewlo", "TS0726_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_kfkqkjqe", "TS0726_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_wsspgtcd", "TS0726_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_s678wazd", "TS0726_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_uu4uircb", "TS0726_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_yptomml1", "TS0726_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_pw4ad2xa", "TS0726_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_82iab0pn", "TS0726_4_gang_switch_and_4_scene", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_57kqwetw", "TS0726_4_gang_switch_and_4_scene", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_9vcekkp1", "TS0726_multi_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"switch_mode", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_m4ah6bcz", "TS0726_multi_1_gang", {{"state", SS}, {"power_on_behavior", SS}, {"switch_mode", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_m3pafcnk", "TS0726_multi_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_m3pafcnk", "TS0726_multi_3_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_aewsvjcu", "TS0726_multi_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_phu8ygaw", "TS0726_multi_4_gang", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_qhyadm57", "TS0726_4_gang_switch_and_2_scene", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"backlight_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_sal078g8", "TS0726_switch_4g_2s", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_sfh0jtz0", "TS0726_switch_4g_2s", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_cumqn2av", "TS0726_switch_4g_2s", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_fhbcipep", "TS0726_switch_4g_2s", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_5kxl9esg", "TS0726_1_gang_scene_switch", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_jn2x20tg", "TS0726_1_gang_scene_switch", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_xkxgfxsg", "TS0726_1_gang_scene_switch", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_rncj86af", "TS0726_1_gang_scene_switch", {{"state", SS}, {"countdown", SS}, {"power_on_behavior", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_ezqbvrqz", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_ymv5vytn", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_6ahhkwyh", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_zjuvw9zf", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_a4kvf6zd", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_ohjmifiz", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_tlsvxhxc", "TS0726_2_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_noru9tix", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_rbnycsav", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_kq3kqwjt", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_ybtqbyk3", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_iedhxgyi", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_vsom92pp", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_cziew6eu", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_r2fgo9ks", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_vqrs45nj", "TS0726_3_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_rsylfthg", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_umdkr64x", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_hkaktryd", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_pzao9ls1", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ300A_vkflnsl0", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_eda6eitk", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3000_hurauima", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"backlight_mode", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
    {"TS0726", "_TZ3002_tdf2m4ch", "TS0726_4_gang_scene_switch", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"indicator_mode", SS}, {"switch_mode_l1", SS}, {"switch_mode_l2", SS}, {"switch_mode_l3", SS}, {"switch_mode_l4", SS}, {"action", S}}},
};

void w5_t5_batch_b() {
    std::printf("W5-T5 batch B\n");
    check_rows(kRowsT5B);
    const PreparedDefinition& g2 = def_for("TS0726", "_TZ3002_1s0vfmtv");
    check(has_magic_packet(g2) && configure_is(g2, {{1, 0x0006}, {2, 0x0006}}, {}) && g2.config_steps_count == 2 &&
          g2.config_steps[1].cluster_id == 0x0006, "TS0726_2_gang configure: magic packet, binds, indicator read");
    const PreparedDefinition& s48 = def_for("TS0726", "_TZ300A_57kqwetw");
    check(has_magic_packet(s48) && configure_is(s48, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006},
        {6, 0x0006}, {7, 0x0006}, {8, 0x0006}}, {}), "TS0726_4_gang_switch_and_4_scene configure: binds 1-8");
    const PreparedDefinition& s42 = def_for("TS0726", "_TZ3002_sal078g8");
    check(has_magic_packet(s42) && configure_is(s42, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006},
        {6, 0x0006}}, {}), "TS0726_switch_4g_2s configure");
    // fzLocal.TS0726_action: scene_<endpoint>.
    check(r_str(dispatch(g2, 0x0006, 2, {0x01, 0x31, 0xFD, 0x00}), "action", "scene_2"), "TS0726_2_gang scene_2");
    check(r_str(dispatch(s42, 0x0006, 6, {0x01, 0x32, 0xFD, 0x00}), "action", "scene_6"), "TS0726_switch_4g_2s scene_6");
    check(r_str(dispatch(s48, 0x0006, 8, {0x01, 0x33, 0xFD, 0x01}), "action", "scene_8"), "TS0726_4_gang_switch_and_4_scene scene_8");
    // switch_mode 0xE001 0xD020: write (all), decode (tuyaOnOff ones, per gang).
    check(is_write(encode(g2, "switch_mode", str("scene")), 0xE001, 0xD020, 0x30, 1), "TS0726_2_gang switch_mode write");
    check(r_str(dispatch(s42, 0xE001, 3, Report().u8(0xD020, 0x30, 1).span()), "switch_mode_l3", "scene"),
          "TS0726_switch_4g_2s switch_mode_l3");
    // indicator_mode none / relay / pos on genOnOff 0x8001.
    check(r_str(dispatch(g2, 0x0006, 1, Report().u8(0x8001, 0x30, 2).span()), "indicator_mode", "pos"),
          "TS0726_2_gang indicator_mode bare");
    const PreparedDefinition& g1s = def_for("TS0726", "_TZ3000_5kxl9esg");
    check(is_write(encode(g1s, "indicator_mode", str("relay")), 0x0006, 0x8001, 0x30, 1), "TS0726_1_gang_scene_switch indicator write");
    // power_on_behavior_2 per gang, backlight switch, bare countdown.
    check(r_str(dispatch(g2, 0xE001, 2, Report().u8(0xD010, 0x30, 2).span()), "power_on_behavior_l2", "previous"),
          "TS0726_2_gang power_on_behavior_l2");
    check(r_bool(dispatch(s42, 0x0006, 1, Report().u8(0x5000, 0x30, 1).span()), "backlight_mode", true),
          "TS0726_switch_4g_2s backlight_mode bare");
    check(is_write(encode(def_for("TS0726", "_TZ3000_m4ah6bcz"), "backlight_mode", str("ON")), 0x0006, 0x5000, 0x30, 1),
          "TS0726_multi_1_gang backlight_mode write");
    check(r_float(dispatch(def_for("TS0726", "_TZ3000_rsylfthg"), 0x0006, 2, Report().u16(0x4001, 0x21, 30).span()),
                  "countdown") == 30, "TS0726_4_gang_scene_switch bare countdown");
    check(r_float(dispatch(def_for("TS0726", "_TZ3000_ezqbvrqz"), 0x0006, 2, Report().u16(0x4001, 0x21, 30).span()),
                  "countdown_l2") == 30, "TS0726_2_gang_scene_switch countdown_l2");
    check(r_bool(dispatch(def_for("TS0726", "_TZ3000_kfkqkjqe"), 0x0006, 3, Report().u8(0x0000, 0x10, 1).span()),
                 "state_l3", true), "TS0726_3_gang state_l3");
}
// Batch C — metering / protection relays (TS011F family) + TS0001_power's firmware-dependent four.
const Row kRowsT5C[] = {
    {"TS011F", "_TZ3000_cayepv1a", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_lepzuhto", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_qystbcjg", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_zrm3oxsh", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_zv6x8bt2", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_yi0n4xfd", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_3o7r0mno", "TS011F_with_threshold", {{"temperature", S}, {"temperature_threshold", SS}, {"temperature_breaker", SS}, {"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_303avxxt", "TS011F_with_threshold", {{"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_ibefeicf", "TS011F_with_threshold", {{"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_zjchz7pd", "TS011F_with_threshold", {{"power_threshold", SS}, {"power_breaker", SS}, {"over_current_threshold", SS}, {"over_current_breaker", SS}, {"over_voltage_threshold", SS}, {"over_voltage_breaker", SS}, {"under_voltage_threshold", SS}, {"under_voltage_breaker", SS}, {"state", SS}, {"countdown", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"child_lock", SS}}},
    {"TS011F", "_TZ3000_8bxrzyxz", "TS011F_din_smart_relay", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3210_vbfp8eyv", "TS011F_din_smart_relay", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_qeuvnohg", "TS011F_din_smart_relay_polling", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_6l1pjfqe", "TS011F_din_smart_relay_polling", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_2iiimqs9", "TS011F_din_smart_relay_polling", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_viqwamhn", "TS011F_din_smart_relay_polling", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_ky0fq4ho", "TS011F_din_smart_relay_polling", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_7issjl2q", "ATMS1601Z", {{"state", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS0011", "_TZ3000_gzvniqjb", "ATMS1601Z", {{"state", SS}, {"power_outage_memory", SS}, {"indicator_mode", SS}}},
    {"TS011F", "_TZ3000_bep7ccew", "TS011F_2_gang_power", {{"state_left", SS}, {"state_right", SS}, {"power", S}, {"voltage", S}, {"current", S}, {"energy", S}}},
    {"TS011F", "_TZ3000_qiutut5y", "TS011F_quad_power1", {{"state_1", SS}, {"state_2", SS}, {"state_3", SS}, {"state_4", SS}}},
    {"TS011F", "_TZ3000_rul9yxcc", "SM-PW801EZ", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"child_lock", SS}}},
};

void w5_t5_batch_c() {
    std::printf("W5-T5 batch C\n");
    check_rows(kRowsT5C);
    // TS0001_power: the four manufacturers whose firmware z2m polls get the reporting branch (optional) + poll steps.
    for (const char* m : {"_TZ3000_xkap8wtb", "_TZ3000_x3ewpzyr", "_TZ3000_mkhkxx1p", "_TZ3000_kqvb5akv"}) {
        const PreparedDefinition& p = def_for("TS0001", m);
        bool polls = p.config_steps_count == 3 && is_poll_step(p.config_steps[1]) && is_poll_step(p.config_steps[2]) &&
                     p.config_steps[1].cluster_id == 0x0B04 && p.config_steps[1].payload_len == 6 &&
                     p.config_steps[2].cluster_id == 0x0702 && p.config_steps[1].wait_ms == 60;
        bool optional = p.reports_count == 4;
        for (std::size_t i = 0; i < p.reports_count; ++i) optional &= (p.reports[i].flags & kReportFlagOptional) != 0;
        check(has_magic_packet(p) && polls && optional && p.meter_poll == 0 &&
              configure_is(p, {{1, 0x0006}, {1, 0x0B04}, {1, 0x0702}},
                  {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50},
                   {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}),
              "TS0001_power firmware-dependent manufacturer: reports (optional) + 60 s polls");
    }
    const PreparedDefinition& base = def_for("TS0001", "_TZ3000_qnejhcsu");
    check(base.config_steps_count == 1 && base.reports_count == 4 && (base.reports[0].flags & kReportFlagOptional) == 0,
          "TS0001_power other manufacturers unchanged");
    // TS011F_with_threshold.
    const PreparedDefinition& th = def_for("TS011F", "_TZ3000_cayepv1a");
    check(has_magic_packet(th) && th.config_steps_count == 2 && th.config_steps[1].op == ConfigStepOp::Cmd &&
          th.config_steps[1].cluster_id == 0x0000 && th.config_steps[1].cmd_id == 0xF0 &&
          configure_is(th, {{1, 0x0402}, {1, 0x0006}, {1, 0x0B04}, {1, 0x0702}},
              {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50},
               {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}),
          "TS011F_with_threshold configure: magic packet, tuyaSetup, binds, meter reports");
    const DispatchResult e6 = dispatch(th, 0xE001, 1, {0x09, 0x41, 0xE6, 0x05, 0x01, 0x00, 0x50, 0x07, 0x00, 0x00, 0x0A});
    check(r_float(e6, "temperature_threshold") == 80 && r_bool(e6, "temperature_breaker", true) &&
          r_float(e6, "power_threshold") == 10 && r_bool(e6, "power_breaker", false), "TS011F_with_threshold setOptions2 decode");
    const DispatchResult e7 = dispatch(th, 0xE001, 1, {0x01, 0x42, 0xE7, 0x01, 0x01, 0x00, 0x3F, 0x03, 0x00, 0x01, 0x09,
                                                       0x04, 0x01, 0x00, 0xAA});
    check(r_float(e7, "over_current_threshold") == 63 && r_bool(e7, "over_current_breaker", true) &&
          r_float(e7, "over_voltage_threshold") == 265 && r_bool(e7, "over_voltage_breaker", false) &&
          r_float(e7, "under_voltage_threshold") == 170 && r_bool(e7, "under_voltage_breaker", true),
          "TS011F_with_threshold setOptions3 decode");
    g_kept = {{"over_voltage_breaker", "true"}, {"over_voltage_threshold", "250"}, {"power_threshold", "20"}};
    check(frame_is(encode_kept(th, "over_voltage_threshold", num(265)), 0xE001, {0x01, 0x00, 0xE7, 0x03, 0x01, 0x01, 0x09}),
          "TS011F_with_threshold over_voltage_threshold write (u16 BE)");
    check(frame_is(encode_kept(th, "over_voltage_breaker", str("OFF")), 0xE001, {0x01, 0x00, 0xE7, 0x03, 0x00, 0x00, 0xFA}),
          "TS011F_with_threshold over_voltage_breaker write (threshold low byte)");
    check(frame_is(encode_kept(th, "power_breaker", flag(true)), 0xE001, {0x01, 0x00, 0xE6, 0x07, 0x01, 0x00, 0x14}),
          "TS011F_with_threshold power_breaker write");
    check(!encode_kept(th, "temperature_threshold", num(70)).ok, "TS011F_with_threshold: threshold refused while its breaker is unknown");
    g_kept.clear();
    check(approx(r_float(dispatch(th, 0x0402, 1, Report().u16(0x0000, 0x29, 3550).span()), "temperature"), 35.5f),
          "TS011F_with_threshold temperature");
    check(approx(r_float(dispatch(th, 0x0B04, 1, Report().u16(0x0508, 0x21, 2500).span()), "current"), 2.5f),
          "TS011F_with_threshold current / 1000");
    // DIN relays.
    const PreparedDefinition& din = def_for("TS011F", "_TZ3000_8bxrzyxz");
    check(has_magic_packet(din) && din.meter_poll == 0 && configure_is(din, {{1, 0x0006}, {1, 0x0B04}, {1, 0x0702}},
        {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50},
         {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}), "TS011F_din_smart_relay configure");
    const PreparedDefinition& dinp = def_for("TS011F", "_TZ3000_qeuvnohg");
    check(dinp.meter_poll == kMeterPollElectrical && dinp.reports_count == 4, "TS011F_din_smart_relay_polling: reports + electrical poll");
    check(r_str(dispatch(din, 0x0006, 1, Report().u8(0x8001, 0x30, 2).span()), "indicator_mode", "off_on"),
          "TS011F_din_smart_relay indicator_mode off_on");
    check(is_write(encode(din, "indicator_mode", str("on_off")), 0x0006, 0x8001, 0x30, 1), "TS011F_din_smart_relay indicator_mode write");
    const PreparedDefinition& atms = def_for("TS0011", "_TZ3000_gzvniqjb");
    check(has_magic_packet(atms) && configure_is(atms, {{1, 0x0006}}, {}), "ATMS1601Z configure");
    check(r_str(dispatch(atms, 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()), "power_outage_memory", "restore"),
          "ATMS1601Z power_outage_memory");
    // m.onOff / m.electricityMeter devices.
    const PreparedDefinition& g2 = def_for("TS011F", "_TZ3000_bep7ccew");
    check(has_magic_packet(g2) && g2.bindings_count == 4 && g2.bindings_optional_count == 2 && g2.reports_count == 6 &&
          g2.reports[0].attr_id == 0x0000 && g2.config_steps_count == 5, "TS011F_2_gang_power configure: onOff + electricityMeter");
    check(r_bool(dispatch(g2, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_right", true), "TS011F_2_gang_power state_right");
    const PreparedDefinition& q = def_for("TS011F", "_TZ3000_qiutut5y");
    check(!has_magic_packet(q) && configure_is(q, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}},
        {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}, {2, 0x0006, 0x0000, 0x10, 0, 3600, 0}, {3, 0x0006, 0x0000, 0x10, 0, 3600, 0},
         {4, 0x0006, 0x0000, 0x10, 0, 3600, 0}}), "TS011F_quad_power1 configure");
    check(r_bool(dispatch(q, 0x0006, 3, Report().u8(0x0000, 0x10, 1).span()), "state_3", true), "TS011F_quad_power1 state_3");
    const PreparedDefinition& sm = def_for("TS011F", "_TZ3000_rul9yxcc");
    check(has_magic_packet(sm) && configure_is(sm, {}, {}), "SM-PW801EZ configure: magic packet only");
    check(r_bool(dispatch(sm, 0x0006, 2, Report().u8(0x8000, 0x10, 1).span()), "child_lock", true), "SM-PW801EZ child_lock bare");
}
// Batch C2 — more relay modules, the dual-rail blind.
const Row kRowsT5C2[] = {
    {"TS000F", "_TZ3000_xkap8wtb", "TS000F_power", {{"state", SS}, {"power", S}, {"current", S}, {"voltage", S}, {"energy", S}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS000F", "_TZ3218_n0jsuogs", "ZRM01", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS}}},
    {"TS000F", "_TZ3218_sgbsg6mr", "ZRM02", {{"state_l1", SS}, {"state_l2", SS}, {"power_outage_memory", SS}, {"switch_type_l1", SS}}},
    {"TS000F", "_TZ3000_hdc8bbha", "QS-Zigbee-SEC01-U", {{"state", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS000F", "_TZ3000_m8f3z8ju", "QS-Zigbee-SEC02-U", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}, {"switch_type", SS}}},
    {"TS000F", "_TZ3218_hdc8bbha", "QS-Zigbee-SEC01-DC", {{"state", SS}, {"power_outage_memory", SS}, {"switch_type", SS}}},
    {"TS000F", "_TZ3218_ya5d6wth", "TYZGTH4CH-D1RF", {{"state_l1", SS}, {"state_l2", SS}, {"state_l3", SS}, {"state_l4", SS}, {"countdown_l1", SS}, {"countdown_l2", SS}, {"countdown_l3", SS}, {"countdown_l4", SS}, {"power_on_behavior_l1", SS}, {"power_on_behavior_l2", SS}, {"power_on_behavior_l3", SS}, {"power_on_behavior_l4", SS}, {"temperature", S}, {"humidity", S}, {"inching_control_1", W}, {"inching_time_1", W}, {"inching_control_2", W}, {"inching_time_2", W}, {"inching_control_3", W}, {"inching_time_3", W}, {"inching_control_4", W}, {"inching_time_4", W}}},
    {"TS0011", "_TZ3000_uaa34g7v", "CSP041", {{"state", SS}}},
    {"TS0012", "_TZ3000_biakwrag", "CSP042", {{"state_l1", SS}, {"state_l2", SS}, {"power_on_behavior", SS}}},
    {"TS0301", "_TZE200_eatmkx5j", "TS0301_dual_rail_2", {{"state", SS}, {"position", SS}, {"state_bottom", SS}, {"position_bottom", SS}, {"state_top", SS}, {"position_top", SS}, {"battery", S}}},
};

void w5_t5_batch_c2() {
    std::printf("W5-T5 batch C2\n");
    check_rows(kRowsT5C2);
    const PreparedDefinition& pw = def_for("TS000F", "_TZ3000_xkap8wtb");
    check(has_magic_packet(pw) && configure_is(pw, {{1, 0x0006}, {1, 0x0B04}, {1, 0x0702}},
        {{1, 0x0B04, 0x0505, 0x21, 5, 3600, 5}, {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50}, {1, 0x0702, 0x0000, 0x25, 5, 3600, 257}}),
          "TS000F_power configure: no activePower report");
    check(approx(r_float(dispatch(pw, 0x0B04, 1, Report().u16(0x0508, 0x21, 1500).span()), "current"), 1.5f), "TS000F_power current / 1000");
    check(r_str(dispatch(pw, 0xE001, 1, Report().u8(0xD030, 0x30, 1).span()), "switch_type", "state"), "TS000F_power switch_type");
    const PreparedDefinition& z1 = def_for("TS000F", "_TZ3218_n0jsuogs");
    check(has_magic_packet(z1) && configure_is(z1, {}, {}) && z1.config_steps_count == 2 && z1.config_steps[1].cluster_id == 0x0006 &&
          z1.config_steps[1].manu_code == 0x1141, "ZRM01 configure: magic packet + switch_type read (0x1141)");
    check(r_str(dispatch(z1, 0x0006, 1, Report().u8(0x8001, 0x30, 0).span()), "switch_type", "momentary"), "ZRM01 switch_type");
    check(is_write(encode(z1, "switch_type", str("state")), 0x0006, 0x8001, 0x30, 2, 0x1141), "ZRM01 switch_type write (0x1141)");
    const PreparedDefinition& z2 = def_for("TS000F", "_TZ3218_sgbsg6mr");
    check(r_str(dispatch(z2, 0x0006, 1, Report().u8(0x8001, 0x30, 1).span()), "switch_type_l1", "toggle"), "ZRM02 switch_type_l1");
    check(!r_has(dispatch(z2, 0x0006, 2, Report().u8(0x8001, 0x30, 1).span()), "switch_type_l2"), "ZRM02 no switch_type_l2 (z2m: l1 only)");
    check(r_str(dispatch(z2, 0x0006, 2, Report().u8(0x8002, 0x30, 1).span()), "power_outage_memory", "on"), "ZRM02 power_outage_memory bare");
    const PreparedDefinition& s1 = def_for("TS000F", "_TZ3000_hdc8bbha");
    check(has_magic_packet(s1) && s1.power_source_override == 0x01 &&
          configure_is(s1, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}), "QS-Zigbee-SEC01-U configure + mains");
    check(r_str(dispatch(def_for("TS000F", "_TZ3000_m8f3z8ju"), 0xE001, 2, Report().u8(0xD030, 0x30, 2).span()), "switch_type",
                "momentary"), "QS-Zigbee-SEC02-U switch_type bare");
    const PreparedDefinition& dc = def_for("TS000F", "_TZ3218_hdc8bbha");
    check(has_magic_packet(dc) && dc.power_source_override == 0x01 && dc.config_steps_count == 2 &&
          configure_is(dc, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}), "QS-Zigbee-SEC01-DC configure + mains");
    const PreparedDefinition& th = def_for("TS000F", "_TZ3218_ya5d6wth");
    check(has_magic_packet(th) && configure_is(th, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}}, {}), "TYZGTH4CH-D1RF configure");
    const DispatchResult t = dispatch_dp(th, {dp_num(102, 235), dp_num(103, 55)});
    check(approx(r_float(t, "temperature"), 23.5f) && r_float(t, "humidity") == 55, "TYZGTH4CH-D1RF temperature / humidity DPs");
    check(r_float(dispatch(th, 0x0006, 3, Report().u16(0x4001, 0x21, 9).span()), "countdown_l3") == 9, "TYZGTH4CH-D1RF countdown_l3");
    check(r_str(dispatch(th, 0xE001, 4, Report().u8(0xD010, 0x30, 1).span()), "power_on_behavior_l4", "on"),
          "TYZGTH4CH-D1RF power_on_behavior_l4");
    const PreparedDefinition& c41 = def_for("TS0011", "_TZ3000_uaa34g7v");
    check(has_magic_packet(c41) && c41.power_source_override == 0x01 &&
          configure_is(c41, {{1, 0x0006}}, {{1, 0x0006, 0x0000, 0x10, 0, 65000, 1}}), "CSP041 configure + mains");   // Task 58: was {0, 3600, 0}; z2m m.onOff reporting {min 0, max 65000, change 1} (modernExtend.ts:633-637)
    check(r_str(dispatch(def_for("TS0012", "_TZ3000_biakwrag"), 0x0006, 2, Report().u8(0x8002, 0x30, 2).span()),
                "power_on_behavior", "previous"), "CSP042 power_on_behavior bare");
    // TS0301_dual_rail_2: one lift percentage, two rails.
    const PreparedDefinition& r = def_for("TS0301", "_TZE200_eatmkx5j");
    check(!has_magic_packet(r) && configure_is(r, {{1, 0x0102}, {1, 0x0001}},
        {{1, 0x0102, 0x0008, 0x20, 1, 65000, 1}, {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}), "TS0301_dual_rail_2 configure");
    const DispatchResult a = dispatch(r, 0x0102, 1, Report().u8(0x0008, 0x20, 75).span());
    check(r_float(a, "position") == 75 && r_str(a, "state", "OPEN") && r_float(a, "position_bottom") == 50 &&
          r_str(a, "state_bottom", "OPEN") && r_float(a, "position_top") == 0 && r_str(a, "state_top", "CLOSE"),
          "TS0301_dual_rail_2 lift 75");
    const DispatchResult b = dispatch(r, 0x0102, 1, Report().u8(0x0008, 0x20, 25).span());
    check(r_float(b, "position_bottom") == 0 && r_float(b, "position_top") == 50, "TS0301_dual_rail_2 lift 25");
    check(frame_is(encode(r, "position_bottom", num(50)), 0x0102, {0x01, 0x00, 0x05, 75}), "TS0301_dual_rail_2 position_bottom 50 -> lift 75");
    check(frame_is(encode(r, "position_top", num(100)), 0x0102, {0x01, 0x00, 0x05, 50}), "TS0301_dual_rail_2 position_top 100 -> lift 50");
    check(frame_is(encode(r, "state_top", str("OPEN")), 0x0102, {0x01, 0x00, 0x05, 50}), "TS0301_dual_rail_2 state_top OPEN");
    check(frame_is(encode(r, "state_bottom", str("STOP")), 0x0102, {0x01, 0x00, 0x02}), "TS0301_dual_rail_2 stop");
    check(frame_is(encode(r, "state", str("CLOSE")), 0x0102, {0x01, 0x00, 0x01}), "TS0301_dual_rail_2 state CLOSE -> downClose");
    check(frame_is(encode(r, "position", num(30)), 0x0102, {0x01, 0x00, 0x05, 30}), "TS0301_dual_rail_2 position 30");
}
// Batch D1 — TS110E dimmers, m.light dimmers, the ECODO repeater LED.
const Row kRowsT5D1[] = {
    {"TS110E", "_TZ3210_ngqk6jia", "TS110E_1gang_2", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"light_type", SS}, {"power_on_behavior", SS}, {"countdown", SS}}},
    {"TS110E", "_TZ3210_weaqkhab", "TS110E_1gang_2", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"light_type", SS}, {"power_on_behavior", SS}, {"countdown", SS}}},
    {"TS110E", "_TZ3210_o235agwx", "TS110E_1gang_2", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"light_type", SS}, {"power_on_behavior", SS}, {"countdown", SS}}},
    {"TS110E", "_TZ3210_k1msuvg6", "TS110E_1gang_2", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"switch_type", SS}, {"power_on_behavior", SS}, {"countdown", SS}}},
    {"TS110E", "_TZ3210_pagajpog", "TS110E_2gang_2", {{"power_on_behavior", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}}},
    {"TS110E", "_TZ3210_4ubylghk", "TS110E_2gang_2", {{"power_on_behavior", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}}},
    {"TS110E", "_TZ3210_vfwhhldz", "TS110E_2gang_2", {{"power_on_behavior", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}}},
    {"TS110E", "_TZ3210_3mpwqzuu", "TS110E_2gang_2", {{"power_on_behavior", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}}},
    {"TS110E", "_TZ3210_mt5xjoy6", "TS110E_2gang_2", {{"power_on_behavior", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}}},
    {"TS110E", "_TZ3210_guijtl8k", "QS-Zigbee-D04", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}}},
    {"TS110E", "_TZ3210_hquixjeg", "QS-Zigbee-D04", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}}},
    {"TS110E", "_TZ3210_ysfo0wla", "EKAC-T3095Z", {{"state", SS}, {"brightness", SS}, {"min_brightness", SS}, {"max_brightness", SS}, {"power_on_behavior", SS}}},
    {"TS110E", "_TZ3210_wdexaypg", "TS110E_2gang_1", {{"min_brightness_l1", SS}, {"max_brightness_l1", SS}, {"min_brightness_l2", SS}, {"max_brightness_l2", SS}, {"power_on_behavior", SS}, {"switch_type_l1", SS}, {"switch_type_l2", SS}, {"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}}},
    {"TS110F", "_TZ3000_estfrmup", "CSP051", {{"state", SS}, {"brightness", SS}, {"effect", W}, {"power_on_behavior", SS}}},
    {"TS110F", "_TZ3000_ktuoyvt5", "CSP051", {{"state", SS}, {"brightness", SS}, {"effect", W}, {"power_on_behavior", SS}}},
    {"TS110F", "_TZ3000_hexqj6ls", "CSP052", {{"state_l1", SS}, {"brightness_l1", SS}, {"state_l2", SS}, {"brightness_l2", SS}, {"effect_l1", W}, {"effect_l2", W}}},
    {"TS0501B", "_TZ3210_cmnwaylf", "ECD-ZB-REPEATER", {{"state", SS}, {"brightness", SS}, {"effect", W}, {"do_not_disturb", SS}}},
};

void w5_t5_batch_d1() {
    std::printf("W5-T5 batch D1\n");
    check_rows(kRowsT5D1);
    const PreparedDefinition& d1 = def_for("TS110E", "_TZ3210_ngqk6jia");
    check(has_magic_packet(d1) && configure_is(d1, {{1, 0x0006}, {1, 0x0008}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}),
          "TS110E_1gang_2 configure");
    const DispatchResult lv = dispatch(d1, 0x0008, 1, Report().u16(0xFC03, 0x21, 500).u16(0xF000, 0x21, 1000).u8(0xFC02, 0x20, 2).span());
    check(r_float(lv, "min_brightness") == 128 && r_float(lv, "brightness") == 255 && r_str(lv, "light_type", "halogen") &&
          !r_has(lv, "switch_type"), "TS110E_1gang_2 min_brightness / brightness 0-255 / light_type");
    const DispatchResult sw = dispatch(def_for("TS110E", "_TZ3210_k1msuvg6"), 0x0008, 1, Report().u8(0xFC02, 0x20, 2).span());
    check(r_str(sw, "switch_type", "state") && !r_has(sw, "light_type"), "TS110E_1gang_2 _TZ3210_k1msuvg6: 0xFC02 = switch_type");
    check(is_write(encode(d1, "min_brightness", num(128)), 0x0008, 0xFC03, 0x21, 500), "TS110E min_brightness write (1-255 -> 0-1000)");
    check(is_write(encode(d1, "max_brightness", num(255)), 0x0008, 0xFC04, 0x21, 1000), "TS110E max_brightness write");
    check(is_write(encode(d1, "light_type", str("incandescent")), 0x0008, 0xFC02, 0x20, 1), "TS110E light_type write");
    check(frame_is(encode(d1, "brightness", num(127)), 0x0008, {0x01, 0x00, 0xF0, 0xF4, 0x01, 100, 0}),
          "TS110E brightness -> moveToLevelTuya level 500, transtime 100");
    g_kept = {{"state", "OFF"}, {"brightness", "127"}};
    check(frame_is(encode_kept(d1, "brightness", num(127)), 0x0008, {0x01, 0x00, 0x01}),
          "TS110E brightness unchanged while OFF -> genOnOff on");
    g_kept.clear();
    check(frame_is(encode(d1, "countdown", num(60)), 0x0006, {0x01, 0x00, 0xF0, 60, 0, 0, 0}), "TS110E_1gang_2 countdown (tuyaCountdown)");
    const PreparedDefinition& d2 = def_for("TS110E", "_TZ3210_pagajpog");
    check(has_magic_packet(d2) && configure_is(d2, {{1, 0x0006}, {1, 0x0008}}, {{1, 0x0006, 0x0000, 0x10, 0, 3600, 0}}),
          "TS110E_2gang_2 configure: endpoint 1 only");
    check(r_float(dispatch(d2, 0x0008, 2, Report().u16(0xF000, 0x21, 500).span()), "brightness_l2") == 128, "TS110E_2gang_2 brightness_l2");
    check(r_str(dispatch(d2, 0x0008, 1, Report().u8(0xFC02, 0x20, 1).span()), "switch_type_l1", "toggle"), "TS110E_2gang_2 switch_type_l1");
    check(r_str(dispatch(d2, 0x0006, 2, Report().u8(0x8002, 0x30, 1).span()), "power_on_behavior", "on"), "TS110E_2gang_2 power_on_behavior bare");
    const PreparedDefinition& g1 = def_for("TS110E", "_TZ3210_wdexaypg");
    check(has_magic_packet(g1) && configure_is(g1, {{1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008}},
        {{1, 0x0006, 0x0000, 0x10, 0, 65000, 1}, {1, 0x0008, 0x0000, 0x20, 5, 65000, 1},
         {2, 0x0006, 0x0000, 0x10, 0, 65000, 1}, {2, 0x0008, 0x0000, 0x20, 5, 65000, 1}}), "TS110E_2gang_1 configure (m.light)");
    check(r_float(dispatch(g1, 0x0008, 2, Report().u8(0x0000, 0x20, 100).span()), "brightness_l2") == 100, "TS110E_2gang_1 brightness_l2");
    check(r_float(dispatch(g1, 0x0008, 1, Report().u16(0xFC04, 0x21, 1000).span()), "max_brightness_l1") == 255,
          "TS110E_2gang_1 max_brightness_l1");
    const PreparedDefinition& qs = def_for("TS110E", "_TZ3210_guijtl8k");
    check(has_magic_packet(qs) && qs.bindings_count == 2, "QS-Zigbee-D04 configure");
    check(r_str(dispatch(def_for("TS110E", "_TZ3210_ysfo0wla"), 0x0006, 1, Report().u8(0x8002, 0x30, 2).span()),
                "power_on_behavior", "previous"), "EKAC-T3095Z power_on_behavior");
    const PreparedDefinition& c51 = def_for("TS110F", "_TZ3000_estfrmup");
    check(!has_magic_packet(c51) && configure_is(c51, {}, {}), "CSP051 configure: nothing");
    check(r_str(dispatch(c51, 0x0006, 1, Report().u8(0x4003, 0x30, 2).span()), "power_on_behavior", "toggle"),
          "CSP051 power_on_behavior (startUpOnOff)");
    const PreparedDefinition& c52 = def_for("TS110F", "_TZ3000_hexqj6ls");
    check(!has_magic_packet(c52) && c52.bindings_count == 4 && c52.reports_count == 4, "CSP052 configure (m.light per gang)");
    check(r_bool(dispatch(c52, 0x0006, 2, Report().u8(0x0000, 0x10, 1).span()), "state_l2", true), "CSP052 state_l2");
    const PreparedDefinition& ecd = def_for("TS0501B", "_TZ3210_cmnwaylf");
    check(!has_magic_packet(ecd) && configure_is(ecd, {}, {}), "ECD-ZB-REPEATER configure: nothing");
    check(encode(ecd, "do_not_disturb", flag(true)).ok && encode(ecd, "do_not_disturb", flag(true)).cluster == 0x0300,
          "ECD-ZB-REPEATER do_not_disturb write");
    check(r_float(dispatch(ecd, 0x0008, 1, Report().u16(0xF000, 0x21, 500).span()), "brightness") == 128, "ECD-ZB-REPEATER tuya brightness");
}
// Batch E — PIR / door sensors with Tuya extras; ids added to existing definitions.
const Row kRowsT5E[] = {
    {"TS0202", "_TZ3000_mcxw5ehu", "IH012-RT01", {{"battery", S}, {"voltage", S}, {"sensitivity", SS}, {"keep_time", SS}, {"occupancy", S}, {"battery_low", S}}},
    {"TS0202", "_TZ3000_6ygjfyll", "IH012-RT01", {{"battery", S}, {"voltage", S}, {"sensitivity", SS}, {"keep_time", SS}, {"occupancy", S}, {"battery_low", S}}},
    {"TS0202", "_TZ3040_6ygjfyll", "IH012-RT01", {{"battery", S}, {"voltage", S}, {"sensitivity", SS}, {"keep_time", SS}, {"occupancy", S}, {"battery_low", S}}},
    {"TS0202", "_TZ3000_msl6wxk9", "IH012-RT01", {{"battery", S}, {"voltage", S}, {"sensitivity", SS}, {"keep_time", SS}, {"occupancy", S}, {"battery_low", S}}},
    {"TS0202", "_TZ3000_o4mkahkc", "IH012-RT02", {{"occupancy", S}, {"battery_low", S}, {"tamper", S}, {"battery", S}, {"voltage", S}, {"sensitivity", SS}, {"keep_time", SS}}},
    {"TS0202", "_TZ3040_fwxuzcf4", "ZM-35H-Q", {{"occupancy", S}, {"battery_low", S}, {"battery", S}, {"sensitivity", SS}, {"keep_time", SS}}},
    {"TS0202", "_TZ3040_msl6wxk9", "ZM-35H-Q", {{"occupancy", S}, {"battery_low", S}, {"battery", S}, {"sensitivity", SS}, {"keep_time", SS}}},
    {"TS0202", "_TZ3210_cwamkvua", "TS0202_2", {{"battery", S}, {"voltage", S}, {"occupancy", S}, {"light", S}, {"action", S}}},
    {"TS0203", "_TZ3210_jowhpxop", "TS0203_1", {{"contact", S}, {"battery_low", S}, {"tamper", S}, {"battery", S}, {"voltage", S}, {"action", S}}},
};
const Row kRowsT5EAdded[] = {

    {"TS1201", "_TZ3290_lidgqyzu", "ZS05", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS030F", "_TZ3210_rundhkxp", "ADCBZI01", {{"position", SS}}},
};

void w5_t5_batch_e() {
    std::printf("W5-T5 batch E\n");
    check_rows(kRowsT5E);
    check_rows_present(kRowsT5EAdded);
    // ZC-W1 brought to z2m while its TS0202 id moves onto it: exactly z2m's exposes + m.temperature / humidity / battery.
    const Row zc[] = {{"TS0202", "Zbeacon", "ZC-W1", {{"temperature", S}, {"humidity", S}, {"battery", S}}},
                      {"TS0203", "Zbeacon", "ZC-W1", {{"temperature", S}, {"humidity", S}, {"battery", S}}}};
    check_rows(zc);
    const PreparedDefinition& zcw = def_for("TS0202", "Zbeacon");
    check(configure_is(zcw, {{1, 0x0402}, {1, 0x0405}, {1, 0x0001}}, {{1, 0x0402, 0x0000, 0x29, 10, 3600, 100},
        {1, 0x0405, 0x0000, 0x21, 10, 3600, 100}, {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10}}), "ZC-W1 configure");
    check(approx(r_float(dispatch(zcw, 0x0402, 1, Report().u16(0x0000, 0x29, 2150).span()), "temperature"), 21.5f), "ZC-W1 temperature");
    const PreparedDefinition& r1 = def_for("TS0202", "_TZ3000_mcxw5ehu");
    check(!has_magic_packet(r1) && configure_is(r1, {{1, 0x0001}},
        {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0}, {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0}}), "IH012-RT01 configure");
    const DispatchResult z = dispatch(r1, 0x0500, 1, Report().u8(0x0013, 0x20, 2).u8(0xF001, 0x20, 1).span());
    check(r_str(z, "sensitivity", "high") && r_str(z, "keep_time", "60"), "IH012-RT01 sensitivity / keep_time");
    check(is_write(encode(r1, "keep_time", str("120")), 0x0500, 0xF001, 0x20, 2), "IH012-RT01 keep_time write");
    check(is_write(encode(r1, "sensitivity", str("low")), 0x0500, 0x0013, 0x20, 0), "IH012-RT01 sensitivity write");
    check(r_bool(dispatch(r1, 0x0500, 1, {0x09, 0x51, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00}), "occupancy", true),
          "IH012-RT01 occupancy (zone status change)");
    const PreparedDefinition& r2 = def_for("TS0202", "_TZ3000_o4mkahkc");
    check(!has_magic_packet(r2) && r2.bindings_count == 1 && r2.reports_count == 2, "IH012-RT02 configure");
    const PreparedDefinition& zm = def_for("TS0202", "_TZ3040_fwxuzcf4");
    check(has_magic_packet(zm) && configure_is(zm, {}, {}), "ZM-35H-Q configure: magic packet");
    const PreparedDefinition& t2 = def_for("TS0202", "_TZ3210_cwamkvua");
    check(has_magic_packet(t2) && configure_is(t2, {}, {{1, 0x0001, 0x0021, 0x20, 3600, 65000, 0}, {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0}}),
          "TS0202_2 configure: magic packet + battery reports, no bind");
    const DispatchResult d = dispatch_dp(t2, {dp_bool(102, true), dp_enum(101, 1)});
    check(r_str(d, "light", "bright") && r_str(d, "action", "double"), "TS0202_2 light / action DPs");
    check(r_str(dispatch_dp(t2, {dp_bool(102, false)}), "light", "dark"), "TS0202_2 light dark");
    const PreparedDefinition& t3 = def_for("TS0203", "_TZ3210_jowhpxop");
    check(r_str(dispatch_dp(t3, {dp_enum(101, 2)}), "action", "hold"), "TS0203_1 action hold");
    check(r_bool(dispatch(t3, 0x0500, 1, {0x09, 0x52, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}), "contact", false),
          "TS0203_1 contact open");
}
// Batch F — Moes MS-108ZR curtain module, Tuya ZS06 IR remote (z2m's TS1201 model).
const Row kRowsT5F[] = {
    {"TS130F", "_TZ3000_1dd0d5yi", "MS-108ZR", {{"state", SS}, {"position", SS}, {"calibration_time", SS}, {"moving", S}, {"motor_reversal", SS}, {"switch_type", SS}}},
    {"TS1201", "_TZ3290_rlkmy85q4pzoxobl", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_jxvzqatwgsaqzx1u", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_lypnqvlem5eq1ree", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_yac64inudpovoaba", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_uc8lwbi2", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_8xzb2ghn", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "_TZ3290_s6ezpa3j", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
    {"TS1201", "x", "ZS06", {{"learn_ir_code", W}, {"learned_ir_code", S}, {"ir_code_to_send", W}}},
};

void w5_t5_batch_f() {
    std::printf("W5-T5 batch F\n");
    check_rows(kRowsT5F);
    const PreparedDefinition& ms = def_for("TS130F", "_TZ3000_1dd0d5yi");
    check(has_magic_packet(ms) && configure_is(ms, {}, {}) && ms.config_steps_count == 2 && ms.config_steps[1].cluster_id == 0x0102,
          "MS-108ZR configure: magic packet + switch type read");
    const DispatchResult c = dispatch(ms, 0x0102, 1, Report().u8(0x0008, 0x20, 30).u16(0xF003, 0x21, 250).span());
    check(r_float(c, "position") == 30 && approx(r_float(c, "calibration_time"), 25.0f), "MS-108ZR position (coverInverted) + calibration_time");
    check(is_write(encode(ms, "calibration_time", num(30)), 0x0102, 0xF003, 0x21, 300), "MS-108ZR calibration_time write (x 10)");
    const PreparedDefinition& ir = def_for("TS1201", "_TZ3290_uc8lwbi2");
    check(!has_magic_packet(ir) && configure_is(ir, {}, {}), "ZS06 configure: nothing");
    check(std::strcmp(model_of("TS1201", "_TZ3290_u9xac5rv"), "ZS05") == 0 && std::strcmp(model_of("TS1201", "_TZ3290_lidgqyzu"), "ZS05") == 0,
          "TS1201: WMUN ZS05 ids keep their definition");
    check(encode(ir, "learn_ir_code", flag(true)).ok, "ZS06 learn_ir_code write");
}
// ── C10 phase B: definition polls, JSON text values, object values in a set, state-only writes ──
// The first converter that claims `key`: its result and frame (a state-only write is true with no frame).
struct TzOut { bool ok = false; std::vector<std::uint8_t> frame; std::uint16_t cluster = 0; std::uint8_t endpoint = 0; };
TzOut tz(const PreparedDefinition& def, const char* key, const Value& v) {
    TzOut o{};
    RuntimeContext& ctx = fix_ctx();
    std::uint8_t buf[64] = {};
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || !c->key || std::strcmp(c->key, key) != 0) continue;
        std::size_t n = 0;
        o.ok = c->fn(key, v, *c, def, ctx, std::span<std::uint8_t>(buf, sizeof buf), n);
        o.frame.assign(buf, buf + n);
        o.cluster = c->cluster_id;
        o.endpoint = c->endpoint;
        return o;
    }
    return o;
}
bool state_only_ok(const TzOut& o) { return o.ok && o.frame.empty(); }
const char* r_text(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef ? v->str : nullptr;
}
std::size_t count_sent(char kind, std::uint16_t cluster, std::uint8_t ep = 0) {
    std::size_t n = 0;
    for (const Sent& x : g_sent) n += x.kind == kind && x.cluster == cluster && (!ep || x.ep == ep);
    return n;
}

void c10b_json_reader() {
    std::printf("C10 phase B: library JSON reader\n");
    JsonSpan o, v, w;
    const char* text = " {\"a\": [1, -2.5e1, {\"b\": \"x\\\"y\\u00e9\"}], \"c\": true, \"a2\": null, \"c\": false} ";
    double d = 0;
    bool b = true;
    char buf[16];
    check(json_parse(text, kTextMax + 1, o) && o.kind() == '{', "json: an object");
    check(json_member(o, "a", v) && json_count(v) == 3 && json_at(v, 1, w) && json_number(w, d) && d == -25,
          "json: array element number");
    check(json_at(v, 2, w) && json_member(w, "b", w) && json_string(w, buf, sizeof buf) &&
          std::strcmp(buf, "x\"y\xC3\xA9") == 0, "json: string escapes");
    check(json_member(o, "c", v) && json_bool(v, b) && !b, "json: a repeated key takes the last value");
    check(json_member(o, "a2", v) && json_is_null(v) && !json_member(o, "zz", v), "json: null / absent");
    check(!json_parse("{\"a\":1} x", 64, o) && !json_parse("{\"a\":}", 64, o) && !json_parse("[1,]", 64, o) &&
          !json_parse("\"a\x01\"", 64, o) && !json_parse("01", 64, o) && !json_parse("{\"a\":1}", 4, o),
          "json: malformed / unbounded text refused");
    check(json_parse("[[[[[[[[1]]]]]]]]", 64, o) && !json_parse("[[[[[[[[[1]]]]]]]]]", 64, o),
          "json: nesting bounded at 8");
    check(json_parse("\"abcdefghijklmnopq\"", 64, o) && !json_string(o, buf, sizeof buf), "json: string past the buffer");
    // Fix round 1 (M2): a span built by hand over malformed text gives false, not a null dereference.
    const char* bad = "{\"a\" 1, \"b\":}";
    check(!json_member(JsonSpan{bad, std::strlen(bad)}, "b", v) && !json_at(JsonSpan{"[1,}", 4}, 1, v) &&
          !json_member(JsonSpan{"{\"a\":}", 6}, "a", v), "json: a hand-made span over malformed text gives false");
}

void c10b_polls() {
    std::printf("C10 phase B: definition polls\n");
    // run_configure leaves the flagged Read / Callback steps to the hub; a flagged Cmd is no poll and still runs.
    static constexpr std::uint8_t kIds[] = { 0x00, 0x00 };
    static constexpr ConfigStep kSteps[] = {
        {ConfigStepOp::Read, 1, 0x0006, 0, kStepFlagPoll, kIds, 2, 60, 0},
        {ConfigStepOp::Read, 1, 0x0008, 0, 0, kIds, 2, 0, 0},
        {ConfigStepOp::Callback, 1, 0, 0, kStepFlagPoll, nullptr, 0, 0, 0},
        {ConfigStepOp::Cmd, 1, 0x0006, 0x01, kStepFlagPoll, nullptr, 0, 0, 0} };
    PreparedDefinition d{};
    d.config_steps = kSteps;
    d.config_steps_count = sizeof kSteps / sizeof kSteps[0];
    g_sent.clear();
    const bool ok = run_configure(d, fix_ctx());
    check(ok && g_sent.size() == 2 && g_sent[0].kind == 'r' && g_sent[0].cluster == 0x0008 && g_sent[1].kind == 'c',
          "run_configure skips the poll steps (a null callback slot would have failed configure)");

    // FP400: fp400_room and fp400_zones every 60 s.
    constexpr std::uint16_t L = 0x115F;
    const PreparedDefinition& fp = def_for("lumi.models.4447_8295", "Aqara");
    std::vector<const ConfigStep*> polls;
    for (std::size_t i = 0; i < fp.config_steps_count; ++i)
        if (is_poll_step(fp.config_steps[i])) polls.push_back(&fp.config_steps[i]);
    check(polls.size() == 2 && polls[0]->op == ConfigStepOp::Callback && polls[0]->wait_ms == 60 &&
          polls[1]->wait_ms == 15, "FP400 polls: room 60 s, zones 15 s");
    if (polls.size() != 2) return;
    const auto run = [&](const ConfigStep* s) {
        g_sent.clear();
        return fp.config_callbacks[s->cmd_id](0, s->endpoint, fix_ctx());
    };
    check(run(polls[0]) && g_sent.size() == 2 && g_sent[0].cluster == 0xFC0B && g_sent[0].body == std::vector<std::uint8_t>{2, 0} &&
          g_sent[0].manu == L && g_sent[1].cluster == 0xFC0C && g_sent[1].body == std::vector<std::uint8_t>{7, 0},
          "FP400 fp400_room reads people and activity");
    // fp400_zones: every 15 s, at most 5 frames a call, 3..10 covered in 4 calls (C10 phase B fix round 1, I2).
    g_fix_store = {};
    std::size_t most = 0;
    std::vector<std::uint8_t> idread, occread;
    for (int call = 0; call < 4; ++call) {
        run(polls[1]);
        most = std::max(most, g_sent.size());
        for (const Sent& x : g_sent) {
            if (x.kind == 'r' && x.cluster == 0xFC0B && x.ep >= 3) idread.push_back(x.ep);
            if (x.kind == 'r' && x.cluster == 0x0406) occread.push_back(x.ep);
        }
        if (call == 0) check(count_sent('r', 0xFC0B, 1) == 1, "FP400 the sweep starts with childEndpointList");
    }
    check(polls[1]->wait_ms == 15 && most <= 5 && idread.size() == 8 && occread.size() == 8,
          "FP400 fp400_zones: <= 5 frames a call, every zone endpoint once in 4 calls");
    const std::vector<std::uint8_t> zones35{0x1C, 0x5F, 0x11, 0x01, 0x01, 0x00, 0x00, 0x00, 0x48, 0x20, 0x02, 0x00, 0x03, 0x05};
    g_sent.clear();
    dispatch_kept(fp, 0xFC0B, 1, zones35);
    check(g_sent.empty(), "FP400 zone answer: nothing sent from the receive path");
    run(polls[1]);
    check(g_sent.size() == 5 && count_sent('b', 0x0406) == 2 && count_sent('p', 0x0406) == 2 && count_sent('r', 0xFC0A) == 1,
          "FP400 next call: zones 3 / 5 shared, zone list read (5 frames)");
    occread.clear();
    for (int call = 0; call < 4; ++call) {
        run(polls[1]);
        for (const Sent& x : g_sent) if (x.kind == 'r' && x.cluster == 0x0406) occread.push_back(x.ep);
    }
    check(occread.size() == 6 && std::count(occread.begin(), occread.end(), 3) == 0 &&
          std::count(occread.begin(), occread.end(), 5) == 0, "FP400 occupancy read only where no reporting entry");
    g_sent.clear();
    dispatch_kept(fp, 0xFC0B, 1, zones35);
    run(polls[1]);
    check(count_sent('b', 0x0406) == 0 && count_sent('p', 0x0406) == 0 && count_sent('r', 0xFC0A) == 0,
          "FP400 unchanged zones: nothing shared or listed again");
    dispatch_kept(fp, 0xFC0B, 1, {0x1C, 0x5F, 0x11, 0x01, 0x01, 0x00, 0x00, 0x00, 0x48, 0x20, 0x01, 0x00, 0x03});
    run(polls[1]);
    bool freed5 = false;
    for (const Sent& x : g_sent) freed5 |= x.kind == 'p' && x.ep == 5 && x.body[5] == 0xFF && x.body[6] == 0xFF;
    check(freed5 && count_sent('b', 0x0406) == 0 && count_sent('r', 0xFC0A) == 1 && g_sent.size() == 2,
          "FP400 zone 5 gone: its entry freed, the list read");
    // I1: six zones (list order 8, 3, 4, 5, 6, 7): the three lowest zone endpoints (z2m fp400ReadZoneEndpoints
    // filters its endpoint list, W6-T7c2) take the sensor's three zone entries, the others stay polled for
    // occupancy; the share spreads over calls of at most 5 frames.
    dispatch_kept(fp, 0xFC0B, 1, {0x1C, 0x5F, 0x11, 0x01, 0x01, 0x00, 0x00, 0x00, 0x48, 0x20, 0x06, 0x00,
                                  0x08, 0x03, 0x04, 0x05, 0x06, 0x07});
    std::vector<std::uint8_t> bound;
    for (int call = 0; call < 2; ++call) {
        run(polls[1]);
        check(g_sent.size() <= 5, "FP400 share call within 5 frames");
        for (const Sent& x : g_sent) if (x.kind == 'b') bound.push_back(x.ep);
    }
    std::sort(bound.begin(), bound.end());
    check(bound == std::vector<std::uint8_t>{4, 5}, "FP400 3 already reported; 4 and 5 complete the lowest three");
    occread.clear();
    for (int call = 0; call < 4; ++call) {
        run(polls[1]);
        for (const Sent& x : g_sent) if (x.kind == 'r' && x.cluster == 0x0406) occread.push_back(x.ep);
    }
    std::sort(occread.begin(), occread.end());
    check(occread == std::vector<std::uint8_t>{6, 7, 8, 9, 10}, "FP400 zones past the reporting table polled (I1)");
    // run_configure: no poll reads; the next call shares the first three again.
    g_sent.clear();
    run_configure(fp, fix_ctx());
    check(count_sent('r', 0xFC0B, 3) == 0 && count_sent('r', 0x0406, 4) == 0, "FP400 configure sends no poll reads");
    run(polls[1]);
    check(count_sent('b', 0x0406) == 2, "FP400 after configure the zones are shared again");

    // native_zones: the zone list (0xFC0A 0x0010) as JSON, only whole.
    std::vector<std::uint8_t> list{0x1C, 0x5F, 0x11, 0x01, 0x01, 0x10, 0x00, 0x00, 0x48, 0x4C, 0x02, 0x00};
    const auto zone = [&](std::uint8_t id, std::uint8_t first, bool en, std::uint16_t fields = 4) {
        list.insert(list.end(), {std::uint8_t(fields), 0x00, 0x20, id, 0x30, 0x00, 0x41, 40, first});
        list.insert(list.end(), 39, 0x00);
        if (fields >= 4) list.insert(list.end(), {0x10, std::uint8_t(en ? 1 : 0)});
    };
    zone(1, 0xAB, true);
    zone(4, 0x01, false);
    const std::string z0 = "00000000000000000000000000000000000000000000000000000000000000000000000000";
    const std::string want = std::string(1, kJsonTextMark) + "[{\"zone_id\":1,\"mask_hex\":\"ab" + z0 +
        "0000\",\"enabled\":true},{\"zone_id\":4,\"mask_hex\":\"01" + z0 + "0000\",\"enabled\":false}]";
    const char* got = r_text(dispatch_kept(fp, 0xFC0A, 1, list), "native_zones");
    check(got && want == got, "FP400 native_zones as JSON text");
    JsonSpan js;
    check(got && json_parse(got + 1, kTextMax + 1, js) && json_count(js) == 2, "FP400 native_zones parses");
    list.resize(12);
    list[10] = 0x01;
    zone(2, 0x00, true, 3);
    check(!r_has(dispatch_kept(fp, 0xFC0A, 1, list), "native_zones"), "FP400 a zone record cut short: nothing published");
    check(r_text(dispatch_kept(fp, 0xFC0A, 1, {0x1C, 0x5F, 0x11, 0x01, 0x01, 0x10, 0x00, 0x00, 0x48, 0x4C, 0x00, 0x00}),
                 "native_zones") == std::string(1, kJsonTextMark) + "[]", "FP400 no zones: an empty list");
    check(!r_has(dispatch_kept(fp, 0xFC0A, 3, {0x1C, 0x5F, 0x11, 0x01, 0x01, 0x10, 0x00, 0x00, 0x48, 0x4C, 0x00, 0x00}),
                 "native_zones_3"), "FP400 native_zones from the room only");
    // Eight full zones fit the 1,023-byte bound.
    list.assign({0x1C, 0x5F, 0x11, 0x01, 0x01, 0x10, 0x00, 0x00, 0x48, 0x4C, 0x08, 0x00});
    for (std::uint8_t i = 1; i <= 8; ++i) zone(i, 0xFF, false);
    got = r_text(dispatch_kept(fp, 0xFC0A, 1, list), "native_zones");
    check(got && std::strlen(got) <= kTextMax && json_parse(got + 1, kTextMax + 1, js) && json_count(js) == 8,
          "FP400 eight zones within the text bound");
}

void c10b_writes() {
    std::printf("C10 phase B: object values and state-only writes\n");
    // SONOFF TRV-ZBT / TRV-ZBL / TP-WGZBA: linkage ON, a setpoint while unlinked, and a temporary-mode value while
    // the mode is disabled are kept, not sent.
    for (const char* model : {"TRV-ZBT", "TRV-ZBL"}) {
        const PreparedDefinition& trv = def_for(model, "SONOFF");
        g_kept = {};
        check(state_only_ok(tz(trv, "remote_temperature_linkage", str("ON"))) &&
              !tz(trv, "remote_temperature_linkage", str("maybe")).ok &&
              tz(trv, "remote_temperature_linkage", str("OFF")).frame.size() == 17, "TRV linkage ON state only, OFF sent");
        check(state_only_ok(tz(trv, "remote_setpoint_temperature", real(19))) &&
              !tz(trv, "remote_setpoint_temperature", real(40)).ok, "TRV setpoint while unlinked: state only");
        g_kept = {{"remote_temperature_linkage", "ON"}};
        check(tz(trv, "remote_setpoint_temperature", real(19)).frame.size() == 17, "TRV setpoint while linked: sent");
        g_kept = {{"temporary_mode_mode", "disabled"}};
        check(state_only_ok(tz(trv, "temporary_mode_duration", num(30))) &&
              state_only_ok(tz(trv, "temporary_mode_target_temperature", real(22))) &&
              !tz(trv, "temporary_mode_duration", num(1441)).ok, "TRV temporary mode values while disabled: state only");
    }
    const PreparedDefinition& panel = def_for("TP-WGZBA", "SONOFF");
    g_kept = {{"temporary_mode_mode", "disabled"}};
    check(state_only_ok(tz(panel, "temporary_mode_duration", num(30))) &&
          state_only_ok(tz(panel, "temporary_mode_target_temperature", real(22))) &&
          tz(panel, "temporary_mode_mode", str("disabled")).frame.size() == 8, "TP-WGZBA temporary values while disabled");
    g_kept = {};

    // SONOFF SWV-ZF2: the irrigation plan as one object.
    const PreparedDefinition& valve = def_for("SWV-ZF2", "SONOFF");
    g_tz_endpoint = 2;
    const char* full = "{\"plan_index\":3,\"enable_state\":true,\"loop_type_mode\":\"weekdays\","
        "\"loop_type_week_days\":{\"monday\":true,\"friday\":true,\"sunday\":\"yes\"},\"enable_date\":\"2026-12-08\","
        "\"start_time\":\"06:30\",\"irrigation_mode\":\"capacity\",\"irrigation_total_duration\":20,"
        "\"irrigation_duration\":5,\"interval_duration\":\"4\",\"irrigation_amount_unit\":\"us_gallon\","
        "\"irrigation_amount\":300,\"fail_safe\":15,\"create_datetime\":\"2026-12-08T06:00:00+02:00\"}";
    const TzOut plan = tz(valve, "irrigation_plan_settings", str(full));
    // 2026-12-08 as device seconds since 2000: 850003200; 2026-12-08T04:00:00Z = 1796702400.
    const std::vector<std::uint8_t> want{0x01, 0x00, 0x06, 3, 1, 3, 0x22, 0x32, 0xAA, 0x05, 0x00, 1, 0x00, 0x00, 0x5B,
        0x68, 0x00, 20, 0x00, 5, 0x00, 4, 0, 0x01, 0x2C, 0x00, 15, 0x6B, 0x17, 0x80, 0xC0};
    check(plan.ok && plan.frame == want, "SWV-ZF2 plan: one irrigationPlanSettings command");
    const TzOut defaults = tz(valve, "irrigation_plan_settings",
        str("{\"enable_date\":\"2026-12-08\",\"start_time\":\"00:00\",\"create_datetime\":\"2026-12-08T04:00:00Z\"}"));
    check(defaults.ok && defaults.frame.size() == 31 && defaults.frame[3] == 0 && defaults.frame[4] == 0 &&
          defaults.frame[5] == 0 && defaults.frame[17] == 10 && defaults.frame[19] == 2 && defaults.frame[21] == 3 &&
          defaults.frame[22] == 1 && defaults.frame[24] == 30 && defaults.frame[26] == 10,
          "SWV-ZF2 plan defaults (odd days, 10 / 2 / 3 min, liter, 30, 10)");
    for (const char* bad : {
             "{\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\"}",
             "{\"enable_date\":\"2026-02-30\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\"}",
             "{\"enable_date\":\"2026-12-08\",\"start_time\":\"24:00\",\"create_datetime\":\"2026-12-08T04:00:00Z\"}",
             "{\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00\"}",
             "{\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\","
             "\"irrigation_duration\":61}",
             "{\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\","
             "\"plan_index\":2.5}",
             "{\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\","
             "\"irrigation_amount_unit\":\"imperial_gallon\"}",
             "[1,2]", "not json"})
        check(!tz(valve, "irrigation_plan_settings", str(bad)).ok, bad);
    g_kept = {{"water_flow_unit", "imperial_gallon"}};   // the unified firmware
    const TzOut unified = tz(valve, "irrigation_plan_settings",
        str("{\"enable_date\":\"2026-12-08\",\"start_time\":\"06:30\",\"create_datetime\":\"2026-12-08T04:00:00Z\"}"));
    check(unified.ok && unified.frame[22] == 2, "SWV-ZF2 plan amount unit from the unified water_flow_unit");
    g_kept = {};
    g_tz_endpoint = 0;
    check(!tz(valve, "irrigation_plan_settings", str(full)).ok, "SWV-ZF2 plan needs an outlet");

    // MakeDIY MD-GATE-ZB1: sensor_mode is kept, gate_state follows the contacts heard since.
    const PreparedDefinition& gate = def_for("MD-GATE-ZB1", "MakeDIY");
    g_fix_store = {};
    check(state_only_ok(tz(gate, "sensor_mode", str("two"))) && !tz(gate, "sensor_mode", str("three")).ok,
          "MD-GATE sensor_mode state only");
    g_kept = {{"sensor_mode", "two"}};
    DispatchResult r = dispatch_kept(gate, 0x000F, 2, Report().u8(0x0055, 0x10, 1).v);
    check(r_str(r, "gate_state", "unknown") && r_str(r, "sensor_mode", "two"), "MD-GATE two sensors: one known = unknown");
    check(r_str(dispatch_kept(gate, 0x000F, 3, Report().u8(0x0055, 0x10, 0).v), "gate_state", "closed") &&
          r_str(dispatch_kept(gate, 0x000F, 3, Report().u8(0x0055, 0x10, 1).v), "gate_state", "sensor_error") &&
          r_str(dispatch_kept(gate, 0x000F, 2, Report().u8(0x0055, 0x10, 0).v), "gate_state", "open") &&
          r_str(dispatch_kept(gate, 0x000F, 3, Report().u8(0x0055, 0x10, 0).v), "gate_state", "intermediate"),
          "MD-GATE two sensors");
    tz(gate, "sensor_mode", str("one"));
    g_kept = {};
    r = dispatch_kept(gate, 0x000F, 3, Report().u8(0x0055, 0x10, 1).v);
    check(r_str(r, "gate_state", "unknown") && r_str(r, "sensor_mode", "one") && r_bool(r, "open", true),
          "MD-GATE mode change forgets the contacts; one sensor needs the closed one");
    check(r_str(dispatch_kept(gate, 0x000F, 2, Report().u8(0x0055, 0x10, 0).v), "gate_state", "open"),
          "MD-GATE one sensor: closed limit inactive = open");

    // Ubisys LD6: configure_device_setup as an object.
    const PreparedDefinition& ld = def_for("LD6", "ubisys");
    const TzOut cfg = tz(ld, "configure_device_setup", str("{\"input_configurations\":[0,0,128]}"));
    check(cfg.ok && cfg.cluster == 0xFC00 && cfg.endpoint == 232 &&
          cfg.frame == std::vector<std::uint8_t>{0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x48, 0x08, 3, 0, 0, 0, 128},
          "LD6 input_configurations: writeStructured array of data8");
    const TzOut both = tz(ld, "configure_device_setup",
        str("{\"input_actions\":[[0,13,1,6,0,2],[1,13,2,6,0,2]],\"input_configurations\":[0]}"));
    check(both.ok && both.frame == std::vector<std::uint8_t>{0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x48, 0x08, 1, 0, 0,
          0x01, 0x00, 0x00, 0x48, 0x41, 2, 0, 6, 0, 13, 1, 6, 0, 2, 6, 1, 13, 2, 6, 0, 2},
          "LD6 input_configurations then input_actions (octet strings)");
    check(!tz(ld, "configure_device_setup", str("{}")).ok &&
          !tz(ld, "configure_device_setup", str("{\"input_configurations\":[256]}")).ok &&
          !tz(ld, "configure_device_setup", str("{\"input_actions\":[1]}")).ok &&
          !tz(ld, "configure_device_setup", str("{\"input_action_templates\":[{\"type\":\"toggle\"}]}")).ok,
          "LD6 setup refusals");

    // PushOk POK018: volume kept for the next track.
    const PreparedDefinition& mp = def_for("POK018", "x");
    check(state_only_ok(tz(mp, "volume", str("21"))) && !tz(mp, "volume", str("22")).ok, "POK018 volume state only");
    g_kept = {{"volume", "6"}};
    const TzOut track = tz(mp, "track", num(4));
    check(track.ok && track.frame.size() == 8 && track.frame[4] == 4 && track.frame[6] == 1, "POK018 track at the kept volume");
    g_kept = {};
}

}  // namespace

int main() {
    std::printf("== SLS z2m parity, wave 5 ==\n");
    // W5-T1: 56 z2m definitions ZHAC did not recognise.
    w5_t1_recognition();
    w5_t1_batch_a();
    w5_t1_batch_b();
    w5_t1_batch_c();
    w5_t1_batch_d();
    w5_t1_batch_e();
    w5_t1_batch_f();
    w5_t1_batch_g();
    w5_t1_fix1();
    w5_t1_fix1_trv();
    w5_t1_fix1_fp400();
    // W5-T2: 55 more.
    w5_t2_batch_a();
    w5_t2_batch_b();
    w5_t2_batch_c();
    w5_t2_batch_d();
    w5_t2_fix1();
    w5_t2_fix2();
    w5_t2b();
    w5_t2c_panel();
    w5_t2c_valve_settings();
    w5_t2c_valve_status();
    w5_t2c_valve_plans();
    w5_t2c_fix1();
    w5_t2c_fix2();
    // W5-T3: 191 ids of 126 definitions recognised in part.
    w5_t3_batch_a();
    w5_t3_batch_b();
    w5_t3_batch_c();
    // W5-T4: fall-through fingerprints, neutered stubs, named identity fixes.
    w5_t4_batch_a();
    w5_t4_batch_b();
    w5_t4_batch_d();
    w5_t4_batch_e();
    w5_t4_batch_f();
    // W5-T5: remaining fall-through families.
    w5_t5_batch_a();
    w5_t5_batch_b();
    w5_t5_batch_c();
    w5_t5_batch_c2();
    w5_t5_batch_d1();
    w5_t5_batch_e();
    w5_t5_batch_f();
    // C10 phase B.
    c10b_json_reader();
    c10b_polls();
    c10b_writes();
    if (g_failures) { std::printf("%d failure(s)\n", g_failures); return 1; }
    std::printf("all wave-5 checks passed\n");
    return 0;
}
