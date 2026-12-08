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

}  // namespace

int main() {
    w3_bundles();
    w3_setting_wire();
    w3_turns_off_at_1();
    w3_color_options();
    w3t2_class_items();
    if (g_failures) { std::printf("%d failure(s)\n", g_failures); return 1; }
    std::printf("all w3 checks passed\n");
    return 0;
}
