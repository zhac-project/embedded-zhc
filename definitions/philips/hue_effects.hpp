// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Hue effects and gradients (philips.m.light hueEffect / gradient): the rows and converters a Philips light adds.
// Everything goes out as manuSpecificPhilips2 (0xFC03, manufacturer code 0x100B) command multiColor (0x00) with
// the Hue state blob as its payload, frame control 0x05 (cluster-specific, manufacturer-specific, default response
// on: herdsman sets disableDefaultResponse only for commands that have a response). The blob: a u16 LE flag word,
// then the flagged fields in wire order onOff, brightness, mirek, xy, fadeSpeed, effectType, gradientColors,
// effectSpeed, gradientParams (philips.ts HUE_DATA_TYPES).
//
// Converters (one key each; sibling keys of the same message come through tz_take, W6-T1):
//   effect          kTzHueEffect: the Hue effects ({onOff, effectType} + effectSpeed from the message's
//                   effect_speed), then a state read 1 s later with code 0x100B; none / stop_hue_effect = the Hue
//                   stop; finish_effect / stop_effect = the Hue stop and the identify stop (two frames, z2m's
//                   order; the main frame is the one that stops what runs: the Hue stop while a Hue effect runs
//                   (kept `effect`), else the identify stop). It declines the identify effects (blink, breathe,
//                   okay, channel_change), which generic::kTzEffect after it sends as genIdentify triggerEffect.
//   effect_speed    kTzEffectSpeed ({effectSpeed}).
//   effect_color    kTzEffectColor ({colorXY}, + the running effect from the kept `effect` — `effect_<label>`
//                   first on a multi-light definition — as z2m re-sends it, then the state read).
//   gradient_scene  kTzGradientScene (z2m's fixed scene blobs).
//   gradient        kTzGradient (a JSON list of 1..9 "#rrggbb", sent in reverse order as z2m's gradient({reverse});
//                   the message's gradient_style rides in the same frame).
//   gradient_style  kTzGradientStyle (with gradient in the message: that frame; alone: re-sends the kept gradient
//                   with the style, as z2m's gradient converter; z2m's own routing sends nothing for this key
//                   alone). A kept gradient that came from a 0xFC03 report (wire order, as z2m publishes it) is
//                   re-sent reversed; long texts are not kept over a hub restart, so until the next `gradient`
//                   write the key sends nothing.
//   gradient_scale  kTzGradientScale / gradient_offset kTzGradientOffset ({gradientParams}: both from the message,
//                   else the other field at z2m's default: offset 0 / scale 1).
//   0xFC03 state    kFzPhilips2State (z2m manuSpecificPhilips2Fz): effect, effect_speed, gradient, gradient_style,
//                   gradient_scale, gradient_offset.
// Kept out of _shared.hpp so an edit here does not rebuild every definition.
//
// z2m-source: lib/philips.ts light() (hueEffect, gradient), philipsTz.effect / gradient / gradient_scene,
//             philipsLightTz (philips2Keys), manuSpecificPhilips2Fz, EncodeManuSpecificPhilips2.

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::philips {

inline constexpr std::uint16_t kClusterPhilips2 = 0xFC03;
inline constexpr std::uint16_t kSignifyCode     = 0x100B;

// effect values (philips.ts light(): base, + fireplace / colorloop with colour, + the Hue effects and stops).
inline constexpr const char* kHueEffectsWhite[] = {
    "blink", "breathe", "okay", "channel_change", "candle", "sunset", "sunrise", "sparkle", "opal", "glisten",
    "underwater", "cosmos", "sunbeam", "enchant", "none", "finish_effect", "stop_effect", "stop_hue_effect"};
inline constexpr const char* kHueEffectsColor[] = {
    "blink", "breathe", "okay", "channel_change", "candle", "fireplace", "colorloop", "sunset", "sunrise",
    "sparkle", "opal", "glisten", "underwater", "cosmos", "sunbeam", "enchant", "none", "finish_effect",
    "stop_effect", "stop_hue_effect"};
inline constexpr const char* kGradientStyleValues[] = {"linear", "scattered", "mirrored"};
// gradientScenes keys, in z2m's order (payloads in hue_effects.cpp, same order).
inline constexpr const char* kGradientSceneNames[] = {
    "blossom", "crocus", "precious", "narcissa", "beginnings", "first_light",
    "horizon", "valley_dawn", "sunflare", "emerald_flutter", "memento", "resplendent",
    "scarlet_dream", "lovebirds", "smitten", "glitz_and_glam", "promise", "ruby_romance",
    "city_of_love", "honolulu", "savanna_sunset", "golden_pond", "runy_glow", "tropical_twilight",
    "miami", "cancun", "rio", "chinatown", "ibiza", "osaka",
    "tokyo", "motown", "fairfax", "galaxy", "starlight", "blood moon",
    "artic_aurora", "moonlight", "nebula", "sundown", "blue_lagoon", "palm_beach",
    "lake_placid", "mountain_breeze", "lake_mist", "ocean_dawn", "frosty_dawn", "sunday_morning",
    "emerald_isle", "spring_blossom", "midsummer_sun", "autumn_gold", "spring_lake", "winter_mountain",
    "midwinter", "amber_bloom", "lily", "painted_sky", "winter_beauty", "orange_fields",
    "forest_adventure", "blue_planet", "soho", "vapor_wave", "magneto", "tyrell",
    "disturbia", "hal", "golden_star", "under_the_tree", "silent_night", "rosy_sparkle",
    "festive_fun", "colour_burst", "crystalline",
};

// e.enum("effect", ea.STATE_SET, effects) — no description in z2m.
inline constexpr Expose kExposeHueEffectWhite{
    "effect", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kHueEffectsWhite,
    sizeof(kHueEffectsWhite) / sizeof(kHueEffectsWhite[0])};
inline constexpr Expose kExposeHueEffectColor{
    "effect", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kHueEffectsColor,
    sizeof(kHueEffectsColor) / sizeof(kHueEffectsColor[0])};
// e.effect() (m.light effect: true, philips.m.light({hueEffect: false})): the identify effects, set only.
inline constexpr Expose kExposeIdentifyEffect{
    "effect", ExposeType::Enum, Access::Set, nullptr,
    "Triggers an effect on the light (e.g. make light blink for a few seconds)", generic::kIdentifyEffectValues,
    sizeof(generic::kIdentifyEffectValues) / sizeof(generic::kIdentifyEffectValues[0])};
// Numeric effect_speed STATE_SET 0..1 step 0.01 (the step is below the row's integer resolution: unset).
inline constexpr Expose kExposeEffectSpeed{
    "effect_speed", ExposeType::Numeric, Access::StateSet, nullptr,
    "Animation speed for the active effect (0=slowest, 1=fastest)", nullptr, 0, ExposeCategory::State, 0, 1, 0};
inline constexpr Expose kExposeEffectColor{
    "effect_color", ExposeType::String, Access::Set, nullptr,
    "Set the base color of the active effect without stopping it (hex e.g. #FF4400, or JSON {\"x\":0.6,\"y\":0.3})",
    nullptr, 0};
// gradient_scene (deprecated in z2m, still exposed), set only.
inline constexpr Expose kExposeGradientScene{
    "gradient_scene", ExposeType::Enum, Access::Set, nullptr, nullptr, kGradientSceneNames,
    sizeof(kGradientSceneNames) / sizeof(kGradientSceneNames[0])};
// e.list("gradient", ea.ALL, text hex), 1..9 entries: JSON text (C10 list values).
inline constexpr Expose kExposeGradient{
    "gradient", ExposeType::String, Access::StateSet, nullptr, "List of RGB HEX colors", nullptr, 0};
inline constexpr Expose kExposeGradientStyle{
    "gradient_style", ExposeType::Enum, Access::StateSet, nullptr,
    "Gradient rendering style: linear (smooth blend), scattered (color per segment), mirrored (symmetric from "
    "center)", kGradientStyleValues, sizeof(kGradientStyleValues) / sizeof(kGradientStyleValues[0])};
// Numerics 0..31 step 0.125 (5.3 fixed point on the wire), set only.
inline constexpr Expose kExposeGradientScale{
    "gradient_scale", ExposeType::Numeric, Access::Set, nullptr,
    "Gradient scale (0=auto fit, 1.0+=number of colors visible)", nullptr, 0, ExposeCategory::State, 0, 31, 0};
inline constexpr Expose kExposeGradientOffset{
    "gradient_offset", ExposeType::Numeric, Access::Set, nullptr,
    "Gradient color offset (0=start from first color)", nullptr, 0, ExposeCategory::State, 0, 31, 0};

extern const FzConverter kFzPhilips2State;
extern const TzConverter kTzHueEffect;
extern const TzConverter kTzEffectSpeed;
extern const TzConverter kTzEffectColor;
extern const TzConverter kTzGradientScene;
extern const TzConverter kTzGradient;
extern const TzConverter kTzGradientStyle;
extern const TzConverter kTzGradientScale;
extern const TzConverter kTzGradientOffset;

}  // namespace zhc::devices::philips
