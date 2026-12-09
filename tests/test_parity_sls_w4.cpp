// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), wave 4 (Philips Hue effects and gradients): philips.m.light's
// effect / effect_speed / effect_color and the gradient keys (gradient_scene, gradient, gradient_style,
// gradient_scale, gradient_offset) on every Hue light z2m gives them, the manuSpecificPhilips2 (0xFC03, code
// 0x100B) multiColor frames z2m sends and its decode of the 0xFC03 state. Expected keys and effect lists come from
// the z2m oracle (zhac-tools/parity/z2m_oracle) and z2m's own definitions; wire bytes from lib/philips.ts
// (hueEffects, gradientScenes, EncodeManuSpecificPhilips2, encodeGradientColors, manuSpecificPhilips2Fz) and
// lib/color.ts, computed with z2m's code. Worklist and report: zhac-tools/parity/sls_2026_12_07/w4_hue.*, w4-report.md.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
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
#include "definitions/philips/hue_effects.hpp"
#include "zhc/cluster_names.hpp"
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

// Outbound through dispatch_to_zigbee: the cluster the frame goes to (a converter may override it) and the frame.
struct Encoded { bool ok = false; std::uint16_t cluster = 0; std::vector<std::uint8_t> frame; };
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v, RuntimeContext& ctx) {
    Encoded e{};
    std::uint8_t buf[64] = {};   // the hub's write frame
    const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    if (r.ok && r.frame_size) { e.ok = true; e.cluster = r.cluster_id; e.frame.assign(buf, buf + r.frame_size); }
    return e;
}
Encoded encode(const PreparedDefinition& def, const char* key, const Value& v) { return encode(def, key, v, test_ctx()); }
Value str(const char* s)   { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value num(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
Value real(float f)        { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// manuSpecificPhilips2 multiColor: [0x05][0x0B 0x10][tsn][0x00] + blob.
void expect_mc(const Encoded& e, std::initializer_list<std::uint8_t> blob, const char* what) {
    const bool ok = e.ok && e.cluster == 0xFC03 && e.frame.size() == 5 + blob.size() && e.frame[0] == 0x05 &&
                    e.frame[1] == 0x0B && e.frame[2] == 0x10 && e.frame[4] == 0x00 &&
                    std::equal(blob.begin(), blob.end(), e.frame.begin() + 5);
    if (!ok) {
        std::printf("  %s: got (cluster %04X)", what, e.cluster);
        for (auto b : e.frame) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
}
std::vector<std::uint8_t> hex(const char* h) {
    std::vector<std::uint8_t> v;
    for (; h[0] && h[1]; h += 2) v.push_back(static_cast<std::uint8_t>(std::strtoul(std::string(h, 2).c_str(), nullptr, 16)));
    return v;
}
void expect_mc_hex(const Encoded& e, const char* blob, const char* what) {
    const std::vector<std::uint8_t> b = hex(blob);
    const bool ok = e.ok && e.cluster == 0xFC03 && e.frame.size() == 5 + b.size() && e.frame[0] == 0x05 &&
                    e.frame[1] == 0x0B && e.frame[2] == 0x10 && std::equal(b.begin(), b.end(), e.frame.begin() + 5);
    if (!ok) {
        std::printf("  %s: got (cluster %04X)", what, e.cluster);
        for (auto x : e.frame) std::printf(" %02X", x);
        std::printf("\n");
    }
    check(ok, what);
}

DispatchResult dispatch(const PreparedDefinition& def, const std::vector<std::uint8_t>& v) {
    InboundApsFrame raw{};
    raw.cluster_id   = 0xFC03;
    raw.src_endpoint = 11;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = std::span<const std::uint8_t>(v.data(), v.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, def, raw, test_ctx());
}
// A manufacturer-specific (0x100B) attribute report of state (0x0002, octet string) carrying `blob`.
std::vector<std::uint8_t> state_report(const std::vector<std::uint8_t>& blob) {
    std::vector<std::uint8_t> f = {0x1C, 0x0B, 0x10, 0x01, 0x0A, 0x02, 0x00, 0x41, static_cast<std::uint8_t>(blob.size())};
    f.insert(f.end(), blob.begin(), blob.end());
    return f;
}
bool r_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}
bool r_float(const DispatchResult& r, const char* key, double want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Float && std::fabs(v->f - want) < 1e-6;
}

// The device's kept state (z2m meta.state; the hub's ctx.state_text).
const char* g_kept_effect = nullptr;
const char* g_kept_effect_key = "effect";   // the key the kept effect is under (effect_top on the Dymera)
const char* g_kept_gradient = nullptr;
bool kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    const char* v = std::strcmp(key, g_kept_effect_key) == 0 ? g_kept_effect
                  : std::strcmp(key, "gradient") == 0        ? g_kept_gradient
                                                             : nullptr;
    if (!v || std::strlen(v) + 1 > cap) return false;
    std::strcpy(out, v);
    return true;
}
RuntimeContext& kept_ctx() {
    RuntimeContext& c = test_ctx();
    c.state_text = &kept;
    return c;
}

// ── Every Hue light carries z2m's effects / gradients ───────────────
constexpr const char* kWhite[] = {"blink", "breathe", "okay", "channel_change", "candle", "sunset", "sunrise", "sparkle",
    "opal", "glisten", "underwater", "cosmos", "sunbeam", "enchant", "none", "finish_effect", "stop_effect",
    "stop_hue_effect"};
constexpr const char* kColor[] = {"blink", "breathe", "okay", "channel_change", "candle", "fireplace", "colorloop",
    "sunset", "sunrise", "sparkle", "opal", "glisten", "underwater", "cosmos", "sunbeam", "enchant", "none",
    "finish_effect", "stop_effect", "stop_hue_effect"};
constexpr const char* kGradientKeys[] = {"gradient_scene", "gradient", "gradient_style", "gradient_scale", "gradient_offset"};

// W white, C colour, G gradient, D Dymera (per light top / bottom), L LWM007 929004296901 (its keys carry its one
// endpoint label, l1, as its state_l1 / brightness_l1 do).
struct HueRow { const char* zm; const char* model; char kind; };
#include "test_parity_sls_w4_rows.inc"

int g_row_fail = 0;
void row_check(bool cond, const HueRow& r, const char* what) {
    if (cond) return;
    if (++g_row_fail <= 40) std::printf("  %s (%s): %s\n", r.model, r.zm, what);
    ++g_failures;
}
bool same_values(const Expose* x, std::span<const char* const> want) {
    if (!x || x->type != ExposeType::Enum || x->enum_count != want.size()) return false;
    for (std::size_t i = 0; i < want.size(); ++i)
        if (std::strcmp(x->enum_values[i], want[i]) != 0) return false;
    return true;
}
bool has_fz(const PreparedDefinition& d, const FzConverter* f) {
    for (std::size_t i = 0; i < d.from_zigbee_count; ++i)
        if (d.from_zigbee[i] == f) return true;
    return false;
}

void w4_rows() {
    std::printf("w4: every Hue light exposes and writes z2m's effects / gradients (%zu z2m models)\n",
                sizeof(kHueRows) / sizeof(kHueRows[0]));
    for (const HueRow& r : kHueRows) {
        const PreparedDefinition& d = def_for(r.zm, nullptr, r.model);
        const bool grad = r.kind == 'G';
        const std::span<const char* const> values = r.kind == 'W' || r.kind == 'L' ? std::span<const char* const>(kWhite)
                                                                                  : std::span<const char* const>(kColor);
        const char* const top[] = {"_top", "_bottom"};
        const char* const l1[] = {"_l1"};
        const char* const none[] = {""};
        const std::span<const char* const> sfx = r.kind == 'D'   ? std::span<const char* const>(top)
                                               : r.kind == 'L' ? std::span<const char* const>(l1)
                                                               : std::span<const char* const>(none);
        for (const char* s : sfx) {
            const std::string e = std::string("effect") + s, sp = std::string("effect_speed") + s,
                              ec = std::string("effect_color") + s;
            const Expose* fx = find_expose(d, e.c_str());
            row_check(fx && fx->access == Access::StateSet && same_values(fx, values), r, "effect: enum, state+set, z2m values");
            const Expose* xs = find_expose(d, sp.c_str());
            row_check(xs && xs->type == ExposeType::Numeric && xs->access == Access::StateSet && xs->value_min == 0 &&
                      xs->value_max == 1, r, "effect_speed: numeric 0..1, state+set");
            const Expose* xc = find_expose(d, ec.c_str());
            row_check(xc && xc->type == ExposeType::String && xc->access == Access::Set, r, "effect_color: text, set");
            for (const char* k : kGradientKeys) {
                const bool have = find_expose(d, (std::string(k) + s).c_str()) != nullptr;
                row_check(have == grad, r, grad ? "gradient key missing" : "gradient key z2m lacks");
            }
        }
        // A writer behind every key, a decoder behind the state.
        row_check(encode(d, "effect", str("candle")).cluster == 0xFC03, r, "effect candle -> manuSpecificPhilips2");
        row_check(encode(d, "effect", str("blink")).cluster == 0x0003, r, "effect blink -> genIdentify");
        row_check(encode(d, "effect_speed", real(0.5f)).ok, r, "effect_speed writer");
        row_check(encode(d, "effect_color", str("#ff0000")).ok, r, "effect_color writer");
        row_check(has_fz(d, &devices::philips::kFzPhilips2State), r, "0xFC03 state decoder");
        if (grad) {
            row_check(encode(d, "gradient_scene", str("blossom")).ok, r, "gradient_scene writer");
            row_check(encode(d, "gradient", str("[\"#ff0000\"]")).ok, r, "gradient writer");
            row_check(encode(d, "gradient_scale", num(1)).ok, r, "gradient_scale writer");
            row_check(encode(d, "gradient_offset", num(1)).ok, r, "gradient_offset writer");
            const Expose* st = find_expose(d, "gradient_style");
            row_check(st && st->access == Access::StateSet && st->enum_count == 3, r, "gradient_style: enum, state+set");
            const Expose* gl = find_expose(d, "gradient");
            row_check(gl && gl->type == ExposeType::String && gl->access == Access::StateSet, r, "gradient: list (text), state+set");
            const Expose* gs = find_expose(d, "gradient_scene");
            row_check(gs && gs->access == Access::Set && gs->enum_count == 75, r, "gradient_scene: 75 scenes, set");
            const Expose* sc = find_expose(d, "gradient_scale");
            row_check(sc && sc->access == Access::Set && sc->value_max == 31, r, "gradient_scale: 0..31, set");
        } else {
            row_check(!encode(d, "gradient", str("[\"#ff0000\"]")).ok, r, "no gradient writer on a plain light");
        }
    }
}

// philips.m.light({hueEffect: false}) / m.light: the identify effects only (e.effect(), set), no Hue keys.
void w4_no_hue_effect() {
    std::printf("w4: lights without Hue effects keep z2m's identify effect only\n");
    for (const auto& [zm, model] : {std::pair{"LTC015", "3216331P5"}, std::pair{"Xi InterAct", "912401483126"}}) {
        const PreparedDefinition& d = def_for(zm, nullptr, model);
        const Expose* fx = find_expose(d, "effect");
        check(fx && fx->access == Access::Set && same_values(fx, generic::kIdentifyEffectValues), "effect = e.effect()");
        check(!find_expose(d, "effect_speed") && !find_expose(d, "effect_color"), "no effect_speed / effect_color");
        check(encode(d, "effect", str("breathe")).cluster == 0x0003, "effect breathe -> genIdentify");
        check(!encode(d, "effect", str("candle")).ok, "no Hue effect writer");
        check(!has_fz(d, &devices::philips::kFzPhilips2State), "no 0xFC03 decoder");
    }
}

// ── The frames z2m sends ────────────────────────────────────────────
void w4_wire() {
    std::printf("w4: manuSpecificPhilips2 frames\n");
    const PreparedDefinition& c = def_for("LCA001", nullptr, "9290022166");   // colour + CT, effects
    const PreparedDefinition& g = def_for("LCX004", nullptr, "929002994901"); // gradient lightstrip
    // philipsTz.effect: hueEffects table (EncodeManuSpecificPhilips2({onOff: true, effectType})).
    expect_mc(encode(c, "effect", str("candle")), {0x21, 0x00, 0x01, 0x01}, "effect candle = 21000101");
    expect_mc(encode(c, "effect", str("colorloop")), {0x21, 0x00, 0x01, 0x03}, "effect colorloop = 21000103 (Prism)");
    expect_mc(encode(c, "effect", str("enchant")), {0x21, 0x00, 0x01, 0x11}, "effect enchant = 21000111");
    expect_mc(encode(c, "effect", str("none")), {0x20, 0x00, 0x00}, "effect none = 200000");
    expect_mc(encode(c, "effect", str("stop_hue_effect")), {0x20, 0x00, 0x00}, "effect stop_hue_effect = 200000");
    // tz.effect: genIdentify triggerEffect [id, variant 0].
    const Encoded blink = encode(c, "effect", str("blink"));
    check(blink.ok && blink.cluster == 0x0003 && blink.frame == std::vector<std::uint8_t>({0x11, 0x00, 0x40, 0x00, 0x00}),
          "effect blink -> identify triggerEffect 0");
    // Nothing kept: the one frame is the Hue stop (an effect the hub did not start may be a Hue one; W4 tail, W6-T7c2).
    expect_mc(encode(c, "effect", str("stop_effect")), {0x20, 0x00, 0x00}, "effect stop_effect, nothing kept -> Hue stop");
    check(!encode(c, "effect", str("rainbow")).ok, "unknown effect refused");
    // effect_speed: one byte, v * 255 truncated, clamped to 0..1.
    expect_mc(encode(c, "effect_speed", real(0.5f)), {0x80, 0x00, 0x7F}, "effect_speed 0.5 = 80007f");
    expect_mc(encode(c, "effect_speed", real(0.3f)), {0x80, 0x00, 0x4C}, "effect_speed 0.3 = 80004c");
    expect_mc(encode(c, "effect_speed", num(1)), {0x80, 0x00, 0xFF}, "effect_speed 1 = 8000ff");
    expect_mc(encode(c, "effect_speed", num(3)), {0x80, 0x00, 0xFF}, "effect_speed 3 clamped");
    check(!encode(c, "effect_speed", str("fast")).ok, "effect_speed text refused");
    // effect_color: xy (gamma-corrected RGB -> xy, 4 decimals; u16 = v * 65535 truncated).
    expect_mc(encode(c, "effect_color", str("#ff0000")), {0x08, 0x00, 0x59, 0xB3, 0x9E, 0x4C},
              "effect_color #ff0000 = xy 0.7006 / 0.2993");
    expect_mc(encode(c, "effect_color", str("{\"x\":0.6,\"y\":0.3}")), {0x08, 0x00, 0x99, 0x99, 0xCC, 0x4C},
              "effect_color {x 0.6, y 0.3}");
    expect_mc(encode(c, "effect_color", str("{\"r\":255,\"g\":0,\"b\":0}")), {0x08, 0x00, 0x59, 0xB3, 0x9E, 0x4C},
              "effect_color {r, g, b}");
    check(!encode(c, "effect_color", str("red")).ok, "effect_color word refused");
    // With a Hue effect running (meta.state.effect) the effect is sent again in the new colour.
    g_kept_effect = "candle";
    expect_mc(encode(c, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), kept_ctx()),
              {0x28, 0x00, 0x99, 0x99, 0xCC, 0x4C, 0x01}, "effect_color re-sends the running candle");
    g_kept_effect = "blink";
    expect_mc(encode(c, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), kept_ctx()), {0x08, 0x00, 0x99, 0x99, 0xCC, 0x4C},
              "effect_color with an identify effect: colour only");
    // Fix round 1 (review I1): finish_effect / stop_effect stop a running Hue effect with the Hue stop (z2m
    // philips.ts:976-990 sends it for all four stop words); with an identify effect kept the identify stop
    // (nothing kept: the Hue stop, W6-T7c2). One frame per write: the one that stops what runs.
    g_kept_effect = "candle";
    expect_mc(encode(c, "effect", str("stop_effect"), kept_ctx()), {0x20, 0x00, 0x00}, "stop_effect with candle running = 200000");
    g_kept_effect = "sunrise";
    expect_mc(encode(c, "effect", str("finish_effect"), kept_ctx()), {0x20, 0x00, 0x00},
              "finish_effect with sunrise running = 200000");
    g_kept_effect = "blink";
    const Encoded id_stop = encode(c, "effect", str("stop_effect"), kept_ctx());
    check(id_stop.ok && id_stop.cluster == 0x0003 &&
          id_stop.frame == std::vector<std::uint8_t>({0x11, 0x00, 0x40, 0xFF, 0x00}),
          "stop_effect with blink running -> identify triggerEffect 0xFF");
    // Review M3: a light of a multi-light definition keeps its effect under its label (the Dymera's top light on
    // endpoint 11: effect_top).
    {
        const PreparedDefinition& dy = def_for("LCW004", nullptr, "046677585235");
        g_kept_effect_key = "effect_top";
        g_kept_effect = "candle";
        RuntimeContext& ctx = kept_ctx();
        ctx.tz_endpoint = 11;
        expect_mc(encode(dy, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), ctx), {0x28, 0x00, 0x99, 0x99, 0xCC, 0x4C, 0x01},
                  "Dymera top: effect_color re-sends the candle kept as effect_top");
        RuntimeContext& ctx2 = kept_ctx();
        ctx2.tz_endpoint = 11;
        expect_mc(encode(dy, "effect", str("stop_effect"), ctx2), {0x20, 0x00, 0x00}, "Dymera top: stop_effect stops its candle");
        RuntimeContext& ctx3 = kept_ctx();
        ctx3.tz_endpoint = 12;   // the bottom light runs nothing
        expect_mc(encode(dy, "effect_color", str("{\"x\":0.6,\"y\":0.3}"), ctx3), {0x08, 0x00, 0x99, 0x99, 0xCC, 0x4C},
                  "Dymera bottom: colour only");
        g_kept_effect_key = "effect";
    }
    g_kept_effect = nullptr;

    // gradient_scene: z2m's scene blob as is.
    expect_mc_hex(encode(g, "gradient_scene", str("blossom")), "50010400135000000039d553d2955ba5287a9f697e25fb802800",
                  "gradient_scene blossom");
    expect_mc_hex(encode(g, "gradient_scene", str("blood moon")), "500104001350000000202a6987c8599ee647ec632779c3142800",
                  "gradient_scene blood moon");
    expect_mc_hex(encode(g, "gradient_scene", str("crystalline")), "5001040013500000006ea96a92a85e58074e18543d9cf3332800",
                  "gradient_scene crystalline (last)");
    check(!encode(g, "gradient_scene", str("nope")).ok, "unknown scene refused");
    // gradient: encodeGradientColors(colors, {reverse: true}) (fade 4 unless a transition is given).
    expect_mc_hex(encode(g, "gradient", str("[\"#ff0000\",\"#00ff00\"]")), "500104000a20000000c153e741bf5c1000",
                  "gradient red, green");
    expect_mc_hex(encode(g, "gradient", str("[\"#ff0000\", \"#00ff00\", \"#0000ff\"]")),
                  "500104000d30000000f3620cc153e741bf5c1800", "gradient red, green, blue");
    {
        RuntimeContext& ctx = test_ctx();
        ctx.transition_ds = 10;
        expect_mc_hex(encode(g, "gradient", str("[\"#ff0000\",\"#00ff00\"]"), ctx), "50010a000a20000000c153e741bf5c1000",
                      "gradient with transition 1 s: fade 10");
    }
    check(!encode(g, "gradient", str("[]")).ok, "gradient [] refused");
    check(!encode(g, "gradient", str("[\"#000000\",\"#000000\",\"#000000\",\"#000000\",\"#000000\",\"#000000\","
                                    "\"#000000\",\"#000000\",\"#000000\",\"#000000\"]")).ok, "gradient of 10 refused");
    check(!encode(g, "gradient", str("#ff0000")).ok, "gradient not a list refused");
    // gradient_style: the kept gradient again with the style; nothing to send without one.
    g_kept_gradient = "[\"#ff0000\",\"#00ff00\"]";
    expect_mc_hex(encode(g, "gradient_style", str("mirrored"), kept_ctx()), "500104000a20040000c153e741bf5c1000",
                  "gradient_style mirrored re-sends the gradient");
    g_kept_gradient = nullptr;
    check(!encode(g, "gradient_style", str("mirrored"), kept_ctx()).ok, "gradient_style without a gradient sends nothing");
    // gradient_scale / gradient_offset: 5.3 fixed point, the other field at z2m's default.
    expect_mc(encode(g, "gradient_scale", num(2)), {0x40, 0x00, 0x10, 0x00}, "gradient_scale 2 = 40001000");
    expect_mc(encode(g, "gradient_scale", real(0.125f)), {0x40, 0x00, 0x01, 0x00}, "gradient_scale 0.125");
    expect_mc(encode(g, "gradient_offset", real(1.5f)), {0x40, 0x00, 0x08, 0x0C}, "gradient_offset 1.5 = 4000080c");
    expect_mc(encode(g, "gradient_scale", num(40)), {0x40, 0x00, 0xFF, 0x00}, "gradient_scale clamped at 255 / 8");
}

// ── manuSpecificPhilips2Fz ──────────────────────────────────────────
void w4_decode() {
    std::printf("w4: 0xFC03 state decode\n");
    check(cluster_name(0xFC03, 0x100B, true) && std::strcmp(cluster_name(0xFC03, 0x100B, true), "manuSpecificPhilips2") == 0,
          "0xFC03 + Signify code = manuSpecificPhilips2");
    check(cluster_name_denotes(0xFC03, "manuSpecificPhilips2"), "unlabelled 0xFC03 reaches the Philips decoder");
    const PreparedDefinition& g = def_for("LCX004", nullptr, "929002994901");
    // flags 0x01E0: effectType candle, gradientColors (2, mirrored: red, blue), effectSpeed 128, params 0x10 / 0x04.
    const DispatchResult r = dispatch(g, state_report(hex("e00101" "0a20040000" "41bf5c" "f3620c" "80" "1004")));
    check(r_str(r, "effect", "candle"), "effect candle");
    check(r_float(r, "effect_speed", 128.0 / 255.0), "effect_speed 128 / 255");
    check(r_str(r, "gradient", "\x1D[\"#ff0000\",\"#0000ff\"]"), "gradient as JSON list (z2m: not reversed)");
    check(r_str(r, "gradient_style", "mirrored"), "gradient_style mirrored");
    check(r_float(r, "gradient_scale", 2.0), "gradient_scale 2");
    check(r_float(r, "gradient_offset", 0.5), "gradient_offset 0.5");
    // onOff, brightness, xy, effect 0 (ab00 = flags 0x00AB: + fade, + speed) -> none.
    const DispatchResult n = dispatch(g, state_report(hex("ab00" "01" "fe" "11223344" "00" "ff")));
    check(r_str(n, "effect", "none"), "effect 0 = none");
    check(r_float(n, "effect_speed", 1.0), "effect_speed 255 = 1");
    check(r_str(dispatch(g, state_report(hex("2000" "05"))), "effect", "unknown_0x5"), "unknown effect type");
    // A blob shorter than its flags: nothing (z2m's DataView throws).
    check(dispatch(g, state_report(hex("a000" "01"))).merged.find("effect") == nullptr, "truncated blob publishes nothing");
    // Review M4: each decode's gradient text is its own dispatch's (ctx arena), not one buffer the next decode
    // overwrites: the first result still reads red, blue after a second report (blue, red).
    const DispatchResult r2 = dispatch(g, state_report(hex("0001" "0a20000000" "f3620c" "41bf5c")));
    check(r_str(r2, "gradient", "\x1D[\"#0000ff\",\"#ff0000\"]"), "second gradient");
    check(r_str(r, "gradient", "\x1D[\"#ff0000\",\"#0000ff\"]"), "first gradient unchanged by the second decode");
    // Review M6: a colour count past the blob publishes nothing.
    check(dispatch(g, state_report(hex("0001" "0af0000000" "41bf5c"))).merged.find("gradient") == nullptr,
          "gradient count past the blob publishes nothing");
}

}  // namespace

int main() {
    w4_rows();
    w4_no_hue_effect();
    w4_wire();
    w4_decode();
    if (g_failures) { std::printf("%d failure(s)\n", g_failures); return 1; }
    std::printf("all w4 checks passed\n");
    return 0;
}
