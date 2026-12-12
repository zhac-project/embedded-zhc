// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0505B RGB+CCT light (z2m TS0505B_1, zigbeeModel TS0505B).
// z2m tuyaLight({colorTemp: {range: [153, 500]}, color: true}): light with
// color_temp 153-500 and color_xy, Tuya's 0xF000 brightness reports, effect,
// do_not_disturb and color_power_on_behavior; tuyaLight turns
// power_on_behavior off. color_mode as z2m's fz.color_colortemp publishes it
// (z2m has no expose for it; listed so the hub shows it). For eight
// manufacturers z2m sets moveToLevelWithOnOffDisable ("moveToLevelWithOnOff
// seems to be broken, leading to the light randomly switching off for levels
// lower than some threshold"): their brightness goes out as moveToLevel —
// second definition.
// applyRedFix (z2m meta + tuyaLight color default: xy 0.701 / 0.299 goes out as
// 0.7006 / 0.2993), configure as z2m's tuyaLight without configureReporting: no
// binds, no reporting, light.ts reads colorCapabilities and colorTempPhysicalMin / Max.
// The TS0505B_1 transition workaround (tzLocal.TS0505B_1_transitionFixesOnOffBrightness: a write without
// `transition` goes out with 0.1 s, OFF alone as plain Off) is kTzTransitionFix below; the state read after the fade
// is a hub-cannot. Not ported: the colorCapabilities cache, power source "when unknown".
// z2m-source: tuya.ts #TS0505B_1 (v26.105.0).
//
// Skydance WZ5_dim_2 (TS0505B _TZB210_3zfp8mki, z2m v26.139.0, at the end):
// tuyaLight({colorTemp [153, 500], color {modes [hs]}}) with toZigbee
// [tz.on_off, tzLocal.led_control]. The controller has separate colour and
// white channels and genLevelCtrl only drives the white one, so led_control
// keeps a colour mode: color_temp switches to white (moveToColorTemp),
// a colour to colour (Tuya 0xE1 tuyaMoveToHueAndSaturationBrightness2: hue
// u16 degrees, saturation u16 0..1000, brightness u16 0..1000); brightness
// goes out as moveToLevel in white mode, as 0xE1 with the last colour in
// colour mode. Mode, hue, saturation and brightness are what the hub last
// sent, kept in DeviceRuntimeState::scratch[0..5] (lost on restart: white
// mode, hue 0, saturation 100, brightness 254 then, upstream's defaults).
// tuyaRgbMode {enable} (lightingColorCtrl 0xF0) goes out as the frame before a command that
// changes the mode (z2m: colorMode !== meta.state.color_mode; a device with no kept mode counts
// as changing, so even the first brightness write sends {0}): the main frame is the command
// itself, the switch is tz_frames_before = 1. The kept mode is scratch[0], else the hub's
// color_mode (the shadow) after a restart. Gaps: the device's own reports do not
// move the remembered mode / colour (z2m reads its state), and upstream's
// transtime 0.1 is 0 on the wire as here. The colour is exposed as hue + saturation (z2m
// `color` composite, modes [hs]; 0..254 as kFzColor publishes them); hue / saturation, color_hs, color_hex and
// color (rgb() / hex) take the colour path (0xE1, the other axis from the kept colour). A brightness and a colour key in
// one message, in either order, are one 0xE1 carrying both with at most one tuyaRgbMode {1} before it (z2m's one
// convertSet): the converter that sees the first of the two takes the other from ctx.tz_message and marks it consumed
// (tz_consumed); a colour that does not read is not the message's colour. The other colour keys
// fall to the generic kTzColor, which also gives the hub's colour card its write access.
// Configure as z2m's tuyaLight without configureReporting: no binds, no reporting, light.ts reads (kConfigReadLightColor);
// the colorCapabilities cache write of its configure is host bookkeeping.
#include <cstdlib>
#include <cstring>
#include <strings.h>   // strcasecmp
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"   // tuyaLight extras
#include "definitions/tuya/light_rows.hpp"
#include "zhc/color_hex.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_9b1ea8054350;
// z2m tzLocal.TS0505B_1_transitionFixesOnOffBrightness (tuya.ts:1514), first in the definition's toZigbee and wrapping
// tz.light_onoff_brightness (keys state, brightness, brightness_percent): this bulb treats a transition of 0 as 1 s, so
// when the transition is 0 or missing,
//   - state OFF (message.state is the string "off"): the transition is erased, a plain Off (the message becomes {state: OFF});
//   - anything else: the write goes out as if the message had transition 0.1 s (transtime 1).
// A transition above 0 is the sender's and stays. Colour converters are not wrapped there, and not here.
// Not ported: the state read it schedules after the fade (setTimeout(transition + 0.1 s) of tz.on_off.convertGet; the hub
// has no per-command delayed read), so a light that switched itself off at the end of an earlier fade is not noticed.
//
// A wildcard converter that always declines: dispatch_to_zigbee runs a converter's fn before it picks one, and the
// context is the sender's for this one key (zhac_tz builds a fresh RuntimeContext per key), so what it sets in
// ctx.transition_ds is what the real converter below reads. The writer lookups (light_state_writer / light_level_writer /
// light_fade_writer) skip a converter without a key, so a state + brightness message still goes out as one frame.
bool tz_ts0505b1_transition(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                            RuntimeContext& ctx, std::span<std::uint8_t>, std::size_t& out_size) {
    out_size = 0;
    if (key != "state" && key != "brightness" && key != "brightness_percent") return false;
    if (transition_time(ctx) != 0) return false;
    const Value* st = key == "state" ? &input : nullptr;
    for (std::uint8_t i = 0; !st && ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i)
        if (ctx.tz_message[i].key && std::strcmp(ctx.tz_message[i].key, "state") == 0) st = &ctx.tz_message[i].value;
    // z2m: a string, lower-cased, equal to "off"; the hub also sends the booleans and numbers it takes for off.
    bool off = false;
    if (st && st->type == ValueType::StringRef && st->str) off = strcasecmp(st->str, "off") == 0;
    else if (st && st->type == ValueType::Bool) off = !st->b;
    else if (st && st->type == ValueType::Uint) off = st->u == 0;
    else if (st && st->type == ValueType::Int) off = st->i == 0;
    ctx.transition_ds = off ? kTransitionUnset : std::uint16_t{1};
    return false;
}
constexpr TzConverter kTzTransitionFix{
    .key = nullptr, .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04,
    .fn = &tz_ts0505b1_transition, .user_config = nullptr };

// tuyaLight with colour (applyRedFix); the twin sends brightness as moveToLevel.
const TzConverter* const kTz[] = {
    &kTzTransitionFix,
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
const TzConverter* const kTzMoveToLevel[] = {
    &kTzTransitionFix,
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightnessMoveToLevel,
    &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
constexpr const char* kModels[] = { "TS0505B" };
constexpr const char* kManusMoveToLevel[] = {
    "_TZB210_uoiqhjqe", "_TZB210_417ikxay", "_TZB210_qzsxaqqe",
    "_TZB210_u3ri0968", "_TZB210_rs0ufzwg", "_TZ3210_mja6r5ix",
    "_TZB210_yatkpuha",     // MiBoxer E3-ZR (z2m v26.133.0, #13627)
    "_TZB210_wy1pyu1q" };   // MiBoxer E3-ZR (z2m v26.139.0, z2m#33830)

// do_not_disturb / color_power_on_behavior: settings the light never reports.
// StateSet as z2m (its convertSet hands the value back as state), so the hub
// shows what was set last.
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorTemp153_500,
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    // Which of the above the light shows: hs / xy / color_temp (kFzColor).
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};

// z2m TS0505B_1 white labels.
constexpr WhiteLabel kWhiteLabels[] = {
    {"Mercator Ikuü", "SMD4106W-RGB-ZB"},
    {"Tuya", "A5C-21F7-01"},
    {"Mercator Ikuü", "S9E27LED9W-RGB-Z"},
    {"Hatsy", "SDL-312Z"},
    {"Aldi", "L122CB63H11A9.0W"},
    {"Lidl", "14153706L"},
    {"Zemismart", "LXZB-ZB-09A"},
    {"Feconn", "FE-GU10-5W"},
    {"Nedis", "ZBLC1E14"},
    {"Emos", "GoSmart ZQZ516R"},
    {"Emos", "GoSmart ZQZ322R"},
    {"Aldi", "L122FF63H11A5.0W"},
    {"Aldi", "L122AA63H11A6.5W"},
    {"Aldi", "C422AC11D41H140.0W"},
    {"Aldi", "C422AC14D41H140.0W"},
    {"Lidl", "14156506L"},
    {"Lidl", "HG08010"},
    {"Lidl", "HG08008"},
    {"Lidl", "14158704L"},
    {"Lidl", "14158804L"},
    {"Lidl", "HG07834A/HG09155A/HG08131A"},
    {"Lidl", "HG07834B/HG09155B/HG08131B"},
    {"Lidl", "HG07834B"},
    {"Lidl", "HG08131C"},
    {"Lidl", "HG07834C/HG09155C/HG08131C"},
    {"Lidl", "HG08383B"},
    {"Lidl", "HG08383A"},
    {"Garza Smart", "Garza-Standard-A60"},
    {"UR Lighting", "TH008L10RGBCCT"},
    {"Lidl", "HG08007"},
    {"Lidl", "399629_2110"},
    {"Nous", "P3Z"},
    {"Nous", "P4Z"},
    {"Nous", "P8Z"},
    {"Moes", "ZLD-RCW_1"},
    {"Moes", "ZB-TD5-RCW-GU10"},
    {"Moes", "ZB-TDA9-RCW-E27-MS"},
    {"Moes", "ZB-TDA14-RCW-E27-MS"},
    {"Moes", "ZB-LZD10-RCW"},
    {"Moes", "ZB-TDC6-RCW-E14"},
    {"Moes", "ZB-TDD6-RCW-4"},
    {"Moes", "ZB-TD6-RCW-GX53-MS"},
    {"MiBoxer", "E3-ZR"},
    {"MiBoxer", "SZ5"},
    {"MiBoxer", "FUT037Z+"},
    {"MiBoxer", "FUT039Z"},
    {"MiBoxer", "FUT066Z"},
    {"MiBoxer", "FUT068ZR"},
    {"MiBoxer", "FUT103ZR"},
    {"MiBoxer", "FUT105ZR"},
    {"MiBoxer", "FUT106ZR"},
    {"Tuya", "TS0505B_1_1"},
    {"MiBoxer", "FUTC11ZR"},
    {"TechToy", "_TZ3210_iw0zkcu8"},
    {"LUUMR", "10010128"},
    {"ECODO", "BU-GU10-Zigbee"},
    {"KOJIMA", "GX53-RGB-WW-CW-7W-ZGB"},
    {"Ledisons", "LDN22-RGBWW5"},
    {"ECODO", "PSL-24V/RGBCW/ECD"},
};
}  // namespace

// z2m TS0505B_1 = tuyaLight without configureReporting: no binds, no reporting; light.ts configure reads
// colorCapabilities and colorTempPhysicalMin / Max.
extern const PreparedDefinition kDefTS0505B{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0505B_1",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

static constexpr const auto& kWL_kDefTS0505B_moveToLevel = ::zhc::tuya::z2m_white_labels::kTS0505B_1;
extern const PreparedDefinition kDefTS0505B_moveToLevel{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusMoveToLevel,
    .manufacturer_names_count=sizeof(kManusMoveToLevel)/sizeof(kManusMoveToLevel[0]),
    .model="TS0505B_1",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefTS0505B_moveToLevel, .white_labels_count=sizeof(kWL_kDefTS0505B_moveToLevel)/sizeof(kWL_kDefTS0505B_moveToLevel[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzMoveToLevel,.to_zigbee_count=sizeof(kTzMoveToLevel)/sizeof(kTzMoveToLevel[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

// ── Skydance WZ5_dim_2 ──────────────────────────────────────────────────────
namespace {
constexpr std::uint8_t kWzWhite = 1, kWzColour = 2;
struct WzMem {   // scratch[0..5]
    std::uint8_t  mode = 0;       // 0 unknown (= white), kWzWhite, kWzColour
    std::uint16_t hue = 0;        // degrees
    std::uint8_t  sat = 100;      // percent
    std::uint8_t  bri = 254;
};
WzMem wz_load(RuntimeContext& ctx) {
    WzMem m{};
    if (const auto* st = ctx.device_state()) {
        const auto& b = st->scratch;
        m.mode = b[0];
        if (b[4] & 1) { m.hue = static_cast<std::uint16_t>(b[1] | (b[2] << 8)); m.sat = b[3]; }
        if (b[4] & 2) m.bri = b[5];
    }
    // After a restart the mode comes from the hub's state (z2m: meta.state.color_mode), else it is unknown.
    if (m.mode == 0) {
        const int i = ctx.state_index("color_mode", ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0]));
        m.mode = i == 2 ? kWzWhite : i >= 0 ? kWzColour : std::uint8_t{0};
    }
    return m;
}
void wz_store(RuntimeContext& ctx, const WzMem& m, bool colour, bool bri) {
    auto* st = ctx.device_state();
    if (!st) return;
    auto& b = st->scratch;
    b[0] = m.mode;
    if (colour) { b[1] = m.hue & 0xFF; b[2] = m.hue >> 8; b[3] = m.sat; b[4] |= 1; }
    if (bri) { b[5] = m.bri; b[4] |= 2; }
}
bool wz_number(const Value& v, double& out) {
    if      (v.type == ValueType::Int)   out = static_cast<double>(v.i);
    else if (v.type == ValueType::Uint)  out = static_cast<double>(v.u);
    else if (v.type == ValueType::Float) out = v.f;
    else return false;
    return out == out;   // not NaN
}
bool wz_header(std::span<std::uint8_t> out, std::uint8_t cmd, std::size_t payload, std::size_t& out_size) {
    if (out.size() < 3 + payload) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = cmd;   // cluster-specific, client to server; tsn patched by the sender
    out_size = 3 + payload;
    return true;
}
void wz_put16(std::span<std::uint8_t> out, std::size_t at, std::uint16_t v) {
    out[at] = static_cast<std::uint8_t>(v & 0xFF);
    out[at + 1] = static_cast<std::uint8_t>(v >> 8);
}
// lightingColorCtrl tuyaRgbMode (0xF0) {enable}: 1 colour, 0 white (z2m led_control, tuya.ts:1142-1150), the frame before a command in a new mode.
bool wz_rgb_mode(std::span<std::uint8_t> out, std::size_t& out_size, std::uint8_t enable) {
    if (!wz_header(out, 0xF0, 1, out_size)) return false;
    out[3] = enable;
    return true;
}
// 0xE1: hue, saturation 0..1000, brightness 0..1000 (utils.mapNumberRange, rounded).
bool wz_colour_frame(const WzMem& m, std::span<std::uint8_t> out, std::size_t& out_size) {
    if (!wz_header(out, 0xE1, 6, out_size)) return false;
    wz_put16(out, 3, m.hue);
    wz_put16(out, 5, static_cast<std::uint16_t>(m.sat * 10));
    wz_put16(out, 7, static_cast<std::uint16_t>((m.bri * 1000 + 127) / 254));
    return true;
}
// "h,s": hue 0..360, saturation 0..100.
bool wz_parse_hs(const char* s, float& h, float& sat) {
    if (!s) return false;
    char* end = nullptr;
    h = std::strtof(s, &end);
    if (end == s || *end != ',') return false;
    const char* p = end + 1;
    sat = std::strtof(p, &end);
    if (end == p || *end != '\0') return false;
    return h >= 0.0f && h <= 360.0f && sat >= 0.0f && sat <= 100.0f;
}

// The colour a colour key carries, as hue degrees and saturation percent (hue / saturation alone keep the other half of the kept colour).
// False for a key that is no colour key and for a value that does not read.
bool wz_colour_of(std::string_view key, const Value& in, const WzMem& m, float& h, float& sat) {
    if (key == "hue" || key == "saturation") {
        // 0..254 as kFzColor publishes them; the other axis is the kept one (z2m `color` {hue} / {saturation} with the state's other half).
        double v = 0;
        if (!wz_number(in, v) || v < 0 || v > 254) return false;
        h = static_cast<float>(m.hue);
        sat = static_cast<float>(m.sat);
        if (key == "hue") h = static_cast<float>(std::floor(v * 360.0 / 254.0 + 0.5));
        else sat = static_cast<float>(std::floor(v * 100.0 / 254.0 + 0.5));
        return true;
    }
    if (key == "color_hs") return in.type == ValueType::StringRef && wz_parse_hs(in.str, h, sat);
    if (key == "color_hex" || key == "color") {
        // `color` also takes "rgb(r, g, b)" and a bare "rrggbb" (readable colour values).
        ::zhc::color::Rgb rgb{};
        if (in.type != ValueType::StringRef) return false;
        if (!(key == "color" ? ::zhc::color::parse_color(in.str, rgb) : ::zhc::color::parse_hex(in.str, rgb))) return false;
        if (rgb.r == 0 && rgb.g == 0 && rgb.b == 0) return false;   // black has no colour
        double hue = 0, sat01 = 0;
        ::zhc::color::rgb_to_hs(rgb, hue, sat01);
        h = static_cast<float>(hue);
        sat = static_cast<float>(sat01 * 100.0);
        return true;
    }
    return false;
}
// z2m led_control is one convertSet per message: a brightness and a colour in the same message are one 0xE1 carrying both, whatever the
// order of the keys. The message entry (index) of the first colour key that reads, -1 when there is none; reads, does not consume.
int wz_message_colour(const RuntimeContext& ctx, const WzMem& m, float& h, float& sat) {
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i)
        if (ctx.tz_message[i].key && wz_colour_of(ctx.tz_message[i].key, ctx.tz_message[i].value, m, h, sat)) return i;
    return -1;
}
std::uint8_t wz_level_of(double v) { return static_cast<std::uint8_t>(v < 0 ? 0 : v > 254 ? 254 : v + 0.5); }

// White mode: brightness -> genLevelCtrl moveToLevel. Colour mode, or a colour in the same message: not claimed (tz_wz_colour).
bool tz_wz_level(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                 RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (ctx.tz_frame == 1) {   // the switch to white, before the level: a lightingColorCtrl frame from the genLevelCtrl converter
        ctx.tz_cluster_override = 0x0300;
        return wz_rgb_mode(out, out_size, 0);
    }
    WzMem m = wz_load(ctx);
    if (m.mode == kWzColour) return false;
    float h = 0, sat = 0;
    if (wz_message_colour(ctx, m, h, sat) >= 0) return false;
    double v = 0;
    if (!wz_number(in, v)) return false;
    m.bri = wz_level_of(v);
    if (!wz_header(out, 0x00, 5, out_size)) return false;
    out[3] = m.bri;
    out[4] = 0x00; out[5] = 0x00;   // transtime
    out[6] = 0x00; out[7] = 0x00;   // optionsMask, optionsOverride
    if (ctx.tz_frame == 0) ctx.tz_frames_before = m.mode == kWzWhite ? 0 : 1;
    m.mode = kWzWhite;
    wz_store(ctx, m, false, true);
    return true;
}

// color_temp (-> white), hue / saturation / color_hs / color_hex / color (-> colour), brightness in colour mode or with a colour in the message.
bool tz_wz_colour(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (ctx.tz_frame == 1) {   // the mode switch before the main frame: white for color_temp, colour for the colour keys and their brightness
        if (key != "color_temp" && key != "brightness" && key != "hue" && key != "saturation" && key != "color_hs" && key != "color_hex" && key != "color")
            return false;
        return wz_rgb_mode(out, out_size, key == "color_temp" ? 0 : 1);
    }
    WzMem m = wz_load(ctx);
    if (key == "color_temp") {
        double v = 0;
        if (!wz_number(in, v) || v < 0 || v > 0xFFFF) return false;
        if (!wz_header(out, 0x0A, 6, out_size)) return false;   // moveToColorTemp
        wz_put16(out, 3, static_cast<std::uint16_t>(v + 0.5));
        out[5] = 0x00; out[6] = 0x00; out[7] = 0x00; out[8] = 0x00;
        if (ctx.tz_frame == 0) ctx.tz_frames_before = m.mode == kWzWhite ? 0 : 1;
        m.mode = kWzWhite;
        wz_store(ctx, m, false, false);
        return true;
    }
    float h = 0, sat = 0;
    bool colour = false;   // the 0xE1 carries a colour of the message (else only the kept one with a new brightness)
    bool bri = false;      // ... and a brightness of the message (else the kept one)
    if (key == "brightness") {
        double v = 0;
        if (!wz_number(in, v)) return false;
        const int at = wz_message_colour(ctx, m, h, sat);   // brightness first: the colour is a later key of the message, take it with this frame
        if (at < 0 && m.mode != kWzColour) return false;
        m.bri = wz_level_of(v);
        bri = true;
        if (at >= 0) {
            ctx.tz_consumed |= std::uint32_t{1} << at;
            colour = true;
        }
    } else {
        if (!wz_colour_of(key, in, m, h, sat)) return false;
        colour = true;
        // colour first: a brightness that reads, later in the message, is this frame's brightness
        for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i) {
            double v = 0;
            if (ctx.tz_message[i].key && std::strcmp(ctx.tz_message[i].key, "brightness") == 0 && wz_number(ctx.tz_message[i].value, v)) {
                ctx.tz_consumed |= std::uint32_t{1} << i;
                m.bri = wz_level_of(v);
                bri = true;
                break;
            }
        }
    }
    if (colour) {
        m.hue = static_cast<std::uint16_t>(h);              // whole degrees, as the u16 wire field
        m.sat = static_cast<std::uint8_t>(sat + 0.5f);
    }
    if (ctx.tz_frame == 0) ctx.tz_frames_before = m.mode == kWzColour ? 0 : 1;
    m.mode = kWzColour;
    if (!wz_colour_frame(m, out, out_size)) return false;
    wz_store(ctx, m, colour, bri);
    return true;
}

constexpr TzConverter kTzWzLevel{
    .key = "brightness", .cluster = "genLevelCtrl", .cluster_id = 0x0008,
    .command_id = 0x00, .fn = &tz_wz_level, .user_config = nullptr };
constexpr TzConverter kTzWzColour{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0xE1, .fn = &tz_wz_colour, .user_config = nullptr };
const TzConverter* const kTzWz[] = {
    &::zhc::generic::kTzOnOff, &kTzWzLevel, &kTzWzColour, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
constexpr Expose kExposesWz[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorTemp153_500,
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};
constexpr const char* kManusWz[] = { "_TZB210_3zfp8mki" };
}  // namespace

extern const PreparedDefinition kDef_WZ5_dim_2{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusWz,.manufacturer_names_count=sizeof(kManusWz)/sizeof(kManusWz[0]),
    .model="WZ5_dim_2",.vendor="Skydance",
    .meta=nullptr,.exposes=kExposesWz,.exposes_count=sizeof(kExposesWz)/sizeof(kExposesWz[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzWz,.to_zigbee_count=sizeof(kTzWz)/sizeof(kTzWz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
