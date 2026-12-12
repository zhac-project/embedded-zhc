// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0504B RGBW v2. z2m-source: tuya.ts #TS0504B.
// z2m = tuyaLight({colorTemp: {range: [454, 500], startup: false}, color: true}) + tzLocal.TS0504B_color (tuya.ts:5856): on/off,
// brightness (+ tuya 0xF000 report), color_temp 454..500, colour as xy (applyRedFix: xy 0.701 / 0.299 goes out as 0.7006 / 0.2993),
// effect with colorloop, do_not_disturb, color_power_on_behavior. configureReporting is off: no binds, no reporting; light.ts
// configure reads colorCapabilities and colorTempPhysicalMin / Max (kConfigReadLightColor). color_mode is what fz.color_colortemp
// publishes (z2m has no expose for it; the hub lists it).
// TS0504B_color (tuya.ts:1256-1282): a colour that is white sends lightingColorCtrl tuyaRgbMode {enable: 0} (the bulb's white
// channel) and no colour command; any other colour is tz.light_color. White is rgb (1, 1, 1) (255 / 255 each: #FFFFFF, "rgb(255,
// 255, 255)"; {r: 1, g: 1, b: 1} is not white), or xy with x 0.3125 (z2m frontend white) or y 0.32894736842105265 or x 0.323 or y
// 0.329 (Home Assistant white picker) — `||`, one axis is enough. The hub's colour keys: color_xy "x,y", color_hex, color.
#include <cstdlib>
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "zhc/color_hex.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels[] = { "TS0504B" };

bool tz_ts0504b_white(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (in.type != ValueType::StringRef || !in.str || out.size() < 4) return false;
    bool white = false;
    if (key == "color_xy") {
        char* end = nullptr;
        const double x = std::strtod(in.str, &end);
        if (end == in.str || *end != ',') return false;
        const char* p = end + 1;
        const double y = std::strtod(p, &end);
        if (end == p || *end != '\0') return false;
        white = x == 0.3125 || y == 0.32894736842105265 || x == 0.323 || y == 0.329;
    } else if (key == "color_hex" || key == "color") {
        ::zhc::color::Rgb rgb{};
        if (!(key == "color" ? ::zhc::color::parse_color(in.str, rgb) : ::zhc::color::parse_hex(in.str, rgb))) return false;
        white = rgb.r == 255 && rgb.g == 255 && rgb.b == 255;
    }
    if (!white) return false;   // not white: the colour writer behind this one (tz.light_color)
    out[0] = 0x01; out[1] = 0x00; out[2] = 0xF0; out[3] = 0x00;   // tuyaRgbMode {enable: 0}
    out_size = 4;
    return true;
}
constexpr TzConverter kTzWhite{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0xF0,
    .fn = &tz_ts0504b_white, .user_config = nullptr };

const TzConverter* const kTz[] = {
    &kTzWhite,
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };

constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0, ExposeCategory::State, 454, 500, 0},
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};
}

extern const PreparedDefinition kDefTS0504B{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0504B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=::zhc::tuya::kFzTuyaLightColor,
    .from_zigbee_count=sizeof(::zhc::tuya::kFzTuyaLightColor)/sizeof(::zhc::tuya::kFzTuyaLightColor[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
