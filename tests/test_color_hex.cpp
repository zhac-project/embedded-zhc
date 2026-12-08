// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// include/zhc/color_hex.hpp: hex parse/format, xy <-> sRGB, hue/sat <-> sRGB.
// Links zhc_core only, so it builds in seconds (no definitions compiled).
#include "zhc/color_hex.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using zhc::color::Rgb;

// Exact: every vector below comes out to the count, so a one-count change in
// the rounding or either curve's linear segment fails here.
static bool same(const Rgb& c, int r, int g, int b) { return c.r == r && c.g == g && c.b == b; }

int main() {
    Rgb c{};
    assert(zhc::color::parse_hex("#ff8a3d", c) && c.r == 0xff && c.g == 0x8a && c.b == 0x3d);
    assert(zhc::color::parse_hex("#FF8A3D", c) && c.g == 0x8a);
    assert(!zhc::color::parse_hex("ff8a3d", c));
    assert(!zhc::color::parse_hex("#ff8a3", c));
    assert(!zhc::color::parse_hex("#ff8a3dd", c));
    assert(!zhc::color::parse_hex("#ff8g3d", c));
    assert(!zhc::color::parse_hex("", c));
    assert(!zhc::color::parse_hex(nullptr, c));
    char out[8];
    zhc::color::format_hex(Rgb{0xff, 0x8a, 0x3d}, out);
    assert(std::strcmp(out, "#ff8a3d") == 0);

    // xy -> sRGB is z2m's inverse: ColorXY(x, y).toRGB().gammaUncorrected().toHEX() (src/lib/color.ts,
    // z2m v26.139.0; run from its TypeScript source, the call that made each value is on the line).
    // z2m reads xy in the wide-gamut space, so the sRGB primaries (0.64, 0.33) etc. are not #ff0000.
    struct { double x, y; int r, g, b; } const inv[] = {
        {0.64,   0.33,   0xff, 0x5a, 0x2c},     // new ColorXY(0.64, 0.33)...
        {0.30,   0.60,   0x9b, 0xff, 0x43},
        {0.15,   0.06,   0x32, 0x2e, 0xff},
        {0.3127, 0.3290, 0xf5, 0xfe, 0xff},
        {0.4573, 0.41,   0xff, 0xcf, 0x78},
        {0.2,    0.3,    0x7c, 0xe4, 0xff},
        {0.6915, 0.3083, 0xff, 0x27, 0x00},     // Hue gamut C corners
        {0.17,   0.7,    0x00, 0xff, 0x41},
        {0.1532, 0.0475, 0x39, 0x00, 0xff},
        {0.7006, 0.2993, 0xff, 0x00, 0x00},     // what z2m sends for #ff0000
        {0.5416, 0.434,  0xff, 0xb4, 0x00},     // ... for #ffb400
        {0.3227, 0.329,  0xff, 0xff, 0xff},     // ... for #ffffff
    };
    for (const auto& e : inv) {
        if (!(zhc::color::xy_to_rgb(e.x, e.y, c) && same(c, e.r, e.g, e.b))) {
            std::printf("xy_to_rgb(%g, %g) -> %02x%02x%02x, want %02x%02x%02x\n", e.x, e.y, c.r, c.g, c.b, e.r, e.g, e.b);
            assert(false);
        }
    }
    assert(!zhc::color::xy_to_rgb(0.3, 0.0, c));
    assert(!zhc::color::xy_to_rgb(-0.1, 0.3, c));
    assert(!zhc::color::xy_to_rgb(0.7, 0.5, c));
    assert(!zhc::color::xy_to_rgb(std::nan(""), 0.3, c));
    // A denormal y overflows x / y to infinity: no colour, not black (the wire
    // never carries one, its smallest y is 1 / 65535).
    assert(!zhc::color::xy_to_rgb(0.3, 1e-320, c));

    // sRGB -> xy is z2m's too: ColorRGB.fromHex(hex).gammaCorrected().toXY().rounded(4).
    double x = 0, y = 0;
    assert(zhc::color::rgb_to_xy(Rgb{255, 0, 0}, x, y) && x == 0.7006 && y == 0.2993);
    assert(zhc::color::rgb_to_xy(Rgb{0, 255, 0}, x, y) && x == 0.1724 && y == 0.7468);
    assert(zhc::color::rgb_to_xy(Rgb{0, 0, 255}, x, y) && x == 0.1355 && y == 0.0399);
    assert(zhc::color::rgb_to_xy(Rgb{255, 255, 255}, x, y) && x == 0.3227 && y == 0.329);
    assert(zhc::color::rgb_to_xy(Rgb{0xff, 0xb4, 0x00}, x, y) && x == 0.5416 && y == 0.434);
    assert(zhc::color::rgb_to_xy(Rgb{0xff, 0x8a, 0x3d}, x, y) && x == 0.5775 && y == 0.3702);
    assert(zhc::color::rgb_to_xy(Rgb{0x80, 0x80, 0x80}, x, y) && x == 0.3227 && y == 0.329);   // brightness is not colour
    assert(!zhc::color::rgb_to_xy(Rgb{0, 0, 0}, x, y));

    // The wire: x * 65535 rounded (mapNumberRange) out, and back as z2m reads it
    // (mapNumberRange(currentX, 0, 65535, 0, 1, 4)).
    assert(zhc::color::xy_to_wire(0.5416) == 35494 && zhc::color::xy_to_wire(0.434) == 28442);
    assert(zhc::color::xy_from_wire(35494) == 0.5416 && zhc::color::xy_from_wire(28442) == 0.434);
    assert(zhc::color::xy_from_wire(0) == 0.0 && zhc::color::xy_from_wire(65535) == 1.0);

    // The round trip a write takes: hex -> xy -> wire -> hub read-back. The colour comes back
    // at full brightness (the max channel 255); z2m's own pair (gammaCorrected, gammaUncorrected)
    // is exact there. Values: fromHex(h).gammaCorrected().toXY().rounded(4), x16 = round(x * 65535),
    // then ColorXY(round(x16 / 65535, 4), ...).toRGB().gammaUncorrected().toHEX().
    struct { int r, g, b; std::uint16_t x16, y16; int br, bg, bb; } const trip[] = {
        {0xff, 0x00, 0x00, 45914, 19615, 0xff, 0x00, 0x00},
        {0x00, 0xff, 0x00, 11298, 48942, 0x00, 0xff, 0x00},
        {0x00, 0x00, 0xff,  8880,  2615, 0x00, 0x00, 0xff},
        {0xff, 0xff, 0xff, 21148, 21561, 0xff, 0xff, 0xff},
        {0xff, 0xb4, 0x00, 35494, 28442, 0xff, 0xb4, 0x00},
        {0xff, 0x80, 0x00, 40055, 24576, 0xff, 0x80, 0x00},
        {0xff, 0x69, 0xb4, 30742, 16181, 0xff, 0x69, 0xb4},
        {0xff, 0x8a, 0x3d, 37846, 24261, 0xff, 0x8a, 0x3d},
        {0x80, 0xff, 0xff, 13127, 22197, 0x80, 0xff, 0xff},
        {0x34, 0xc7, 0x59, 12563, 39157, 0x45, 0xff, 0x74},     // not full brightness: comes back at full
        {0x40, 0x00, 0x00, 45914, 19615, 0xff, 0x00, 0x00},     // a dark red is red
        {0x33, 0x66, 0xcc, 10545,  9542, 0x42, 0x81, 0xff},     // out of the wide gamut: nearest in-gamut
    };
    for (const auto& e : trip) {
        const Rgb in{static_cast<std::uint8_t>(e.r), static_cast<std::uint8_t>(e.g), static_cast<std::uint8_t>(e.b)};
        double fx = 0, fy = 0;
        assert(zhc::color::rgb_to_xy(in, fx, fy));
        if (zhc::color::xy_to_wire(fx) != e.x16 || zhc::color::xy_to_wire(fy) != e.y16) {
            std::printf("wire %02x%02x%02x -> %u,%u want %u,%u\n", e.r, e.g, e.b, zhc::color::xy_to_wire(fx),
                        zhc::color::xy_to_wire(fy), e.x16, e.y16);
            assert(false);
        }
        assert(zhc::color::xy_to_rgb(zhc::color::xy_from_wire(e.x16), zhc::color::xy_from_wire(e.y16), c));
        if (!same(c, e.br, e.bg, e.bb)) {
            std::printf("read-back of %02x%02x%02x -> %02x%02x%02x, want %02x%02x%02x\n", e.r, e.g, e.b, c.r, c.g, c.b,
                        e.br, e.bg, e.bb);
            assert(false);
        }
    }

    // hue / saturation at full value; half saturation pins the rounding (127.5 -> 128).
    assert(same(zhc::color::hs_to_rgb(0.0f, 1.0f), 255, 0, 0));
    assert(same(zhc::color::hs_to_rgb(120.0f, 1.0f), 0, 255, 0));
    assert(same(zhc::color::hs_to_rgb(240.0f, 1.0f), 0, 0, 255));
    assert(same(zhc::color::hs_to_rgb(360.0f, 1.0f), 255, 0, 0));
    assert(same(zhc::color::hs_to_rgb(0.0f, 0.0f), 255, 255, 255));
    assert(same(zhc::color::hs_to_rgb(0.0f, 0.5f), 255, 128, 128));
    double h = 0, s = 0;
    zhc::color::rgb_to_hs(Rgb{0xff, 0x95, 0x00}, h, s);
    assert(std::fabs(h - 35.0f) < 0.5f && std::fabs(s - 1.0f) < 0.01f);
    zhc::color::rgb_to_hs(Rgb{0x80, 0x80, 0x80}, h, s);
    assert(s == 0.0f);

    // Branches the vectors above do not reach: g- and b-dominant hue, the hue wrap
    // below 0, sub-full saturation (the Green, Blue and Pink presets), the
    // saturation clamp, NaN hue, a seven-character string with no '#', and x == 0.
    zhc::color::rgb_to_hs(Rgb{0x34, 0xc7, 0x59}, h, s);
    assert(std::fabs(h - 135.1f) < 0.5f && std::fabs(s - 0.739f) < 0.01f);
    zhc::color::rgb_to_hs(Rgb{0x0a, 0x84, 0xff}, h, s);
    assert(std::fabs(h - 210.1f) < 0.5f && std::fabs(s - 0.961f) < 0.01f);
    zhc::color::rgb_to_hs(Rgb{0xff, 0x2d, 0x55}, h, s);
    assert(std::fabs(h - 348.6f) < 0.5f && std::fabs(s - 0.824f) < 0.01f);
    assert(same(zhc::color::hs_to_rgb(-30.0f, 1.0f), 255, 0, 128));
    assert(same(zhc::color::hs_to_rgb(30.0f, 7.0f), 255, 128, 0));
    assert(same(zhc::color::hs_to_rgb(std::nanf(""), 1.0f), 255, 0, 0));
    assert(!zhc::color::parse_hex("0ff8a3d", c));
    assert(!zhc::color::xy_to_rgb(0.0, 0.3, c));
    std::puts("color_hex: all passed");
    return 0;
}
