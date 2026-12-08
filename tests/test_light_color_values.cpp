// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Readable colour values (L1-T1): `color` = "rgb(r, g, b)" / "#RRGGBB" / "RRGGBB",
// and `color_temp` = Kelvin ("2700K") or z2m's presets ("warm", ...), in the
// generic colour writers kTzColor / kTzColorEnhancedHue / kTzColorTemp.
//
// Expected xy values come from z2m itself: z2m v26.139.0's real converter
// tz.light_color (key `color`, value {rgb: "r,g,b"} / {hex}) was run through
// the oracle bundle (zhac-tools/parity/z2m_oracle/z2m.cjs) with a mock
// endpoint, and the moveToColor payload (colorx, colory) it sent is pasted
// below. In color.ts terms that is ColorRGB.gammaCorrected().toXY().rounded(4)
// scaled by utils.mapNumberRange(.., 0, 1, 0, 65535) (src/converters/toZigbee.ts
// light_color, src/lib/color.ts). The preset table is light_colortemp.
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "test_ctx.hpp"
#include "zhc/color_hex.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"

namespace zhc::devices::philips { extern const PreparedDefinition kDef_D929003693901; }
namespace zhc::devices::tuya {
extern const PreparedDefinition kDefTS0505B_hs;
extern const PreparedDefinition kDef_WZ5_dim_2;
}

using namespace zhc;
using zhc::color::Rgb;

namespace {

int g_fail = 0;
#define CHECK(c)                                                                      \
    do {                                                                              \
        if (!(c)) { std::printf("  FAIL line %d: %s\n", __LINE__, #c); ++g_fail; }     \
    } while (0)

Value str(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value uns(std::uint64_t u) { Value v{}; v.type = ValueType::Uint; v.u = u; return v; }
Value flt(float f) { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

struct Sent {
    bool ok{false};
    std::uint16_t cluster{0};
    std::size_t n{0};
    std::uint8_t b[16]{};
};

Sent send(const PreparedDefinition& def, const char* key, const Value& v) {
    RuntimeContext& ctx = test_ctx();
    Sent s{};
    std::memset(s.b, 0xEE, sizeof s.b);
    const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, s.b);
    s.ok = r.ok; s.cluster = r.cluster_id; s.n = r.frame_size;
    return s;
}
bool same_frame(const Sent& a, const Sent& b) {
    return a.ok && b.ok && a.cluster == b.cluster && a.n == b.n && std::memcmp(a.b, b.b, a.n) == 0;
}
std::uint16_t le16(const std::uint8_t* p) { return static_cast<std::uint16_t>(p[0] | (p[1] << 8)); }

// moveToColor (0x07): 0x11 0x00 0x07, x u16 LE, y u16 LE, transition u16 LE, optionsMask /
// optionsOverride 0 (z2m optionalParams).
bool is_xy(const Sent& s, std::uint16_t x, std::uint16_t y) {
    return s.ok && s.cluster == 0x0300 && s.n == 11 && s.b[0] == 0x11 && s.b[2] == 0x07 &&
           le16(s.b + 3) == x && le16(s.b + 5) == y && le16(s.b + 7) == 0 && le16(s.b + 9) == 0;
}
// moveToColorTemp (0x0A): 0x11 0x00 0x0A, mireds u16 LE, transition u16 LE, options 0 0.
bool is_ct(const Sent& s, std::uint16_t mireds) {
    return s.ok && s.cluster == 0x0300 && s.n == 9 && s.b[0] == 0x11 && s.b[2] == 0x0A &&
           le16(s.b + 3) == mireds && le16(s.b + 5) == 0 && le16(s.b + 7) == 0;
}

const PreparedDefinition& xy_light() { return devices::philips::kDef_D929003693901; }   // xy + hs, CT 153-500
const PreparedDefinition& hs_light() { return devices::tuya::kDefTS0505B_hs; }          // hue/sat only, CT 153-500

void parsers() {
    Rgb c{9, 9, 9};
    CHECK(color::parse_rgb_func("rgb(255,180,0)", c) && c.r == 255 && c.g == 180 && c.b == 0);
    c = Rgb{9, 9, 9};
    CHECK(color::parse_rgb_func("RGB( 255 , 180 , 0 )", c) && c.r == 255 && c.g == 180 && c.b == 0);
    CHECK(color::parse_rgb_func("Rgb(  1,2  ,3  )", c) && c.r == 1 && c.g == 2 && c.b == 3);
    CHECK(color::parse_rgb_func("rgb(007,0,255)", c) && c.r == 7 && c.b == 255);
    CHECK(color::parse_rgb_func("rgb(0,0,0)", c));          // black parses; the writer refuses it

    c = Rgb{9, 8, 7};
    const char* const bad[] = {
        "rgb(256,0,0)", "rgb(1,2)", "rgb(a,b,c)", "rgb(1,2,3", "rgb(1,2,3)x", "rgb(1,2,3) ", " rgb(1,2,3)",
        "rgb(-1,0,0)", "rgb(1,2,3,4)", "rgb(1.5,2,3)", "rgb()", "rgb(1000,0,0)", "rgb (1,2,3)", "rgb(1 2,3)",
        "rgb(,2,3)", "rgb(1,,3)", "rgba(1,2,3)", "rg", "rgb", "rgb(", "", "#FFB400", "255,180,0"};
    for (const char* s : bad) {
        if (color::parse_rgb_func(s, c)) { std::printf("  accepted: \"%s\"\n", s); CHECK(false); }
    }
    CHECK(!color::parse_rgb_func(nullptr, c));
    CHECK(c.r == 9 && c.g == 8 && c.b == 7);                 // untouched on every refusal

    CHECK(color::parse_color("#FFB400", c) && c.r == 255 && c.g == 180 && c.b == 0);
    CHECK(color::parse_color("ffb400", c) && c.r == 255 && c.g == 180 && c.b == 0);
    CHECK(color::parse_color("FfB400", c) && c.g == 180);
    CHECK(color::parse_color("rgb(1,2,3)", c) && c.r == 1 && c.g == 2 && c.b == 3);
    const char* const bad_color[] = {"#FFB4", "FFB4", "FFB4000", "#FFB40", "#FFB4000", "gg0000", "#gg0000", "", "#", "warm"};
    for (const char* s : bad_color) {
        if (color::parse_color(s, c)) { std::printf("  accepted: \"%s\"\n", s); CHECK(false); }
    }
    CHECK(!color::parse_color(nullptr, c));
}

// The z2m conversion on its own: values from z2m (see the file header).
void z2m_xy_function() {
    double x = 0, y = 0;
    CHECK(color::rgb_to_xy(Rgb{255, 180, 0}, x, y) && x == 0.5416 && y == 0.434);
    CHECK(!color::rgb_to_xy(Rgb{0, 0, 0}, x, y));
}

void color_on_xy_light() {
    const PreparedDefinition& d = xy_light();
    // z2m: color {rgb: "255,180,0"} and {hex: "#FFB400"} -> moveToColor colorx 35494, colory 28442.
    const Sent a = send(d, "color", str("rgb(255,180,0)"));
    CHECK(is_xy(a, 35494, 28442));
    CHECK(same_frame(a, send(d, "color", str("RGB( 255 , 180 , 0 )"))));
    CHECK(same_frame(a, send(d, "color", str("#FFB400"))));
    CHECK(same_frame(a, send(d, "color", str("#ffb400"))));
    CHECK(same_frame(a, send(d, "color", str("FFB400"))));

    // More z2m moveToColor payloads: {rgb: "r,g,b"} -> (colorx, colory).
    struct { const char* v; std::uint16_t x, y; } const z2m[] = {
        {"rgb(255,0,0)",     45914, 19615},
        {"rgb(0,255,0)",     11298, 48942},
        {"rgb(0,0,255)",      8880,  2615},
        {"rgb(1,2,3)",       15119, 18271},
        {"rgb(128,64,32)",   37597, 23540},
        {"rgb(255,128,0)",   40055, 24576},
        {"rgb(200,100,50)",  38259, 23468},
        {"rgb(10,200,255)",   9673, 16600},
    };
    for (const auto& e : z2m) {
        if (!is_xy(send(d, "color", str(e.v)), e.x, e.y)) { std::printf("  z2m mismatch: %s\n", e.v); CHECK(false); }
    }

    // Refused, nothing sent.
    const char* const rejected[] = {"rgb(0,0,0)", "#000000", "000000", "#FFB4", "FFB4", "rgb(256,0,0)", "rgb(1,2)",
                                    "rgb(a,b,c)", "rgb(1,2,3", "warm", ""};
    for (const char* s : rejected) {
        if (send(d, "color", str(s)).ok) { std::printf("  sent: \"%s\"\n", s); CHECK(false); }
    }
    CHECK(!send(d, "color", uns(0xFFB400)).ok);
    CHECK(!send(d, "color", flt(1.0f)).ok);

    // color_hex is the same conversion (one RGB <-> xy everywhere, z2m's): the same hex, the same frame.
    CHECK(same_frame(a, send(d, "color_hex", str("#FFB400"))));
    for (const auto& e : z2m) {
        char hex[8];
        const Rgb want_rgb = [&] { Rgb r{}; color::parse_rgb_func(e.v, r); return r; }();
        color::format_hex(want_rgb, hex);
        if (!same_frame(send(d, "color", str(e.v)), send(d, "color_hex", str(hex)))) {
            std::printf("  color vs color_hex: %s\n", e.v);
            CHECK(false);
        }
    }
    CHECK(!send(d, "color_hex", str("rgb(255,180,0)")).ok);   // the old key stays hex-only
    // The other forms, unchanged.
    CHECK(is_xy(send(d, "color_xy", str("0.5,0.5")), 0x8000, 0x8000));
}

// The enhanced-hue variant shares the encoder.
void color_on_enhanced_variant() {
    static const TzConverter* const kTz[] = {&generic::kTzColorEnhancedHue};
    PreparedDefinition d{};
    d.to_zigbee = kTz;
    d.to_zigbee_count = 1;
    CHECK(is_xy(send(d, "color", str("rgb(255,180,0)")), 35494, 28442));
}

void color_on_hs_only_light() {
    const PreparedDefinition& d = hs_light();
    CHECK(generic::color_hex_support(d).write);
    const Sent red = send(d, "color", str("rgb(255,0,0)"));
    CHECK(red.ok && red.cluster == 0x0300 && red.n == 9 && red.b[2] == 0x06);   // moveToHueAndSaturation
    CHECK(same_frame(red, send(d, "color_hex", str("#FF0000"))));
    CHECK(same_frame(red, send(d, "color", str("#FF0000"))));
    const Sent amber = send(d, "color", str("RGB( 255 , 180 , 0 )"));
    CHECK(same_frame(amber, send(d, "color_hex", str("#FFB400"))));
    CHECK(amber.ok && amber.b[3] == 30 && amber.b[4] == 254);   // hue 42.4 deg -> 30 of 254, saturation 100 %
    // The numbers are z2m's own RGB -> HSV (ColorRGB.toHSV(), then utils.mapNumberRange(hue, 0, 360, 0, 254)
    // and (saturation, 0, 100, 0, 254)), as z2m sends for an HSV colour on a light that takes hue/saturation.
    // #0011FE, #0017FE and #0065FE sit on a rounding tie that float arithmetic lands on the wrong side of.
    struct { const char* hex; std::uint8_t hue, sat; } const z2m_hs[] = {
        {"#FF0000", 0, 254},   {"#00FF00", 85, 254},  {"#0000FF", 169, 254}, {"#FFB400", 30, 254},
        {"#34C759", 95, 188},  {"#0011FE", 166, 254}, {"#0017FE", 165, 254}, {"#0065FE", 153, 254},
        {"#FF8000", 21, 254},  {"#3366CC", 155, 191}, {"#FFFFFF", 0, 0},     {"#010203", 148, 169},
    };
    for (const auto& e : z2m_hs) {
        const Sent c = send(d, "color", str(e.hex)), h = send(d, "color_hex", str(e.hex));
        if (!(c.ok && c.n == 9 && c.b[2] == 0x06 && c.b[3] == e.hue && c.b[4] == e.sat && same_frame(c, h))) {
            std::printf("  hs mismatch: %s -> %u,%u want %u,%u\n", e.hex, c.b[3], c.b[4], e.hue, e.sat);
            CHECK(false);
        }
    }
    CHECK(!send(d, "color", str("rgb(0,0,0)")).ok);
    CHECK(!send(d, "color", str("#FFB4")).ok);
    CHECK(!send(d, "color", str("rgb(256,0,0)")).ok);
}

// What the hub shows after a write: color_state (the shadow's colour_hex and colour mode) is the colour
// that was written, at full brightness, through z2m's inverse of z2m's conversion.
void hub_reads_back_the_write() {
    struct { const char* key; const char* v; const char* hex; } const cases[] = {
        {"color",     "#FFB400",         "#ffb400"},
        {"color_hex", "#FFB400",         "#ffb400"},
        {"color",     "rgb(255,180,0)",  "#ffb400"},
        {"color",     "rgb(255,128,0)",  "#ff8000"},
        {"color",     "#FF69B4",         "#ff69b4"},
        {"color_hex", "#FF8A3D",         "#ff8a3d"},
        {"color",     "#808080",         "#ffffff"},   // brightness is not colour: white at full brightness
        {"color",     "#400000",         "#ff0000"},   // a dark red is red
        {"color_hex", "#34C759",         "#45ff74"},   // z2m's xy of #34C759, read back at full brightness
    };
    for (const auto& e : cases) {
        RuntimeStore<1> store{};
        RuntimeContext ctx{};
        ctx.store = &store; ctx.store_get = &RuntimeStore<1>::get;
        std::uint8_t buf[16]{};
        const TzDispatchResult r = dispatch_to_zigbee(xy_light(), e.key, str(e.v), ctx, buf);
        const generic::ColorState st = generic::color_state(ctx);
        if (!(r.ok && std::strcmp(st.hex, e.hex) == 0 && st.mode && std::strcmp(st.mode, "xy") == 0)) {
            std::printf("  read-back: %s %s -> %s, want %s\n", e.key, e.v, st.hex, e.hex);
            CHECK(false);
        }
    }
}

// Skydance WZ5_dim_2 sends colour as Tuya 0xE1, not through the generic writer.
void color_on_wz5() {
    const PreparedDefinition& d = devices::tuya::kDef_WZ5_dim_2;
    const Sent red = send(d, "color", str("rgb(255,0,0)"));
    CHECK(red.ok && red.cluster == 0x0300 && red.n == 9 && red.b[0] == 0x01 && red.b[2] == 0xE1);
    CHECK(same_frame(red, send(d, "color_hex", str("#FF0000"))));
    CHECK(same_frame(red, send(d, "color", str("FF0000"))));
    CHECK(same_frame(send(d, "color", str("rgb( 255 , 180 , 0 )")), send(d, "color_hex", str("#FFB400"))));
    CHECK(!send(d, "color", str("rgb(0,0,0)")).ok);
    CHECK(!send(d, "color", str("#FFB4")).ok);
}

void color_temp_values() {
    const PreparedDefinition& d = xy_light();       // 153..500
    CHECK(is_ct(send(d, "color_temp", str("2700K")), 370));     // 1e6 / 2700 = 370.4
    CHECK(is_ct(send(d, "color_temp", str("2700k")), 370));
    CHECK(is_ct(send(d, "color_temp", str("4000K")), 250));
    CHECK(is_ct(send(d, "color_temp", str("6500K")), 154));     // 153.85 rounds up
    CHECK(is_ct(send(d, "color_temp", str("0002700K")), 370));
    // z2m light_colortemp presets (warmest / coolest = the light's own range).
    CHECK(is_ct(send(d, "color_temp", str("warm")), 454));
    CHECK(is_ct(send(d, "color_temp", str("neutral")), 370));
    CHECK(is_ct(send(d, "color_temp", str("cool")), 250));
    CHECK(is_ct(send(d, "color_temp", str("coolest")), 153));
    CHECK(is_ct(send(d, "color_temp", str("warmest")), 500));
    // Outside the light's range: clamped, as mireds are.
    CHECK(is_ct(send(d, "color_temp", str("1000K")), 500));
    CHECK(is_ct(send(d, "color_temp", str("99999K")), 153));
    CHECK(is_ct(send(d, "color_temp", str("2000000K")), 153));  // 0.5 mired: still a number
    // Refused.
    const char* const rejected[] = {"0K", "K", "k", "warmish", "", "2700", "300", "27 00K", " 2700K", "2700K ", "-2700K",
                                    "2700KK", "2700 K", "+2700K", "1.5K", "Warm", "WARM", "warm ", "1K", "15K",
                                    "99999999999K", "2000001K", "0000000000K"};
    for (const char* s : rejected) {
        if (send(d, "color_temp", str(s)).ok) { std::printf("  sent: \"%s\"\n", s); CHECK(false); }
    }
    // Numbers: as before.
    CHECK(is_ct(send(d, "color_temp", uns(300)), 300));
    CHECK(is_ct(send(d, "color_temp", uns(100)), 153));
    CHECK(is_ct(send(d, "color_temp", flt(250.5f)), 251));
    CHECK(!send(d, "color_temp", uns(65536)).ok);

    // The same on an HS-only light with the same range.
    CHECK(is_ct(send(hs_light(), "color_temp", str("warm")), 454));
    CHECK(is_ct(send(hs_light(), "color_temp", str("2700K")), 370));
}

// A definition with no declared colour-temperature range: coolest / warmest
// have nothing to mean, the fixed presets and Kelvin still work.
void color_temp_without_range() {
    static const TzConverter* const kTz[] = {&generic::kTzColorTemp};
    PreparedDefinition bare{};
    bare.to_zigbee = kTz;
    bare.to_zigbee_count = 1;
    CHECK(!send(bare, "color_temp", str("coolest")).ok);
    CHECK(!send(bare, "color_temp", str("warmest")).ok);
    CHECK(is_ct(send(bare, "color_temp", str("warm")), 454));
    CHECK(is_ct(send(bare, "color_temp", str("neutral")), 370));
    CHECK(is_ct(send(bare, "color_temp", str("cool")), 250));
    CHECK(is_ct(send(bare, "color_temp", str("2700K")), 370));
    CHECK(is_ct(send(bare, "color_temp", str("1000K")), 1000));   // nothing to clamp to
    CHECK(!send(bare, "color_temp", str("1K")).ok);               // 1 000 000 mired does not fit the u16 field
    CHECK(!send(bare, "color_temp", str("2000001K")).ok);         // rounds to 0 mired
    CHECK(generic::color_temp_to_send(bare, str("coolest")) == -1);
    CHECK(generic::color_temp_to_send(bare, str("warm")) == 454);
    CHECK(generic::color_temp_to_send(xy_light(), str("warmest")) == 500);
    CHECK(generic::color_temp_to_send(xy_light(), str("1000K")) == 500);   // what the hub mirrors
    CHECK(generic::color_temp_to_send(xy_light(), str("warmish")) == -1);
    Value nul{}; nul.type = ValueType::StringRef; nul.str = nullptr;
    CHECK(generic::color_temp_to_send(xy_light(), nul) == -1);
}

}  // namespace

int main() {
    parsers();
    z2m_xy_function();
    color_on_xy_light();
    color_on_enhanced_variant();
    color_on_hs_only_light();
    hub_reads_back_the_write();
    color_on_wz5();
    color_temp_values();
    color_temp_without_range();
    if (g_fail) { std::printf("zhc_light_color_values_tests: %d FAILED\n", g_fail); return 1; }
    std::printf("zhc_light_color_values_tests: ok\n");
    return 0;
}
