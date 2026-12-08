// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Dispatch hands a converter only frames of its own cluster (SLS round 2026-12-07, D1).
// A frame whose cluster cluster_name() cannot label (a vendor id several vendors share,
// e.g. 0xFC04 = Schneider visaConfiguration / Yokis manuSpecificYokisSubSystem) used to
// reach every converter of the definition, so kFzOnOff read 0xFC04 attribute 0 as
// `state`. Now it reaches only the converters whose cluster name stands for the frame's
// id, the way zigbee-herdsman resolves a device's custom cluster by id.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <set>
#include <span>
#include <string>
#include <vector>
#include "zhc/cluster_names.hpp"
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
#include "zhc/runtime/poll.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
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

const PreparedDefinition& def_for(const char* zm, const char* manu) {
    static const PreparedDefinition kNone{};
    const auto& r = registries();
    const PreparedDefinition* d =
        find_definition(zm, manu, std::span<const PreparedDefinition* const>(r.data(), r.size()));
    if (!d) { std::printf("  %s/%s resolves to nothing\n", zm, manu); check(false, "definition found"); }
    return d ? *d : kNone;
}

DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster_id, std::uint8_t src_ep,
                        std::initializer_list<std::uint8_t> bytes) {
    static std::vector<std::uint8_t> keep[64];   // frames outlive the result (raw_data spans)
    static unsigned next = 0;
    std::vector<std::uint8_t>& buf = keep[next++ % 64];
    buf.assign(bytes);
    InboundApsFrame raw{};
    raw.cluster_id   = cluster_id;
    raw.src_endpoint = src_ep;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = std::span<const std::uint8_t>(buf.data(), buf.size());
    DecodedMessage msg{};
    check(decode_frame(raw, {}, msg), "frame decodes");
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}

bool has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }
// `key` or a per-endpoint `key_<label>`.
bool has_any(const DispatchResult& r, const char* key) {
    const std::size_t n = std::strlen(key);
    for (std::uint8_t i = 0; i < r.merged.count; ++i) {
        const char* k = r.merged.items[i].key;
        if (k && std::strncmp(k, key, n) == 0 && (k[n] == '\0' || k[n] == '_')) return true;
    }
    return false;
}
bool is_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}
// `state` travels as Bool (the hub prints ON / OFF).
bool is_bool(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}

constexpr std::uint8_t kSchneiderLo = 0x5E, kSchneiderHi = 0x10;   // 0x105E SCHNEIDER_ELECTRIC
constexpr std::uint8_t kYokisLo = 0x2D, kYokisHi = 0x13;           // 0x132D YOKIS
constexpr std::uint8_t kLumiLo = 0x5F, kLumiHi = 0x11;             // 0x115F LUMI

// Schneider Wiser AvatarOn: z2m adds visaConfiguration (0xFC04) as a custom cluster, so
// herdsman names every 0xFC04 frame of the device visaConfiguration; its attribute 0 is
// indicatorLuminanceLevel (enumLookup 0 → "100", 1 → "80", …), never genOnOff state.
void schneider_visa() {
    const PreparedDefinition& d = def_for("E8331DST300ZB", "Schneider Electric");
    // Report with the Schneider manufacturer code: attr 0x0000 enum8 1.
    DispatchResult r = dispatch(d, 0xFC04, 1, {0x1C, kSchneiderLo, kSchneiderHi, 0x01, 0x0A, 0x00, 0x00, 0x30, 0x01});
    check(is_str(r, "indicator_luminance_level", "80"), "E8331DST300ZB 0xFC04 report: indicator_luminance_level 80");
    check(!has(r, "state"), "E8331DST300ZB 0xFC04 report: no state");
    check(!has(r, "brightness"), "E8331DST300ZB 0xFC04 report: no brightness");
    // The same report without a manufacturer code.
    r = dispatch(d, 0xFC04, 1, {0x18, 0x02, 0x0A, 0x00, 0x00, 0x30, 0x01});
    check(is_str(r, "indicator_luminance_level", "80"), "E8331DST300ZB 0xFC04 plain report: indicator_luminance_level 80");
    check(!has(r, "state") && !has(r, "brightness"), "E8331DST300ZB 0xFC04 plain report: no state / brightness");
    // Read response (answer to an explicit read): attr 0x0000 status 0 enum8 0.
    r = dispatch(d, 0xFC04, 1, {0x1C, kSchneiderLo, kSchneiderHi, 0x03, 0x01, 0x00, 0x00, 0x00, 0x30, 0x00});
    check(is_str(r, "indicator_luminance_level", "100"), "E8331DST300ZB 0xFC04 read response: indicator_luminance_level 100");
    check(!has(r, "state") && !has(r, "brightness"), "E8331DST300ZB 0xFC04 read response: no state / brightness");
    // genOnOff still decodes: onOff 0x0000 bool 1.
    r = dispatch(d, 0x0006, 1, {0x18, 0x04, 0x0A, 0x00, 0x00, 0x10, 0x01});
    check(is_bool(r, "state", true), "E8331DST300ZB genOnOff report: state ON");
    check(!has(r, "indicator_luminance_level"), "E8331DST300ZB genOnOff report: no indicator_luminance_level");

    // Two-gang dimmer (endpoints 10 / 11): no state_lN / brightness_lN from 0xFC04.
    const PreparedDefinition& d2 = def_for("E8332DST350ZB", "Schneider Electric");
    r = dispatch(d2, 0xFC04, 10, {0x1C, kSchneiderLo, kSchneiderHi, 0x05, 0x0A, 0x00, 0x00, 0x30, 0x01});
    check(is_str(r, "indicator_luminance_level", "80"), "E8332DST350ZB 0xFC04 report: indicator_luminance_level 80");
    check(!has_any(r, "state"), "E8332DST350ZB 0xFC04 report: no state_l1");
    check(!has_any(r, "brightness"), "E8332DST350ZB 0xFC04 report: no brightness_l1");
    r = dispatch(d2, 0x0006, 11, {0x18, 0x06, 0x0A, 0x00, 0x00, 0x10, 0x00});
    check(is_bool(r, "state_l2", false), "E8332DST350ZB genOnOff report ep 11: state_l2 OFF");
}

// Yokis MTV300E-UP: one device with several manufacturer clusters, none labelled by
// cluster_name(). Each converter still gets its own cluster's frames, and only those.
void yokis_manufacturer_clusters() {
    const PreparedDefinition& d = def_for("MTV300E-UP", "YOKIS");
    // manuSpecificYokisSubSystem 0xFC04: powerFailureMode 0x0001 enum8.
    DispatchResult r = dispatch(d, 0xFC04, 1, {0x1C, kYokisLo, kYokisHi, 0x07, 0x0A, 0x01, 0x00, 0x30, 0x01});
    check(has(r, "power_failure_mode"), "MTV300E-UP 0xFC04: power_failure_mode decoded");
    check(!has(r, "contact_mode"), "MTV300E-UP 0xFC04: manuSpecificYokisInput converter stays out (no contact_mode)");
    check(!has(r, "state") && !has(r, "brightness"), "MTV300E-UP 0xFC04: no state / brightness");
    // manuSpecificYokisInput 0xFC02: contactMode 0x0001 bool.
    r = dispatch(d, 0xFC02, 1, {0x1C, kYokisLo, kYokisHi, 0x08, 0x0A, 0x01, 0x00, 0x10, 0x01});
    check(has(r, "contact_mode"), "MTV300E-UP 0xFC02: contact_mode decoded");
    check(!has(r, "power_failure_mode"), "MTV300E-UP 0xFC02: SubSystem converter stays out (no power_failure_mode)");
}

// Aqara: manufacturer-specific frames on manuSpecificLumi carry code 0x115F, which
// cluster_name() does not label; they still reach the definition's 0xFCC0 converters.
void lumi_manufacturer_frames() {
    const PreparedDefinition& d = def_for("lumi.plug.maeu01", "LUMI");
    // 0xFCC0 attr 0x0207 bool 1 → consumer_connected true (lumi.ts case "519").
    DispatchResult r = dispatch(d, 0xFCC0, 1, {0x1C, kLumiLo, kLumiHi, 0x09, 0x0A, 0x07, 0x02, 0x10, 0x01});
    check(is_bool(r, "consumer_connected", true), "lumi.plug.maeu01 0xFCC0: consumer_connected true");
}

// Linptech ES1ZZ(TY) (TS0225): z2m's tuyaBase adds manuSpecificTuya2 as a custom cluster
// with ID 0xE002 (the library's label for 0xE002 since W6-T1; 0xE001 is manuSpecificTuya3), and
// fzLocal.TS0225 / tzLocal.TS0225 (linptech.ts) read and write attributes 57345..57355 there.
// Writes carry no manufacturer code (the custom cluster has none) and disable the default
// response (herdsman's write default).
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    std::uint8_t buf[64] = {};
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || !c->key || std::strcmp(c->key, key) != 0) continue;
        std::size_t n = 0;
        if (c->fn(key, v, *c, def, test_ctx(), std::span<std::uint8_t>(buf, sizeof(buf)), n) && n) {
            e.ok = true; e.cluster = c->cluster_id; e.frame.assign(buf, buf + n);
            return e;
        }
    }
    return e;
}
void linptech_es1zz() {
    const PreparedDefinition& d = def_for("TS0225", "_TZ3218_awarhusb");
    // Report: 57354 (0xE00A) uint16 150, 57355 (0xE00B) uint16 300, 57353 (0xE009) bool 1.
    DispatchResult r = dispatch(d, 0xE002, 1, {0x18, 0x0B, 0x0A, 0x0A, 0xE0, 0x21, 0x96, 0x00,
                                               0x0B, 0xE0, 0x21, 0x2C, 0x01, 0x09, 0xE0, 0x10, 0x01});
    const Value* td = r.merged.find("target_distance");
    check(td && td->type == ValueType::Uint && td->u == 150, "ES1ZZ 0xE002: target_distance 150");
    const Value* md = r.merged.find("motion_detection_distance");
    check(md && md->type == ValueType::Uint && md->u == 300, "ES1ZZ 0xE002: motion_detection_distance 300");
    // z2m: msg.data["57353"] === 1; herdsman reads BOOLEAN as a uint8 number.
    check(is_bool(r, "led_indicator", true), "ES1ZZ 0xE002: led_indicator true");
    // Writes go to 0xE002: [fc 0x10, tsn, writeAttributes, attr lo hi, type, value].
    Value n{}; n.type = ValueType::Uint; n.u = 300;
    Encoded e = encode(d, "motion_detection_distance", n);
    check(e.ok && e.cluster == 0xE002 &&
          e.frame == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x0B, 0xE0, 0x21, 0x2C, 0x01},
          "ES1ZZ write motion_detection_distance 300 → 0xE002 attr 0xE00B uint16");
    Value on{}; on.type = ValueType::Bool; on.b = true;
    e = encode(d, "led_indicator", on);
    check(e.ok && e.cluster == 0xE002 &&
          e.frame == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x09, 0xE0, 0x10, 0x01},
          "ES1ZZ write led_indicator ON → 0xE002 attr 0xE009 bool 1");
}

// Every cluster name a registered from_zigbee converter is bound to must stand for some
// cluster id; a name nothing knows would never see an unlabelled frame of its cluster.
void every_converter_cluster_is_known() {
    std::set<std::string> known;
    for (std::uint32_t id = 0; id <= 0xFFFF; ++id)
        if (const char* n = cluster_id_to_name(static_cast<std::uint16_t>(id))) known.insert(n);
    for (const VendorCluster& v : kVendorClusters) known.insert(v.name);
    std::size_t converters = 0;
    for (const PreparedDefinition* d : registries()) {
        for (std::size_t i = 0; d && i < d->from_zigbee_count; ++i) {
            const FzConverter* c = d->from_zigbee[i];
            if (!c || !c->cluster) continue;
            ++converters;
            if (known.count(c->cluster)) continue;
            std::printf("  %s: converter cluster \"%s\" names no cluster id (add it to kVendorClusters)\n",
                        d->model ? d->model : "?", c->cluster);
            check(false, "converter cluster known");
        }
    }
    check(converters > 10000, "registry walk saw the converters");
    // Labelled frames stay as they were; vendor names match only their own id.
    check(cluster_name_denotes(0xFC04, "visaConfiguration"), "0xFC04 denotes visaConfiguration");
    check(!cluster_name_denotes(0xFC04, "genOnOff"), "0xFC04 does not denote genOnOff");
    check(!cluster_name_denotes(0xFC02, "manuSpecificYokisSubSystem"), "0xFC02 does not denote Yokis SubSystem");
    check(cluster_name_denotes(0xFCC0, "manuSpecificLumi"), "0xFCC0 denotes manuSpecificLumi");
}

// Definition polls (poll.hpp, C10): at most kPollRowsMax flagged steps, Read or Callback only, an interval of 0
// (= 60 s) or at least kPollMinS seconds, and a Callback row must name a callback. The hub runs the same rows.
void definition_polls_are_well_formed() {
    std::size_t polled = 0;
    for (const PreparedDefinition* d : registries()) {
        if (!d || !d->config_steps) continue;
        std::size_t rows = 0;
        for (std::size_t i = 0; i < d->config_steps_count; ++i) {
            const ConfigStep& s = d->config_steps[i];
            if (!(s.flags & kStepFlagPoll)) continue;
            ++rows;
            char what[160];
            std::snprintf(what, sizeof what, "%s: poll step %zu is a Read or a Callback", d->model, i);
            check(is_poll_step(s), what);
            std::snprintf(what, sizeof what, "%s: poll step %zu interval is 0 or >= %u s", d->model, i,
                          unsigned(kPollMinS));
            check(s.wait_ms == 0 || s.wait_ms >= kPollMinS, what);
            std::snprintf(what, sizeof what, "%s: poll step %zu callback exists", d->model, i);
            check(s.op != ConfigStepOp::Callback ||
                  (d->config_callbacks && s.cmd_id < d->config_callbacks_count && d->config_callbacks[s.cmd_id]), what);
            std::snprintf(what, sizeof what, "%s: poll step %zu reads at least one attribute", d->model, i);
            check(s.op != ConfigStepOp::Read || (s.payload && s.payload_len >= 2 && s.payload_len % 2 == 0), what);
        }
        char what[128];
        std::snprintf(what, sizeof what, "%s: at most %zu poll steps", d->model, kPollRowsMax);
        check(rows <= kPollRowsMax, what);
        polled += rows ? 1 : 0;
    }
    std::printf("  %zu definitions poll\n", polled);
    // The guard itself: a fifth row, a Cmd row and a 5 s interval are what it refuses.
    constexpr ConfigStep bad[] = {
        {ConfigStepOp::Cmd, 1, 0x0006, 0x01, kStepFlagPoll, nullptr, 0, 0, 0},
        {ConfigStepOp::Read, 1, 0x0006, 0, kStepFlagPoll, nullptr, 0, 5, 0} };
    check(!is_poll_step(bad[0]) && is_poll_step(bad[1]) && bad[1].wait_ms < kPollMinS, "poll guard predicates");
}

}  // namespace

int main() {
    std::printf("== dispatch: converters see only frames of their own cluster ==\n");
    schneider_visa();
    yokis_manufacturer_clusters();
    lumi_manufacturer_frames();
    linptech_es1zz();
    every_converter_cluster_is_known();
    definition_polls_are_well_formed();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("all checks passed\n");
    return 0;
}
