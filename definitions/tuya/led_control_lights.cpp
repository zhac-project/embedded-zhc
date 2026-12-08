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
// One frame per key here (the hub sends one frame per write): the colour-temperature and colour commands go
// out without the tuyaRgbMode switch before them and without the trailing moveToLevel; the kept hue /
// saturation / brightness / color_mode are the hub's shadow (ctx.state_text = z2m meta.state). A brightness
// write in colour mode carries the new level (z2m resends the kept one: it reads `value` only from an object).
// The keys the converter does not take (color_xy, color_x / color_y) fall to the generic colour writer, which
// also makes the hub's colour card writable, as on Skydance WZ5_dim_2.
// fromZigbee [fz.on_off, tuya.fz.led_controller, fz.brightness, …tuyaLight]: led_controller decodes
// lightingColorCtrl tuyaRgbMode (0xF000: 1 → color_mode hs, else color_temp) and tuyaBrightness (0xF001 →
// brightness); colorTemperature / hue / saturation are fz.color_colortemp's (kFzColor).
// Configure as z2m: no binds / reporting, light.ts configure reads (colorCapabilities, colorTempPhysicalMin /
// Max).
// z2m-source: lidl.ts #14149505L/14149506L_2; tuya.ts #TS0505A_led; tuya.ts (lib) led_control, led_controller
#include <cmath>
#include <cstdlib>
#include <cstring>
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kTzColorRedFix
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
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
bool color_temp_mode(const RuntimeContext& ctx) {
    return ctx.state_index("color_mode", kColorModes, sizeof(kColorModes) / sizeof(kColorModes[0])) == 2;
}
// 0x06 tuyaMoveToHueAndSaturationBrightness: hue u8, saturation u8, transtime u16, brightness u8.
bool hs_brightness(std::span<std::uint8_t> out, std::size_t& out_size, std::uint8_t hue, std::uint8_t sat,
                   std::uint8_t bri) {
    if (!led_header(out, 0x06, 5, out_size)) return false;
    out[3] = hue; out[4] = sat; out[5] = 0x00; out[6] = 0x00; out[7] = bri;
    return true;
}

// brightness in color_temp mode: genLevelCtrl moveToLevel {level, transtime 0, optionsMask 0, optionsOverride 0}.
// Any other mode: not claimed (the colour converter below sends it).
bool tz_led_level(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    if (!color_temp_mode(ctx) || !number_of(in, v)) return false;
    if (!led_header(out, 0x00, 5, out_size)) return false;
    out[3] = to_u8(v);
    out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
    return true;
}

bool tz_led_colour(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const auto* cfg = static_cast<const LedControlCfg*>(self.user_config);
    if (key == "color_temp") {
        const std::int32_t mireds = color_temp_to_send(def, in);
        if (mireds < 0) return false;
        // utils.mapNumberRange(value, 500, 154, 0, 254), rounded.
        const double sent = cfg->mireds ? mireds : std::floor((500.0 - mireds) * 254.0 / 346.0 + 0.5);
        if (sent < 0 || sent > 0xFFFF) return false;
        const auto ct = static_cast<std::uint16_t>(sent);
        if (!led_header(out, 0x0A, 6, out_size)) return false;   // moveToColorTemp
        out[3] = static_cast<std::uint8_t>(ct & 0xFF); out[4] = static_cast<std::uint8_t>(ct >> 8);
        out[5] = 0x00; out[6] = 0x00; out[7] = 0x00; out[8] = 0x00;
        return true;
    }
    std::uint8_t hue = kept_u8(ctx, "hue", 100), sat = kept_u8(ctx, "saturation", 100);
    std::uint8_t bri = kept_u8(ctx, "brightness", 100);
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
    return hs_brightness(out, out_size, hue, sat, bri);
}

constexpr TzConverter kTzLedLevel{
    .key = "brightness", .cluster = "genLevelCtrl", .cluster_id = 0x0008,
    .command_id = 0x00, .fn = &tz_led_level, .user_config = nullptr };
constexpr TzConverter kTzLedColourMireds{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0x06, .fn = &tz_led_colour, .user_config = &kMireds };
constexpr TzConverter kTzLedColourMapped{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300,
    .command_id = 0x06, .fn = &tz_led_colour, .user_config = &kMapped };

// tuya.fz.led_controller: tuyaRgbMode 0xF000 (1 → hs, else color_temp), tuyaBrightness 0xF001.
bool fz_led_controller(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("61440"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::StringRef; o.str = v->u == 1 ? kColorModes[0] : kColorModes[2];
        out.put("color_mode", o);
        any = true;
    }
    if (const Value* v = msg.payload.find("61441"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Uint; o.u = v->u;
        out.put("brightness", o);
        any = true;
    }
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

// The frame's tuyaRgbMode wins over a remembered mode (kFzColor runs first).
const FzConverter* const kFz[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &kFzLedController,
    &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTzLidl[] = {
    &kTzOnOff, &kTzLedLevel, &kTzLedColourMireds, &kTzColorRedFix, &kTzEffect, &kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
const TzConverter* const kTzLed[] = {
    &kTzOnOff, &kTzLedLevel, &kTzLedColourMapped, &kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb };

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
};
}  // namespace zhc::devices::tuya
