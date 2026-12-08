// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Colour maths for `color` / `color_hex` ("#rrggbb": the light's colour at
// full brightness). Header-only, no allocation.
//  - RGB <-> xy is z2m's, both ways, so a colour written through any key reads
//    back as the colour that was written (zigbee-herdsman-converters
//    src/lib/color.ts, v26.139.0):
//      rgb_to_xy  ColorRGB.gammaCorrected().toXY().rounded(4): sRGB curve to
//                 linear, the wide-gamut D65 matrix, x and y to 4 decimals;
//      xy_to_rgb  ColorXY.toRGB().gammaUncorrected().toHEX(): the inverse
//                 matrix at full brightness (the brightest channel scaled to
//                 1), then the sRGB curve back. z2m's gammaUncorrected is the
//                 exact pair of its gammaCorrected; toRGB() alone (what z2m's
//                 Hue gradient decode uses) does not invert a write.
//    xy_to_wire / xy_from_wire are z2m's mapNumberRange to and from the u16
//    attribute (x * 65535 rounded; read back to 4 decimals).
//  - hue (degrees) / saturation (0..1) <-> sRGB at full value (HSV);
//    rgb_to_hs is ColorRGB.toHSV().
//  - parse_rgb_func / parse_color: the readable `color` values "rgb(r, g, b)" and
//    "#rrggbb".
#pragma once

#include <cmath>
#include <cstdint>

namespace zhc::color {

struct Rgb { std::uint8_t r{0}, g{0}, b{0}; };

namespace detail {
inline int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
inline double gamma_corrected(double v) {     // z2m gammaCorrected: sRGB -> linear
    return v > 0.04045 ? std::pow((v + 0.055) / (1.0 + 0.055), 2.4) : v / 12.92;
}
inline double gamma_uncorrected(double v) {   // z2m gammaUncorrected: linear -> sRGB
    return v <= 0.0031308 ? 12.92 * v : (1.0 + 0.055) * std::pow(v, 1.0 / 2.4) - 0.055;
}
inline double round4(double v) { return std::floor(v * 10000.0 + 0.5) / 10000.0; }   // utils.precisionRound(v, 4)
inline std::uint8_t to_byte(float c) {
    if (!(c > 0.0f)) return 0;
    if (c >= 1.0f) return 255;
    return static_cast<std::uint8_t>(c * 255.0f + 0.5f);
}
inline std::uint8_t to_byte(double c) {       // ColorRGB.toHEX: (c * 255).toFixed(0)
    if (!(c > 0.0)) return 0;
    if (c >= 1.0) return 255;
    return static_cast<std::uint8_t>(c * 255.0 + 0.5);
}
}  // namespace detail

// "#rrggbb" in either case, exactly seven characters; anything else is refused.
// `out` is left untouched when false.
// "#000000" parses: refusing black (no colour) is the caller's job.
inline bool parse_hex(const char* s, Rgb& out) {
    if (!s || s[0] != '#') return false;
    int v[6];
    for (int i = 0; i < 6; i++) {          // stops at the first non-digit, NUL included
        v[i] = detail::hex_digit(s[i + 1]);
        if (v[i] < 0) return false;
    }
    if (s[7] != '\0') return false;
    out.r = static_cast<std::uint8_t>(v[0] * 16 + v[1]);
    out.g = static_cast<std::uint8_t>(v[2] * 16 + v[3]);
    out.b = static_cast<std::uint8_t>(v[4] * 16 + v[5]);
    return true;
}

// "rgb(r, g, b)": "rgb" in any case, r g b whole numbers 0..255 (up to three
// digits), spaces allowed after "(", around "," and before ")", nothing else
// and nothing after the ")". `out` is left untouched when false. "rgb(0,0,0)"
// parses: refusing black is the caller's job.
inline bool parse_rgb_func(const char* s, Rgb& out) {
    if (!s) return false;
    auto low = [](char c) { return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 32) : c; };
    if (!(low(s[0]) == 'r' && low(s[1]) == 'g' && low(s[2]) == 'b' && s[3] == '(')) return false;
    const char* p = s + 4;
    int v[3];
    for (int i = 0; i < 3; i++) {
        while (*p == ' ') p++;
        int digits = 0, n = 0;
        for (; *p >= '0' && *p <= '9' && digits < 4; p++, digits++) n = n * 10 + (*p - '0');
        if (digits == 0 || digits > 3 || n > 255) return false;
        while (*p == ' ') p++;
        if (*p != (i < 2 ? ',' : ')')) return false;
        p++;
        v[i] = n;
    }
    if (*p != '\0') return false;
    out.r = static_cast<std::uint8_t>(v[0]);
    out.g = static_cast<std::uint8_t>(v[1]);
    out.b = static_cast<std::uint8_t>(v[2]);
    return true;
}

// A `color` value: "rgb(r, g, b)", "#rrggbb" or "rrggbb" (either case); anything
// else is refused and `out` is left untouched. Black parses (see above).
inline bool parse_color(const char* s, Rgb& out) {
    if (!s) return false;
    if (s[0] == '#') return parse_hex(s, out);
    if (parse_rgb_func(s, out)) return true;
    char hex[8] = {'#'};                    // bare "rrggbb": exactly six characters
    int n = 0;
    while (n < 7 && s[n]) n++;
    if (n != 6) return false;
    for (int i = 0; i < 6; i++) hex[i + 1] = s[i];
    hex[7] = '\0';
    return parse_hex(hex, out);
}

// Lower-case "#rrggbb" and its terminating NUL.
inline void format_hex(const Rgb& c, char (&out)[8]) {
    static constexpr char kDigits[] = "0123456789abcdef";
    const std::uint8_t v[3] = {c.r, c.g, c.b};
    out[0] = '#';
    for (int i = 0; i < 3; i++) {
        out[1 + 2 * i] = kDigits[v[i] >> 4];
        out[2 + 2 * i] = kDigits[v[i] & 0x0F];
    }
    out[7] = '\0';
}

// CIE xy -> sRGB, z2m's ColorXY.toRGB().gammaUncorrected().toHEX(): the colour
// at full brightness (the brightest channel is 255). Wide-gamut points outside
// sRGB land on the nearest channel clamp, as z2m's. False when (x, y) is no
// colour: x or y not above 0, x + y above 1, not a number, or y so small that
// 1 / y overflows. `out` is left untouched when false.
inline bool xy_to_rgb(double x, double y, Rgb& out) {
    if (!(x > 0.0) || !(y > 0.0) || !(x + y <= 1.0)) return false;
    const double Y = 1.0, z = 1.0 - x - y;
    const double X = (Y / y) * x, Z = (Y / y) * z;
    if (!std::isfinite(X) || !std::isfinite(Z)) return false;
    double red   = X *  1.656492 - Y * 0.354851 - Z * 0.255038;
    double green = X * -0.707196 + Y * 1.655397 + Z * 0.036152;
    double blue  = X *  0.051713 - Y * 0.121364 + Z * 1.01153;
    if (red > blue && red > green && red > 1.0) {
        green = green / red; blue = blue / red; red = 1.0;
    } else if (green > blue && green > red && green > 1.0) {
        red = red / green; blue = blue / green; green = 1.0;
    } else if (blue > red && blue > green && blue > 1.0) {
        red = red / blue; green = green / blue; blue = 1.0;
    }
    if (std::isnan(red) || red < 0.0) red = 0.0;
    if (std::isnan(green) || green < 0.0) green = 0.0;
    if (std::isnan(blue) || blue < 0.0) blue = 0.0;
    out.r = detail::to_byte(detail::gamma_uncorrected(red));
    out.g = detail::to_byte(detail::gamma_uncorrected(green));
    out.b = detail::to_byte(detail::gamma_uncorrected(blue));
    return true;
}

// sRGB -> CIE xy, z2m's ColorRGB.gammaCorrected().toXY().rounded(4) (the
// conversion z2m's `color` write sends): sRGB curve to linear, then the
// wide-gamut D65 matrix, x and y rounded half up to 4 decimals. Double, so the
// rounding lands where z2m's does. False for black (no chromaticity); `x` and
// `y` are left untouched then.
inline bool rgb_to_xy(const Rgb& c, double& x, double& y) {
    const double r = detail::gamma_corrected(c.r / 255.0);
    const double g = detail::gamma_corrected(c.g / 255.0);
    const double b = detail::gamma_corrected(c.b / 255.0);
    const double X = r * 0.664511 + g * 0.154324 + b * 0.162028;
    const double Y = r * 0.283881 + g * 0.668433 + b * 0.047685;
    const double Z = r * 0.000088 + g * 0.07231 + b * 0.986039;
    const double sum = X + Y + Z;
    if (!(sum > 0.0)) return false;
    x = detail::round4(X / sum);
    y = detail::round4(Y / sum);
    return true;
}

// xy as the ZCL u16 attribute: z2m's utils.mapNumberRange(v, 0, 1, 0, 65535) on
// the way out (round half up, clamped to the field), and mapNumberRange(attr, 0,
// 65535, 0, 1, 4) on the way in (4 decimals), which is what z2m's state holds.
inline std::uint16_t xy_to_wire(double v) {
    const double w = std::floor(v * 65535.0 + 0.5);
    return w <= 0.0 ? 0 : (w >= 65535.0 ? 65535 : static_cast<std::uint16_t>(w));
}
inline double xy_from_wire(std::uint16_t v) { return detail::round4(v / 65535.0); }

// Hue in degrees (any value, wrapped), saturation 0..1 (clamped), full value.
inline Rgb hs_to_rgb(float hue_deg, float sat01) {
    float s = sat01 > 0.0f ? (sat01 < 1.0f ? sat01 : 1.0f) : 0.0f;
    float h = std::fmod(hue_deg, 360.0f);
    if (h < 0.0f) h += 360.0f;
    if (!(h >= 0.0f)) h = 0.0f;   // NaN
    auto f = [&](float n) {
        const float k = std::fmod(n + h / 60.0f, 6.0f);
        float t = k < 4.0f - k ? k : 4.0f - k;
        if (t > 1.0f) t = 1.0f;
        if (t < 0.0f) t = 0.0f;
        return 1.0f - s * t;
    };
    return Rgb{detail::to_byte(f(5.0f)), detail::to_byte(f(3.0f)), detail::to_byte(f(1.0f))};
}

// sRGB -> hue in degrees [0, 360) and saturation 0..1 (HSV; value dropped), z2m's
// ColorRGB.toHSV() in double (z2m multiplies by 360 and 100; the callers map them
// with mapNumberRange, whose rounding is sensitive to the last bit).
inline void rgb_to_hs(const Rgb& c, double& hue_deg, double& sat01) {
    const double r = c.r / 255.0, g = c.g / 255.0, b = c.b / 255.0;
    const double mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
    const double mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
    const double d = mx - mn;
    double h = 0.0;
    if (mx == mn)      h = 0.0;
    else if (mx == r)  h = (g - b + d * (g < b ? 6 : 0)) / (6 * d);
    else if (mx == g)  h = (b - r + d * 2) / (6 * d);
    else               h = (r - g + d * 4) / (6 * d);
    hue_deg = std::fmod(h * 360.0, 360.0);
    sat01 = mx == 0.0 ? 0.0 : d / mx;
}

}  // namespace zhc::color
