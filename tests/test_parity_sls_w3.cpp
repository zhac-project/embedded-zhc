// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 3 (light settings): z2m m.light()'s settings
// (power_on_behavior, color_temp_startup, levelConfig features as flat keys, turnsOffAtBrightness1)
// and the optionsMask / optionsOverride bytes of its colour commands. Expected keys come from the z2m
// oracle (zhac-tools/parity/z2m_oracle/z2m_exposes.json), turnsOffAtBrightness1 /
// omitOptionalLevelAndColorParams from z2m's definition meta, wire bytes from z2m toZigbee.ts /
// fromZigbee.ts and herdsman cluster.ts. Worklists and reports: zhac-tools/parity/sls_2026_12_07/.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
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

const PreparedDefinition& def_for(const char* zm, const char* manu, const char* model) {
    static const PreparedDefinition kNone{};
    const PreparedDefinition* d = find_definition(
        zm, manu, std::span<const PreparedDefinition* const>(registries().data(), registries().size()));
    if (!d || !d->model || std::strcmp(d->model, model) != 0) {
        std::printf("  %s/%s resolves to %s, not %s\n", zm, manu ? manu : "", d && d->model ? d->model : "-", model);
        check(false, "resolves to the z2m model");
    }
    return d ? *d : kNone;
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (d.exposes[i].name && std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}

// Outbound: encode one key through the definition's to_zigbee list.
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    RuntimeContext& ctx = test_ctx();
    std::uint8_t buf[128] = {};
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || (c->key && std::strcmp(c->key, key) != 0)) continue;   // null key = wildcard
        std::size_t n = 0;
        if (c->fn(key, v, *c, def, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n) && n) {
            e.ok = true; e.cluster = c->cluster_id;
            e.frame.assign(buf, buf + n);
            return e;
        }
    }
    return e;
}
Value str(const char* s)   { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value flag(bool b)         { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
Value real(float f)        { Value v{}; v.type = ValueType::Float; v.f = f; return v; }
// ZCL writeAttributes frame [fc tsn 0x02 attr lo hi type value…].
bool is_write(const Encoded& e, std::uint16_t cluster, std::uint16_t attr, std::uint8_t type, std::uint32_t v) {
    if (!e.ok || e.cluster != cluster || e.frame.size() < 7 || e.frame[2] != 0x02) return false;
    std::uint32_t got = 0;
    for (std::size_t i = 6; i < e.frame.size(); ++i) got |= std::uint32_t(e.frame[i]) << (8 * (i - 6));
    return e.frame[3] == (attr & 0xFF) && e.frame[4] == (attr >> 8) && e.frame[5] == type && got == v;
}
// A cluster-specific command frame [fc tsn cmd payload…], payload exactly as given.
bool is_cmd(const Encoded& e, std::uint16_t cluster, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload) {
    if (!e.ok || e.cluster != cluster || e.frame.size() != 3 + payload.size() || e.frame[2] != cmd) return false;
    return std::equal(payload.begin(), payload.end(), e.frame.begin() + 3);
}
void expect_cmd(const Encoded& e, std::uint16_t cluster, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload,
                const char* what) {
    if (!is_cmd(e, cluster, cmd, payload)) {
        std::printf("  %s: got", what);
        for (auto b : e.frame) std::printf(" %02X", b);
        std::printf("\n");
        check(false, what);
    }
}

DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster_id, std::initializer_list<std::uint8_t> bytes) {
    const std::vector<std::uint8_t> v(bytes);
    InboundApsFrame raw{};
    raw.cluster_id   = cluster_id;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = std::span<const std::uint8_t>(v.data(), v.size());
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}
bool r_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}
bool r_bool(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
bool r_uint(const DispatchResult& r, const char* key, std::uint64_t want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Uint && v->u == want;
}
bool r_has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }

// ── The light settings each definition carries = the oracle's ───────
// z2m m.light() settings, flat: the composite level_config is spelled by its features.
constexpr const char* kSettings[] = {
    "power_on_behavior", "color_temp_startup", "on_off_transition_time", "on_transition_time",
    "off_transition_time", "execute_if_off", "on_level", "current_level_startup",
};
struct LsRow { const char* zm; const char* manu; const char* model; std::initializer_list<const char*> keys; };

void check_settings(std::span<const LsRow> rows) {
    for (const LsRow& r : rows) {
        const PreparedDefinition& d = def_for(r.zm, r.manu, r.model);
        for (const char* k : kSettings) {
            const bool want = std::any_of(r.keys.begin(), r.keys.end(), [&](const char* w) { return std::strcmp(w, k) == 0; });
            const Expose* x = find_expose(d, k);
            if (want && !x)  { std::printf("  %s: no %s\n", r.model, k); check(false, "setting exposed as z2m"); }
            if (!want && x)  { std::printf("  %s: %s, z2m has none\n", r.model, k); check(false, "no setting z2m lacks"); }
            if (want && x && x->access != Access::StateSet) { std::printf("  %s: %s access\n", r.model, k); check(false, "access"); }
            if (!want || !x) continue;
            // A setting z2m exposes has a writer behind it.
            Value probe = std::strcmp(k, "power_on_behavior") == 0 ? str("on")
                        : std::strcmp(k, "execute_if_off") == 0    ? flag(true) : num(200);
            if (!encode(d, k, probe).ok) { std::printf("  %s: %s has no writer\n", r.model, k); check(false, "writer"); }
        }
    }
}

// One z2m model per light bundle, and the bundle users whose z2m settings differ from the bundle's (they
// keep their own arrays). Bundles whose users split evenly (Gledopto colour, Dresden colour+CT) and users
// that need more than their bundle gives are W3-T2's.
const LsRow kBundleRows[] = {
    // Philips (philips.m.light: powerOnBehavior, colorTemp startup)
    {"LCY002", nullptr, "046677577490", {"power_on_behavior", "color_temp_startup"}},
    {"LTB003", nullptr, "046677578138", {"power_on_behavior", "color_temp_startup"}},
    {"LWB015", nullptr, "046677476816", {"power_on_behavior"}},
    {"LLC014", nullptr, "7099860PH", {"power_on_behavior"}},
    {"LGT001", nullptr, "929003711201", {}},
    {"LWA034", nullptr, "929003856201", {"power_on_behavior"}},
    {"Xi InterAct", nullptr, "912401483126", {"power_on_behavior", "color_temp_startup"}},
    // Gledopto
    {"GL-B-001P", nullptr, "GL-B-001P", {"color_temp_startup"}},
    {"GL-B-002P", nullptr, "GL-B-002P", {"color_temp_startup"}},
    {"GL-S-003Z", nullptr, "GL-S-003Z", {}},
    {"GL-S-004P", nullptr, "GL-S-004P", {"color_temp_startup"}},
    {"HOMA2023", nullptr, "GD-CZ-006", {}},
    // IKEA (ikeaLight: levelConfig execute_if_off + current_level_startup)
    {"NYMANE PENDANT", nullptr, "90504044", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}},
    {"TRADFRI bulb E26 opal 1000lm", nullptr, "LED1622G12", {"power_on_behavior", "execute_if_off", "current_level_startup"}},
    {"ORMANAS LED Strip", nullptr, "L2112", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}},
    // Müller Licht
    {"ZBT-ExtendedColor", nullptr, "404000/404005/404012/404019", {"power_on_behavior", "color_temp_startup"}},
    {"tint Retro Bulb white+ambiance", nullptr, "404114", {"power_on_behavior", "color_temp_startup"}},
    {"Smart Socket", nullptr, "404017", {"power_on_behavior"}},
    {"Power Socket", nullptr, "404078", {}},
    {"TS0505B", "_TZ3210_mntza0sw", "404062", {}},
    {"Garden light", "MLI", "MDGARD401", {"color_temp_startup"}},
    {"ZBT-DimmableLight", "MLI", "404001", {"power_on_behavior"}},
    // Paulmann
    {"371000002", nullptr, "371000002", {"power_on_behavior", "color_temp_startup"}},
    {"371000001", nullptr, "371000001", {"power_on_behavior", "color_temp_startup"}},
    {"371222402", nullptr, "371222402", {"power_on_behavior"}},
    {"RGB", "Paulmann Licht GmbH", "150257", {"power_on_behavior"}},
    // Sengled
    {"E11-N1EA", nullptr, "E11-N1EA", {"color_temp_startup"}},
    {"E11-U2E", nullptr, "E11-U2E", {"color_temp_startup"}},
    {"E11-G23", nullptr, "E11-G23/E11-G33", {}},
    // Hornbach, AduroSmart, Paul Neuhaus
    {"VIYU-C35-470-CCT-10011722", nullptr, "10011722", {"power_on_behavior", "color_temp_startup"}},
    {"VIYU-A60-806-RGBW-10011725", nullptr, "10011725", {"power_on_behavior", "color_temp_startup"}},
    {"AD-RGBW3001", "AduroSmart ERIA", "81809/81813", {"color_temp_startup"}},
    {"AD-E1XCTW3001", "AduroSmart ERIA", "E1XCTW3001", {"color_temp_startup"}},
    {"JZD60-J4R150", nullptr, "100.001.96", {"power_on_behavior", "color_temp_startup"}},
    {"JZ-CT-Z01", nullptr, "100.110.51", {"power_on_behavior", "color_temp_startup"}},
    // Aurora
    {"FWBulb51AU", nullptr, "AU-A1GSZ9B/27", {"power_on_behavior"}},
    {"NPD3032", nullptr, "AU-A1ZB110", {}},
    {"AU-A1CE14ZCX6", nullptr, "AU-A1CE14ZCX6", {"power_on_behavior", "color_temp_startup"}},
    {"TWMPROZXBulb50AU", nullptr, "AU-A1ZBMPRO1ZX", {"color_temp_startup"}},
    {"RGBBulb01UK", nullptr, "AU-A1GSZ9RGBW_HV-GSCXZB269K", {"power_on_behavior", "color_temp_startup"}},
    // Leedarson, Linkind, Ledvance, Iluminize, AwoX, EcoSmart, EGLO, Bosch, Dresden Elektronik
    {"TWGU10Bulb02UK", nullptr, "6xy-M350ST-W1Z", {"power_on_behavior", "color_temp_startup"}},
    {"LED_GU10_OWDT", nullptr, "ZM350STW1TCF", {"power_on_behavior"}},
    {"ZBT-CCTLight-M3500107", nullptr, "ZL00030014", {"power_on_behavior", "color_temp_startup"}},
    {"ZBT-DIMLight-GLS0010", nullptr, "ZL100010008", {"power_on_behavior"}},
    {"Outdoor Plug", nullptr, "AC26940/AC31266", {}},
    {"PLUG COMPACT OUTDOOR EU EM T", nullptr, "4099854293276", {"power_on_behavior"}},
    {"HK-ZD-RGB-A", nullptr, "5110.40", {"power_on_behavior", "color_temp_startup"}},
    {"ESMLzm_TW_GU10", nullptr, "110308", {"power_on_behavior", "color_temp_startup"}},
    {"ESMLzm_c5_GU10", nullptr, "33943/33944/33946", {"power_on_behavior", "color_temp_startup"}},
    {"EGLO_ZM_RGB_W", nullptr, "EGLO_ZM_RGB_W", {"power_on_behavior"}},
    {"TLSR82xx", "AwoX", "AwoX-light", {"power_on_behavior"}},
    {"Ecosmart-ZBT-A19-CCT-Bulb", nullptr, "A9A19A60WESDZ02", {"power_on_behavior", "color_temp_startup"}},
    {"EZMB-RGB-TW-CLB", nullptr, "300686", {"power_on_behavior", "color_temp_startup"}},
    {"EGLO_ZM_TW_CLP", nullptr, "98847", {"power_on_behavior", "color_temp_startup"}},
    {"RBSH-SP2-ZB-EU", nullptr, "BSP-FD", {"power_on_behavior"}},
    {"FLS-PP3", nullptr, "FLS-PP", {}},
};

void w3_bundles() {
    std::printf("w3: light bundles carry z2m's m.light settings\n");
    check_settings(kBundleRows);
    // e.power_on_behavior(["off", "on", "toggle", "previous"]); color_temp_startup in mired.
    const PreparedDefinition& d = def_for("LCY002", nullptr, "046677577490");
    const Expose* pob = find_expose(d, "power_on_behavior");
    check(pob && pob->type == ExposeType::Enum && pob->enum_count == 4 &&
          std::strcmp(pob->enum_values[3], "previous") == 0, "power_on_behavior values = z2m");
    const Expose* cts = find_expose(d, "color_temp_startup");
    check(cts && cts->type == ExposeType::Numeric && cts->unit && std::strcmp(cts->unit, "mired") == 0,
          "color_temp_startup in mired");
    // IKEA white bulbs: z2m exposes no colour temperature at all.
    check(!find_expose(def_for("TRADFRI bulb E26 opal 1000lm", nullptr, "LED1622G12"), "color_temp"),
          "LED1622G12 has no color_temp (z2m white bulb)");
}

// ── The settings' wire format ───────────────────────────────────────
void w3_setting_wire() {
    std::printf("w3: power_on_behavior / color_temp_startup / level_config wire\n");
    const PreparedDefinition& hue = def_for("LCY002", nullptr, "046677577490");
    // tz.power_on_behavior: genOnOff startUpOnOff (0x4003, enum8), previous = 255.
    check(is_write(encode(hue, "power_on_behavior", str("previous")), 0x0006, 0x4003, 0x30, 0xFF),
          "power_on_behavior previous -> 0x4003 = 255");
    // fz.power_on_behavior: 2 -> toggle.
    check(r_str(dispatch(hue, 0x0006, {0x18, 0x01, 0x0A, 0x03, 0x40, 0x30, 0x02}), "power_on_behavior", "toggle"),
          "0x4003 = 2 -> toggle");
    // tz.light_colortemp_startup: previous = 65535 (u16 0x4010).
    check(is_write(encode(hue, "color_temp_startup", str("previous")), 0x0300, 0x4010, 0x21, 0xFFFF),
          "color_temp_startup previous -> 0x4010 = 65535");
    // fz.color_colortemp: startUpColorTemperature -> color_temp_startup.
    check(r_uint(dispatch(hue, 0x0300, {0x18, 0x01, 0x0A, 0x10, 0x40, 0x21, 0x2C, 0x01}), "color_temp_startup", 300),
          "0x4010 = 300 -> color_temp_startup 300");

    const PreparedDefinition& ikea = def_for("NYMANE PENDANT", nullptr, "90504044");
    // tz.level_config: execute_if_off = options (0x000F, bitmap8) bit 0; current_level_startup minimum = 0.
    check(is_write(encode(ikea, "execute_if_off", flag(true)), 0x0008, 0x000F, 0x18, 1), "execute_if_off -> options bit 0");
    check(is_write(encode(ikea, "current_level_startup", str("minimum")), 0x0008, 0x4000, 0x20, 0),
          "current_level_startup minimum -> 0x4000 = 0");
    // fz.level_config publishes the features z2m's levelConfig names for the light, nothing else:
    // onOffTransitionTime 0x0010 = 10, onLevel 0x0011 = 200, onTransitionTime 0x0012 = 5,
    // offTransitionTime 0x0013 = 5, startUpCurrentLevel 0x4000 = 255, options 0x000F = 1.
    const DispatchResult r = dispatch(ikea, 0x0008, {0x18, 0x01, 0x0A,
        0x10, 0x00, 0x21, 0x0A, 0x00,  0x11, 0x00, 0x20, 0xC8,  0x12, 0x00, 0x21, 0x05, 0x00,
        0x13, 0x00, 0x21, 0x05, 0x00,  0x00, 0x40, 0x20, 0xFF,  0x0F, 0x00, 0x18, 0x01});
    check(r_bool(r, "execute_if_off", true), "execute_if_off published");
    check(r_str(r, "current_level_startup", "previous"), "current_level_startup previous published");
    check(!r_has(r, "on_level") && !r_has(r, "on_off_transition_time") && !r_has(r, "on_transition_time") &&
          !r_has(r, "off_transition_time"), "features the light lacks are not published");
}

// ── turnsOffAtBrightness1: brightness 1 goes out as 2 ───────────────
void w3_turns_off_at_1() {
    std::printf("w3: turnsOffAtBrightness1\n");
    // philips.m.light sets turnsOffAtBrightness1 (philips.ts:315): moveToLevelWithOnOff level 2.
    const PreparedDefinition& hue = def_for("LTB003", nullptr, "046677578138");
    expect_cmd(encode(hue, "brightness", num(1)), 0x0008, 0x04, {0x02, 0x00, 0x00, 0x00, 0x00}, "Hue brightness 1 -> level 2");
    expect_cmd(encode(hue, "brightness", real(1.0f)), 0x0008, 0x04, {0x02, 0x00, 0x00, 0x00, 0x00}, "Hue brightness 1.0 -> level 2");
    // z2m tests `brightness === 1` before the frame: 1.2 is not 1 and goes out as level 1.
    expect_cmd(encode(hue, "brightness", real(1.2f)), 0x0008, 0x04, {0x01, 0x00, 0x00, 0x00, 0x00}, "Hue brightness 1.2 -> level 1");
    // lumi.ts XDD11LM / XDD12LM / XDD13LM set turnsOffAtBrightness1 too.
    for (const auto& [zm, model] : {std::pair{"lumi.light.cwopcn01", "XDD11LM"}, std::pair{"lumi.light.cwopcn02", "XDD12LM"},
                                    std::pair{"lumi.light.cwopcn03", "XDD13LM"}})
        expect_cmd(encode(def_for(zm, nullptr, model), "brightness", num(1)), 0x0008, 0x04, {0x02, 0x00, 0x00, 0x00, 0x00},
                   "Aqara XDD brightness 1 -> level 2");
    expect_cmd(encode(hue, "brightness", num(3)), 0x0008, 0x04, {0x03, 0x00, 0x00, 0x00, 0x00}, "Hue brightness 3 as is");
    // A light without the meta sends 1 (IKEA NYMANE: ikeaLight without turnsOffAtBrightness1).
    expect_cmd(encode(def_for("NYMANE PENDANT", nullptr, "90504044"), "brightness", num(1)), 0x0008, 0x04,
               {0x01, 0x00, 0x00, 0x00, 0x00}, "IKEA brightness 1 as is");
    // z2m meta.turnsOffAtBrightness1 is off for Xi InterAct (m.light, not philips.m.light).
    expect_cmd(encode(def_for("Xi InterAct", nullptr, "912401483126"), "brightness", num(1)), 0x0008, 0x04,
               {0x01, 0x00, 0x00, 0x00, 0x00}, "Xi InterAct brightness 1 as is");
}

// ── Colour commands carry optionsMask = optionsOverride = 0 ─────────
// tz.light_color / tz.light_colortemp `optionalParams` (toZigbee.ts:69, 182); herdsman writes the two
// trailing bitmap8 fields when given (zclFrame.ts:101-120). meta.omitOptionalLevelAndColorParams leaves
// them out (Paul Neuhaus, Ribag Air O, Schneider WDE002386).
void w3_color_options() {
    std::printf("w3: colour commands' optionsMask / optionsOverride\n");
    const PreparedDefinition& hue = def_for("LCY002", nullptr, "046677577490");
    expect_cmd(encode(hue, "color_temp", num(300)), 0x0300, 0x0A, {0x2C, 0x01, 0x00, 0x00, 0x00, 0x00},
               "moveToColorTemp + options");
    // x 0.5 -> 32768 (0x8000), y 0.25 -> 16384 (0x4000) (round(v * 65535)).
    expect_cmd(encode(hue, "color_xy", str("0.5,0.25")), 0x0300, 0x07,
               {0x00, 0x80, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00}, "moveToColor + options");
    // Paulmann 150257: m.light colour without enhancedHue.
    const PreparedDefinition& plain = def_for("RGB", "Paulmann Licht GmbH", "150257");
    expect_cmd(encode(plain, "hue", num(100)), 0x0300, 0x00, {100, 0x00, 0x00, 0x00, 0x00, 0x00}, "moveToHue + options");
    expect_cmd(encode(hue, "saturation", num(200)), 0x0300, 0x03, {200, 0x00, 0x00, 0x00, 0x00},
               "moveToSaturation + options");
    // hs 180,50 -> hue round(180 * 254 / 360) = 127, saturation round(50 * 254 / 100) = 127.
    expect_cmd(encode(plain, "color_hs", str("180,50")), 0x0300, 0x06, {127, 127, 0x00, 0x00, 0x00, 0x00},
               "moveToHueAndSaturation + options");
    // omitOptionalLevelAndColorParams: the short frames.
    const PreparedDefinition& pn = def_for("JZD60-J4R150", nullptr, "100.001.96");
    expect_cmd(encode(pn, "color_temp", num(300)), 0x0300, 0x0A, {0x2C, 0x01, 0x00, 0x00}, "Paul Neuhaus moveToColorTemp short");
    expect_cmd(encode(pn, "color_xy", str("0.5,0.25")), 0x0300, 0x07, {0x00, 0x80, 0x00, 0x40, 0x00, 0x00},
               "Paul Neuhaus moveToColor short");
    const PreparedDefinition& pn_ct = def_for("JZ-CT-Z01", nullptr, "100.110.51");
    expect_cmd(encode(pn_ct, "color_temp", num(300)), 0x0300, 0x0A, {0x2C, 0x01, 0x00, 0x00}, "Paul Neuhaus CT short");
    expect_cmd(encode(def_for("Ribag Air O", nullptr, "Ribag Air O"), "color_temp", num(300)), 0x0300, 0x0A,
               {0x2C, 0x01, 0x00, 0x00}, "Ribag Air O moveToColorTemp short");
    // The short writers still count as the definition's colour writers (the hub offers color_hex and
    // mirrors a written colour / colour temperature by these checks).
    check(generic::color_hex_support(pn).write, "Paul Neuhaus color_hex writable");
    check(generic::writes_generic_color_temp(pn) && generic::writes_generic_color_temp(pn_ct) &&
          generic::writes_generic_color_temp(def_for("Ribag Air O", nullptr, "Ribag Air O")) &&
          generic::writes_generic_color_temp(hue), "short and plain colour-temperature writers recognised");
}

// ── W3-T2: every registered light with a z2m model carries z2m's settings ──
// One row per z2m model ZHAC registers (model + vendor as ZHAC names them) that z2m gives a light setting
// or ZHAC exposes one: the flat settings z2m exposes for it (oracle) and its turnsOffAtBrightness1 meta.
// Deferred models (see w3_t2-report.md) are not listed.
// pob: z2m's power_on_behavior values for the model (empty when it has none).
struct OracleRow { const char* model; const char* vendor; std::initializer_list<const char*> keys; bool t1;
                   std::initializer_list<const char*> pob; };
// BEGIN generated: W3 oracle rows (zhac-tools/parity/z2m_oracle/z2m_exposes.json + z2m meta), 1778 defs
const OracleRow kOracleRows[] = {
    {"0140302", "Idinio", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"0190015", "Shada", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"020B0B", "SeastarIntelligence", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"046677476816", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"046677551780", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"046677562229", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"046677577490", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677577520", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677577957", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677578138", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677584658", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677584719", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677590161", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677592530", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677592622", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"046677803087", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"050-0131558M", "Xal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"050-0511558F", "Xal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"050-1212558H", "Xal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"064882", "Legrand", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"064888", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"067766", "Legrand", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"067771", "Legrand", {"power_on_behavior", "on_level"}, false, {"off", "on", "toggle", "previous"}},
    {"067775/741811", "Legrand", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"067797", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"07001L/07005B", "Immax", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"07004D/07005L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"07008L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"07042L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"07073L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"07088L", "Immax", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"07089L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"07115L", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"100.001.96", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"100.075.74", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"100.110.51", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"100.425.90", "PaulNeuhaus", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"100.491.61", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10011722", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10011723", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10011724", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10011725", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1001248", "Slv", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1001923", "Slv", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1005314", "Slv", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1005318", "Slv", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10297665", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10297666", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10297667", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10447293", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454466", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454467", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454468", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454469", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454470", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"10454471", "Hornbach", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"110308", "Awox", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"12226", "Awox", {"power_on_behavior", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"12242", "Eglo", {"power_on_behavior", "color_temp_startup", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"122576", "Tci", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"12501", "Scanproducts", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"12502", "Scanproducts", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"12AB", "Lubeez", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"13190230", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"13557", "Bega", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1402755", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"1402767", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"1402768", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"1402769", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"150257", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"151570", "Tci", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"1740193P0", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"1740293P0", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"1740393P0", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"1741530P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1741730V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1741830P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1741930V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1742030P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1742330P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1742830P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1742930P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743030P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743230P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743430P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"17435/30/P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"17436/30/P7", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"1743730P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743830P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743830V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1743930P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1744130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1744230P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745430P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745530P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745630P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745730V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745930P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1745930V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746230V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746330P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746430P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746447P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746530P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746547P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746630P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746630V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1746730V7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"1871215B", "Somfy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"199182", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"1CH-HP-RELAY-7853", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"1GNNTS", "Weten", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"200106V3", "Lightsolutions", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"200403V2-B", "Lightsolutions", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"2189/1-xx", "Bankamp", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"22670", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3004482/3137308/3137309", "Lightsolutions", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"300686", "Eglo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"303-0136", "Hfh", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3115331PH", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"31154", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216131P5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216131P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216231P5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216231P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216331P5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216431P5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3216431P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"322054", "Lanesto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3261030P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261030P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261031P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261048P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261330P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261331P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3261348P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3306431P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3308431", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"33850000", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"33943/33944/33946", "Awox", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"33955", "Awox", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"33957", "Awox", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3402831P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3417511P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3417711P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3417831P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3417931P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418031P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418131P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418411P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418631P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3418931P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3420-G", "Centralite", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3435011P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3435731P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"35104001", "Rademacher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"35144001", "Rademacher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"371000001", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"371000002", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"371222402", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"371232040", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3802960", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3802961", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3802962", "Namron", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3802963", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3802964", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3802965", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3802966", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3802967", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3802968", "Namron", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"3A12S-15", "Nue3a", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3RCB01057Z", "ThirdReality", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3RRE0194Z", "Third Reality", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSL011Z", "ThirdReality", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSL012Z", "ThirdReality", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSNL02043Z", "ThirdReality", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSP019BZ", "ThirdReality", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSP02028BZ", "ThirdReality", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"3RSP02064Z", "ThirdReality", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"3RSPE01044BZ", "ThirdReality", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"3RSS007Z", "ThirdReality", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4000116784070", "Lonsonho", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4023330P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4023330P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4023331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4033930P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4033930P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4033931P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4034030P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4034031P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4034031P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"404000/404005/404012/404019", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404001", "MullerLicht", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"404006/404008/404004", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404017", "MullerLicht", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"404021", "MullerLicht", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"404023", "MullerLicht", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"404024", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404028/44435", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404031", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404036/45327/45317/45328", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404037/404038", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404051", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404065", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404114", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404122/404123", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"404127", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"4041xx", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"4058075729025", "Ledvance", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4058075729322", "Ledvance", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4076130P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4076131P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080148P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080148P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080148U9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080248P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080248P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4080248U9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090130P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090230P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090231P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090330P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090331P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090431P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090531P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090531P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090631P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090631P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4090631U9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4096730P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4096730U7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4098430P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4099854293276", "Ledvance", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4099854295232", "Ledvance", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4100448U9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"412170", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"412171", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"412173", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4137", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"41EPBDWCLMZ/354PBDMBTZ", "Schneider", {"on_level", "current_level_startup"}, false, {}},
    {"42-032", "Lightsolutions", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"42-050", "Light Solutions", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"421786", "Calex", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"421792", "Calex", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"43023", "Vbled", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"43080", "Enbrighten", {"execute_if_off", "on_level"}, false, {}},
    {"43082", "Enbrighten", {"execute_if_off", "on_level"}, false, {}},
    {"43095", "Jasco", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"43132", "Jasco", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"433714", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"4411C/L4411C/N4411C/NT4411C", "Bticino", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"442296118491", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4440156P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"44435", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"4503145", "Ctm", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4503748C6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4503848C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4505748C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4505848C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4507748C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4509243", "Futurehome", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512700", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512704", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512707", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512708", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512733", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512739", "Namron", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"4512749", "Namron", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"4512749-N", "Namron", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"4512750", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512760", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512761", "Namron", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"4512766", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512767", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512785", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512788", "Namron", {"power_on_behavior", "execute_if_off", "on_level"}, false, {"off", "on", "toggle", "previous"}},
    {"4512789", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4512792", "Namron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"45391", "MullerLicht", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"45723", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"45727", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"45728", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"45730", "MullerLicht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"45852GE", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"45857GE", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"464800", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"4713406", "Airam", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"4713407", "Airam", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"500.44", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"500.45", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"500.46", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"500.47", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"500.48", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"50043", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"50044/50045", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"50049/500.63", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"50064", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"501.22", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"501.31", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"50208702", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"50394", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5041131P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5042131P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5042148P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5045131P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5045148P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047130P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047130P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047131P8", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047131P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047230P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047231P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047330P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5047430P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5055131P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5055148P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060730P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060731P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060830P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060831P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060930P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5060931P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5061030P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5061031P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062131P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062148P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062231P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062248P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062331P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062348P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062431P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5062448P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063130P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063131P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063230P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063231P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063330P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063331P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063430P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5063431P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"511.000", "Iluminize", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"511.010", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"511.012", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"511.020", "Iluminize", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"511.040", "Iluminize", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"511.050", "Iluminize", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"511.10", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"511.201", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"511.202", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5110.40", "Iluminize", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5110131H5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5110731H5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5111531H5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5120.1100", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5120.1110", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5120.1200", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5120.1210", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5120.2110", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5120.2210", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5121.10", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5123.1110", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5309030P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5309031P8", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5309230P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5309331P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"53170161", "CommercialElectric", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5412748727364", "Prolight", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5412748727371", "Prolight", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5412748727395", "Prolight", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5412748727401", "Prolight", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5412748727432", "Prolight", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"545D6115", "Schneider", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"5463", "Envilar", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"54668161", "HamptonBay", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"5480", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"548727", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5491", "Envilar", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"552-72201", "Niko", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"552-80698", "Niko", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"552-80699", "Niko", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"5633030P6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5633031P9", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5715", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"5717", "Iluminize", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"578526", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"579573", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5900131C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5995111U5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5996311U5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5996411U5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5996511U5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"5996611U5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"6109231C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"6109331C5", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"6717-84", "BuschJaeger", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"67200BL", "Anchor", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"676-00301024955Z", "Tci", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"6xy-M350ST-W1Z", "Leedarson", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"7099860PH", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"7099930PH", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"7121131PU/7120031PH/7120131PH/7120231PU", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7146060PH", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7199960PH", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"72922-A", "Sylvania", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"7299355PH", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7299760PH", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7531609", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"756200027", "Ls", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"7602031K6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7602031N6", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7602031P7", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"7848", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"7859", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"7ZA-A806ST-Q1R", "Smartthings", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"800094", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"801480", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"81809/81813", "Adurosmart", {"color_temp_startup"}, false, {}},
    {"81812/81814", "Adurosmart", {"color_temp_startup"}, false, {}},
    {"81863", "Adurosmart", {"color_temp_startup"}, false, {}},
    {"81895", "Adurosmart", {"color_temp_startup"}, false, {}},
    {"84845506", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"84845509", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"84870054", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"84870058", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"85000", "Bega", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"8718696126523", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696153055", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696153062", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696166079", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696167991", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696170557", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696170625", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696170656", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696174548", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696175798", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696485880", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696548738", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696598283", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718696695203", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718699673147", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718699688820", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718699688882", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8718699689308", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"8718699703424", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8718801528204", "Ynoa", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"8718801528273", "Ynoa", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"8719514279131", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514279155", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514279193", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514301443", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514301481", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514301528", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514301542", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514302235", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514328242", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514329843", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514338142", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514338487", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514338524", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"871951433908", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514339125", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514339163", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514342361", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"8719514343320", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514344723", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514382350", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514392830", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514419155", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514419278", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514434479", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514434530", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514434592", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514491106", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514491229", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8719514491342", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8720169264151", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8720169363649", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"8720169364066", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8720169392182", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"8720169392540", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"89665", "Namron", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"900008-WW", "Ilux", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"900024/12253", "Eglo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"900091", "Eglo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"90504044", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"91-943", "Lightsolutions", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"91-943-PRO", "Lightsolutions", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"91-943-PRO-RGBCW", "Light Solutions", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"91-947-micro", "Lightsolutions", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"912401483126", "Philips", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"915005106701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005587401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005732902", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"915005733701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005821901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005914501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005914601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005916901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005986901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005987901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988502", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005988602", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005996401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005996601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005996701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005996901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005997901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005998001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005998101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"915005998201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"924.70", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"929.60", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"929.63", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"929.66", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"9290002269A", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290002579A", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290011370", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290011998B", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290012573A", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018187B", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018189", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018194", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018195", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018215", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018216", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929001821618", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018216A", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018217", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290018609", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929001953101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290019532", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290019533", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929001953301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290019534", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290019536", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002039801", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290020399", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290020400", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022166", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022167", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022169", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022266A", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022267", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022267A", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022268", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002240401", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9290022407", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9290022408", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9290022411", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002241201", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022415", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002277501", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022890", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022891", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002294101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002294102", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002294203", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022943", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022944", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290022975", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002297503", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290023349", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002335001", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290023351", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002335105", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290023351B", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002375901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376703", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376803", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002376901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002401001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002401101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002401201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002422702", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002422801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002422901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024406", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024406A", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024426", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"92900244777", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002459201", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024683", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024684", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024687", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024688", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024691", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024691A", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002469202", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002469216", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024693", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929002471601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024717", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002471901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002477901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024782", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024783", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002478401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024785", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024796", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290024896", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002966501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290029808", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002980901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929002994901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030211", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003021301", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003045201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003045301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003045401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003045501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003045901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003046201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003046601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003047801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003048201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003050601", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9290030509", "Philips", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9290030514", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030516", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030517", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030518", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030519", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030520", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030521", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290030523", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003052601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003052701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003052901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003053001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003053201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003053401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003054801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003055901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003056001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003056701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003056801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003056901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003074701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003074801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003089301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003098601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003098901", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003099001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003099101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003099301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003103601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003115701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003116001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003116101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003116401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003116601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003117201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003117401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003117801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003128901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003129001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031345", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031346", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031347", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003134801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031451", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031452", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031508", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031509", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"9290031512", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003151501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003151601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003151701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"92900336667", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003479901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003498601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003516101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003521401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003521501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003521601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003521701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003526301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003531502", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003531702", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003535301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003536001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003553001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003555701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290035753", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003575501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003575701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290035842", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003596001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003596101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003597601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003597701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003597702", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003597802", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003597901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003621101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003621301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003666501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003666701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003666901", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003667001", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003693901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290037121", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003736801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003777301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003802101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038022", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003808901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003809701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003810901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003812301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003812701", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003812901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003816901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003817002", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003822701", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003822901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003823501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003853404", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003853601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038536H", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038538A", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038539", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929003853901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038548H", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038549H", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038550H", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038551", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038552", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9290038561", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003856201", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003856303", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003856401", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003856501", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929003858301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004276602", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004276902", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004284702", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004291501", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004291601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004294901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004294903", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004295101", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004295401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004295601", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004296901", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"929004297401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004308301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004308401", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004320801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004320901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004321001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004440102", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004456604", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004581801", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004581901", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004582001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004608001", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004610402", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004611002", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004611201", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"929004611301", "Philips", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"93999", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"94191", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"948.47/29165", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"94842", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"968.93", "Paulmann", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"984.42", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"98423051", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98424072", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98425031", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98425033", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98425034", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98425271", "Nordtronic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"98847", "Eglo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"99432", "HamptonBay", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"9CZA-A806ST-Q1A", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9CZA-A806ST-Q1Z", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9CZA-G1521-Q1A", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9CZA-M350ST-Q1A", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"9CZA-P470T-A1A", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"A319463", "Ls", {"color_temp_startup"}, false, {}},
    {"A806S-Q1G", "Leedarson", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"A806S-Q1R", "Leedarson", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"A9A19A60WESDZ02", "Ecosmart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"A9BR3065WESDZ02", "Ecosmart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AB32840", "Osram", {"power_on_behavior"}, false, {"off", "on"}},
    {"AC03641", "Osram", {"power_on_behavior"}, false, {"off", "on"}},
    {"AD-DL4CT3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AD-DL4RGBW3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AD-DL6CT3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AD-DL6RGBW3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AD-FLMCT3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AD-GU10RGB3001", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"AE 260", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 262", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 264", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 270 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 270 T-2", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 280 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"AE 282 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AE 287 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"AJ_ZB_GU10", "AjaxOnline", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AJ_ZIGPROA60", "AjaxOnline", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"AL8RGB13W-AP", "Alchemy", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AL8TC13W-AP", "Alchemy", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1CE14ZCX6", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GSZ9B/27", "AuroraLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GSZ9CX", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GSZ9RGBW_HV-GSCXZB269K", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GUZB5/30", "AuroraLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GUZBCX5", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1GUZBRGBW", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1VG125Z5E/19", "AuroraLighting", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"AU-A1VGSZ5E/19", "AuroraLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1ZB2WDM", "AuroraLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AU-A1ZBMPRO1ZX", "AuroraLighting", {"color_temp_startup"}, false, {}},
    {"AU-A1ZBSCRGBCX", "AuroraLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AV2010/16", "Bitron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AV2010/18", "Bitron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AV2010/26", "Bitron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AV2010/28", "Bitron", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"AY-601ZL", "AOYAN", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"AY-602ZL", "AOYAN", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"AY-603ZL", "AOYAN", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"AY301Z-2CH", "AOYAN", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"Aj_Zigbee_Led_Strip", "AjaxOnline", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"AwoX-light", "Awox", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"B00TN589ZG", "Cree", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"B07CVL9SZF", "Quotra", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"B07JHL6DRV", "Quotra", {"color_temp_startup"}, false, {}},
    {"B07KG5KF5R", "Gmy", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"B1027EB0Z01", "Lg", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"B1027EB0Z02", "Lg", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"B1027EB4Z01", "Lg", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"BASIC-ZB1GSP", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"BB 262", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BB 282 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BB 287 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BB 287 C-2", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BD05C-FL-21-G-ENK", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"BDHM8E27W70-I1", "Gs", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BE 220", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BF 263", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BF 265", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BMCT-DZ", "Bosch", {"power_on_behavior", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BRHM8E27W70-I1", "Gs", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"BSD29/BSD59", "Woolley", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"BSP-FD", "Bosch", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"BSP-FZ2", "Bosch", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"BW-SS7_1gang", "Blitzwolf", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"BY 165", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BY 178 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"BY 185 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"BY 266", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"BY 285 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"BY 286 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"C-RFZB-SM1", "Candeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-DM204", "Candeo", {"power_on_behavior", "on_off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-DM204v2", "Candeo", {"power_on_behavior", "on_off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-LC20-CCT", "Candeo", {"power_on_behavior", "color_temp_startup", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-LC20-Dim", "Candeo", {"power_on_behavior", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-LC20-RGB", "Candeo", {"power_on_behavior", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-LC20-RGBCCT", "Candeo", {"power_on_behavior", "color_temp_startup", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-LC20-RGBW", "Candeo", {"power_on_behavior", "color_temp_startup", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-RD1", "Candeo", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-RD1P-DIM", "Candeo", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-RD1P-DPM", "Candeo", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-RD1Pv2-DIM", "Candeo", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C-ZB-SSFS", "Candeo", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"C0040000", "VilleroyBoch", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C201", "Candeo", {"power_on_behavior", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C202", "Candeo", {"power_on_behavior", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C203", "Candeo", {"power_on_behavior", "on_off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C204", "Candeo", {"power_on_behavior", "on_off_transition_time", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C205", "Candeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"C210", "Candeo", {"power_on_behavior", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"C5850000", "VilleroyBoch", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"CB432", "Owon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CCT-I", "Paulmann", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"CCT5010-0001", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"CCT5010-0003", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"CCT711119", "Schneider", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CCTFR6730", "Schneider", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CH8Z", "AutomatOn", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"CK-BL702-AL-01(7008_Z102LG01-1)", "Tuya", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CK-BL702-AL-01_1", "eWeLink", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"CK-BL702-MSW-01(7010)", "Ewelink", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CK-TLSR8258-L5PI-01(7009)", "eWeLink", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"CL-L02D", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off"}},
    {"CL001", "Terncy", {"color_temp_startup"}, false, {}},
    {"CM001", "Lellki", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CMA30651", "ClickSmart+", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"CPXC 2X4 TUWH", "AcuityBrandsLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CS-Z-CZ-2402", "Dnake", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CSAC451-WTC-E", "Casaia", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CSLC601-D-E", "Casaia", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"CSP042", "ClickSmart+", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"CSP051", "ClickSmart+", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D077-ZG", "HzcElectric", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1", "Ubisys", {"on_off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"D1523", "EcoSmart", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1531", "EcoSmart", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1532", "EcoSmart", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1533", "EcoSmart", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1542", "Ecosmart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"D160-ZG", "Hilux", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"D1821", "Ecosmart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"D1Z", "Nous", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"DG15A-1BW", "Leviton", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DG3HL-1BW", "Leviton", {"on_transition_time", "off_transition_time", "execute_if_off", "on_level"}, false, {}},
    {"DG6HD-1BW", "Leviton", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DL 110 N", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"DL 110 W", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"DL001", "Terncy", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DL15S-1BZ", "Leviton", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DM A60F", "CyLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DM10ZW", "Orvibo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DM2500ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DM2550ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DMZ250", "Wisdom", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DNCKATSD001", "CustomDevicesDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DNCKATSW001", "CustomDevicesDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_CCT", "DOMRAEM", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_DIMMER", "DOMRAEM", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_RGB", "DOMRAEM", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_RGBCCT", "DOMRAEM", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_RGBW", "DOMRAEM", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DOM-Z-105P_WW/CW", "DOMRAEM", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DR3000", "DowsingReynolds", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DS-Z-001DE", "DirectSigns", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DS20Z07B", "Orvibo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DSZ12060", "Orvibo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"DTZ09039", "Orvibo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"DZ8", "Hilux", {"color_temp_startup"}, false, {}},
    {"E11-N1EA", "Sengled", {"color_temp_startup"}, false, {}},
    {"E11-U2E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E11-U3E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E12-N1E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E160x/E170x/E190x", "Ikea", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E1836", "Ikea", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E1842", "Ikea", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E1C-NB6", "Sengled", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E1F-N5E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E1G-G8E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E1XCTW3001", "Adurosmart", {"color_temp_startup"}, false, {}},
    {"E21-N1EA", "Sengled", {"color_temp_startup"}, false, {}},
    {"E22-N1E", "Sengled", {"color_temp_startup"}, false, {}},
    {"E220-KR4N0Z0-HA", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"E22x4", "Ikea", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E22xx", "Ikea", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"E2499", "Ikea", {"power_on_behavior", "color_temp_startup", "on_off_transition_time", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"EB-E14-FLA-CCT", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E14-P45-RGBW", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E27-A60-CCT", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E27-A60-CCT-FC", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E27-A60-RGBW", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E27-G95-CCT-FV", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-E27-ST64-CCT-FV", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-GU10-MR16-CCT", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EB-GU10-MR16-RGBW", "Essentialb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EBF_RGB_Zm", "Awox", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"EC1366", "Villeroy & Boch", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ECO-DIM.06-ZGB", "Ecodim", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ECO-DIM.13", "Ecodim", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ED2004-012", "Databyte", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"EGLO_ZM_RGB_W", "Awox", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"EKAC-T3095Z", "Ekaza", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"EKO09716", "Schneider", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"EKO09738", "Schneider", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"EREL-16ZB", "ENGO", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"EZMB-RGB-TW-I2C", "AwoX", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"Eco-Dim.07/Eco-Dim.10", "Ecodim", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"Extended Color WS Strip V1.0", "AduroSmart", {"color_temp_startup"}, false, {}},
    {"F7C033", "Belkin", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FH9127", "Futurehome", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FL 120 C", "Innr", {"color_temp_startup"}, true, {}},
    {"FL 122 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"FL 130 C", "Innr", {"color_temp_startup"}, true, {}},
    {"FL 140 C", "Innr", {"color_temp_startup"}, true, {}},
    {"FL 230 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"FL 250 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"FL 290 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"FLS-CT", "DresdenElektronik", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"FLS-H", "DresdenElektronik", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"FPS-4-1-00", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FWBulb03UK", "Lds", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FWGU10Bulb02UK", "Hive", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FWGU10Bulb03UK", "Hive", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"FZB-1", "Nova Digital", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"FZCWD2HW-YH", "Feibit", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"FZCWF2LW-BW", "Feibit", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"G2015", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GD-ZCRGB012", "Giderwel", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GDSD12LM", "Aqara", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-B-001P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-001Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-001ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-002P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-003P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"GL-B-004P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-007P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-B-007Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-007ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-008P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-008Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-B-008ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-003P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-004P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-006", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-006P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-006S", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-007-1ID", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-007P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-007S", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-008-1ID", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-008P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-008S", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-C-009P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-103P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-C-310P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-D-001P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-002P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-003P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-003Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-003ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-004P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-004Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-004ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-005P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-005Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-005ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-006P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-007P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-008P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-009P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-010P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-D-013P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-D-015P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-FL-001P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-004P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-004TZ", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-004TZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-005P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-005TZ", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-005TZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-006P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-006TZ", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-006TZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-FL-007P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-001P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-001Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-001ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-002P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-003P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-004P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-005P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-007Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-G-101P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-H-001", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-LB-001P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-MC-001", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-MC-001P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-MC-002P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-P-101P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-004P", "Gledopto", {"color_temp_startup"}, true, {}},
    {"GL-S-004Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-004ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-005Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-006P", "Gledopto", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"GL-S-007P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-007Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-007ZS", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-008Z", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-S-014P", "Gledopto", {"color_temp_startup"}, false, {}},
    {"GL-SD-001P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-SD-003P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GL-SD-301P", "Gledopto", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GP-LBU019BBAWU", "Smartthings", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GP-WOU019BBDWG", "Smartthings", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GWA1221", "Gewiss", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"GWA1521", "Gewiss", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HA-ZGMW2-E", "Halemeier", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HA-ZM12/24-1K", "Halemeier", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HA-ZM12/24-mw2", "Halemeier", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL300", "Schwaiger", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL400", "Schwaiger", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL500", "Schwaiger", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL550", "Schwaiger", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL600", "Schwaiger", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HAL800", "Schwaiger", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HALIGHTDIMWWB22", "Hive", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HALIGHTDIMWWE14", "Hive", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HCXDD13LM", "Aqara", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"HD300W-ZB", "Hoftronic", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"HG06337", "Lidl", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"HG06338", "Lidl", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"HG06619", "Lidl", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"HGZB-01A", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-04D / HGZB-4D-UK", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-06A", "Nue3a", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-07A", "SmartHomePty", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-20-DE", "SmartHomePty", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-20-UK", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-20A", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-41", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-42-UK / HGZB-41 / HGZB-41-UK", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-DLC4-N12B", "Nue3a", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HGZB-DLC4-N15B", "Zemismart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HK-LN-DIM-A", "LedTrading", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HK-SL-DIM-AU-R-A", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HK-SL-DIM-US-A", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HK-ZD-CCT-A", "Sunricher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HLC610", "Ilightsin", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLC610-Z", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLC821-Z-SC", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLC833-Z-SC", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLC929-Z-RGBW-4C-IA-OTA-3.0", "Letsled", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HLD503-Z-CT", "ShenzhenHoma", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HLD812-Z-SC", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLL6948V1", "Cwd", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HLQDQ01LM", "Xiaomi", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HLU2909K", "Datek", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HOMA1001_CT", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HOMA1001_RGB", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HOMA1001_SC", "ShenzhenHoma", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HS1RGB", "Heiman", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"HS2NLV", "HEIMAN", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HS2WDS", "Heiman", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HS8MLS-EF1-3.0", "Heiman", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HSSA18-Z-MID", "Ilightsin", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"HV-CE14CXZB6", "Hive", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HV-GSCXZB229B", "Hive", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HV-GSCXZB269", "Hive", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HV-GSCXZB279_HV-GSCXZB229_HV-GSCXZB229K", "Hive", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"HV-GUCXZB5", "Hive", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"Hive", "Phoscon", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"IA-CDZFB2AA007NA-MZN-01", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IA-CDZFB2AA007NA-MZN-02", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IA-CDZOTAAA007MA-MAN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IC-CDZFB2AC004HA-MZN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IC-CDZFB2AC005HA-MZN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ICPSHC24-10EU-IL-1/ICPSHC24-10EU-IL-2", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ICPSHC24-30-IL44-1", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ICPSHC24-30EU-IL-1/ICPSHC24-10EU-IL-2", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ICZB-B1FC60/B3FC64/B2FC95/B2FC125", "Icasa", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-DC11", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-IW11D", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-IW11SW", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-IW21D", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-R11D", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ICZB-R12D", "Icasa", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ID-UK21FW09", "Iolloi", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"IG-CDZB2AG009RA-MZN-01", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IG-CDZFB2AG010RA-MNZ", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IG-CDZFB2G009RA-MZN-02", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IG-CDZOTAAG014RA-MAN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IM-CDZDGAAA0005KA_MAN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IM-CDZDGAAG005KA-MZN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IP-CDZOTAAP005JA-MAN", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IST-CDZFB2AS007NA-MZN-01", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"IST-CDZFB2AS007NA-MZN-02", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"J2182548", "Jumitech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"JR-ZDS01", "Girier", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"JW-A04-CT", "Jiawen", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"K10-1220Z", "Tlwglobal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"K10-1230Z", "Tlwglobal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"K10-1250Z", "Tlwglobal", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"K2RGBW01", "Jiawen", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"KD-R01D", "Xiaomi", {"power_on_behavior", "on_transition_time", "off_transition_time", "execute_if_off"}, false, {"on", "previous", "off", "inverted"}},
    {"KK-LP-Q01D", "Konke", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"KK-QD-Y01w", "Konke", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"Kobold", "DresdenElektronik", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"L1527", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"L1528", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"L1529", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"L1530", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L1531", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L2112", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L2205", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L2206", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L2207", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L2208", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"L258", "Sowilo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LA-A60-CCT", "Ynoa", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LA-GU10-RGBW", "Ynoa", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LB-L18D", "Aqara", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LC201060", "Megaman", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LCM-1C09-ZB", "Eucontrols", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LD6", "Ubisys", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LDR-GU10-Mod", "Svetomaniya", {"power_on_behavior", "color_temp_startup", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LDSENK01F", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LDSENK01S", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LDSENK02F", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LDSENK02S", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1536G5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1537R6/LED1739R5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1545G12", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1546G12", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1622G12", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1623G12", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1624G9", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1649C5", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1650R5", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1732G11", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1733G7", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1736G9", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1738G7", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1835C6", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1836G9", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LED1837R5", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1842G3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1923R5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1924G9", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LED1925G6", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LED1934G3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LED1935C3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1936G5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1937T5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED1949C5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2002G5", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2003G10", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2004G8", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2005R5/LED2106R3", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2006R9", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2008G3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2009C3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2035G10", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2101G4", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2102G3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2103G5", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2104R3", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2107C4", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2109G6", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2110R3", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2111G6", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LED2201G8", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LF101W2-Mod", "Svetomaniya", {"power_on_behavior", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"LGYCDD01LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off"}},
    {"LLKZMK12LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "toggle"}},
    {"LMZA4376", "Radium", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LP_CF_7904008_EU", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"LS-L05E", "Aqara", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LS-L08D", "Aqara", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LST103", "Gumax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LVS-ZB15R", "Livingwise", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LVS-ZB15S", "Livingwise", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LVS-ZB500D", "Livingwise", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LWG004", "Philips", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"LWM005", "Modular", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LXN56-SS27LX1.1", "Zemismart", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"LXZB-12A", "Zemismart", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"LZWSM16-1", "Avatto", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"M350STW1", "Leedarson", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"MCLH-02", "Lifecontrol", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"MDGARD401", "MullerLicht", {"color_temp_startup"}, false, {}},
    {"MEG5116-0300/MEG5171-0000", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"MEG5126-0300/MEG5171-0000", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"MG-AU03GPOZLP-XX", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"MINI-ZB1GS", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"MINI-ZB1GSP", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"MINI-ZBDIM", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ML-ST-BP-DIM", "MElec", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ML-ST-D200", "MElec", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ML-ST-D200-NF", "MElec", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ML-ST-R200", "MElec", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"MS-104BZ", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"MS-104Z", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"MUR36014", "Schneider", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"MWM002", "Modular", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"NH3516A", "Schneider", {"on_level", "current_level_startup"}, false, {}},
    {"NH3527A", "Schneider", {"on_level", "current_level_startup"}, false, {}},
    {"NHMOTION/UNIDIM/1", "Schneider", {"on_level", "current_level_startup"}, false, {}},
    {"NL08-0800", "Nanoleaf", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"NLG-CCT light", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"NLG-RGB-TW light", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"NLG-RGBW__light", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"NLG-RGBW_light", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"NLG-TW light", "PaulNeuhaus", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"OFL 120 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"OFL 122 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"OFL 140 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"OFL 142 C", "Innr", {"color_temp_startup"}, true, {}},
    {"OGL 130 C", "Innr", {"color_temp_startup"}, true, {}},
    {"OLS 210", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"OSL 130 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"OSL 132 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"OSL 140 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"OSL 232 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"OSP 210", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"OSP 240", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PCI E", "Weten", {"power_on_behavior"}, false, {"on", "off"}},
    {"PEZ1-042-1020-C1D1", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"PL 110", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"PL 115", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"POTLK-WH02", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PQC19-DY01", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PRL-1ZBS-12/24V", "Climax", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PS-ZIGBEE-SMART-CONTROLER-1CH-DIMMABLE", "Niviss", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PSB19-SW27", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PSS-23ZBS", "Climax", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"PTAPT-WH02", "Ge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"QADZ1", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QADZ1LR", "QA", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"QADZ2", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QARZ1DC", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QARZ2LR", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QARZ3LR", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QARZ4LR", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QARZDC1LR", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QAT42Z1H", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QAT42Z2H", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QAT42Z3H", "Qa", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QS-Zigbee-SEC01-Mod", "SlackyDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"QS-Zigbee-SEC01-U", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QS-Zigbee-SEC02-U", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"QZ-4x4-6 W/B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"R11W2Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"R30W3Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"RB 145", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 148 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 162", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 165", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 172 W", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 175 W", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 178 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 185 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 243", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 245", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 246 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 247 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 248 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 249 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 250 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 251 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 252 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RB 255 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 256 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RB 262", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 265", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 266", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 267", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 272 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 278 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 279 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 282 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 285 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 286 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB 287 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RB56AC", "AcuityBrandsLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RB56SC", "AcuityBrandsLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RCL 110", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RCL 231 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RCL 232 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RCL 240 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RCL 241 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RCL 242 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RCS-ST16-z-SlD", "SlackyDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RD-250ZG", "RepenicLtd", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RDCBC/Z", "SohanElectric", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RDM-35274001", "Rademacher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RF 261", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 262", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 263", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 264", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 265", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 271 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 273 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RF 274 T", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RL460WHZHA69", "EatonhaloLed", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RL804CZB", "Orvibo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RM3250ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"RMC002", "BouffaloLab", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-003-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-004-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-004-1", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-006-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-011-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-011-1", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-014-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-026-0", "Robb", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ROB_200-030-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-060-0", "Robb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-061-0", "Robb", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-063-0", "Robb", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ROB_200-065-0", "ROBB", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RS 122", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 125", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 128 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 225", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 226", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 227 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 228 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 229 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 230 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 232 C", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 240", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 241 T", "Innr", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"RS 242 C", "Innr", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"RSL 110", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"RSL 115", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"Ribag Air O", "RIBAG Licht", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"S-ZB-PDM1-R251", "Smarli", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S1", "Ubisys", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S1-R", "Ubisys", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S24013", "TheLightGroup", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S24019", "TheLightGroup", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"S32052", "TheLightGroup", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"S32053", "TheLightGroup", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S32055", "TheLightGroup", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"S4DM-0010WW", "Shelly", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S4DM-0A101WWL", "Shelly", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S60ZBTPF", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S60ZBTPG", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"S61SZBTPB", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SA-028/SA-029", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SA-030-1", "Ewelink", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SA-4W", "Nova Digital", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SAV-DL6IN-24V-12W", "Savolar", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"SBDV-00196", "Sber", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SBDV-00197", "Sber", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SBDV-00202", "Sber", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SCCV2401-1", "Istar", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"SCCV2401-4", "Istar", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"SCCV2403-2", "Istar", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"SEHAZB-DR-SWITCH-2", "Solaredge", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SFD02-Z", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SFD02-Z_2", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SFL02-Z-2", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SIN-4-1-20", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-20_EQU", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-20_LEX", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-20_PRO", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-21", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-21_EQU", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-1-22_LEX", "Adeo", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-FP-20", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SIN-4-FP-21", "Nodon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SKY01-TS1-101", "Feibit", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SL 110 M", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"SL 110 N", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"SL 110 W", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"SLC611", "OWON", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM-PW801EZ", "Coswall", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SM308", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM308-S", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM309", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM309-S", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM323_v1", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM323_v2", "Samotech", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SM324", "Samotech", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"SMRZB-143", "Develco", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SMRZB-153", "Frient", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 110", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 220", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 222", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 224", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 234", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP 240", "Innr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP-P05D", "Aqara", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"SP-P06D", "Aqara", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"SP-P06E", "Aqara", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"SP-PS1-02", "Spotmau", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP-WS-02", "Spotmau", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP2600ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP2610ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SP600", "SalusControls", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SPE600", "SalusControls", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SPLZB-134", "Develco", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG2835PAC-AU", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG2835RAC-NK4", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG2835RAC-UK", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9021A", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9030A-MW", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9040A-S", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9040A/ZG9041A-D", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9100A-S", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR-ZG9101SAC-HP-CLN", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SR600", "SalusControls", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SRB01", "Evvr", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SRP-ZG9105-CC", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SRP-ZG9105-CV", "Sunricher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"SSW03G", "Mercator", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"SSWQD22LM", "Xiaomi", {"on_transition_time", "off_transition_time", "on_level"}, false, {}},
    {"SSWQDYH02", "Aqara", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level"}, false, {"on", "previous", "off"}},
    {"ST 110", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"SW2500ZB", "Sinope", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SWDZ-1-B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"SWITCH EDP RE:DY", "Edp", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SWITCH-ZR03-1", "Ewelink", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SX885ZB", "SalusControls", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"SYZB-6W", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"T-TWAV-60W-PSR", "TaskLighting", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T1820", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T1828", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T1829", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T18W3Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T2011", "Ikea", {"power_on_behavior", "color_temp_startup", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T2030", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"T2035", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T2037", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T2105", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T2106", "Ikea", {"power_on_behavior", "execute_if_off", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"T21W1Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T21W2Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T2_E27", "Xiaomi", {"power_on_behavior"}, false, {"off", "on", "reverse", "restore"}},
    {"T2_E27_CCT", "Xiaomi", {"power_on_behavior"}, false, {"off", "on", "reverse", "restore"}},
    {"T30W3Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T40W1Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T40W2Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T40W3Z_v1", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T40W3Z_v2", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T41W1Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"T41W2Z", "Orvibo", {"power_on_behavior"}, false, {"off", "previous"}},
    {"TB25", "Zemismart", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TCI - Mini ZLL I", "Tci", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TDL01LM", "Xiaomi", {"power_on_behavior", "on_transition_time", "off_transition_time", "on_level"}, false, {"on", "previous", "off"}},
    {"TLSR-DIY-ZR01-LIGHT-CCT", "Custom devices (DiY)", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TO-6 W/B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TO-DM-W/B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TO-WK-1W/B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TO-WK-2W/B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TRV602WZ", "Topband", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TS0001_1_gang_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0001_power-SlD", "SlackyDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TS0001_switch_1_gang", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0001_switch_module_1", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0001_switch_module_2", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0002_power", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0003_switch_module_1", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0003_switch_module_2", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0004_switch_module", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0004_switch_module_2", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0006", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS000F_power", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0011", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0011_switch_module", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0012", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0012_switch_module", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0013", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0013_switch_module", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0014", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0052", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0101", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0108", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0111", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0111_valve", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0115", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS011F_1", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS011F_2_gang_2_usb_wall", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS011F_2_gang_wall", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS011F_plug-SlD", "SlackyDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TS011F_socket_module", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS011F_wall_outlet", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0502C", "Immax", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"TS0505B_3", "Tuya", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"TS0601_1gang_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0601_2gang_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0601_3gang_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0601_6gang_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0601_ND_4Gang", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TS0601_fan_5_levels_and_light_switch", "Tuya", {"power_on_behavior"}, false, {"OFF", "ON"}},
    {"TS0601_multifunction_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0601_switch_6_gang", "Tuya", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"TS0726_1_gang", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0726_1_gang_scene_switch", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS0726_multi_1_gang", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS110E_1gang_1", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS110E_1gang_2", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS110E_2gang_1", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS110E_2gang_2", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"TS202PIR1-z", "Tuya", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TSKT222W-H4", "Feibit", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"TSM1-SlD", "SlackyDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"U201DST600ZB", "Schneider", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"U201SRY2KWZB", "Schneider", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"UC 110", "Innr", {"power_on_behavior"}, true, {"off", "on", "toggle", "previous"}},
    {"VAV-256215-MOD1", "Vav", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"VAV-256215-MOD2", "Vav", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"VB-FTW-A19", "Control4", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"VB-RGBTW-A19", "Control4", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"VES-ZB-DIM-004", "Vesternet", {"power_on_behavior", "on_off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"VES-ZB-HLD-017", "Vesternet", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"VES-ZB-SWI-005", "Vesternet", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"VES-ZB-SWI-015", "Vesternet", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"VM-Zigbee-S02-0-10V", "Lonsonho", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"VR-X701U", "Vrey", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"WDE002334", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"WDE002386", "Schneider", {"power_on_behavior", "on_level", "current_level_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"WDE002960", "Schneider", {"on_off_transition_time", "on_transition_time", "off_transition_time", "execute_if_off", "on_level", "current_level_startup"}, false, {}},
    {"WF4C_WF6C", "AcuityBrandsLighting", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"WHD02", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"WL-SD001-9W", "Nue3a", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"WNAL50/WNRL50", "Legrand", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"WNRR15/WNRR20", "Legrand", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"WP-P01D", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WP-P09D", "Aqara", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WP33-EU/WP34-EU", "Lellki", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"WS-K02E", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WS-K03E", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WS-K04E", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WS-K07E", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"WSP404", "Owon", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"X2SK11", "Xinghuoyuan", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"X701A", "Lonsonho", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"XY12S-15", "Nue3a", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"YNDX_00530", "Yandex", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"Z01-A19NAE26", "Sengled", {"color_temp_startup"}, false, {}},
    {"Z01-A60EAE27", "Sengled", {"color_temp_startup"}, false, {}},
    {"ZA806SQ1TCF", "Leedarson", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB-1026", "RgbGenie", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB-CCT_Filament", "AjaxOnline", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB-CL01", "Kurvia", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB-MPL01", "Easyiot", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB006-X", "Fantem", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB24100VS", "Evn", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB250", "Micromatic", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB3102", "Jasco", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBEK-30", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ZBEK-32", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ZBEK-33", "Adeo", {"power_on_behavior", "color_temp_startup"}, true, {"off", "on", "toggle", "previous"}},
    {"ZBEK-37", "Adeo", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBM5-1C-120", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBMINI-L", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBMINIL2", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBMicro", "SONOFF", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBPD23400", "Evn", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBT-CCTLight-Candle0904", "Leedarson", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBT-CCTLight-GLS0904", "Leedarson", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBT-DIMLight-GLS0800", "Leedarson", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZBT-RGBWLight-A0000", "Lds", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZB_A60_RGBCW", "AjaxOnline", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZC05M", "Gidealed", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZCC-250", "Klikaanklikuit", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZCC-3500", "Klikaanklikuit", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZCM-1800", "Klikaanklikuit", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZCM-300", "Trust", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZDMS16-1", "Avatto", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZDMS16-2", "Avatto", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZDMS16-US-W2", "Avatto", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZG-204ZL-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-204ZS-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-204ZV-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-204ZV1-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-204ZV2-TH-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-204ZV2-z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG-305Z", "HOBEIAN", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZG102-BOX-UNIDIM", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG192910-4", "Sunricher", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG2835RAC", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG302-BOX-RELAY", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG401224", "MatcallBv", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG430700", "MatcallBv", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG50CC-CCT-DRIVER", "Envilar", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG9101SAC-HP", "Sunricher", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZG_LED_DRIVER42CC", "Envilar", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL00030014", "Linkind", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL1000100-CCT-US-V1A02", "Linkind", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL100010008", "Linkind", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL1000400-CCT-EU-2-V1A02", "Linkind", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL100050004", "Linkind", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL1000700-22-EU-V1A02", "Linkind", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL1000701-27-EU-V1A02", "Linkind", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZL13100314", "Linkind", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZLED-2709", "Trust", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZLED-RGB9", "Trust", {"color_temp_startup"}, false, {}},
    {"ZLED-TUNE9", "Trust", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
    {"ZM350STW1TCF", "Leedarson", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZMO-606-20A", "Zemismart", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZMO-606-P2", "Zemismart", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZN231392", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZNDDQDQ11LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off"}},
    {"ZNDDQDQ12LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off"}},
    {"ZNDDQDQ13LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off"}},
    {"ZNQBCZ11LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG38LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG39LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG40LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG41LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG42LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG43LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG44LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNQBKG45LM", "Xiaomi", {"power_on_behavior"}, false, {"on", "previous", "off", "inverted"}},
    {"ZNYB01LM", "Aqara", {"color_temp_startup"}, false, {}},
    {"ZOT60", "AVATTO", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZPLUG_Boost", "Cleode", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZS-EUB_1gang", "Moes", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"ZS057-D0Z", "Leviton", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZS190000118", "Linkind", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"ZTS-8B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZTS-8W-B", "Nova Digital", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZTS-EU_1gang", "Moes", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZTS-EU_2gang", "Moes", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZTS-EU_3gang", "Moes", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZTS-EU_4gang", "Moes", {"power_on_behavior"}, false, {"off", "on", "previous"}},
    {"ZW-EC-01", "Nue3a", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"_TZ3000_a8mhmsol", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"_TZ3000_mw1pqqqt", "Tuya", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"_TZ3000_pgq7ormg", "iHseno", {"power_on_behavior"}, false, {"off", "previous", "on"}},
    {"iL03_1", "Iris", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"m5NanoC6", "CustomDevicesDiy", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"mTouch_OnOff", "Ctm", {"power_on_behavior"}, false, {"off", "on", "toggle", "previous"}},
    {"rgbw2.zbee27", "Zipato", {"power_on_behavior", "color_temp_startup"}, false, {"off", "on", "toggle", "previous"}},
};
// END generated: W3 oracle rows

void w3t2_oracle_rows() {
    std::printf("w3-t2: z2m light settings on every registered light (%zu models)\n",
                sizeof(kOracleRows) / sizeof(kOracleRows[0]));
    for (const OracleRow& r : kOracleRows) {
        std::vector<const PreparedDefinition*> defs;
        for (const PreparedDefinition* d : registries())
            if (d->model && d->vendor && std::strcmp(d->model, r.model) == 0 && std::strcmp(d->vendor, r.vendor) == 0 &&
                std::find(defs.begin(), defs.end(), d) == defs.end())
                defs.push_back(d);
        if (defs.empty()) { std::printf("  %s (%s): not registered\n", r.model, r.vendor); check(false, "registered"); }
        for (const PreparedDefinition* d : defs) {
            for (const char* k : kSettings) {
                const bool want = std::any_of(r.keys.begin(), r.keys.end(), [&](const char* w) { return std::strcmp(w, k) == 0; });
                const Expose* x = find_expose(*d, k);
                if (want && !x) { std::printf("  %s: no %s\n", r.model, k); check(false, "setting exposed as z2m"); }
                if (!want && x) { std::printf("  %s: %s, z2m has none\n", r.model, k); check(false, "no setting z2m lacks"); }
                if (!want || !x) continue;
                if (x->access != Access::StateSet) { std::printf("  %s: %s access\n", r.model, k); check(false, "access"); }
                // The values z2m offers, no more, no fewer (order aside).
                if (std::strcmp(k, "power_on_behavior") == 0 && r.pob.size()) {
                    bool same = x->enum_count == r.pob.size();
                    for (const char* v : r.pob)
                        same = same && std::any_of(x->enum_values, x->enum_values + x->enum_count,
                                                   [&](const char* e) { return e && std::strcmp(e, v) == 0; });
                    if (!same) { std::printf("  %s: power_on_behavior values differ from z2m\n", r.model); check(false, "power_on_behavior values = z2m"); }
                }
                // power_on_behavior: the row's first value (Tuya / Orvibo lists differ from m.light's).
                Value probe = std::strcmp(k, "power_on_behavior") == 0 ? str(x->enum_count ? x->enum_values[0] : "on")
                            : std::strcmp(k, "execute_if_off") == 0    ? flag(true) : num(200);
                if (!encode(*d, k, probe).ok) { std::printf("  %s: %s has no writer\n", r.model, k); check(false, "writer"); }
            }
            // turnsOffAtBrightness1: brightness 1 goes out as level 2 on the generic level writers (a vendor's
            // own scaled writer, e.g. Control4's 0..100, is not this rule's).
            bool generic_level = false;
            for (std::size_t i = 0; i < d->to_zigbee_count; ++i) {
                const TzConverter* c = d->to_zigbee[i];
                generic_level |= c == &generic::kTzBrightness || c == &generic::kTzBrightnessTurnsOffAt1 ||
                                 c == &generic::kTzBrightnessShort || c == &generic::kTzBrightnessMoveToLevel;
            }
            const Encoded b = encode(*d, "brightness", num(1));
            if (generic_level && b.ok && b.cluster == 0x0008 && b.frame.size() >= 4 && b.frame[3] != (r.t1 ? 2 : 1)) {
                std::printf("  %s: brightness 1 -> level %u\n", r.model, b.frame[3]);
                check(false, "turnsOffAtBrightness1 as z2m");
            }
        }
    }
}

// ── W3-T2 class items ───────────────────────────────────────────────
// The on/off fade needs a store and the shadow (light_transition's rig, cut down).
const char* g_state = nullptr;
const char* g_bri   = nullptr;
bool shadow_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* s = std::strcmp(key, "state") == 0 ? g_state : std::strcmp(key, "brightness") == 0 ? g_bri : nullptr;
    if (!s || std::strlen(s) + 1 > cap) return false;
    std::strcpy(out, s);
    return true;
}
struct FadeRig {
    RuntimeStore<1> store{};
    RuntimeContext  ctx{};
    std::uint8_t    buf[32]{};
    FadeRig() { ctx.store = &store; ctx.store_get = &RuntimeStore<1>::get; ctx.state_text = &shadow_text; }
    Encoded send(const PreparedDefinition& def, const char* key, const Value& v) {
        Encoded e{};
        const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, buf);
        if (r.ok) { e.ok = true; e.cluster = r.cluster_id; e.frame.assign(buf, buf + r.frame_size); }
        return e;
    }
};
// OFF with a transition, then ON: the fade restores the remembered level.
Encoded fade_restore(const PreparedDefinition& def, const char* level) {
    FadeRig g;
    g_state = "1"; g_bri = level;
    g.ctx.transition_ds = 25;
    g.send(def, "state", str("OFF"));
    g_state = "0"; g_bri = "0";
    g.ctx.transition_ds = kTransitionUnset;
    return g.send(def, "state", str("ON"));
}

void w3t2_class_items() {
    std::printf("w3-t2: brightness options bytes, fade, red fix, enhanced hue\n");
    // tz.light_onoff_brightness: moveToLevelWithOnOff {level, transtime, optionsMask 0, optionsOverride 0}
    // (toZigbee.ts:1260, 1394-1403) unless meta.omitOptionalLevelAndColorParams.
    expect_cmd(encode(def_for("NYMANE PENDANT", nullptr, "90504044"), "brightness", num(100)), 0x0008, 0x04,
               {100, 0x00, 0x00, 0x00, 0x00}, "IKEA moveToLevelWithOnOff + options");
    for (const auto& [zm, model] : {std::pair{"JZD60-J4R150", "100.001.96"}, std::pair{"JZ-CT-Z01", "100.110.51"},
                                    std::pair{"Ribag Air O", "Ribag Air O"}, std::pair{"NHPB/DIMMER/1", "WDE002386"}})
        expect_cmd(encode(def_for(zm, nullptr, model), "brightness", num(100)), 0x0008, 0x04, {100, 0x00, 0x00},
                   "omitOptionalLevelAndColorParams: short moveToLevelWithOnOff");
    // The fade (OFF / ON with a transition) is the same command: options bytes; a remembered level 1 goes
    // out as 2 on a turnsOffAtBrightness1 light (z2m applies it after the restore, toZigbee.ts:1377-1379).
    const PreparedDefinition& hue = def_for("LTB003", nullptr, "046677578138");
    expect_cmd(fade_restore(hue, "1"), 0x0008, 0x04, {0x02, 0x00, 0x00, 0x00, 0x00}, "Hue fade restore 1 -> 2 + options");
    expect_cmd(fade_restore(hue, "120"), 0x0008, 0x04, {120, 0x00, 0x00, 0x00, 0x00}, "Hue fade restore 120");
    expect_cmd(fade_restore(def_for("NYMANE PENDANT", nullptr, "90504044"), "1"), 0x0008, 0x04,
               {0x01, 0x00, 0x00, 0x00, 0x00}, "IKEA fade restore 1 as is");
    expect_cmd(fade_restore(def_for("JZD60-J4R150", nullptr, "100.001.96"), "120"), 0x0008, 0x04, {120, 0x00, 0x00},
               "Paul Neuhaus fade restore short");
    // meta.applyRedFix (toZigbee.ts:149): xy 0.701 / 0.299 -> 0.7006 / 0.2993 = round(v * 65535) 45914 / 19615.
    expect_cmd(encode(def_for("TS0505B", "_TZ3210_mntza0sw", "404062"), "color_xy", str("0.701,0.299")), 0x0300, 0x07,
               {0x5A, 0xB3, 0x9F, 0x4C, 0x00, 0x00, 0x00, 0x00}, "applyRedFix 0.701/0.299 -> 0.7006/0.2993");
    expect_cmd(encode(def_for("TS0505B", "_TZ3210_mntza0sw", "404062"), "color_xy", str("0.5,0.25")), 0x0300, 0x07,
               {0x00, 0x80, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00}, "applyRedFix leaves other colours alone");
    // Without the meta: 0.701 -> 45940, 0.299 -> 19595.
    expect_cmd(encode(def_for("LCY002", nullptr, "046677577490"), "color_xy", str("0.701,0.299")), 0x0300, 0x07,
               {0x74, 0xB3, 0x8B, 0x4C, 0x00, 0x00, 0x00, 0x00}, "no applyRedFix: 0.701/0.299 as is");
    // meta.supportsEnhancedHue (philips.m.light, Innr, Müller Licht …): hs -> enhancedMoveToHueAndSaturation
    // {enhancehue round(180 * 65535 / 360) = 32768, saturation 127, transtime, options}; hue alone ->
    // enhancedMoveToHue {enhancehue, direction 0, transtime, options}; ZHAC's hue 100 (0..254) = 141.7°,
    // round(100 * 65535 / 254) = 25801.
    const PreparedDefinition& hue_color = def_for("LCY002", nullptr, "046677577490");
    expect_cmd(encode(hue_color, "color_hs", str("180,50")), 0x0300, 0x43, {0x00, 0x80, 127, 0x00, 0x00, 0x00, 0x00},
               "Hue enhancedMoveToHueAndSaturation");
    expect_cmd(encode(hue_color, "hue", num(100)), 0x0300, 0x40, {0xC9, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00},
               "Hue enhancedMoveToHue");
    expect_cmd(encode(def_for("RB 287 C", nullptr, "RB 287 C"), "color_hs", str("180,50")), 0x0300, 0x43,
               {0x00, 0x80, 127, 0x00, 0x00, 0x00, 0x00}, "Innr RB 287 C enhancedMoveToHueAndSaturation");
    // Paulmann 500.47: enhancedHue and applyRedFix.
    const PreparedDefinition& p47 = def_for("500.47", nullptr, "500.47");
    expect_cmd(encode(p47, "color_hs", str("180,50")), 0x0300, 0x43, {0x00, 0x80, 127, 0x00, 0x00, 0x00, 0x00},
               "Paulmann 500.47 enhanced hue");
    expect_cmd(encode(p47, "color_xy", str("0.701,0.299")), 0x0300, 0x07, {0x5A, 0xB3, 0x9F, 0x4C, 0x00, 0x00, 0x00, 0x00},
               "Paulmann 500.47 red fix");
    // The variants are still the definitions' colour writers.
    check(generic::color_hex_support(hue_color).write && generic::color_hex_support(p47).write,
          "enhanced / red-fix colour writers recognised");
}

// ── W3-T2 batch 3: configure, IKEA colour options, per-endpoint settings ──
DispatchResult dispatch_ep(const PreparedDefinition& def, std::uint8_t ep, std::uint16_t cluster_id,
                           std::initializer_list<std::uint8_t> bytes) {
    const std::vector<std::uint8_t> v(bytes);
    InboundApsFrame raw{};
    raw.cluster_id = cluster_id; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(v.data(), v.size());
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}
// The registered definition of that model (several share a fingerprint: NUE-AUWZO2 / HGZB-42,
// HOMA1001_RGBW / HOMA1001_CT resolve by device data the test has not got).
const PreparedDefinition& def_by_model(const char* model) {
    static const PreparedDefinition kNone{};
    for (const PreparedDefinition* d : registries())
        if (d->model && std::strcmp(d->model, model) == 0) return *d;
    std::printf("  %s not registered\n", model);
    check(false, "registered");
    return kNone;
}
bool binds(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i) if (d.bindings[i].cluster_id == cluster) return true;
    return false;
}
bool reports(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.reports_count; ++i) if (d.reports[i].cluster_id == cluster) return true;
    return false;
}

void w3t2_batch3() {
    std::printf("w3-t2: configure reads, IKEA colour options, per-endpoint settings\n");
    // m.onOff({powerOnBehavior, configureReporting}): read startUpOnOff (genOnOff 0x4003) at configure.
    for (const auto& [zm, model] : {std::pair{"PLUG COMPACT OUTDOOR EU EM T", "4099854293276"},
                                    std::pair{"PLUG EU EM T", "4099854295232"}, std::pair{"RBSH-SP2-ZB-EU", "BSP-FD"}}) {
        const PreparedDefinition& d = def_for(zm, nullptr, model);
        bool read = false;
        for (std::size_t i = 0; i < d.config_steps_count; ++i) {
            const ConfigStep& s = d.config_steps[i];
            read |= s.op == ConfigStepOp::Read && s.cluster_id == 0x0006 && s.payload_len == 2 && s.payload[0] == 0x03 &&
                    s.payload[1] == 0x40;
        }
        if (!read) { std::printf("  %s: no startUpOnOff read\n", model); check(false, "configure reads startUpOnOff"); }
    }
    // IKEA white bulbs: z2m sets up nothing on lightingColorCtrl; the CT bulbs keep it.
    const PreparedDefinition& white = def_for("TRADFRI bulb E26 opal 1000lm", nullptr, "LED1622G12");
    check(!binds(white, 0x0300) && !reports(white, 0x0300) && binds(white, 0x0008) && reports(white, 0x0008),
          "IKEA white bulb: no 0x0300 bind / colour report");
    const PreparedDefinition& ct = def_for("NYMANE PENDANT", nullptr, "90504044");
    check(binds(ct, 0x0300) && reports(ct, 0x0300), "IKEA CT bulb keeps lightingColorCtrl");
    // presets.light_color_options() on IKEA colour / CT lights, flat as color_options_execute_if_off:
    // tz.light_color_options writes lightingColorCtrl options (0x000F, bitmap8) 1 / 0; fz.color_colortemp
    // publishes (options & 1) > 0. The level_config execute_if_off stays genLevelCtrl's.
    for (const PreparedDefinition* d : {&ct, &def_for("TRADFRI bulb E27 CWS 806lm", nullptr, "LED1924G9")}) {
        const Expose* x = find_expose(*d, "color_options_execute_if_off");
        check(x && x->type == ExposeType::Binary && x->access == Access::StateSet, "color_options_execute_if_off row");
        check(is_write(encode(*d, "color_options_execute_if_off", flag(true)), 0x0300, 0x000F, 0x18, 1),
              "color_options_execute_if_off true -> 0x0300 options = 1");
        check(is_write(encode(*d, "color_options_execute_if_off", flag(false)), 0x0300, 0x000F, 0x18, 0),
              "color_options_execute_if_off false -> 0");
        check(is_write(encode(*d, "execute_if_off", flag(true)), 0x0008, 0x000F, 0x18, 1), "execute_if_off stays genLevelCtrl");
        check(r_bool(dispatch(*d, 0x0300, {0x18, 0x01, 0x0A, 0x0F, 0x00, 0x18, 0x01}), "color_options_execute_if_off", true),
              "0x0300 options 1 -> color_options_execute_if_off true");
    }
    check(!find_expose(white, "color_options_execute_if_off"), "white bulb has no colour options (z2m)");
    // Per-endpoint power_on_behavior / color_temp_startup (oracle keys) on multi-endpoint lights and switches.
    struct EpRow { const char* zm; const char* manu; const char* model; std::initializer_list<const char*> keys; };
    const EpRow rows[] = {
        {"FB56+ZSW1JKJ2.7", nullptr, "HGZB-44", {"power_on_behavior_top_left", "power_on_behavior_top_right",
                                                  "power_on_behavior_bottom_right", "power_on_behavior_bottom_left"}},
        {"LXN-2S27LX1.0", "3A Smart Home DE", "NUE-AUWZO2", {"power_on_behavior_left", "power_on_behavior_right"}},
        {"LXN56-1S27LX1.2", nullptr, "NUE-ZBFLB", {"power_on_behavior_button_light", "power_on_behavior_button_fan_high",
                                                   "power_on_behavior_button_fan_med", "power_on_behavior_button_fan_low"}},
        {"DNCKAT_S004", nullptr, "DNCKATSW004", {"power_on_behavior_bottom_left", "power_on_behavior_bottom_right",
                                                 "power_on_behavior_top_left", "power_on_behavior_top_right"}},
        {"EBF-RGB-ZMB-CLB", nullptr, "901471", {"color_temp_startup_white", "power_on_behavior_white", "power_on_behavior_rgb"}},
        {"HOMA1001", nullptr, "HOMA1001_RGBW", {"power_on_behavior_white", "power_on_behavior_rgb"}},
        {"SBDV-00199", "SDevices", "SBDV-00199", {"power_on_behavior_switch_1", "power_on_behavior_switch_2"}},
        {"SBDV-00200", "SDevices", "SBDV-00200", {"power_on_behavior_switch_1", "power_on_behavior_switch_2"}},
    };
    for (const EpRow& r : rows) {
        const PreparedDefinition& d = def_by_model(r.model);
        for (const char* k : r.keys) {
            const Expose* x = find_expose(d, k);
            if (!x || x->access != Access::StateSet) { std::printf("  %s: no %s\n", r.model, k); check(false, "per-endpoint setting"); continue; }
            // The hub strips the endpoint label and sends the bare key to that endpoint (definition.hpp
            // endpoint_map): the label must be the definition's, the bare key must have a writer.
            const bool pob = std::strncmp(k, "power_on_behavior", 17) == 0;
            const char* label = k + (pob ? 18 : 19);
            bool mapped = false;
            for (std::size_t i = 0; i < d.endpoint_map_count; ++i)
                mapped |= d.endpoint_map[i].label && std::strcmp(d.endpoint_map[i].label, label) == 0;
            if (!mapped) { std::printf("  %s: %s not an endpoint label\n", r.model, label); check(false, "endpoint label"); }
            const Encoded e = encode(d, pob ? "power_on_behavior" : "color_temp_startup", pob ? str("previous") : num(300));
            const bool ok = pob ? is_write(e, 0x0006, 0x4003, 0x30, 0xFF) : is_write(e, 0x0300, 0x4010, 0x21, 300);
            if (!ok) { std::printf("  %s: %s write\n", r.model, k); check(false, "per-endpoint setting writer"); }
        }
        check(!find_expose(d, "power_on_behavior"), "no bare power_on_behavior next to the per-endpoint ones");
    }
    // HGZB-44 top_right = endpoint 2: startUpOnOff 2 -> power_on_behavior_top_right toggle.
    check(r_str(dispatch_ep(def_for("FB56+ZSW1JKJ2.7", nullptr, "HGZB-44"), 2, 0x0006,
                            {0x18, 0x01, 0x0A, 0x03, 0x40, 0x30, 0x02}), "power_on_behavior_top_right", "toggle"),
          "endpoint 2 startUpOnOff -> power_on_behavior_top_right");
}

// ── W3-T3: specific lights ──────────────────────────────────────────
// Encode through a given context (state_text = z2m meta.state).
Encoded encode_in(RuntimeContext& ctx, const PreparedDefinition& def, const char* key, const Value& v) {
    Encoded e{};
    std::uint8_t buf[128] = {};
    for (std::size_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || (c->key && std::strcmp(c->key, key) != 0)) continue;
        std::size_t n = 0;
        if (c->fn(key, v, *c, def, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n) && n) {
            e.ok = true; e.cluster = c->cluster_id; e.frame.assign(buf, buf + n);
            return e;
        }
    }
    return e;
}
const char* g_mode = nullptr;   // the shadow's color_mode for shadow_mode
bool shadow_mode(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* s = std::strcmp(key, "color_mode") == 0 ? g_mode : nullptr;
    if (!s || std::strlen(s) + 1 > cap) return false;
    std::strcpy(out, s);
    return true;
}
// m.light configure: read colorCapabilities, then colorTempPhysicalMin / Max, on every endpoint with
// lightingColorCtrl (light.ts configure; a failure is caught there).
bool reads_light_color(const PreparedDefinition& d) {
    bool caps = false, minmax = false;
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != 0x0300 || s.endpoint != 0 || !(s.flags & 0x04)) continue;
        caps |= s.payload_len == 2 && s.payload[0] == 0x0A && s.payload[1] == 0x40;
        minmax |= s.payload_len == 4 && s.payload[0] == 0x0B && s.payload[1] == 0x40 && s.payload[2] == 0x0C &&
                  s.payload[3] == 0x40;
    }
    return caps && minmax;
}

// One z2m id and the rows ZHAC carries for its z2m exposes (the oracle flattened: x / y as color_x /
// color_y, the colour composite's hue / saturation as rows, plus color_mode on a colour light, which z2m
// publishes without an expose). Exactly these rows, z2m's access, colour-temperature range, effect list.
struct T3Row {
    const char* zm; const char* manu; const char* model;
    std::initializer_list<std::pair<const char*, Access>> rows;
    int ct_min, ct_max, effects;
};
constexpr Access kS = Access::State, kSS = Access::StateSet, kW = Access::Set;
const T3Row kT3Rows[] = {
    {"TS0505B", "_TZ3210_it1u8ahz", "TS0505B_2", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS}, {"hue", kSS},
        {"saturation", kSS}, {"color_mode", kS}, {"effect", kW}, {"do_not_disturb", kSS}, {"color_power_on_behavior", kSS}},
     153, 500, 8},
    {"TS0505B", "_TZB210_azjhlyvy", "TS0505B_2", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS}, {"hue", kSS},
        {"saturation", kSS}, {"color_mode", kS}, {"effect", kW}, {"do_not_disturb", kSS}, {"color_power_on_behavior", kSS}},
     153, 500, 8},
    {"TS0505B", "_TZB210_gj0ccsar", "TS0505B_3", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"color_temp_startup", kSS}, {"hue", kSS}, {"saturation", kSS}, {"color_mode", kS}, {"effect", kW},
        {"power_on_behavior", kSS}}, 153, 500, 8},
    {"TS0505B", "_TZ3210_jaap6jeb", "TS0505B_3", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"color_temp_startup", kSS}, {"hue", kSS}, {"saturation", kSS}, {"color_mode", kS}, {"effect", kW},
        {"power_on_behavior", kSS}}, 153, 500, 8},
    {"TS0505B", "_TZ3210_bfwvfyx1", "CK-BL702-AL-01_1", {{"do_not_disturb", kSS}, {"state", kSS}, {"brightness", kSS},
        {"color_temp", kSS}, {"color_temp_startup", kSS}, {"hue", kSS}, {"saturation", kSS}, {"color_x", kSS},
        {"color_y", kSS}, {"color_mode", kS}, {"effect", kW}, {"power_on_behavior", kSS}}, 25, 1000, 8},
    {"TS0505B", "_TZ3210_iystcadi", "14149505L/14149506L_2", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"hue", kSS}, {"saturation", kSS}, {"color_mode", kS}, {"effect", kW}, {"do_not_disturb", kSS},
        {"color_power_on_behavior", kSS}}, 153, 500, 8},
    {"TS0505B", "_TZ3210_cnicaghm", "GKZ-LB431RGBCW-E26", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"color_x", kSS}, {"color_y", kSS}, {"color_mode", kS}, {"effect", kW}, {"do_not_disturb", kSS},
        {"color_power_on_behavior", kSS}}, 153, 500, 8},
    {"TS0505A", "_TZ3000_sosdczdl", "TS0505A_led", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"effect", kW}, {"do_not_disturb", kSS}}, 153, 500, 6},
    // tuyaLight({colorTemp: {range: undefined}, color: true}): z2m's default range [150, 500].
    {"TS0505A", "_TZ3000_riwp3k79", "TS0505A", {{"state", kSS}, {"brightness", kSS}, {"color_temp", kSS},
        {"color_x", kSS}, {"color_y", kSS}, {"color_mode", kS}, {"effect", kW}, {"do_not_disturb", kSS},
        {"color_power_on_behavior", kSS}}, 150, 500, 8},
};
Value probe_for(const char* k) {
    if (!std::strcmp(k, "state")) return str("ON");
    if (!std::strcmp(k, "effect")) return str("blink");
    if (!std::strcmp(k, "do_not_disturb")) return flag(true);
    if (!std::strcmp(k, "color_power_on_behavior")) return str("previous");
    if (!std::strcmp(k, "power_on_behavior")) return str("on");
    if (!std::strcmp(k, "color_x") || !std::strcmp(k, "color_y")) return real(0.5f);
    return num(200);
}

void w3t3_colour_lights() {
    std::printf("w3-t3: Tuya colour lights (W5-T5 carry-overs) and TS0505A\n");
    for (const T3Row& r : kT3Rows) {
        const PreparedDefinition& d = def_for(r.zm, r.manu, r.model);
        for (const auto& [name, access] : r.rows) {
            const Expose* x = find_expose(d, name);
            if (!x) { std::printf("  %s: no %s\n", r.model, name); check(false, "row as z2m"); continue; }
            if (x->access != access) { std::printf("  %s: %s access\n", r.model, name); check(false, "access as z2m"); }
            if (access != kS && !encode(d, name, probe_for(name)).ok) {
                std::printf("  %s: %s has no writer\n", r.model, name);
                check(false, "writer behind the row");
            }
        }
        if (d.exposes_count != r.rows.size()) {
            std::printf("  %s: %u rows, want %u\n", r.model, unsigned(d.exposes_count), unsigned(r.rows.size()));
            check(false, "no row z2m lacks");
        }
        for (const char* ct : {"color_temp", "color_temp_startup"})
            if (const Expose* x = find_expose(d, ct); x && (x->value_min != r.ct_min || x->value_max != r.ct_max)) {
                std::printf("  %s: %s range %d..%d\n", r.model, ct, int(x->value_min), int(x->value_max));
                check(false, "colour-temperature range as z2m");
            }
        if (const Expose* x = find_expose(d, "effect"); x && x->enum_count != r.effects) {
            std::printf("  %s: %u effects\n", r.model, unsigned(x->enum_count));
            check(false, "effect list as z2m");
        }
        // Configure = z2m: no binds, no reporting (m.light configureReporting false), the colour read.
        if (d.bindings_count || d.reports_count || !reads_light_color(d)) {
            std::printf("  %s: configure\n", r.model);
            check(false, "configure as z2m");
        }
    }
    const PreparedDefinition& b2  = def_for("TS0505B", "_TZ3210_it1u8ahz", "TS0505B_2");
    const PreparedDefinition& b3  = def_for("TS0505B", "_TZ3210_jaap6jeb", "TS0505B_3");
    const PreparedDefinition& ck  = def_for("TS0505B", "_TZ3210_bfwvfyx1", "CK-BL702-AL-01_1");
    const PreparedDefinition& gkz = def_for("TS0505B", "_TZ3210_cnicaghm", "GKZ-LB431RGBCW-E26");
    const PreparedDefinition& a   = def_for("TS0505A", "_TZ3000_riwp3k79", "TS0505A");
    // hs lights: moveToHueAndSaturation (enhancedHue false) {round(180 * 254 / 360) = 127, 127, transtime, options}.
    expect_cmd(encode(b2, "color_hs", str("180,50")), 0x0300, 0x06, {127, 127, 0x00, 0x00, 0x00, 0x00},
               "TS0505B_2 moveToHueAndSaturation");
    expect_cmd(encode(b3, "color_hs", str("180,50")), 0x0300, 0x06, {127, 127, 0x00, 0x00, 0x00, 0x00},
               "TS0505B_3 moveToHueAndSaturation");
    // applyRedFix (tuyaLight default, TS0505B_3 / GKZ / TS0505A meta): 0.701 / 0.299 -> 0.7006 / 0.2993.
    for (const PreparedDefinition* d : {&gkz, &a, &b3})
        expect_cmd(encode(*d, "color_xy", str("0.701,0.299")), 0x0300, 0x07,
                   {0x5A, 0xB3, 0x9F, 0x4C, 0x00, 0x00, 0x00, 0x00}, "applyRedFix");
    // CK-BL702-AL-01_1: m.light without the fix, moveToLevelWithOnOffDisable -> moveToLevel (0x00).
    expect_cmd(encode(ck, "color_xy", str("0.701,0.299")), 0x0300, 0x07, {0x74, 0xB3, 0x8B, 0x4C, 0x00, 0x00, 0x00, 0x00},
               "CK-BL702-AL-01_1 no red fix");
    expect_cmd(encode(ck, "brightness", num(100)), 0x0008, 0x00, {100, 0x00, 0x00, 0x00, 0x00},
               "CK-BL702-AL-01_1 moveToLevel");
    expect_cmd(encode(ck, "color_temp", num(1000)), 0x0300, 0x0A, {0xE8, 0x03, 0x00, 0x00, 0x00, 0x00},
               "CK-BL702-AL-01_1 color_temp 1000");
    check(is_write(encode(ck, "color_temp_startup", num(25)), 0x0300, 0x4010, 0x21, 25), "CK color_temp_startup 25");
    check(is_write(encode(b3, "power_on_behavior", str("previous")), 0x0006, 0x4003, 0x30, 0xFF), "TS0505B_3 pob");
    expect_cmd(encode(ck, "do_not_disturb", flag(true)), 0x0300, 0xFA, {0x01}, "CK do_not_disturb");
    // tuyaLight adds tuya.fz.brightness: genLevelCtrl 0xF000 0..1000 -> brightness.
    check(r_uint(dispatch(b2, 0x0008, {0x18, 0x01, 0x0A, 0x00, 0xF0, 0x21, 0xF4, 0x01}), "brightness", 128),
          "TS0505B_2 tuya brightness 500 -> 128");
    // TS0505A (L1 review M6): colour writable, colour temperature clamped to z2m's 150..500.
    check(generic::color_hex_support(a).write && std::strcmp(generic::color_hex_support(a).mode, "xy") == 0,
          "TS0505A colour writable (xy)");
    expect_cmd(encode(a, "color_temp", str("coolest")), 0x0300, 0x0A, {0x96, 0x00, 0x00, 0x00, 0x00, 0x00},
               "TS0505A coolest = 150");
    expect_cmd(encode(a, "color_temp", num(1000)), 0x0300, 0x0A, {0xF4, 0x01, 0x00, 0x00, 0x00, 0x00},
               "TS0505A 1000 mired clamped to 500");
    // GKZ-LB431RGBCW-E26 m.poll: genBasic appVersion every 120 s.
    bool poll = false;
    for (std::size_t i = 0; i < gkz.config_steps_count; ++i) {
        const ConfigStep& s = gkz.config_steps[i];
        poll |= s.op == ConfigStepOp::Read && s.cluster_id == 0x0000 && (s.flags & 0x40) && s.wait_ms == 120 &&
                s.payload_len == 2 && s.payload[0] == 0x01 && s.payload[1] == 0x00;
    }
    check(poll, "GKZ keep-alive poll genBasic appVersion 120 s");

    // tuya.tz.led_control (14149505L/14149506L_2, TS0505A_led): brightness / color / color_temp.
    const PreparedDefinition& lidl = def_for("TS0505B", "_TZ3210_iystcadi", "14149505L/14149506L_2");
    const PreparedDefinition& led  = def_for("TS0505A", "_TZ3000_sosdczdl", "TS0505A_led");
    // color_temp: moveToColorTemp, mireds with meta.tuyaColorTempInMireds, else mapNumberRange(v, 500, 154, 0, 254).
    expect_cmd(encode(lidl, "color_temp", num(300)), 0x0300, 0x0A, {0x2C, 0x01, 0x00, 0x00, 0x00, 0x00},
               "led_control color_temp in mireds");
    expect_cmd(encode(led, "color_temp", num(300)), 0x0300, 0x0A, {0x93, 0x00, 0x00, 0x00, 0x00, 0x00},
               "led_control color_temp 300 -> 147");
    // colour: tuyaMoveToHueAndSaturationBrightness (0x06) {hue, saturation, transtime u16 0, brightness}; the
    // brightness the light was last given, else 100.
    expect_cmd(encode(lidl, "color_hs", str("180,50")), 0x0300, 0x06, {127, 127, 0x00, 0x00, 100},
               "led_control colour -> tuyaMoveToHueAndSaturationBrightness");
    // brightness: moveToLevel {level, 0, options} in color_temp mode, else the colour command.
    RuntimeContext& ct = test_ctx();
    ct.state_text = &shadow_mode;
    g_mode = "color_temp";
    expect_cmd(encode_in(ct, lidl, "brightness", num(200)), 0x0008, 0x00, {200, 0x00, 0x00, 0x00, 0x00},
               "led_control brightness in color_temp mode -> moveToLevel");
    g_mode = "hs";
    expect_cmd(encode_in(ct, lidl, "brightness", num(200)), 0x0300, 0x06, {100, 100, 0x00, 0x00, 200},
               "led_control brightness in colour mode -> colour command");
    g_mode = nullptr;
    // tuya.fz.led_controller: tuyaRgbMode (0xF000) 1 -> hs, else color_temp; tuyaBrightness (0xF001) -> brightness.
    check(r_str(dispatch(lidl, 0x0300, {0x18, 0x01, 0x0A, 0x00, 0xF0, 0x20, 0x01}), "color_mode", "hs"),
          "tuyaRgbMode 1 -> hs");
    check(r_str(dispatch(led, 0x0300, {0x18, 0x01, 0x0A, 0x00, 0xF0, 0x20, 0x00}), "color_mode", "color_temp"),
          "tuyaRgbMode 0 -> color_temp");
    check(r_uint(dispatch(lidl, 0x0300, {0x18, 0x01, 0x0A, 0x01, 0xF0, 0x20, 0x96}), "brightness", 150),
          "tuyaBrightness 150");
    // Deviation (ruling "W3: brightness in colour mode"): the hs-mode check above expects the new level 200;
    // z2m's led_control re-sends the kept brightness (100) there (it reads `value` only from an object).
}

// W3-T3 fix round 1 (review I1 / I2): led_control keeps what it sent (z2m globalStore / meta.state) in the
// device's scratch, so the next brightness write uses that mode and colour; an unknown mode is white.
void w3t3_led_control_memory() {
    std::printf("w3-t3 fix 1: led_control keeps mode / colour\n");
    static RuntimeStore<1> store{};
    auto fresh = []() -> RuntimeContext& {
        store = RuntimeStore<1>{};
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0; c.state_text = &shadow_mode;
        return c;
    };
    auto again = []() -> RuntimeContext& {   // the same device, a later write
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0; c.state_text = &shadow_mode;
        return c;
    };
    const PreparedDefinition& lidl = def_for("TS0505B", "_TZ3210_iystcadi", "14149505L/14149506L_2");
    const PreparedDefinition& led  = def_for("TS0505A", "_TZ3000_sosdczdl", "TS0505A_led");
    g_mode = nullptr;
    // I2: nothing known (fresh pairing, no shadow mode) = white: moveToLevel, never the colour command.
    expect_cmd(encode_in(fresh(), led, "brightness", num(120)), 0x0008, 0x00, {120, 0x00, 0x00, 0x00, 0x00},
               "TS0505A_led first dim, mode unknown -> moveToLevel");
    expect_cmd(encode_in(fresh(), lidl, "brightness", num(120)), 0x0008, 0x00, {120, 0x00, 0x00, 0x00, 0x00},
               "Lidl first dim, mode unknown -> moveToLevel");
    // I1: colour, then brightness -> the colour command with that colour and the new level.
    g_mode = "color_temp";   // a stale shadow: the write wins over it
    fresh();
    expect_cmd(encode_in(again(), lidl, "color_hs", str("180,50")), 0x0300, 0x06, {127, 127, 0x00, 0x00, 100},
               "colour write");
    expect_cmd(encode_in(again(), lidl, "brightness", num(200)), 0x0300, 0x06, {127, 127, 0x00, 0x00, 200},
               "colour -> brightness keeps the colour");
    expect_cmd(encode_in(again(), lidl, "hue", num(50)), 0x0300, 0x06, {50, 127, 0x00, 0x00, 200},
               "hue alone keeps saturation and brightness");
    // A text colour-temperature pick, then brightness -> white: moveToLevel.
    g_mode = "hs";
    expect_cmd(encode_in(again(), lidl, "color_temp", str("warmest")), 0x0300, 0x0A, {0xF4, 0x01, 0x00, 0x00, 0x00, 0x00},
               "text CT pick");
    expect_cmd(encode_in(again(), lidl, "brightness", num(90)), 0x0008, 0x00, {90, 0x00, 0x00, 0x00, 0x00},
               "CT text -> brightness = moveToLevel");
    // Back to colour: the kept colour and the kept level 90.
    expect_cmd(encode_in(again(), lidl, "saturation", num(254)), 0x0300, 0x06, {50, 254, 0x00, 0x00, 90},
               "saturation alone keeps hue and the level");
    // A report of tuyaRgbMode 1 (the device in colour mode) is kept too.
    g_mode = nullptr;
    RuntimeContext& rc = fresh();
    {
        const std::vector<std::uint8_t> v{0x18, 0x01, 0x0A, 0x00, 0xF0, 0x20, 0x01};
        InboundApsFrame raw{};
        raw.cluster_id = 0x0300; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
        raw.data = std::span<const std::uint8_t>(v.data(), v.size());
        DecodedMessage msg{};
        assert(decode_frame(raw, {}, msg));
        dispatch_from_zigbee(msg, {}, led, raw, rc);
    }
    expect_cmd(encode_in(again(), led, "brightness", num(60)), 0x0300, 0x06, {100, 100, 0x00, 0x00, 60},
               "reported colour mode -> colour command");
}

void w3t3_xdd() {
    std::printf("w3-t3: XDD configure read\n");
    // lumiLight = m.light: XDD11LM / XDD12LM / XDD13LM read the colour attributes at configure.
    for (const auto& [zm, model] : {std::pair{"lumi.light.cwopcn01", "XDD11LM"}, std::pair{"lumi.light.cwopcn02", "XDD12LM"},
                                    std::pair{"lumi.light.cwopcn03", "XDD13LM"}})
        if (!reads_light_color(def_for(zm, nullptr, model))) {
            std::printf("  %s: no colour read\n", model);
            check(false, "XDD configure reads lightingColorCtrl");
        }
}

void w3t3_dymera() {
    std::printf("w3-t3: Dymera per-light color_mode\n");
    // Hue Dymera: each light publishes its own color_mode (z2m syncColorState color_mode_<ep>), from the
    // frame or from that light's kept mode.
    static RuntimeStore<1> store{};
    auto ctx_store = []() -> RuntimeContext& {
        RuntimeContext& c = test_ctx();
        c.store = &store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
        return c;
    };
    auto dispatch_s = [&](const PreparedDefinition& def, std::uint8_t ep, std::initializer_list<std::uint8_t> bytes) {
        const std::vector<std::uint8_t> v(bytes);
        InboundApsFrame raw{};
        raw.cluster_id = 0x0300; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
        raw.data = std::span<const std::uint8_t>(v.data(), v.size());
        DecodedMessage msg{};
        assert(decode_frame(raw, {}, msg));
        return dispatch_from_zigbee(msg, {}, def, raw, ctx_store());
    };
    const PreparedDefinition& dym = def_by_model("046677585235");
    // Top: colorMode hs (0x0008 = 0), then hue alone -> color_mode_top hs.
    dispatch_s(dym, 11, {0x18, 0x01, 0x0A, 0x08, 0x00, 0x30, 0x00, 0x01, 0x00, 0x20, 0xFE});
    check(r_str(dispatch_s(dym, 11, {0x18, 0x02, 0x0A, 0x00, 0x00, 0x20, 0x64}), "color_mode_top", "hs"),
          "Dymera top color_mode from its kept mode");
    // Bottom: nothing kept -> no mode; after colorMode xy (1), currentX alone -> color_mode_bottom xy.
    check(!dispatch_s(dym, 12, {0x18, 0x03, 0x0A, 0x03, 0x00, 0x21, 0x20, 0x4E}).merged.find("color_mode_bottom"),
          "Dymera bottom: no mode known, none published");
    dispatch_s(dym, 12, {0x18, 0x04, 0x0A, 0x08, 0x00, 0x30, 0x01});
    check(r_str(dispatch_s(dym, 12, {0x18, 0x05, 0x0A, 0x03, 0x00, 0x21, 0x20, 0x4E}), "color_mode_bottom", "xy"),
          "Dymera bottom color_mode from its kept mode");
    check(r_str(dispatch_s(dym, 11, {0x18, 0x06, 0x0A, 0x00, 0x00, 0x20, 0x10}), "color_mode_top", "hs"),
          "Dymera top keeps its own mode");
}

bool has_value(const Expose* x, const char* v) {
    for (std::size_t i = 0; x && i < x->enum_count; ++i)
        if (x->enum_values[i] && std::strcmp(x->enum_values[i], v) == 0) return true;
    return false;
}
void w3t3_545d6102() {
    std::printf("w3-t3: 545D6102 level_config presets\n");
    // 545D6102 level_config presets (withLevelConfig): on_level previous, current_level_startup minimum /
    // previous, on / off_transition_time disabled; the writer takes the words.
    const PreparedDefinition& lk = def_for("LK Dimmer", nullptr, "545D6102");
    check(has_value(find_expose(lk, "on_level_l1"), "previous"), "545D6102 on_level_l1 previous");
    check(has_value(find_expose(lk, "current_level_startup_l1"), "minimum") &&
          has_value(find_expose(lk, "current_level_startup_l1"), "previous"), "545D6102 current_level_startup_l1 presets");
    check(has_value(find_expose(lk, "on_transition_time_l1"), "disabled") &&
          has_value(find_expose(lk, "off_transition_time_l1"), "disabled"), "545D6102 transition time disabled");
    check(is_write(encode(lk, "on_level", str("previous")), 0x0008, 0x0011, 0x20, 255), "on_level previous -> 255");
    check(is_write(encode(lk, "current_level_startup", str("minimum")), 0x0008, 0x4000, 0x20, 0), "minimum -> 0");
}

// ── W3-T2 fix round 1: the colour writer per model = z2m's meta ──
// supportsEnhancedHue (with hs) -> kTzColorEnhancedHue, applyRedFix -> kTzColorRedFix, both ->
// kTzColorEnhancedHueRedFix, omitOptionalLevelAndColorParams -> kTzColorShort, else kTzColor. A meta z2m
// computes per device (a function: Müller Licht 404000's GU10 has no enhanced hue) counts as plain.
struct ColorRow { const char* model; const char* vendor; const TzConverter* writer; };
// BEGIN generated: W3 colour writer rows (z2m meta), 693 defs
const ColorRow kColorRows[] = {
    {"020B0B", "SeastarIntelligence", &generic::kTzColor},
    {"046677577490", "Philips", &generic::kTzColorEnhancedHue},
    {"046677577520", "Philips", &generic::kTzColorEnhancedHue},
    {"046677577957", "Philips", &generic::kTzColorEnhancedHue},
    {"046677584658", "Philips", &generic::kTzColorEnhancedHue},
    {"046677585235", "Philips", &generic::kTzColorEnhancedHue},
    {"046677590161", "Philips", &generic::kTzColorEnhancedHue},
    {"046677592530", "Philips", &generic::kTzColorEnhancedHue},
    {"046677592622", "Philips", &generic::kTzColorEnhancedHue},
    {"07004D/07005L", "Immax", &generic::kTzColor},
    {"07008L", "Immax", &generic::kTzColor},
    {"07115L", "Immax", &generic::kTzColor},
    {"07743L", "Immax", &generic::kTzColorRedFix},
    {"100.001.96", "PaulNeuhaus", &generic::kTzColorShort},
    {"100.075.74", "PaulNeuhaus", &generic::kTzColorShort},
    {"100.491.61", "PaulNeuhaus", &generic::kTzColorShort},
    {"10011725", "Hornbach", &generic::kTzColor},
    {"1001923", "Slv", &generic::kTzColor},
    {"1005318", "Slv", &generic::kTzColor},
    {"10297666", "Hornbach", &generic::kTzColor},
    {"10297667", "Hornbach", &generic::kTzColor},
    {"10454466", "Hornbach", &generic::kTzColor},
    {"10454467", "Hornbach", &generic::kTzColor},
    {"10454471", "Hornbach", &generic::kTzColor},
    {"13557", "Bega", &generic::kTzColor},
    {"14149505L/14149506L_2", "Lidl", &generic::kTzColorRedFix},
    {"150257", "Paulmann", &generic::kTzColor},
    {"1741530P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1741730V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1741830P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1741930V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1742030P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1742330P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1742830P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1742930P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743030P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743230P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743430P7", "Philips", &generic::kTzColorEnhancedHue},
    {"17435/30/P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743730P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743830P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743830V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1743930P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1744130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1744230P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745430P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745530P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745630P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745730V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745930P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1745930V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746230V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746330P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746430P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746447P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746530P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746547P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746630P7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746630V7", "Philips", &generic::kTzColorEnhancedHue},
    {"1746730V7", "Philips", &generic::kTzColorEnhancedHue},
    {"291.52", "Paulmann", &generic::kTzColor},
    {"300686", "Eglo", &generic::kTzColorEnhancedHue},
    {"3115331PH", "Philips", &generic::kTzColorEnhancedHue},
    {"33943/33944/33946", "Awox", &generic::kTzColor},
    {"35104001", "Rademacher", &generic::kTzColor},
    {"35144001", "Rademacher", &generic::kTzColor},
    {"371000002", "Paulmann", &generic::kTzColor},
    {"371232040", "Paulmann", &generic::kTzColor},
    {"3802962", "Namron", &generic::kTzColor},
    {"3802967", "Namron", &generic::kTzColor},
    {"3A12S-15", "Nue3a", &generic::kTzColor},
    {"3RCB01057Z", "ThirdReality", &generic::kTzColor},
    {"404000/404005/404012/404019", "MullerLicht", &generic::kTzColor},
    {"404028/44435", "MullerLicht", &generic::kTzColor},
    {"404036/45327/45317/45328", "MullerLicht", &generic::kTzColor},
    {"404051", "MullerLicht", &generic::kTzColor},
    {"404062", "MullerLicht", &generic::kTzColorRedFix},
    {"404122/404123", "MullerLicht", &generic::kTzColorEnhancedHue},
    {"404127", "MullerLicht", &generic::kTzColor},
    {"4041xx", "MullerLicht", &generic::kTzColorEnhancedHue},
    {"4052899926110", "Osram", &generic::kTzColor},
    {"4058075036147", "Osram", &generic::kTzColor},
    {"4058075036185", "Osram", &generic::kTzColor},
    {"4058075047853", "Osram", &generic::kTzColor},
    {"4058075208339", "Ledvance", &generic::kTzColor},
    {"4058075208353", "Ledvance", &generic::kTzColor},
    {"4058075208360", "Ledvance", &generic::kTzColor},
    {"4058075208391", "Ledvance", &generic::kTzColor},
    {"4058075729025", "Ledvance", &generic::kTzColor},
    {"4058075729049", "Ledvance", &generic::kTzColor},
    {"4058075729186", "Ledvance", &generic::kTzColor},
    {"4058075729346", "Ledvance", &generic::kTzColor},
    {"4058075729360", "Ledvance", &generic::kTzColor},
    {"4058075729384", "Ledvance", &generic::kTzColor},
    {"4058075816718", "Osram", &generic::kTzColor},
    {"4058075816732", "Osram", &generic::kTzColor},
    {"4080148P7", "Philips", &generic::kTzColorEnhancedHue},
    {"4080148P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4080148U9", "Philips", &generic::kTzColorEnhancedHue},
    {"4080248P7", "Philips", &generic::kTzColorEnhancedHue},
    {"4080248P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4080248U9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"4090130P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090230P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090231P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090330P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090331P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090431P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090531P7", "Philips", &generic::kTzColorEnhancedHue},
    {"4090531P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090631P7", "Philips", &generic::kTzColorEnhancedHue},
    {"4090631P9", "Philips", &generic::kTzColorEnhancedHue},
    {"4090631U9", "Philips", &generic::kTzColorEnhancedHue},
    {"4137", "Paulmann", &generic::kTzColor},
    {"421792", "Calex", &generic::kTzColor},
    {"442296118491", "Philips", &generic::kTzColorEnhancedHue},
    {"44435", "MullerLicht", &generic::kTzColor},
    {"45723", "MullerLicht", &generic::kTzColorEnhancedHue},
    {"45728", "MullerLicht", &generic::kTzColor},
    {"45730", "MullerLicht", &generic::kTzColor},
    {"500.44", "Paulmann", &generic::kTzColorRedFix},
    {"500.45", "Paulmann", &generic::kTzColor},
    {"500.47", "Paulmann", &generic::kTzColorEnhancedHueRedFix},
    {"500.48", "Paulmann", &generic::kTzColor},
    {"500.54", "Paulmann", &generic::kTzColorEnhancedHue},
    {"50049/500.63", "Paulmann", &generic::kTzColorRedFix},
    {"5045131P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5045148P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5047330P6", "Philips", &generic::kTzColorEnhancedHue},
    {"5055131P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5055148P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060730P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060731P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060830P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060831P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060930P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5060931P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5061030P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5061031P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062131P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062148P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062231P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062248P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062331P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062348P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062431P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5062448P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063130P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063131P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063230P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063231P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063330P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063331P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063430P7", "Philips", &generic::kTzColorEnhancedHue},
    {"5063431P7", "Philips", &generic::kTzColorEnhancedHue},
    {"511.000", "Iluminize", &generic::kTzColor},
    {"511.040", "Iluminize", &generic::kTzColor},
    {"511.050", "Iluminize", &generic::kTzColor},
    {"5110.40", "Iluminize", &generic::kTzColor},
    {"5412748727371", "Prolight", &generic::kTzColor},
    {"5412748727401", "Prolight", &generic::kTzColor},
    {"548727", "Philips", &generic::kTzColorEnhancedHue},
    {"579573", "Philips", &generic::kTzColorEnhancedHue},
    {"5996511U5", "Philips", &generic::kTzColorEnhancedHue},
    {"5996611U5", "Philips", &generic::kTzColorEnhancedHue},
    {"7099860PH", "Philips", &generic::kTzColorEnhancedHue},
    {"7099930PH", "Philips", &generic::kTzColorEnhancedHue},
    {"7121131PU/7120031PH/7120131PH/7120231PU", "Philips", &generic::kTzColorEnhancedHue},
    {"7146060PH", "Philips", &generic::kTzColorEnhancedHue},
    {"7199960PH", "Philips", &generic::kTzColorEnhancedHue},
    {"7299355PH", "Philips", &generic::kTzColorEnhancedHue},
    {"7299760PH", "Philips", &generic::kTzColorEnhancedHue},
    {"73693", "Sylvania", &generic::kTzColor},
    {"73699", "Osram", &generic::kTzColor},
    {"73739", "Sylvania", &generic::kTzColor},
    {"73741", "Sylvania", &generic::kTzColor},
    {"73741_LIGHTIFY", "Osram", &generic::kTzColor},
    {"73773", "Sylvania", &generic::kTzColor},
    {"74746", "Ledvance", &generic::kTzColor},
    {"75541", "Sylvania", &generic::kTzColor},
    {"75564", "Sylvania", &generic::kTzColor},
    {"7602031K6", "Philips", &generic::kTzColorEnhancedHue},
    {"7602031N6", "Philips", &generic::kTzColorEnhancedHue},
    {"7602031P7", "Philips", &generic::kTzColorEnhancedHue},
    {"800094", "Philips", &generic::kTzColorEnhancedHue},
    {"81809/81813", "Adurosmart", &generic::kTzColor},
    {"81812/81814", "Adurosmart", &generic::kTzColor},
    {"81863", "Adurosmart", &generic::kTzColor},
    {"81895", "Adurosmart", &generic::kTzColor},
    {"84845506", "Adeo", &generic::kTzColor},
    {"84845509", "Adeo", &generic::kTzColor},
    {"84870054", "Adeo", &generic::kTzColor},
    {"84870058", "Adeo", &generic::kTzColor},
    {"85000", "Bega", &generic::kTzColorEnhancedHue},
    {"8718696126523", "Philips", &generic::kTzColorEnhancedHue},
    {"8718696167991", "Philips", &generic::kTzColorEnhancedHue},
    {"8718696170557", "Philips", &generic::kTzColorEnhancedHue},
    {"8718696174548", "Philips", &generic::kTzColorEnhancedHue},
    {"8718696485880", "Philips", &generic::kTzColorEnhancedHue},
    {"8718699703424", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514344723", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514382350", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514419155", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514419278", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514434479", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514434530", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514434592", "Philips", &generic::kTzColorEnhancedHue},
    {"8719514491229", "Philips", &generic::kTzColorEnhancedHue},
    {"8720169264151", "Philips", &generic::kTzColorEnhancedHue},
    {"8720169364066", "Philips", &generic::kTzColorEnhancedHue},
    {"8720169392182", "Philips", &generic::kTzColorEnhancedHue},
    {"8720169392540", "Philips", &generic::kTzColorEnhancedHue},
    {"89665", "Namron", &generic::kTzColor},
    {"900024/12253", "Eglo", &generic::kTzColor},
    {"900091", "Eglo", &generic::kTzColor},
    {"901471", "Eglo", &generic::kTzColorEnhancedHue},
    {"91-943", "Lightsolutions", &generic::kTzColor},
    {"91-943-PRO-RGBCW", "Light Solutions", &generic::kTzColorEnhancedHue},
    {"915005106701", "Philips", &generic::kTzColorEnhancedHue},
    {"915005733701", "Philips", &generic::kTzColorEnhancedHue},
    {"915005821901", "Philips", &generic::kTzColorEnhancedHue},
    {"915005986901", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987001", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987101", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987301", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987401", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987501", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987601", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987701", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987801", "Philips", &generic::kTzColorEnhancedHue},
    {"915005987901", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988001", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988101", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988201", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988401", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988501", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988502", "Philips", &generic::kTzColorEnhancedHue},
    {"915005988602", "Philips", &generic::kTzColorEnhancedHue},
    {"915005997301", "Philips", &generic::kTzColorEnhancedHue},
    {"915005997501", "Philips", &generic::kTzColorEnhancedHue},
    {"915005997801", "Philips", &generic::kTzColorEnhancedHue},
    {"915005997901", "Philips", &generic::kTzColorEnhancedHue},
    {"915005998201", "Philips", &generic::kTzColorEnhancedHue},
    {"924.70", "Paulmann", &generic::kTzColor},
    {"929.66", "Paulmann", &generic::kTzColor},
    {"9290002579A", "Philips", &generic::kTzColorEnhancedHue},
    {"9290012573A", "Philips", &generic::kTzColorEnhancedHue},
    {"9290018187B", "Philips", &generic::kTzColorEnhancedHue},
    {"929001953101", "Philips", &generic::kTzColorEnhancedHue},
    {"9290019532", "Philips", &generic::kTzColorEnhancedHue},
    {"9290022166", "Philips", &generic::kTzColorEnhancedHue},
    {"9290022266A", "Philips", &generic::kTzColorEnhancedHue},
    {"9290022890", "Philips", &generic::kTzColorEnhancedHue},
    {"9290022891", "Philips", &generic::kTzColorEnhancedHue},
    {"929002294101", "Philips", &generic::kTzColorEnhancedHue},
    {"929002294203", "Philips", &generic::kTzColorEnhancedHue},
    {"929002297503", "Philips", &generic::kTzColorEnhancedHue},
    {"929002375901", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376001", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376101", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376201", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376301", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376401", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376501", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376701", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376703", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376801", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376803", "Philips", &generic::kTzColorEnhancedHue},
    {"929002376901", "Philips", &generic::kTzColorEnhancedHue},
    {"929002401001", "Philips", &generic::kTzColorEnhancedHue},
    {"929002401101", "Philips", &generic::kTzColorEnhancedHue},
    {"929002401201", "Philips", &generic::kTzColorEnhancedHue},
    {"929002422702", "Philips", &generic::kTzColorEnhancedHue},
    {"929002422801", "Philips", &generic::kTzColorEnhancedHue},
    {"929002422901", "Philips", &generic::kTzColorEnhancedHue},
    {"9290024687", "Philips", &generic::kTzColorEnhancedHue},
    {"9290024688", "Philips", &generic::kTzColorEnhancedHue},
    {"929002471601", "Philips", &generic::kTzColorEnhancedHue},
    {"9290024717", "Philips", &generic::kTzColorEnhancedHue},
    {"9290024896", "Philips", &generic::kTzColorEnhancedHue},
    {"929002966501", "Philips", &generic::kTzColorEnhancedHue},
    {"929002994901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003045201", "Philips", &generic::kTzColorEnhancedHue},
    {"929003045301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003045401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003045501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003047401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003047501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003047601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003052601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003052701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003052901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003053001", "Philips", &generic::kTzColorEnhancedHue},
    {"929003053201", "Philips", &generic::kTzColorEnhancedHue},
    {"929003053401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003055701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003074701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003074801", "Philips", &generic::kTzColorEnhancedHue},
    {"929003089301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003098601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003103601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003115701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003116001", "Philips", &generic::kTzColorEnhancedHue},
    {"929003116101", "Philips", &generic::kTzColorEnhancedHue},
    {"929003116401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003116601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003117201", "Philips", &generic::kTzColorEnhancedHue},
    {"929003117401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003117801", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128801", "Philips", &generic::kTzColorEnhancedHue},
    {"929003128901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003129001", "Philips", &generic::kTzColorEnhancedHue},
    {"9290031345", "Philips", &generic::kTzColorEnhancedHue},
    {"9290031346", "Philips", &generic::kTzColorEnhancedHue},
    {"9290031508", "Philips", &generic::kTzColorEnhancedHue},
    {"9290031512", "Philips", &generic::kTzColorEnhancedHue},
    {"929003151501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003151601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003151701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003479901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003498601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003516101", "Philips", &generic::kTzColorEnhancedHue},
    {"929003521401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003521501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003521601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003521701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003526301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003531702", "Philips", &generic::kTzColorEnhancedHue},
    {"929003535301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003536001", "Philips", &generic::kTzColorEnhancedHue},
    {"929003553001", "Philips", &generic::kTzColorEnhancedHue},
    {"929003555701", "Philips", &generic::kTzColorEnhancedHue},
    {"9290035753", "Philips", &generic::kTzColorEnhancedHue},
    {"929003575501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003575701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003621101", "Philips", &generic::kTzColorEnhancedHue},
    {"929003621301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003666501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003693901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003711201", "Philips", &generic::kTzColorEnhancedHue},
    {"9290037121", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736101", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736201", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003736801", "Philips", &generic::kTzColorEnhancedHue},
    {"929003802101", "Philips", &generic::kTzColorEnhancedHue},
    {"9290038022", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808801", "Philips", &generic::kTzColorEnhancedHue},
    {"929003808901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809001", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809101", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809301", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809401", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809601", "Philips", &generic::kTzColorEnhancedHue},
    {"929003809701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003812701", "Philips", &generic::kTzColorEnhancedHue},
    {"929003812901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003816901", "Philips", &generic::kTzColorEnhancedHue},
    {"929003817002", "Philips", &generic::kTzColorEnhancedHue},
    {"929003823501", "Philips", &generic::kTzColorEnhancedHue},
    {"929003853404", "Philips", &generic::kTzColorEnhancedHue},
    {"929003853601", "Philips", &generic::kTzColorEnhancedHue},
    {"9290038536H", "Philips", &generic::kTzColorEnhancedHue},
    {"9290038538A", "Philips", &generic::kTzColorEnhancedHue},
    {"9290038539", "Philips", &generic::kTzColorEnhancedHue},
    {"929003858301", "Philips", &generic::kTzColorEnhancedHue},
    {"929004276602", "Philips", &generic::kTzColorEnhancedHue},
    {"929004276902", "Philips", &generic::kTzColorEnhancedHue},
    {"929004284702", "Philips", &generic::kTzColorEnhancedHue},
    {"929004291501", "Philips", &generic::kTzColorEnhancedHue},
    {"929004291601", "Philips", &generic::kTzColorEnhancedHue},
    {"929004294901", "Philips", &generic::kTzColorEnhancedHue},
    {"929004294903", "Philips", &generic::kTzColorEnhancedHue},
    {"929004295101", "Philips", &generic::kTzColorEnhancedHue},
    {"929004295401", "Philips", &generic::kTzColorEnhancedHue},
    {"929004297401", "Philips", &generic::kTzColorEnhancedHue},
    {"929004308301", "Philips", &generic::kTzColorEnhancedHue},
    {"929004308401", "Philips", &generic::kTzColorEnhancedHue},
    {"929004320801", "Philips", &generic::kTzColorEnhancedHue},
    {"929004320901", "Philips", &generic::kTzColorEnhancedHue},
    {"929004321001", "Philips", &generic::kTzColorEnhancedHue},
    {"929004440102", "Philips", &generic::kTzColorEnhancedHue},
    {"929004456604", "Philips", &generic::kTzColorEnhancedHue},
    {"929004581801", "Philips", &generic::kTzColorEnhancedHue},
    {"929004581901", "Philips", &generic::kTzColorEnhancedHue},
    {"929004582001", "Philips", &generic::kTzColorEnhancedHue},
    {"929004608001", "Philips", &generic::kTzColorEnhancedHue},
    {"929004610402", "Philips", &generic::kTzColorEnhancedHue},
    {"929004611002", "Philips", &generic::kTzColorEnhancedHue},
    {"929004611201", "Philips", &generic::kTzColorEnhancedHue},
    {"929004611301", "Philips", &generic::kTzColorEnhancedHue},
    {"94191", "Paulmann", &generic::kTzColor},
    {"948.47/29165", "Paulmann", &generic::kTzColor},
    {"9CZA-A806ST-Q1A", "Adeo", &generic::kTzColor},
    {"9CZA-G1521-Q1A", "Adeo", &generic::kTzColor},
    {"9CZA-M350ST-Q1A", "Adeo", &generic::kTzColor},
    {"9CZA-P470T-A1A", "Adeo", &generic::kTzColor},
    {"A319463", "Ls", &generic::kTzColor},
    {"A806S-Q1G", "Leedarson", &generic::kTzColor},
    {"AA69697", "Osram", &generic::kTzColor},
    {"AB35996", "Osram", &generic::kTzColor},
    {"AC0363900NJ", "Osram", &generic::kTzColor},
    {"AC03645", "Osram", &generic::kTzColor},
    {"AC03647", "Osram", &generic::kTzColor},
    {"AC08559", "Osram", &generic::kTzColor},
    {"AC08560", "Ledvance", &generic::kTzColor},
    {"AC16381", "Osram", &generic::kTzColor},
    {"AC25697", "Ledvance", &generic::kTzColor},
    {"AC33906", "Ledvance", &generic::kTzColor},
    {"AD-DL4RGBW3001", "AduroSmart", &generic::kTzColor},
    {"AD-DL6RGBW3001", "AduroSmart", &generic::kTzColor},
    {"AD-GU10RGB3001", "AduroSmart", &generic::kTzColor},
    {"AE 280 C", "Innr", &generic::kTzColorRedFix},
    {"AE 282 C", "Innr", &generic::kTzColorEnhancedHue},
    {"AE 287 C", "Innr", &generic::kTzColorEnhancedHue},
    {"AJ_RGBCCT_CTRL", "AjaxOnline", &generic::kTzColorRedFix},
    {"AJ_ZB_GU10", "AjaxOnline", &generic::kTzColor},
    {"AJ_ZIGPROA60", "AjaxOnline", &generic::kTzColor},
    {"AL8RGB13W-AP", "Alchemy", &generic::kTzColor},
    {"AU-A1GSZ9RGBW_HV-GSCXZB269K", "AuroraLighting", &generic::kTzColor},
    {"AU-A1GUZBRGBW", "AuroraLighting", &generic::kTzColor},
    {"AU-A1ZBSCRGBCX", "AuroraLighting", &generic::kTzColor},
    {"Aj_Zigbee_Led_Strip", "AjaxOnline", &generic::kTzColor},
    {"B07JHL6DRV", "Quotra", &generic::kTzColor},
    {"BB 282 C", "Innr", &generic::kTzColorEnhancedHue},
    {"BB 287 C", "Innr", &generic::kTzColorEnhancedHue},
    {"BB 287 C-2", "Innr", &generic::kTzColorEnhancedHue},
    {"BD05C-FL-21-G-ENK", "Adeo", &generic::kTzColor},
    {"BN1-1-03/PW", "STREDA", &generic::kTzColor},
    {"BN1-C-03/PW", "STREDA", &generic::kTzColor},
    {"BN3-110-03/PW", "STREDA", &generic::kTzColor},
    {"BRHM8E27W70-I1", "Gs", &generic::kTzColor},
    {"BY 178 T", "Innr", &generic::kTzColorRedFix},
    {"BY 185 C", "Innr", &generic::kTzColorRedFix},
    {"BY 285 C", "Innr", &generic::kTzColorRedFix},
    {"BY 286 C", "Innr", &generic::kTzColorRedFix},
    {"C-ZB-LC20-RGB", "Candeo", &generic::kTzColorEnhancedHue},
    {"C-ZB-LC20-RGBCCT", "Candeo", &generic::kTzColorEnhancedHue},
    {"C-ZB-LC20-RGBW", "Candeo", &generic::kTzColorEnhancedHue},
    {"CK-BL702-AL-01(7008_Z102LG01-1)", "Tuya", &generic::kTzColorRedFix},
    {"CK-BL702-AL-01_1", "eWeLink", &generic::kTzColor},
    {"CK-TLSR8258-L5PI-01(7009)", "eWeLink", &generic::kTzColor},
    {"CL-L02D", "Xiaomi", &generic::kTzColor},
    {"D1821", "Ecosmart", &generic::kTzColor},
    {"DF3-11R-03/PW", "STREDA", &generic::kTzColor},
    {"DL41-03-10-R-ZB", "Ozsmartthings", &generic::kTzColorRedFix},
    {"DOM-Z-105P_RGB", "DOMRAEM", &generic::kTzColor},
    {"DOM-Z-105P_RGBCCT", "DOMRAEM", &generic::kTzColorEnhancedHue},
    {"DOM-Z-105P_RGBW", "DOMRAEM", &generic::kTzColorEnhancedHue},
    {"DS-Z-001DE", "DirectSigns", &generic::kTzColorEnhancedHue},
    {"E11-N1EA", "Sengled", &generic::kTzColor},
    {"E11-U2E", "Sengled", &generic::kTzColor},
    {"E11-U3E", "Sengled", &generic::kTzColor},
    {"E12-N1E", "Sengled", &generic::kTzColor},
    {"E1F-N5E", "Sengled", &generic::kTzColor},
    {"E1G-G8E", "Sengled", &generic::kTzColor},
    {"E21-N1EA", "Sengled", &generic::kTzColor},
    {"E22-N1E", "Sengled", &generic::kTzColor},
    {"E2499", "Ikea", &generic::kTzColor},
    {"EB-E14-P45-RGBW", "Essentialb", &generic::kTzColor},
    {"EB-E27-A60-RGBW", "Essentialb", &generic::kTzColor},
    {"EB-GU10-MR16-RGBW", "Essentialb", &generic::kTzColor},
    {"EBF_RGB_Zm", "Awox", &generic::kTzColor},
    {"EGLO_ZM_RGB_W", "Awox", &generic::kTzColor},
    {"EZMB-RGB-TW-I2C", "AwoX", &generic::kTzColorEnhancedHue},
    {"Extended Color WS Strip V1.0", "AduroSmart", &generic::kTzColor},
    {"FL 120 C", "Innr", &generic::kTzColorRedFix},
    {"FL 122 C", "Innr", &generic::kTzColorRedFix},
    {"FL 130 C", "Innr", &generic::kTzColorRedFix},
    {"FL 140 C", "Innr", &generic::kTzColorRedFix},
    {"FL 230 C", "Innr", &generic::kTzColorRedFix},
    {"FL 250 C", "Innr", &generic::kTzColorEnhancedHue},
    {"FL 290 C", "Innr", &generic::kTzColorEnhancedHue},
    {"FLS-H", "DresdenElektronik", &generic::kTzColor},
    {"FLS-PP", "DresdenElektronik", &generic::kTzColor},
    {"FUT038Z", "MiBoxer", &generic::kTzColorRedFix},
    {"FZCWD2HW-YH", "Feibit", &generic::kTzColorEnhancedHue},
    {"FZCWF2LW-BW", "Feibit", &generic::kTzColorEnhancedHue},
    {"GD-ZCRGB012", "Giderwel", &generic::kTzColor},
    {"GKZ-LB431RGBCW-E26", "Hejhome", &generic::kTzColorRedFix},
    {"GL-B-001P", "Gledopto", &generic::kTzColor},
    {"GL-B-001Z", "Gledopto", &generic::kTzColor},
    {"GL-B-001ZS", "Gledopto", &generic::kTzColor},
    {"GL-B-007P", "Gledopto", &generic::kTzColor},
    {"GL-B-007Z", "Gledopto", &generic::kTzColor},
    {"GL-B-007ZS", "Gledopto", &generic::kTzColor},
    {"GL-B-008P", "Gledopto", &generic::kTzColor},
    {"GL-B-008Z", "Gledopto", &generic::kTzColor},
    {"GL-B-008ZS", "Gledopto", &generic::kTzColor},
    {"GL-C-003P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-C-007-1ID", "Gledopto", &generic::kTzColor},
    {"GL-C-007-2ID", "Gledopto", &generic::kTzColor},
    {"GL-C-007P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-C-007S", "Gledopto", &generic::kTzColor},
    {"GL-C-008-1ID", "Gledopto", &generic::kTzColor},
    {"GL-C-008-2ID", "Gledopto", &generic::kTzColor},
    {"GL-C-008P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-C-008S", "Gledopto", &generic::kTzColor},
    {"GL-C-103P", "Gledopto", &generic::kTzColor},
    {"GL-D-001P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-D-002P", "Gledopto", &generic::kTzColor},
    {"GL-D-003P", "Gledopto", &generic::kTzColor},
    {"GL-D-003Z", "Gledopto", &generic::kTzColor},
    {"GL-D-003ZS", "Gledopto", &generic::kTzColor},
    {"GL-D-004P", "Gledopto", &generic::kTzColor},
    {"GL-D-004Z", "Gledopto", &generic::kTzColor},
    {"GL-D-004ZS", "Gledopto", &generic::kTzColor},
    {"GL-D-005P", "Gledopto", &generic::kTzColor},
    {"GL-D-005Z", "Gledopto", &generic::kTzColor},
    {"GL-D-005ZS", "Gledopto", &generic::kTzColor},
    {"GL-D-006P", "Gledopto", &generic::kTzColor},
    {"GL-D-007P", "Gledopto", &generic::kTzColor},
    {"GL-D-008P", "Gledopto", &generic::kTzColor},
    {"GL-D-009P", "Gledopto", &generic::kTzColor},
    {"GL-D-010P", "Gledopto", &generic::kTzColor},
    {"GL-D-013P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-D-015P", "Gledopto", &generic::kTzColor},
    {"GL-FL-001P", "Gledopto", &generic::kTzColor},
    {"GL-FL-004P", "Gledopto", &generic::kTzColor},
    {"GL-FL-004TZ", "Gledopto", &generic::kTzColor},
    {"GL-FL-004TZS", "Gledopto", &generic::kTzColor},
    {"GL-FL-005P", "Gledopto", &generic::kTzColor},
    {"GL-FL-005TZ", "Gledopto", &generic::kTzColor},
    {"GL-FL-005TZS", "Gledopto", &generic::kTzColor},
    {"GL-FL-006P", "Gledopto", &generic::kTzColor},
    {"GL-FL-006TZ", "Gledopto", &generic::kTzColor},
    {"GL-FL-006TZS", "Gledopto", &generic::kTzColor},
    {"GL-FL-007P", "Gledopto", &generic::kTzColor},
    {"GL-G-001P", "Gledopto", &generic::kTzColor},
    {"GL-G-001Z", "Gledopto", &generic::kTzColor},
    {"GL-G-001ZS", "Gledopto", &generic::kTzColor},
    {"GL-G-002P", "Gledopto", &generic::kTzColor},
    {"GL-G-003P", "Gledopto", &generic::kTzColor},
    {"GL-G-004P", "Gledopto", &generic::kTzColor},
    {"GL-G-005P", "Gledopto", &generic::kTzColorEnhancedHue},
    {"GL-G-007Z", "Gledopto", &generic::kTzColor},
    {"GL-G-101P", "Gledopto", &generic::kTzColor},
    {"GL-H-001", "Gledopto", &generic::kTzColor},
    {"GL-LB-001P", "Gledopto", &generic::kTzColor},
    {"GL-MC-001", "Gledopto", &generic::kTzColor},
    {"GL-MC-001P", "Gledopto", &generic::kTzColor},
    {"GL-MC-002P", "Gledopto", &generic::kTzColor},
    {"GL-S-003Z", "Gledopto", &generic::kTzColor},
    {"GL-S-004P", "Gledopto", &generic::kTzColor},
    {"GL-S-004Z", "Gledopto", &generic::kTzColor},
    {"GL-S-004ZS", "Gledopto", &generic::kTzColor},
    {"GL-S-005Z", "Gledopto", &generic::kTzColor},
    {"GL-S-006P", "Gledopto", &generic::kTzColor},
    {"GL-S-007P", "Gledopto", &generic::kTzColor},
    {"GL-S-007Z", "Gledopto", &generic::kTzColor},
    {"GL-S-007ZS", "Gledopto", &generic::kTzColor},
    {"GL-S-008Z", "Gledopto", &generic::kTzColor},
    {"GL-S-014P", "Gledopto", &generic::kTzColor},
    {"GPDRPLOP401100CE", "Ledvance", &generic::kTzColor},
    {"HAL300", "Schwaiger", &generic::kTzColor},
    {"HAL550", "Schwaiger", &generic::kTzColorEnhancedHue},
    {"HAL800", "Schwaiger", &generic::kTzColor},
    {"HALO", "HaloSmartLabs", &generic::kTzColor},
    {"HALO+", "HaloSmartLabs", &generic::kTzColor},
    {"HGZB-06A", "Nue3a", &generic::kTzColor},
    {"HGZB-07A", "SmartHomePty", &generic::kTzColor},
    {"HGZB-DLC4-N12B", "Nue3a", &generic::kTzColor},
    {"HGZB-DLC4-N15B", "Zemismart", &generic::kTzColor},
    {"HLC929-Z-RGBW-4C-IA-OTA-3.0", "Letsled", &generic::kTzColor},
    {"HOMA1001_RGB", "ShenzhenHoma", &generic::kTzColor},
    {"HOMA1001_RGBW", "ShenzhenHoma", &generic::kTzColor},
    {"HS1RGB", "Heiman", &generic::kTzColorEnhancedHueRedFix},
    {"HS2NLV", "HEIMAN", &generic::kTzColor},
    {"Hive", "Phoscon", &generic::kTzColor},
    {"IA-CDZOTAAA007MA-MAN", "Adeo", &generic::kTzColor},
    {"IG-CDZOTAAG014RA-MAN", "Adeo", &generic::kTzColor},
    {"IM-CDZDGAAA0005KA_MAN", "Adeo", &generic::kTzColor},
    {"IP-CDZOTAAP005JA-MAN", "Adeo", &generic::kTzColor},
    {"K2RGBW01", "Jiawen", &generic::kTzColor},
    {"L2112", "Ikea", &generic::kTzColor},
    {"L2205", "Ikea", &generic::kTzColor},
    {"L2206", "Ikea", &generic::kTzColor},
    {"L258", "Sowilo", &generic::kTzColor},
    {"LA-GU10-RGBW", "Ynoa", &generic::kTzColor},
    {"LB-L18D", "Aqara", &generic::kTzColor},
    {"LD6", "Ubisys", &generic::kTzColor},
    {"LED1624G9", "Ikea", &generic::kTzColor},
    {"LED1923R5", "Ikea", &generic::kTzColor},
    {"LED1924G9", "Ikea", &generic::kTzColor},
    {"LED1925G6", "Ikea", &generic::kTzColor},
    {"LED2109G6", "Ikea", &generic::kTzColor},
    {"LED2110R3", "Ikea", &generic::kTzColor},
    {"LED2111G6", "Ikea", &generic::kTzColor},
    {"LF101W2-Mod", "Svetomaniya", &generic::kTzColor},
    {"LGYCDD01LM", "Xiaomi", &generic::kTzColor},
    {"LS-L05E", "Aqara", &generic::kTzColor},
    {"LS-L08D", "Aqara", &generic::kTzColor},
    {"LST103", "Gumax", &generic::kTzColorEnhancedHue},
    {"LTFY004", "Sylvania", &generic::kTzColor},
    {"LXZB-12A", "Zemismart", &generic::kTzColor},
    {"MCLH-02", "Lifecontrol", &generic::kTzColor},
    {"MDGARD401", "MullerLicht", &generic::kTzColor},
    {"NLG-RGB-TW light", "PaulNeuhaus", &generic::kTzColorShort},
    {"NLG-RGBW__light", "PaulNeuhaus", &generic::kTzColorShort},
    {"NLG-RGBW_light", "PaulNeuhaus", &generic::kTzColorShort},
    {"OFL 120 C", "Innr", &generic::kTzColorRedFix},
    {"OFL 122 C", "Innr", &generic::kTzColorRedFix},
    {"OFL 140 C", "Innr", &generic::kTzColorRedFix},
    {"OFL 142 C", "Innr", &generic::kTzColorRedFix},
    {"OGL 130 C", "Innr", &generic::kTzColorRedFix},
    {"OPL 130 C", "Innr", &generic::kTzColorRedFix},
    {"OSL 130 C", "Innr", &generic::kTzColorRedFix},
    {"OSL 132 C", "Innr", &generic::kTzColorEnhancedHue},
    {"OSL 140 C", "Innr", &generic::kTzColorEnhancedHue},
    {"OSL 232 C", "Innr", &generic::kTzColorEnhancedHue},
    {"PEZ1-042-1020-C1D1", "Adeo", &generic::kTzColor},
    {"R9077", "Woox", &generic::kTzColorRedFix},
    {"RB 148 T", "Innr", &generic::kTzColorRedFix},
    {"RB 185 C", "Innr", &generic::kTzColorRedFix},
    {"RB 248 T", "Innr", &generic::kTzColorRedFix},
    {"RB 250 C", "Innr", &generic::kTzColorRedFix},
    {"RB 251 C", "Innr", &generic::kTzColorRedFix},
    {"RB 252 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RB 255 C", "Innr", &generic::kTzColorRedFix},
    {"RB 256 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RB 282 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RB 285 C", "Innr", &generic::kTzColorRedFix},
    {"RB 286 C", "Innr", &generic::kTzColorRedFix},
    {"RB 287 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RB56AC", "AcuityBrandsLighting", &generic::kTzColor},
    {"RB56SC", "AcuityBrandsLighting", &generic::kTzColor},
    {"RCL 232 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RCL 242 C", "Innr", &generic::kTzColorEnhancedHue},
    {"RDM-35274001", "Rademacher", &generic::kTzColorEnhancedHue},
    {"RL804CZB", "Orvibo", &generic::kTzColor},
    {"ROB_200-060-0", "Robb", &generic::kTzColor},
    {"ROB_200-065-0", "ROBB", &generic::kTzColorEnhancedHue},
    {"RS 228 T", "Innr", &generic::kTzColorRedFix},
    {"RS 229 T", "Innr", &generic::kTzColorRedFix},
    {"RS 230 C", "Innr", &generic::kTzColorRedFix},
    {"RS 232 C", "Innr", &generic::kTzColorRedFix},
    {"RS 242 C", "Innr", &generic::kTzColorEnhancedHue},
    {"SAV-DL6IN-24V-12W", "Savolar", &generic::kTzColor},
    {"SCCV2401-4", "Istar", &generic::kTzColorEnhancedHue},
    {"SMARTZBA60RGBW", "Ledvance", &generic::kTzColor},
    {"SMD4109W-RGB-ZB", "Mercator", &generic::kTzColorRedFix},
    {"SN2-E-03/PW", "STREDA", &generic::kTzColor},
    {"SN3-1TB5-03/PW", "STREDA", &generic::kTzColor},
    {"SN3-1TB5K-03/PW", "STREDA", &generic::kTzColor},
    {"T-TWAV-60W-PSR", "TaskLighting", &generic::kTzColor},
    {"T2_E27", "Xiaomi", &generic::kTzColor},
    {"TS0503A", "Tuya", &generic::kTzColorRedFix},
    {"TS0503B", "Tuya", &generic::kTzColorRedFix},
    {"TS0503B_hs", "Tuya", &generic::kTzColorRedFix},
    {"TS0504A", "Tuya", &generic::kTzColorRedFix},
    {"TS0504B", "Tuya", &generic::kTzColorRedFix},
    {"TS0505A", "Tuya", &generic::kTzColorRedFix},
    {"TS0505B_2", "Tuya", &generic::kTzColorRedFix},
    {"TS0505B_3", "Tuya", &generic::kTzColorRedFix},
    {"TS0505B_hs", "Tuya", &generic::kTzColorRedFix},
    {"VB-RGBTW-A19", "Control4", &generic::kTzColor},
    {"WL-SD001-9W", "Nue3a", &generic::kTzColor},
    {"WZ5_dim_2", "Skydance", &generic::kTzColorRedFix},
    {"WZ5_rgb_1", "Skydance", &generic::kTzColorRedFix},
    {"XY12S-15", "Nue3a", &generic::kTzColor},
    {"YSR-MINI-01_rgbcct", "Ysrsai", &generic::kTzColorRedFix},
    {"ZB-CL01", "Kurvia", &generic::kTzColorRedFix},
    {"ZB-RGBCW", "Lonsonho", &generic::kTzColor},
    {"ZB24100VS", "Evn", &generic::kTzColor},
    {"ZBEK-30", "Adeo", &generic::kTzColorEnhancedHue},
    {"ZBEK-32", "Adeo", &generic::kTzColor},
    {"ZBEK-33", "Adeo", &generic::kTzColor},
    {"ZBEK-37", "Adeo", &generic::kTzColorEnhancedHue},
    {"ZBT-RGBWLight-A0000", "Lds", &generic::kTzColor},
    {"ZB_A60_RGBCW", "AjaxOnline", &generic::kTzColor},
    {"ZC05M", "Gidealed", &generic::kTzColor},
    {"ZFP-1A-CH", "Siglis", &generic::kTzColor},
    {"ZFU-1D-CH", "Siglis", &generic::kTzColor},
    {"ZLED-RGB9", "Trust", &generic::kTzColor},
    {"ZNDDMK11LM", "Xiaomi", &generic::kTzColor},
    {"rgbw2.zbee27", "Zipato", &generic::kTzColor},
};
// END generated: W3 colour writer rows

void w3t2_fix1() {
    std::printf("w3-t2 fix 1: colour writers per model, fill-in red fix, power_on_behavior values\n");
    for (const ColorRow& r : kColorRows) {
        for (const PreparedDefinition* d : registries()) {
            if (!d->model || !d->vendor || std::strcmp(d->model, r.model) != 0 || std::strcmp(d->vendor, r.vendor) != 0) continue;
            const TzConverter* w = nullptr;
            for (std::size_t i = 0; i < d->to_zigbee_count; ++i)
                if (d->to_zigbee[i] && d->to_zigbee[i]->fn == generic::tz_color) w = d->to_zigbee[i];
            if (w != r.writer) { std::printf("  %s: colour writer differs from z2m meta\n", r.model); check(false, "colour writer = z2m meta"); }
        }
    }
    // Müller Licht 404000/…: supportsEnhancedHue is a function in z2m (false on the GU10) -> the plain hs command.
    expect_cmd(encode(def_by_model("404000/404005/404012/404019"), "color_hs", str("180,50")), 0x0300, 0x06,
               {127, 127, 0x00, 0x00, 0x00, 0x00}, "Müller Licht 404000 moveToHueAndSaturation");
    // applyRedFix on lights whose colour came from the hub fill-in (plain kTzColor): now their own colour block.
    for (const char* model : {"TS0503A", "TS0503B", "TS0504A", "TS0504B", "OPL 130 C"}) {
        const PreparedDefinition& d = def_by_model(model);
        expect_cmd(encode(d, "color_xy", str("0.701,0.299")), 0x0300, 0x07, {0x5A, 0xB3, 0x9F, 0x4C, 0x00, 0x00, 0x00, 0x00},
                   "applyRedFix on a former fill-in colour light");
        // TS0503B (z2m tuyaLight without configureReporting, sonoff_miboxer Task 3) binds nothing; nor does TS0504B (tuya.ts:5856,
        // tuyaLight({colorTemp, color}) with configureReporting off: lib/modernExtend.ts:1310 default false, :1424 binds only when true; Task 28).
        const bool want_bind = std::strcmp(model, "TS0503B") != 0 && std::strcmp(model, "TS0504B") != 0;
        check(find_expose(d, "color_x") && find_expose(d, "color_mode") && binds(d, 0x0300) == want_bind,
              "colour block rows + 0x0300 bind (not TS0503B / TS0504B)");
    }
    check(find_expose(def_by_model("OPL 130 C"), "hue") && find_expose(def_by_model("TS0504B"), "color_temp") &&
          !find_expose(def_by_model("TS0503A"), "color_temp"), "colour block = z2m's colour modes");
    // CT-only colour blocks keep color_mode as the fill-in gave it (z2m fz.color_colortemp publishes it):
    // colorMode 2 -> color_temp.
    const PreparedDefinition& ha = def_by_model("HA-ZGMW2-E");
    check(find_expose(ha, "color_mode") != nullptr, "CT-only block exposes color_mode");
    check(r_str(dispatch(ha, 0x0300, {0x18, 0x01, 0x0A, 0x08, 0x00, 0x30, 0x02}), "color_mode", "color_temp"),
          "CT-only block decodes colorMode");
    // BSP-FZ2 reads startUpOnOff at configure too.
    const PreparedDefinition& fz2 = def_by_model("BSP-FZ2");
    bool read = false;
    for (std::size_t i = 0; i < fz2.config_steps_count; ++i)
        read |= fz2.config_steps[i].op == ConfigStepOp::Read && fz2.config_steps[i].cluster_id == 0x0006;
    check(read, "BSP-FZ2 configure reads startUpOnOff");
}

}  // namespace

int main() {
    w3_bundles();
    w3_setting_wire();
    w3_turns_off_at_1();
    w3_color_options();
    w3t2_class_items();
    w3t2_oracle_rows();
    w3t2_batch3();
    w3t2_fix1();
    w3t3_colour_lights();
    w3t3_led_control_memory();
    w3t3_xdd();
    w3t3_dymera();
    w3t3_545d6102();
    if (g_failures) { std::printf("%d failure(s)\n", g_failures); return 1; }
    std::printf("all w3 checks passed\n");
    return 0;
}
