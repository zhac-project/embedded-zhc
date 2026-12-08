// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// D2 (SLS parity round 2026-12-07): one multiplier / divisor mechanism for every meter, as z2m's
// fz.metering / fz.electrical_measurement with m.electricityMeter's configure. Expected values come from
// z2m's converter code (fromZigbee.ts) run in node: value = raw * (multiplier / divisor), seMetering
// instantaneousDemand * factor * 1000, then utils.precisionRound(value, 2) for the keys z2m rounds by
// default (index.ts postProcessConvertedFromZigbeeMessage); no factor = electrical 1, metering raw.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <map>
#include <span>
#include <tuple>
#include <vector>

#include "definitions/_generic/metering.hpp"
#include "test_ctx.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/decoder.hpp"

using namespace zhc;

namespace zhc::devices::aeotec { extern const PreparedDefinition kDef_ZGA003; }
namespace zhc::devices::namron { extern const PreparedDefinition kDef_D4512768; }
namespace zhc::devices::shelly { extern const PreparedDefinition kDef_S4PL_00416EU; }
namespace zhc::devices::samotech { extern const PreparedDefinition kDef_SM308_2CH; }
namespace zhc::devices::robb {
extern const PreparedDefinition kDef_ROB_200_026_0;
extern const PreparedDefinition kDef_ROB_200_026_1;
}
namespace zhc::devices::smartenit { extern const PreparedDefinition kDef_D4040B; }
namespace zhc::devices::smarli { extern const PreparedDefinition kDef_S_ZB_1RE1_R251; }
namespace zhc::devices::sunricher {
extern const PreparedDefinition kDef_SR_ZG9041A_2R;
extern const PreparedDefinition kDef_SR_ZG9081A;
extern const PreparedDefinition kDef_SR_ZG9098A_Light;
extern const PreparedDefinition kDef_SR_ZG9098A_Win;
extern const PreparedDefinition kDef_SR_ZG9101SAC_HP_SWITCH_2CH;
}
namespace zhc::devices::third_reality { extern const PreparedDefinition kDefThirdReality_3RDP01072Z; }
namespace zhc::devices::xyzroe { extern const PreparedDefinition kDef_ZigUSB_C6; }
namespace zhc::devices::candeo {
extern const PreparedDefinition kDef_C_ZB_SM205_2G;
extern const PreparedDefinition kDef_C_ZB_SM30_2G;
}
namespace zhc::devices::ubisys { extern const PreparedDefinition kDef_S2; }

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}

// ── The host's store: a map standing in for the hub's flash ─────────
using Key = std::tuple<std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t>;
std::map<Key, std::uint32_t> g_kept;
bool kept_get(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t* v) {
    auto it = g_kept.find({idx, ep, cl, attr});
    if (it == g_kept.end()) return false;
    *v = it->second;
    return true;
}
void kept_save(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t v) {
    g_kept[{idx, ep, cl, attr}] = v;
}
bool kept_is(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t want) {
    auto it = g_kept.find({idx, ep, cl, attr});
    return it != g_kept.end() && it->second == want;
}
// The node's descriptors: both meter clusters on endpoints 1 and 2.
int node_eps(std::uint16_t, std::uint16_t cluster, std::uint8_t* out, std::size_t cap) {
    if ((cluster != 0x0B04 && cluster != 0x0702) || cap < 2) return 0;
    out[0] = 1;
    out[1] = 2;
    return 2;
}
void use_store(bool on) {
    zhc::g_cluster_attr_store = on ? ClusterAttrStore{&kept_get, &kept_save, &node_eps} : ClusterAttrStore{};
}

// ── Frames ──────────────────────────────────────────────────────────
// Attribute report (cmd 0x0A) or read attributes response (cmd 0x01, status 0 per record).
struct Frame {
    std::vector<std::uint8_t> v;
    bool rsp;
    explicit Frame(bool read_response = false) : v{0x18, 0x01, std::uint8_t(read_response ? 0x01 : 0x0A)},
                                                 rsp(read_response) {}
    Frame& attr(std::uint16_t id, std::uint8_t type, std::uint64_t val, int bytes) {
        v.push_back(std::uint8_t(id & 0xFF));
        v.push_back(std::uint8_t(id >> 8));
        if (rsp) v.push_back(0x00);
        v.push_back(type);
        for (int i = 0; i < bytes; ++i) v.push_back(std::uint8_t(val >> (8 * i)));
        return *this;
    }
    Frame& u16(std::uint16_t id, std::uint16_t val) { return attr(id, 0x21, val, 2); }
    Frame& s16(std::uint16_t id, std::int16_t val)  { return attr(id, 0x29, std::uint16_t(val), 2); }
    Frame& s8(std::uint16_t id, std::int8_t val)    { return attr(id, 0x28, std::uint8_t(val), 1); }
    Frame& u24(std::uint16_t id, std::uint32_t val) { return attr(id, 0x22, val, 3); }
    Frame& s24(std::uint16_t id, std::int32_t val)  { return attr(id, 0x2A, std::uint32_t(val) & 0xFFFFFF, 3); }
    Frame& u48(std::uint16_t id, std::uint64_t val) { return attr(id, 0x25, val, 6); }
    std::span<const std::uint8_t> span() const { return {v.data(), v.size()}; }
};

DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t idx, std::uint16_t cluster, std::uint8_t ep,
                        const Frame& f) {
    RuntimeContext& ctx = test_ctx();
    ctx.device_index = idx;
    InboundApsFrame raw{};
    raw.cluster_id   = cluster;
    raw.src_endpoint = ep;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = f.span();
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, ctx);
}

bool is_float(const DispatchResult& r, const char* key, double want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Float && std::fabs(double(v->f) - want) < 1e-3 * (1 + std::fabs(want));
}
bool is_uint(const DispatchResult& r, const char* key, std::uint64_t want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Uint && v->u == want;
}
bool is_int(const DispatchResult& r, const char* key, std::int64_t want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Int && v->i == want;
}

// ── The mechanism, on Namron 4512768 (m.electricityMeter, channels l1 / l2) ──
void mechanism() {
    std::printf("mechanism: read -> kept -> scaled reports (Namron 4512768)\n");
    const auto& d = devices::namron::kDef_D4512768;
    g_kept.clear();
    use_store(true);
    constexpr std::uint16_t kIdx = 3;

    // configure's reads answered on endpoint 1: kept per endpoint / cluster / attribute.
    const DispatchResult r1 = dispatch(d, kIdx, 0x0B04, 1, Frame(true).u16(0x0605, 10).u16(0x0604, 1));
    check(r1.any_matched, "divisor-only read response consumed");
    dispatch(d, kIdx, 0x0B04, 1, Frame(true).u16(0x0603, 1000).u16(0x0602, 1));
    dispatch(d, kIdx, 0x0B04, 1, Frame(true).u16(0x0601, 10).u16(0x0600, 1));
    check(kept_is(kIdx, 1, 0x0B04, 0x0605, 10) && kept_is(kIdx, 1, 0x0B04, 0x0604, 1), "acPower divisor / multiplier kept");
    check(kept_is(kIdx, 1, 0x0B04, 0x0603, 1000) && kept_is(kIdx, 1, 0x0B04, 0x0601, 10), "acCurrent / acVoltage kept");

    // A later report: z2m 1234 * (1/10) = 123.4 W, 1503 * (1/1000) = 1.503 -> 1.5 A, 2304 * (1/10) = 230.4 V.
    const DispatchResult r2 = dispatch(d, kIdx, 0x0B04, 1, Frame().s16(0x050B, 1234).u16(0x0508, 1503).u16(0x0505, 2304));
    check(is_float(r2, "power_l1", 123.4), "power_l1 123.4 W");
    check(is_float(r2, "current_l1", 1.5), "current_l1 1.5 A (precisionRound 2)");
    check(is_float(r2, "voltage_l1", 230.4), "voltage_l1 230.4 V");

    // Endpoint 2 has no pair kept: z2m's factor 1, the reading as reported.
    const DispatchResult r3 = dispatch(d, kIdx, 0x0B04, 2, Frame().s16(0x050B, 50).u16(0x0505, 230).u16(0x0508, 15));
    check(is_int(r3, "power_l2", 50) && is_uint(r3, "voltage_l2", 230) && is_uint(r3, "current_l2", 15),
          "no divisor: electrical as reported (factor 1)");

    // seMetering: divisor 1000 kept on endpoint 2 -> 123456 * 0.001 = 123.456 -> 123.46 kWh; 250 * 0.001 * 1000 = 250 W.
    dispatch(d, kIdx, 0x0702, 2, Frame(true).u24(0x0302, 1000).u24(0x0301, 1));
    check(kept_is(kIdx, 2, 0x0702, 0x0302, 1000) && kept_is(kIdx, 2, 0x0702, 0x0301, 1), "metering pair kept on 2");
    const DispatchResult r4 = dispatch(d, kIdx, 0x0702, 2, Frame().u48(0x0000, 123456).s24(0x0400, 250));
    check(is_float(r4, "energy_l2", 123.46), "energy_l2 123.46 kWh");
    check(is_float(r4, "power_l2", 250), "power_l2 250 W (kW * 1000)");
    // produced_energy / energy_tier_1: scaled, not rounded (not in z2m's precision list).
    const DispatchResult r4b = dispatch(d, kIdx, 0x0702, 2, Frame().u48(0x0001, 7777).u48(0x0100, 5555));
    check(is_float(r4b, "produced_energy_l2", 7.777) && is_float(r4b, "energy_tier_1_l2", 5.555),
          "produced_energy / energy_tier_1 scaled");

    // seMetering without a pair: z2m factor null -> energy and power as reported (no x1000).
    const DispatchResult r5 = dispatch(d, kIdx, 0x0702, 1, Frame().u48(0x0000, 777).s24(0x0400, 25));
    check(is_uint(r5, "energy_l1", 777) && is_int(r5, "power_l1", 25), "no metering divisor: raw energy / power");

    // The rest of fz.electrical_measurement's table, scaled by its pair (acPower for apparent / phase power).
    const DispatchResult r6 = dispatch(d, kIdx, 0x0B04, 1,
        Frame().u16(0x050F, 999).s16(0x090B, 1001).u16(0x0908, 2004).u16(0x0303, 3333).u16(0x0A05, 2311).s8(0x0510, 95));
    check(is_float(r6, "power_apparent_l1", 99.9), "power_apparent_l1 99.9");
    check(is_float(r6, "power_phase_b_l1", 100.1), "power_phase_b_l1 100.1");
    check(is_float(r6, "current_phase_b_l1", 2.0), "current_phase_b_l1 2.004 -> 2");
    check(is_float(r6, "current_neutral_l1", 3.33), "current_neutral_l1 3.333 -> 3.33");
    check(is_float(r6, "voltage_phase_c_l1", 231.1), "voltage_phase_c_l1 231.1");
    check(is_float(r6, "power_factor_l1", 0.95), "power_factor_l1 0.95");

    // A zero divisor is no pair (z2m: multiplier && divisor).
    dispatch(d, kIdx, 0x0B04, 2, Frame(true).u16(0x0605, 0).u16(0x0604, 1));
    const DispatchResult r7 = dispatch(d, kIdx, 0x0B04, 2, Frame().s16(0x050B, 1234));
    check(is_int(r7, "power_l2", 1234), "divisor 0: factor 1");
    // A multiplier above the divisor: 321 * (2 / 1) = 642.
    dispatch(d, kIdx, 0x0B04, 2, Frame(true).u16(0x0605, 1).u16(0x0604, 2));
    check(is_float(dispatch(d, kIdx, 0x0B04, 2, Frame().s16(0x050B, 321)), "power_l2", 642), "multiplier 2: 642 W");
}

// The hub restarts: its RAM is gone, the store it keeps in flash is not. A fresh runtime state and context
// scale exactly as before, without the configure reads running again.
void restart() {
    std::printf("restart keeps the scaling\n");
    const auto& d = devices::namron::kDef_D4512768;
    use_store(true);
    g_kept.clear();
    kept_save(5, 1, 0x0B04, 0x0605, 10);   // what the hub loads from flash for device 5
    kept_save(5, 1, 0x0B04, 0x0604, 1);
    static RuntimeStore<8> fresh{};
    RuntimeContext& ctx = test_ctx();
    ctx.device_index = 5;
    ctx.store = &fresh;
    ctx.store_get = &RuntimeStore<8>::get;
    Frame f;
    f.s16(0x050B, 1234);
    InboundApsFrame raw{};
    raw.cluster_id = 0x0B04; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.data = f.span();
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    const DispatchResult r = dispatch_from_zigbee(msg, {}, d, raw, ctx);
    check(is_float(r, "power_l1", 123.4), "after restart: power_l1 123.4 W");
    for (const auto& s : fresh.devices) for (auto b : s.scratch) check(b == 0, "nothing kept in the per-boot scratch");
}

// No host store: a frame that carries its pair is still scaled by it (z2m stores before it converts).
void no_store() {
    std::printf("no host store\n");
    const auto& d = devices::namron::kDef_D4512768;
    use_store(false);
    const DispatchResult r = dispatch(d, 9, 0x0B04, 1, Frame(true).u16(0x0605, 100).u16(0x0604, 1).s16(0x050B, 1234));
    check(is_float(r, "power_l1", 12.34), "pair in the same frame: 12.34 W");
    check(is_int(dispatch(d, 9, 0x0B04, 1, Frame().s16(0x050B, 1234)), "power_l1", 1234), "nothing kept: as reported");
    use_store(true);
}

// ── Pinned pairs ────────────────────────────────────────────────────
void pinned() {
    std::printf("pinned divisors (z2m saveClusterAttributeKeyValue / electricityMeter({energy: {divisor}}))\n");
    use_store(true);
    g_kept.clear();
    // Smartenit 4040B: divisor 100000 saved on endpoint 2 only; a device answer is ignored.
    const auto& sm = devices::smartenit::kDef_D4040B;
    dispatch(sm, 4, 0x0702, 2, Frame(true).u24(0x0302, 10).u24(0x0301, 1));
    const DispatchResult a = dispatch(sm, 4, 0x0702, 2, Frame().u48(0x0000, 1234567).s24(0x0400, 1500));
    check(is_float(a, "energy", 12.35), "4040B ep2 energy 1234567 / 100000 = 12.35 kWh (read ignored)");
    check(is_float(a, "power", 15), "4040B ep2 power 1500 / 100000 * 1000 = 15 W");
    check(is_uint(dispatch(sm, 4, 0x0702, 1, Frame().u48(0x0000, 1234567)), "energy", 1234567),
          "4040B ep1: no divisor saved -> raw");
    check(sm.config_steps_count == 0, "4040B reads nothing (z2m saves the divisor)");

    // Third Reality 3RDP01072Z: energy divisor 1000 pinned on every endpoint; the rest read.
    const auto& tr = devices::third_reality::kDefThirdReality_3RDP01072Z;
    check(is_float(dispatch(tr, 6, 0x0702, 2, Frame().u48(0x0000, 12345)), "energy_2", 12.35), "3RDP energy_2 12.35 kWh");
    dispatch(tr, 6, 0x0B04, 1, Frame(true).u16(0x0401, 10).u16(0x0400, 1));
    const DispatchResult b = dispatch(tr, 6, 0x0B04, 1, Frame().u16(0x0300, 500).s8(0x0510, 95));
    check(is_float(b, "ac_frequency_1", 50) && is_float(b, "power_factor_1", 0.95),
          "3RDP ac_frequency_1 500 / 10 = 50 Hz, power_factor_1 0.95");

    // Shelly S4PL: ac_frequency through the same pair (it had its own raw decoder before).
    const auto& sh = devices::shelly::kDef_S4PL_00416EU;
    dispatch(sh, 7, 0x0B04, 3, Frame(true).u16(0x0401, 10).u16(0x0400, 1));
    check(is_float(dispatch(sh, 7, 0x0B04, 3, Frame().u16(0x0300, 499)), "ac_frequency_3", 49.9),
          "S4PL ac_frequency_3 499 / 10 = 49.9 Hz");

    // ZigUSB_C6: DC readings by the dc pairs (electricalMeasurementType "both").
    const auto& zu = devices::xyzroe::kDef_ZigUSB_C6;
    dispatch(zu, 8, 0x0B04, 1, Frame(true).u16(0x0205, 100).u16(0x0204, 1));
    check(is_float(dispatch(zu, 8, 0x0B04, 1, Frame().s16(0x0106, 1234)), "power_1", 12.34), "ZigUSB dc power_1 12.34 W");
}

// ── Configure: reads, reports, binds as z2m ─────────────────────────
// `change` as the row carries it; `scaled`: a kReportFlagMeterChange row, whose change is z2m's base change in
// thousandths, scaled by the endpoint's pair when it is sent (see meter_report_change below).
struct Rep {
    std::uint16_t cluster, attr; std::uint8_t type; std::uint16_t min, max; std::uint32_t change; bool scaled = false;
};
struct Rd { std::uint16_t cluster; std::initializer_list<std::uint8_t> ids; };

bool has_read(const PreparedDefinition& d, std::uint8_t ep, std::uint8_t flags, const Rd& want) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.endpoint != ep || s.cluster_id != want.cluster || s.flags != flags) continue;
        if (s.payload_len != want.ids.size() || !std::equal(want.ids.begin(), want.ids.end(), s.payload)) continue;
        return true;
    }
    return false;
}
bool has_report(const PreparedDefinition& d, std::uint8_t ep, const Rep& w, bool optional) {
    for (std::size_t i = 0; i < d.reports_count; ++i) {
        const ReportingSpec& r = d.reports[i];
        if (r.endpoint == ep && r.cluster_id == w.cluster && r.attr_id == w.attr && r.attr_type == w.type &&
            r.min_interval == w.min && r.max_interval == w.max && r.reportable_change == w.change &&
            ((r.flags & kReportFlagOptional) != 0) == optional &&
            ((r.flags & kReportFlagMeterChange) != 0) == w.scaled)
            return true;
    }
    return false;
}
bool has_optional_bind(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster)
            return i + d.bindings_optional_count >= d.bindings_count;
    return false;
}

const Rd kPower{0x0B04, {0x05, 0x06, 0x04, 0x06}};
const Rd kCurrent{0x0B04, {0x03, 0x06, 0x02, 0x06}};
const Rd kFreq{0x0B04, {0x01, 0x04, 0x00, 0x04}};
const Rd kVoltage{0x0B04, {0x01, 0x06, 0x00, 0x06}};
const Rd kMeter{0x0702, {0x02, 0x03, 0x01, 0x03}};

void check_meter(const char* name, const PreparedDefinition& d, std::initializer_list<Rd> reads,
                 std::initializer_list<Rep> reps, bool metering = true) {
    char what[160];
    for (const Rd& r : reads) {
        std::snprintf(what, sizeof what, "%s reads 0x%04x pair on every endpoint", name, r.cluster);
        check(has_read(d, 0, kStepFlagEveryEndpoint, r), what);
    }
    for (const Rep& r : reps) {
        std::snprintf(what, sizeof what, "%s reports 0x%04x/0x%04x {%u, %u, %u}", name, r.cluster, r.attr,
                      unsigned(r.min), unsigned(r.max), unsigned(r.change));
        check(has_report(d, 0, r, true), what);
    }
    std::snprintf(what, sizeof what, "%s binds the meter clusters on every endpoint (optional)", name);
    check(has_optional_bind(d, 0, 0x0B04) && (!metering || has_optional_bind(d, 0, 0x0702)), what);
}

void configure_rows() {
    std::printf("configure rows (m.electricityMeter)\n");
    // z2m's base changes 5 W, 0.05 A, 5 V, 0.1 kWh, scaled by the endpoint's pair when sent (I1).
    const std::initializer_list<Rep> kDefault = {
        {0x0B04, 0x050B, 0x29, 10, 65000, 5000, true}, {0x0B04, 0x0508, 0x21, 10, 65000, 50, true},
        {0x0B04, 0x0505, 0x21, 10, 65000, 5000, true}, {0x0702, 0x0000, 0x25, 10, 65000, 100, true}};
    const std::initializer_list<Rd> kReads = {kPower, kCurrent, kVoltage, kMeter};
    check_meter("ZGA003", devices::aeotec::kDef_ZGA003, kReads, kDefault);
    check_meter("4512768", devices::namron::kDef_D4512768, kReads, kDefault);
    check_meter("SM308-2CH", devices::samotech::kDef_SM308_2CH, kReads, kDefault);
    check_meter("ROB_200-026-1", devices::robb::kDef_ROB_200_026_1, kReads, kDefault);
    check_meter("S-ZB-1RE1-R251", devices::smarli::kDef_S_ZB_1RE1_R251, kReads, kDefault);
    check_meter("SR-ZG9041A-2R", devices::sunricher::kDef_SR_ZG9041A_2R, kReads, kDefault);
    check_meter("SR-ZG9081A", devices::sunricher::kDef_SR_ZG9081A, kReads, kDefault);
    check_meter("SR-ZG9098A-Light", devices::sunricher::kDef_SR_ZG9098A_Light, kReads, kDefault);
    check_meter("SR-ZG9098A-Win", devices::sunricher::kDef_SR_ZG9098A_Win, kReads, kDefault);
    check_meter("SR-ZG9101SAC-HP-SWITCH-2CH", devices::sunricher::kDef_SR_ZG9101SAC_HP_SWITCH_2CH, kReads, kDefault);
    // Forced changes and extra attributes, as each definition passes them to electricityMeter.
    check_meter("S4PL-00416EU", devices::shelly::kDef_S4PL_00416EU, {kPower, kCurrent, kFreq, kVoltage, kMeter},
                {{0x0B04, 0x050B, 0x29, 10, 65000, 6}, {0x0B04, 0x0508, 0x21, 10, 65000, 60},
                 {0x0B04, 0x0300, 0x21, 10, 65000, 125}, {0x0B04, 0x0505, 0x21, 10, 65000, 625},
                 {0x0702, 0x0000, 0x25, 10, 65000, 125000}});
    check_meter("3RDP01072Z", devices::third_reality::kDefThirdReality_3RDP01072Z, {kPower, kCurrent, kFreq, kVoltage},
                {{0x0B04, 0x050B, 0x29, 10, 65000, 5000, true}, {0x0B04, 0x0508, 0x21, 10, 65000, 50, true},
                 {0x0B04, 0x0300, 0x21, 10, 65000, 1000, true}, {0x0B04, 0x0510, 0x28, 10, 65000, 10},
                 {0x0B04, 0x0505, 0x21, 10, 65000, 5000, true}, {0x0702, 0x0000, 0x25, 10, 65000, 100}});
    check(!has_read(devices::third_reality::kDefThirdReality_3RDP01072Z, 0, kStepFlagEveryEndpoint, kMeter),
          "3RDP01072Z: the energy pair is pinned, not read");
    check_meter("ZigUSB_C6", devices::xyzroe::kDef_ZigUSB_C6,
                {kPower, kCurrent, kVoltage, {0x0B04, {0x05, 0x02, 0x04, 0x02}}, {0x0B04, {0x01, 0x02, 0x00, 0x02}},
                 {0x0B04, {0x03, 0x02, 0x02, 0x02}}},
                {{0x0B04, 0x050B, 0x29, 10, 65000, 100}, {0x0B04, 0x0508, 0x21, 10, 65000, 100},
                 {0x0B04, 0x0505, 0x21, 10, 65000, 100}, {0x0B04, 0x0106, 0x29, 10, 65000, 100},
                 {0x0B04, 0x0100, 0x29, 10, 65000, 100}, {0x0B04, 0x0103, 0x29, 10, 65000, 100}},
                false);
    check_meter("C-ZB-SM205-2G", devices::candeo::kDef_C_ZB_SM205_2G, kReads,
                {{0x0B04, 0x050B, 0x29, 10, 600, 50}, {0x0B04, 0x0508, 0x21, 10, 600, 500},
                 {0x0B04, 0x0505, 0x21, 10, 600, 500}, {0x0702, 0x0000, 0x25, 10, 1800, 360000}});
    check_meter("C-ZB-SM30-2G", devices::candeo::kDef_C_ZB_SM30_2G, kReads,
                {{0x0B04, 0x050B, 0x29, 5, 300, 10}, {0x0B04, 0x0508, 0x21, 5, 900, 10},
                 {0x0B04, 0x0505, 0x21, 5, 600, 500}, {0x0702, 0x0000, 0x25, 5, 1800, 50}});

    // Explicit configures: ROBB ROB_200-026-0 reads [acPowerMultiplier, acPowerDivisor] and
    // [multiplier, divisor] on endpoint 1; ubisys S2 the metering pair on endpoint 5 (and polls it there).
    check(has_read(devices::robb::kDef_ROB_200_026_0, 1, 0, {0x0B04, {0x04, 0x06, 0x05, 0x06}}) &&
          has_read(devices::robb::kDef_ROB_200_026_0, 1, 0, {0x0702, {0x01, 0x03, 0x02, 0x03}}),
          "ROB_200-026-0 reads the acPower and metering pairs on 1");
    const auto& s2 = devices::ubisys::kDef_S2;
    check(has_read(s2, 5, 0, {0x0702, {0x01, 0x03, 0x02, 0x03}}), "S2 reads the metering pair on 5");
    check(s2.meter_poll == kMeterPollMetering, "S2 polls currentSummDelivered (pollCurrentSummDelivered(5))");
}

// ── The configure walker: endpoint 0 + kStepFlagEveryEndpoint ───────
struct ReadCall { std::uint8_t ep; std::uint16_t cluster; };
std::vector<ReadCall> g_reads;
bool g_fail_cluster_0b04 = false;
bool rec_read(std::uint16_t, std::uint8_t ep, std::uint16_t cluster, const std::uint8_t*, std::uint8_t, std::uint16_t) {
    g_reads.push_back({ep, cluster});
    return !(g_fail_cluster_0b04 && cluster == 0x0B04);
}
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 0, 0x0B04, 0, kStepFlagEveryEndpoint, generic::kReadAcPowerScale,
     sizeof(generic::kReadAcPowerScale), 0, 0},
    {ConfigStepOp::Read, 0, 0x0702, 0, 0, generic::kReadMeteringScale, sizeof(generic::kReadMeteringScale), 0, 0},
};
constexpr PreparedDefinition kWalkDef{
    .zigbee_models = nullptr, .zigbee_models_count = 0, .manufacturer_name_prefix = nullptr,
    .manufacturer_names = nullptr, .manufacturer_names_count = 0, .model = "walk", .vendor = "test",
    .meta = nullptr, .exposes = nullptr, .exposes_count = 0, .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = nullptr, .from_zigbee_count = 0, .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
    .config_steps = kSteps, .config_steps_count = sizeof(kSteps) / sizeof(kSteps[0]),
};

void walker() {
    std::printf("configure walker: every-endpoint reads\n");
    RuntimeContext& ctx = test_ctx();
    ctx.configure_read = &rec_read;
    g_reads.clear();
    g_fail_cluster_0b04 = false;
    check(run_configure(kWalkDef, ctx), "configure ok");
    check(g_reads.size() == 2 && g_reads[0].ep == 0 && g_reads[0].cluster == 0x0B04,
          "flagged read keeps endpoint 0 for the host (every endpoint with the cluster)");
    check(g_reads.size() == 2 && g_reads[1].ep == 1, "unflagged endpoint 0 still means 1");
    g_reads.clear();
    g_fail_cluster_0b04 = true;
    check(run_configure(kWalkDef, ctx), "a failed every-endpoint read does not fail the configure");
    check(g_reads.size() == 2, "the steps after it still run");
}

// ── Meter report rows: z2m's change x divisor / multiplier (fix round 1, I1) ──
// z2m (modernExtend.ts genericMeter) reads the pair, then configures reporting with change * (divisor / multiplier);
// herdsman writes the integer part. Expected values from node: 5 * (10 / 1) = 50, 0.05 * (1000 / 1) = 50,
// 0.1 * (1000 / 1) = 100; no pair: 5, 0.05 -> 0, 5, 0.1 -> 0 (the change for divisor 1).
struct ReportCall { std::uint8_t ep; std::uint16_t cluster, attr; std::uint32_t change; };
std::vector<ReportCall> g_reps;
std::vector<char> g_order;   // 'r' read, 'p' report, in the order the walker sent them
bool rec_report(std::uint16_t, std::uint8_t ep, std::uint16_t cluster, std::uint16_t attr, std::uint8_t,
                std::uint16_t, std::uint16_t, std::uint32_t change, std::uint16_t) {
    g_reps.push_back({ep, cluster, attr, change});
    g_order.push_back('p');
    return true;
}
bool rec_read_ok(std::uint16_t, std::uint8_t, std::uint16_t, const std::uint8_t*, std::uint8_t, std::uint16_t) {
    g_order.push_back('r');
    return true;
}
bool rec_bind(std::uint16_t, std::uint8_t, std::uint16_t) { return true; }
int g_sleeps = 0;
// The read answers come in while the configure waits: the decoder keeps the pairs of both endpoints.
void sleep_answers(std::uint16_t) {
    if (g_sleeps++ != 0) return;
    for (std::uint8_t ep : {1, 2}) {
        kept_save(12, ep, 0x0B04, 0x0605, 10);   kept_save(12, ep, 0x0B04, 0x0604, 1);
        kept_save(12, ep, 0x0B04, 0x0603, 1000); kept_save(12, ep, 0x0B04, 0x0602, 1);
        kept_save(12, ep, 0x0B04, 0x0601, 10);   kept_save(12, ep, 0x0B04, 0x0600, 1);
        kept_save(12, ep, 0x0702, 0x0302, 1000); kept_save(12, ep, 0x0702, 0x0301, 1);
    }
}
std::uint32_t sent(std::uint8_t ep, std::uint16_t cluster, std::uint16_t attr) {
    for (const ReportCall& c : g_reps)
        if (c.ep == ep && c.cluster == cluster && c.attr == attr) return c.change;
    return 0xFFFFFFFFu;
}
bool meter_changes(std::uint8_t ep, std::uint32_t p, std::uint32_t i, std::uint32_t v, std::uint32_t e) {
    return sent(ep, 0x0B04, 0x050B) == p && sent(ep, 0x0B04, 0x0508) == i && sent(ep, 0x0B04, 0x0505) == v &&
           sent(ep, 0x0702, 0x0000) == e;
}
RuntimeContext& configure_ctx(std::uint16_t idx, bool sleep) {
    RuntimeContext& ctx = test_ctx();
    ctx.device_index = idx;
    ctx.configure_bind = &rec_bind;
    ctx.configure_report = &rec_report;
    ctx.configure_read = &rec_read_ok;
    ctx.configure_sleep = sleep ? &sleep_answers : nullptr;
    g_reps.clear();
    g_order.clear();
    g_sleeps = 0;
    return ctx;
}

void meter_report_change() {
    std::printf("meter report rows: z2m's change from the pair\n");
    const auto& d = devices::namron::kDef_D4512768;
    use_store(true);

    // Re-interview: endpoint 1's pairs already kept (current /1000, power /10, voltage /10, energy /1000);
    // endpoint 2 none -> the change for divisor 1.
    g_kept.clear();
    kept_save(11, 1, 0x0B04, 0x0605, 10);   kept_save(11, 1, 0x0B04, 0x0604, 1);
    kept_save(11, 1, 0x0B04, 0x0603, 1000); kept_save(11, 1, 0x0B04, 0x0602, 1);
    kept_save(11, 1, 0x0B04, 0x0601, 10);   kept_save(11, 1, 0x0B04, 0x0600, 1);
    kept_save(11, 1, 0x0702, 0x0302, 1000); kept_save(11, 1, 0x0702, 0x0301, 1);
    check(run_configure(d, configure_ctx(11, false)), "configure ok");
    check(meter_changes(1, 50, 50, 50, 100), "kept pair: activePower 50, rmsCurrent 50, rmsVoltage 50, energy 100");
    check(meter_changes(2, 5, 0, 5, 0), "no pair: the change for divisor 1 (5, 0, 5, 0)");
    check(sent(0, 0x0B04, 0x050B) == 0xFFFFFFFFu, "rows sent per endpoint the node lists, not endpoint 0");
    check(sent(1, 0x0006, 0x0000) == 1 && sent(2, 0x0006, 0x0000) == 1, "the on/off rows as before");

    // First configure: nothing kept; the reads go out, the answers arrive while the configure waits, then the
    // meter rows are sent with z2m's change.
    g_kept.clear();
    check(run_configure(d, configure_ctx(12, true)), "first configure ok");
    check(g_sleeps >= 1 && g_sleeps <= 20, "waited (bounded) for the read answers");
    check(meter_changes(1, 50, 50, 50, 100) && meter_changes(2, 50, 50, 50, 100),
          "answers in time: z2m's change on both endpoints");
    std::size_t last_read = 0, first_meter = g_order.size();
    for (std::size_t i = 0; i < g_order.size(); ++i) if (g_order[i] == 'r') last_read = i;
    for (std::size_t i = 0; i < g_reps.size(); ++i)
        if (g_reps[i].cluster == 0x0B04 || g_reps[i].cluster == 0x0702) { first_meter = i; break; }
    // g_reps index i maps to the i-th 'p' in g_order.
    std::size_t p = 0, first_meter_pos = g_order.size();
    for (std::size_t i = 0; i < g_order.size(); ++i)
        if (g_order[i] == 'p' && p++ == first_meter) { first_meter_pos = i; break; }
    check(first_meter_pos > last_read, "meter rows after the pair reads (z2m reads, then configures)");

    // Nobody answers: after the bounded wait, the change for divisor 1.
    g_kept.clear();
    RuntimeContext& quiet = configure_ctx(13, true);
    g_sleeps = 1;   // sleep_answers stays silent
    check(run_configure(d, quiet), "unanswered configure ok");
    check(meter_changes(1, 5, 0, 5, 0) && meter_changes(2, 5, 0, 5, 0), "no answer: the change for divisor 1");
    check(g_sleeps <= 21, "the wait is bounded");

    // No host store: one endpoint-0 row each, the change for divisor 1 (the host fans it out).
    use_store(false);
    check(run_configure(d, configure_ctx(14, true)), "configure without a store ok");
    check(meter_changes(0, 5, 0, 5, 0) && g_sleeps == 0, "no store: endpoint 0, divisor-1 change, no wait");
    use_store(true);
}

}  // namespace

int main() {
    mechanism();
    restart();
    no_store();
    pinned();
    configure_rows();
    walker();
    meter_report_change();
    if (g_failures) {
        std::printf("FAILED: %d check(s)\n", g_failures);
        return 1;
    }
    std::printf("zhc_meter_divisor_tests: all checks passed\n");
    return 0;
}
