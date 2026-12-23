// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: the two z2m Tuya lights driven by tuya.tz.led_control / tuya.fz.led_controller (W3-T3; before,
// they fell to the bare TS0505B / TS0505A and neutered stubs):
//   14149505L/14149506L_2  TS0505B _TZ3210_iystcadi (Lidl Livarno Lux light bar), meta tuyaColorTempInMireds,
//                          tuyaLight({colorTemp [153, 500], color {modes [hs], applyRedFix}})
//   TS0505A_led            TS0505A _TZ3000_sosdczdl, tuyaLight({colorTemp [153, 500]}) — no colour exposed
// toZigbee [tz.on_off, tuya.tz.led_control, …tuyaLight]: led_control takes brightness / color / color_temp.
//   color_temp   tuyaRgbMode {0}, moveToColorTemp {mireds with tuyaColorTempInMireds, else
//                mapNumberRange(v, 500, 154, 0, 254)}, moveToLevel {kept brightness}
//   colour       tuyaRgbMode {1}, tuyaMoveToHueAndSaturationBrightness (0x06) {hue 0..254, saturation 0..254,
//                transtime u16 0, brightness: the kept one, else 100}; hue / saturation not given = the light's
//                (state), else 100
//   brightness   in color_temp mode (state color_mode): moveToLevel {level, 0, options 0}; otherwise the colour
//                command above
//   brightness   with color_temp in the same message: the color_temp branch with the message's color_temp and
//                this level (one frame set for both keys)
// Several frames per write (W6-T1, RuntimeContext::tz_frame): the main frame is the colour-temperature / colour
// command, the tuyaRgbMode switch goes before it and the color_temp branch's moveToLevel after it. A sender that
// sends one frame per write sends the main command alone.
// Kept state (z2m globalStore brightness + meta.state color_mode / color, which led_control returns after each
// write): the mode, hue, saturation and brightness this converter last sent, or the device last reported
// (tuyaRgbMode, colorMode, currentHue / currentSaturation, tuyaBrightness), live in DeviceRuntimeState::scratch
// [0..4] (as the Skydance WZ5_dim_2 port, TS0505B.cpp); what scratch lacks (after a hub restart) comes from the
// hub shadow (ctx.state_text), else hue / saturation / brightness 100 as z2m. A kept brightness 0 reads as 100
// (z2m `|| 100`); an xy write keeps mode colour; a genLevelCtrl currentLevel report refreshes the kept
// brightness (W6-T7c2, W3-T3 M1 / M3 / M2).
// Deviations from z2m (W3-T3 rulings): a brightness write in colour mode carries the new level (z2m re-sends the
// kept one: it reads `value` only from an object); an unknown mode (fresh pairing, nothing kept) counts as white,
// so a first dim is moveToLevel and never the colour command (z2m falls to the colour command with hue /
// saturation 100). W6-T7c2: a genLevelCtrl currentLevel report refreshes the kept brightness (z2m's globalStore
// ignores reports); a kept hue / saturation 0 stays 0 (z2m `|| 100` turns it into 100); an xy write keeps the
// hue / saturation of the xy colour by z2m's own xy -> hs (ColorXY.toHSV, W6-T7c2 fix round 2; z2m never sends xy
// on these lights: its `color` {x, y} maps to the kept h / s).
// The keys the converter does not take (color_xy, color_x / color_y) fall to the generic colour writer, which
// also makes the hub's colour card writable, as on Skydance WZ5_dim_2.
// fromZigbee [fz.on_off, tuya.fz.led_controller, fz.brightness, …tuyaLight]: led_controller decodes
// lightingColorCtrl tuyaRgbMode (0xF000: 1 → color_mode hs, else color_temp) and tuyaBrightness (0xF001 →
// brightness); colorTemperature / hue / saturation are fz.color_colortemp's (kFzColor).
// Configure as z2m: no binds / reporting, light.ts configure reads (colorCapabilities, colorTempPhysicalMin /
// Max).
// Task 29: TYZS1L (tuya.ts:8698, zigbeeModel TS0503A, "Led strip controller HSB"; the xy TS0503A is pinned to _TZ3000_obacbukl): tuyaLight() +
// fz [on_off, led_controller], tz [led_controller, ignore_transition, ignore_rate] (lib/tuya.ts:3785-3822). Exposes state, brightness,
// effect (six), do_not_disturb. `state` is led_controller's, not light_onoff_brightness': ON (and TOGGLE, any word but "off") =
// moveToLevelWithOnOff {255, 0}, OFF = offWithEffect {1, 1}; `color` {h, s} = moveToHue then moveToSaturation, hue 0..360 and saturation
// 0..100 mapped to 0..254, transtime 0 (the hub's key is `color_hs` "h,s"; z2m exposes no colour). brightness / brightness_move / brightness_step /
// effect / do_not_disturb are m.light's and tuyaLight's; a brightness in a message whose state is off sends `off` (z2m: light_onoff_brightness). configure: light.ts' colour reads (no bind, no report, no magic packet).
// z2m-source: lidl.ts #14149505L/14149506L_2; tuya.ts #TS0505A_led, #TYZS1L; tuya.ts (lib) led_control, led_controller
#include <cmath>
#include <cstdlib>
#include <cstring>
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kTzColorRedFix
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "zhc/color_hex.hpp"
#include "zhc/runtime/dispatch.hpp"
namespace zhc::devices::tuya {
namespace {
using namespace ::zhc::generic;

struct LedControlCfg { bool mireds; };   // meta.tuyaColorTempInMireds
constexpr LedControlCfg kMireds{true}, kMapped{false};

bool led_header(std::span<std::uint8_t> out, std::uint8_t cmd, std::size_t payload, std::size_t& out_size) {
    if (out.size() < 3 + payload) return false;
    out[0] = 0x11; out[1] = 0x00; out[2] = cmd;   // cluster-specific, client to server; tsn patched by the sender
    out_size = 3 + payload;
    return true;
}
bool number_of(const Value& v, double& out) {
    if      (v.type == ValueType::Uint)  out = static_cast<double>(v.u);
    else if (v.type == ValueType::Int)   out = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) out = v.f;
    else return false;
    return out == out;   // not NaN
}
std::uint8_t to_u8(double v) { return static_cast<std::uint8_t>(v < 0 ? 0 : v > 254 ? 254 : std::floor(v + 0.5)); }
// A number the light was last given / reported (hub shadow), else `fallback` (z2m `|| 100`).
std::uint8_t kept_u8(const RuntimeContext& ctx, const char* key, std::uint8_t fallback) {
    char b[24];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof b)) return fallback;
    b[sizeof b - 1] = '\0';
    char* end = nullptr;
    const double v = std::strtod(b, &end);
    if (end == b || v <= 0) return fallback;
    return to_u8(v);
}
// scratch[0..4]: mode, hue, saturation, brightness, have-bits.
constexpr std::uint8_t kModeUnknown = 0, kModeWhite = 1, kModeColour = 2;
constexpr std::uint8_t kHaveHue = 1, kHaveSat = 2, kHaveBri = 4;
struct LedMem { std::uint8_t mode = kModeUnknown, hue = 100, sat = 100, bri = 100; };
LedMem led_load(RuntimeContext& ctx) {
    LedMem m{};
    std::uint8_t have = 0;
    if (const auto* st = ctx.device_state()) {
        const auto& b = st->scratch;
        m.mode = b[0] <= kModeColour ? b[0] : kModeUnknown;
        have = b[4];
        if (have & kHaveHue) m.hue = b[1];
        if (have & kHaveSat) m.sat = b[2];
        if (have & kHaveBri) m.bri = b[3];
    }
    if (m.mode == kModeUnknown) {
        const int i = ctx.state_index("color_mode", kColorModes, sizeof(kColorModes) / sizeof(kColorModes[0]));
        m.mode = i == 2 ? kModeWhite : i >= 0 ? kModeColour : kModeUnknown;
    }
    if (!(have & kHaveHue)) m.hue = kept_u8(ctx, "hue", 100);
    if (!(have & kHaveSat)) m.sat = kept_u8(ctx, "saturation", 100);
    if (!(have & kHaveBri)) m.bri = kept_u8(ctx, "brightness", 100);
    if (m.bri == 0) m.bri = 100;   // z2m `globalStore brightness || 100` (W3-T3 M1)
    return m;
}
// Keep `m` (mode always; hue / saturation / brightness by `bits`).
void led_store(RuntimeContext& ctx, const LedMem& m, std::uint8_t bits) {
    auto* st = ctx.device_state();
    if (!st) return;
    auto& b = st->scratch;
    if (m.mode != kModeUnknown) b[0] = m.mode;
    if (bits & kHaveHue) b[1] = m.hue;
    if (bits & kHaveSat) b[2] = m.sat;
    if (bits & kHaveBri) b[3] = m.bri;
    b[4] = static_cast<std::uint8_t>(b[4] | bits);
}
// 0x06 tuyaMoveToHueAndSaturationBrightness: hue u8, saturation u8, transtime u16, brightness u8.
bool hs_brightness(std::span<std::uint8_t> out, std::size_t& out_size, std::uint8_t hue, std::uint8_t sat,
                   std::uint8_t bri) {
    if (!led_header(out, 0x06, 5, out_size)) return false;
    out[3] = hue; out[4] = sat; out[5] = 0x00; out[6] = 0x00; out[7] = bri;
    return true;
}

// brightness in white (color_temp) or unknown mode: genLevelCtrl moveToLevel {level, transtime 0, optionsMask 0,
// optionsOverride 0}. Colour mode: not claimed (the colour converter below sends it).
bool tz_led_level(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    LedMem m = led_load(ctx);
    // With color_temp in the message the colour converter sends the color_temp set (z2m's second branch).
    if (m.mode == kModeColour || !number_of(in, v) || tz_take(ctx, "color_temp")) return false;
    if (!led_header(out, 0x00, 5, out_size)) return false;
    m.bri = to_u8(v);
    out[3] = m.bri;
    out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
    led_store(ctx, m, kHaveBri);
    return true;
}

// lightingColorCtrl tuyaRgbMode (0xF0) {enable}: 1 colour, 0 white.
bool rgb_mode(std::span<std::uint8_t> out, std::size_t& out_size, std::uint8_t enable) {
    if (!led_header(out, 0xF0, 1, out_size)) return false;
    out[3] = enable;
    return true;
}
// genLevelCtrl moveToLevel {level, transtime 0, optionsMask 0, optionsOverride 0}.
bool move_to_level(std::span<std::uint8_t> out, std::size_t& out_size, std::uint8_t level) {
    if (!led_header(out, 0x00, 5, out_size)) return false;
    out[3] = level;
    out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
    return true;
}

bool tz_led_colour(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const auto* cfg = static_cast<const LedControlCfg*>(self.user_config);
    // color_temp, or brightness with color_temp in the message: tuyaRgbMode {0}, moveToColorTemp, moveToLevel
    // {the brightness given, else the kept one}.
    const Value* ct_in = key == "color_temp" ? &in : key == "brightness" ? tz_take(ctx, "color_temp") : nullptr;
    if (ct_in) {
        double level = 0;
        if (key == "brightness" && !number_of(in, level)) return false;
        const std::int32_t mireds = color_temp_to_send(def, *ct_in);
        if (mireds < 0) return false;
        // utils.mapNumberRange(value, 500, 154, 0, 254), rounded.
        const double sent = cfg->mireds ? mireds : std::floor((500.0 - mireds) * 254.0 / 346.0 + 0.5);
        if (sent < 0 || sent > 0xFFFF) return false;
        LedMem m = led_load(ctx);
        const std::uint8_t bri = key == "brightness" ? to_u8(level) : m.bri;
        if (ctx.tz_frame == 1) return rgb_mode(out, out_size, 0);
        if (ctx.tz_frame == 2) {
            ctx.tz_cluster_override = 0x0008;
            return move_to_level(out, out_size, bri);
        }
        const auto ct = static_cast<std::uint16_t>(sent);
        if (!led_header(out, 0x0A, 6, out_size)) return false;   // moveToColorTemp
        out[3] = static_cast<std::uint8_t>(ct & 0xFF); out[4] = static_cast<std::uint8_t>(ct >> 8);
        out[5] = 0x00; out[6] = 0x00; out[7] = 0x00; out[8] = 0x00;
        ctx.tz_frames_before = 1;
        ctx.tz_frames_after  = 1;
        m.mode = kModeWhite;
        m.bri  = bri;
        led_store(ctx, m, key == "brightness" ? kHaveBri : 0);
        return true;
    }
    if (ctx.tz_frame == 1) return rgb_mode(out, out_size, 1);
    LedMem m = led_load(ctx);
    std::uint8_t hue = m.hue, sat = m.sat, bri = m.bri;
    double v = 0;
    float h = 0, s = 0;
    if (key == "brightness") {
        if (!number_of(in, v)) return false;
        bri = to_u8(v);
    } else if (key == "hue" || key == "saturation") {   // 0..254 as the generic rows
        if (!number_of(in, v) || v < 0 || v > 254) return false;
        (key == "hue" ? hue : sat) = to_u8(v);
    } else if (key == "color_hs") {
        if (in.type != ValueType::StringRef || !in.str) return false;
        char* end = nullptr;
        h = std::strtof(in.str, &end);
        if (end == in.str || *end != ',') return false;
        const char* p = end + 1;
        s = std::strtof(p, &end);
        if (end == p || *end != '\0' || h < 0 || h > 360 || s < 0 || s > 100) return false;
        hue = to_u8(h * 254.0 / 360.0); sat = to_u8(s * 254.0 / 100.0);
    } else if (key == "color_hex" || key == "color") {
        ::zhc::color::Rgb rgb{};
        if (in.type != ValueType::StringRef) return false;
        if (!(key == "color" ? ::zhc::color::parse_color(in.str, rgb) : ::zhc::color::parse_hex(in.str, rgb)))
            return false;
        if (rgb.r == 0 && rgb.g == 0 && rgb.b == 0) return false;   // black has no colour
        double hd = 0, s01 = 0;
        ::zhc::color::rgb_to_hs(rgb, hd, s01);
        hue = to_u8(hd * 254.0 / 360.0); sat = to_u8(s01 * 254.0);
    } else {
        return false;
    }
    if (!hs_brightness(out, out_size, hue, sat, bri)) return false;
    ctx.tz_frames_before = 1;   // tuyaRgbMode {1} first
    m.mode = kModeColour; m.hue = hue; m.sat = sat; m.bri = bri;
    led_store(ctx, m, kHaveHue | kHaveSat | kHaveBri);
    return true;
}

// color_xy / color_x / color_y go out through the generic red-fix writer (kTzColorRedFix); the light is in colour
// mode afterwards (z2m meta.state color_mode xy), so the next dim is the colour command (W3-T3 M3).
// z2m's xy -> hs for the kept colour (lib/color.ts ColorXY.toRGB().toHSV(), syncColorState .rounded(0)): XYZ at
// Y = 1, Wide RGB D65, the largest channel above 1 scaled down, NaN / negative channels 0, then HSV. Hue in degrees
// (% 360) and saturation in % rounded as Math.round, then led_control's mapNumberRange to 0..254. A NaN result
// (x / y the conversion cannot use, e.g. y = 0) is what z2m turns into 100 (`NaN || 100`) on the next colour command.
// W6-T7c2 fix round 2 (review m-A): was the sRGB-gamma inverse, which lost saturation on mid-saturation colours.
std::uint8_t js_round_u8(double v, bool& ok) {
    if (std::isnan(v)) { ok = false; return 100; }
    return to_u8(std::floor(v + 0.5));
}
void z2m_xy_hs(double x, double y, std::uint8_t& hue, std::uint8_t& sat) {
    const double z = 1.0 - x - y;
    const double Y = 1.0;   // Number((254 / 254).toFixed(2))
    const double X = (Y / y) * x;
    const double Z = (Y / y) * z;
    double r = X * 1.656492 - Y * 0.354851 - Z * 0.255038;
    double g = -X * 0.707196 + Y * 1.655397 + Z * 0.036152;
    double b = X * 0.051713 - Y * 0.121364 + Z * 1.01153;
    if (r > b && r > g && r > 1.0) { g = g / r; b = b / r; r = 1.0; }
    else if (g > b && g > r && g > 1.0) { r = r / g; b = b / g; g = 1.0; }
    else if (b > r && b > g && b > 1.0) { r = r / b; g = g / b; b = 1.0; }
    r = std::isnan(r) || r < 0 ? 0 : r;
    g = std::isnan(g) || g < 0 ? 0 : g;
    b = std::isnan(b) || b < 0 ? 0 : b;
    const double mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
    const double mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
    const double d = mx - mn;
    double h = 0;
    if (mx == mn) h = 0;
    else if (mx == r) h = (g - b + d * (g < b ? 6 : 0)) / (6 * d);
    else if (mx == g) h = (b - r + d * 2) / (6 * d);
    else h = (r - g + d * 4) / (6 * d);
    const double s = mx == 0 ? 0 : d / mx;
    // ColorHSV: hue % 360; rounded(0) builds a new ColorHSV, so % 360 again (359.6 -> 360 -> 0).
    const double hdeg = std::fmod(std::floor(std::fmod(h * 360, 360) + 0.5), 360);
    const double spct = std::floor(s * 100 + 0.5);
    bool ok = true;
    hue = js_round_u8(hdeg * 254 / 360, ok);
    sat = js_round_u8(spct * 254 / 100, ok);
    if (!ok) { hue = 100; sat = 100; }
}
bool tz_led_xy(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def,
               RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    if (!kTzColorRedFix.fn(key, in, kTzColorRedFix, def, ctx, out, out_size)) return false;
    LedMem m = led_load(ctx);
    m.mode = kModeColour;
    // The kept hue / saturation become the xy colour sent (moveToColor 0x07 {x u16, y u16, …}), so a later dim
    // carries this colour and not the previous HS pick (W6-T7c2 fix round 1, review I-2), by z2m's conversion.
    std::uint8_t bits = 0;
    if (out_size >= 7 && out[2] == 0x07) {
        const double x = ::zhc::color::xy_from_wire(static_cast<std::uint16_t>(out[3] | (out[4] << 8)));
        const double y = ::zhc::color::xy_from_wire(static_cast<std::uint16_t>(out[5] | (out[6] << 8)));
        z2m_xy_hs(x, y, m.hue, m.sat);
        bits = kHaveHue | kHaveSat;
    }
    led_store(ctx, m, bits);
    return true;
}
constexpr TzConverter kTzLedXy{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0x07, .fn = &tz_led_xy, .user_config = nullptr };

constexpr TzConverter kTzLedLevel{
    .key = "brightness", .cluster = "genLevelCtrl", .cluster_id = 0x0008,
    .command_id = 0x00, .fn = &tz_led_level, .user_config = nullptr };
constexpr TzConverter kTzLedColourMireds{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0x06, .fn = &tz_led_colour, .user_config = &kMireds };
constexpr TzConverter kTzLedColourMapped{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0x06, .fn = &tz_led_colour, .user_config = &kMapped };

// tuya.fz.led_controller: tuyaRgbMode 0xF000 (1 → hs, else color_temp), tuyaBrightness 0xF001. The reported
// mode / colour / brightness (also colorMode, currentHue, currentSaturation, which kFzColor publishes) are kept
// for the writers (z2m meta.state).
bool fz_led_controller(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    LedMem m{};
    std::uint8_t bits = 0;
    auto u8 = [&](const char* attr, std::uint64_t& to) {
        const Value* v = msg.payload.find(attr);
        if (!v || v->type != ValueType::Uint) return false;
        to = v->u;
        return true;
    };
    std::uint64_t x = 0;
    if (u8("8", x) && x <= 2) m.mode = x == 2 ? kModeWhite : kModeColour;   // colorMode
    if (u8("0", x) && x <= 254) { m.hue = static_cast<std::uint8_t>(x); bits |= kHaveHue; }
    if (u8("1", x) && x <= 254) { m.sat = static_cast<std::uint8_t>(x); bits |= kHaveSat; }
    if (u8("61440", x)) {
        m.mode = x == 1 ? kModeColour : kModeWhite;
        Value o{}; o.type = ValueType::StringRef; o.str = x == 1 ? kColorModes[0] : kColorModes[2];
        out.put("color_mode", o);
        any = true;
    }
    if (u8("61441", x)) {
        Value o{}; o.type = ValueType::Uint; o.u = x;
        out.put("brightness", o);
        if (x <= 254) { m.bri = static_cast<std::uint8_t>(x); bits |= kHaveBri; }
        any = true;
    }
    led_store(ctx, m, bits);
    return any;
}
constexpr FzConverter kFzLedController{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_led_controller },
    .user_config       = nullptr,
};

// genLevelCtrl currentLevel (kFzBrightness publishes it): the level changed at the light / a remote is the kept
// brightness from now on (W3-T3 M2; z2m's globalStore ignores reports). Publishes nothing.
bool fz_led_level_keep(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint || v->u > 254) return false;
    LedMem m{};
    m.bri = static_cast<std::uint8_t>(v->u);
    led_store(ctx, m, kHaveBri);
    return false;
}
constexpr FzConverter kFzLedLevelKeep{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_led_level_keep },
    .user_config       = nullptr,
};

// ── TYZS1L: tuya.tz.led_controller ──
// `state` as a boolean (Bool, 0 / 1, the words ON / OFF / true / false / 1 / 0: value_as_bool); z2m `value.toLowerCase() === "off"` is OFF and ANY other
// word is ON (TOGGLE included), so a string that is no boolean word is ON. Another number, a float or no string is refused.
bool tyzs1l_is_off(const Value& in, bool& off) {
    bool on = true;
    if (!::zhc::tuya::value_as_bool(in, on) && (in.type != ValueType::StringRef || !in.str)) return false;
    off = !on;
    return true;
}
bool tz_tyzs1l_state(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "state") return false;
    bool off = false;
    if (!tyzs1l_is_off(in, off)) return false;
    if (off) {   // genOnOff offWithEffect {effectid 1, effectvariant 1}
        if (!led_header(out, 0x40, 2, out_size)) return false;
        out[3] = 0x01; out[4] = 0x01;
        ctx.tz_cluster_override = 0x0006;
    } else {     // genLevelCtrl moveToLevelWithOnOff {level 255, transtime 0, optionsMask 0, optionsOverride 0}
        if (!led_header(out, 0x04, 5, out_size)) return false;
        out[3] = 0xFF; out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
    }
    return true;
}
constexpr TzConverter kTzTyzs1lState{
    .key = "state", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04, .fn = &tz_tyzs1l_state, .user_config = nullptr };

// m.light's brightness writer on TYZS1L. `state` is led_controller's here, so the generic writer cannot take the message's state along; z2m's
// light_onoff_brightness reads message.state itself: "off" turns the target state off, the level is dropped (genOnOff `off`) unless it is 0 or the
// command has a transition (moveToLevelWithOnOff 0). So {state OFF, brightness N} ends OFF in either key order (z2m: offWithEffect, then `off`).
bool tz_tyzs1l_brightness(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def,
                          RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    if (!kTzBrightness.fn(key, in, kTzBrightness, def, ctx, out, out_size)) return false;   // the generic writer refuses what z2m throws on
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count; ++i) {
        bool off = false;
        if (!ctx.tz_message[i].key || std::strcmp(ctx.tz_message[i].key, "state") != 0 || !tyzs1l_is_off(binary_input(ctx.tz_message[i].value), off) || !off) continue;
        if (out_size < 4 || out[2] != 0x04 || out[3] == 0) break;   // a level 0 is already moveToLevelWithOnOff 0
        if (transition_specified(ctx)) { out[3] = 0x00; break; }    // the fade to off keeps its transition
        if (!led_header(out, 0x00, 0, out_size)) return false;     // genOnOff off
        ctx.tz_cluster_override = 0x0006;
        break;
    }
    return true;
}
constexpr TzConverter kTzTyzs1lBrightness{
    .key = "brightness", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04, .fn = &tz_tyzs1l_brightness, .user_config = nullptr };

// "h,s": hue 0..360, saturation 0..100 (the hub's `color_hs`).
bool parse_hs(const char* s, double& h, double& sat) {
    if (!s) return false;
    char* end = nullptr;
    h = std::strtod(s, &end);
    if (end == s || *end != ',') return false;
    const char* p = end + 1;
    sat = std::strtod(p, &end);
    if (end == p || *end != '\0') return false;
    return h >= 0 && h <= 360 && sat >= 0 && sat <= 100;
}
// z2m `color` {h, s}: moveToHue {hue = mapNumberRange(h, 0, 360, 0, 254), direction 0, transtime 0, options 0 / 0}, then moveToSaturation
// {saturation = mapNumberRange(s, 0, 100, 0, 254), transtime 0, options 0 / 0}: the second one is the frame after.
bool tz_tyzs1l_color(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double h = 0, s = 0;
    if (key != "color_hs" || in.type != ValueType::StringRef || !parse_hs(in.str, h, s)) return false;
    const auto map254 = [](double v, double from_high) { return static_cast<std::uint8_t>(std::floor(v * 254.0 / from_high + 0.5)); };
    if (ctx.tz_frame == 1) {
        if (!led_header(out, 0x03, 5, out_size)) return false;
        out[3] = map254(s, 100.0);
        out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
        return true;
    }
    if (!led_header(out, 0x00, 6, out_size)) return false;
    out[3] = map254(h, 360.0);
    out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00; out[8] = 0x00;
    if (ctx.tz_frame == 0) ctx.tz_frames_after = 1;
    return true;
}
constexpr TzConverter kTzTyzs1lColor{
    .key = "color_hs", .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x00, .fn = &tz_tyzs1l_color, .user_config = nullptr };

// The frame's tuyaRgbMode wins over a remembered mode (kFzColor runs first).
const FzConverter* const kFz[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &kFzLedController,
    &::zhc::tuya::kFzTuyaBrightness, &kFzLedLevelKeep };
// kTzLedXy sends the xy keys through kTzColorRedFix (z2m's applyRedFix writer, listed after it as the def's colour
// writer) and keeps the mode.
const TzConverter* const kTzLidl[] = {
    &kTzOnOff, &kTzLedLevel, &kTzLedColourMireds, &kTzLedXy, &kTzColorRedFix, &kTzEffect, &kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
const TzConverter* const kTzLed[] = {
    &kTzOnOff, &kTzLedLevel, &kTzLedColourMapped, &kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb };

// led_controller [state, color] first, then m.light's brightness writers and tz.effect (colorloop / stop_colorloop too, as z2m, though the expose lists
// six values), then tuyaLight's do_not_disturb.
const TzConverter* const kTzTyzs1l[] = {
    &kTzTyzs1lState, &kTzTyzs1lColor, &kTzTyzs1lBrightness, &kTzBrightnessMove, &kTzBrightnessStep, &kTzEffect, &kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb };
constexpr Expose kExposesTyzs1l[] = {
    ::zhc::tuya::kExposeLightState, ::zhc::tuya::kExposeLightBrightness, ::zhc::tuya::kExposeLightEffect,
    ::zhc::tuya::kExposeDoNotDisturb };
constexpr const char* kModelsTyzs1l[] = { "TS0503A" };

constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr const char* kColorPowerOn[] = { "initial", "previous", "customized" };
constexpr Expose kExposesLidl[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kColorModes,
     sizeof(kColorModes) / sizeof(kColorModes[0])},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kEffects,
     sizeof(kEffects) / sizeof(kEffects[0])},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state", kColorPowerOn,
     sizeof(kColorPowerOn) / sizeof(kColorPowerOn[0]), ExposeCategory::Config},
};
constexpr Expose kExposesLed[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kIdentifyEffectValues,
     sizeof(kIdentifyEffectValues) / sizeof(kIdentifyEffectValues[0])},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};
constexpr const char* kModelsB[] = { "TS0505B" };
constexpr const char* kModelsA[] = { "TS0505A" };
constexpr const char* kManusLidl[] = { "_TZ3210_iystcadi" };
constexpr const char* kManusLed[] = { "_TZ3000_sosdczdl" };
}  // namespace

extern const PreparedDefinition kDef_14149505L_14149506L_2{
    .zigbee_models=kModelsB, .zigbee_models_count=sizeof(kModelsB)/sizeof(kModelsB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusLidl, .manufacturer_names_count=sizeof(kManusLidl)/sizeof(kManusLidl[0]),
    .model="14149505L/14149506L_2", .vendor="Lidl",
    .meta=nullptr, .exposes=kExposesLidl, .exposes_count=sizeof(kExposesLidl)/sizeof(kExposesLidl[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzLidl, .to_zigbee_count=sizeof(kTzLidl)/sizeof(kTzLidl[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
};

extern const PreparedDefinition kDef_TS0505A_led{
    .zigbee_models=kModelsA, .zigbee_models_count=sizeof(kModelsA)/sizeof(kModelsA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusLed, .manufacturer_names_count=sizeof(kManusLed)/sizeof(kManusLed[0]),
    .model="TS0505A_led", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposesLed, .exposes_count=sizeof(kExposesLed)/sizeof(kExposesLed[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzLed, .to_zigbee_count=sizeof(kTzLed)/sizeof(kTzLed[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

// Every TS0503A that is not _TZ3000_obacbukl (kDefTS0503A): model-only, so it takes the other manufacturers (Pass 2).
extern const PreparedDefinition kDefTYZS1L{
    .zigbee_models=kModelsTyzs1l, .zigbee_models_count=sizeof(kModelsTyzs1l)/sizeof(kModelsTyzs1l[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TYZS1L", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposesTyzs1l, .exposes_count=sizeof(kExposesTyzs1l)/sizeof(kExposesTyzs1l[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzTyzs1l, .to_zigbee_count=sizeof(kTzTyzs1l)/sizeof(kTzTyzs1l[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
