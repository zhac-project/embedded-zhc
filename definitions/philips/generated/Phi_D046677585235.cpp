// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 046677585235 — auto-generated.
// Hue Dymera indoor and outdoor wall light
// z2m-source: philips.ts #046677585235
//   m.deviceEndpoints({endpoints: {top: 11, bottom: 12}})
//   philips.m.light({colorTemp: {range: [153, 500]}, color: true, endpointNames: ["top", "bottom"]})
//     (color modes xy + hs, enhancedHue; hueEffect; powerOnBehavior; colorTemp startup)
//   m.identify({endpointNames: ["top", "bottom"]})
//
// Two lights on endpoints 11 / 12 (the port mapped 1 / 2 and bound endpoint 1, which the lamp has
// not got). Per light, as z2m names them: state, brightness, color_temp (153-500 mired),
// color_temp_startup, the colour (color_<label> flattened as ZHAC does: color_x / color_y / hue /
// saturation) and power_on_behavior. m.light configures no reporting; the port's light binds
// (genOnOff / genLevelCtrl / lightingColorCtrl, as every ZHAC Hue light) move to 11 and 12.
// Per light also z2m's Hue effects (W4, hue_effects.hpp): effect_<label> (colour list), effect_speed_<label>,
// effect_color_<label> over manuSpecificPhilips2 on that light's endpoint. DEFERRED: identify_<label> —
// round-level class.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::philips {
namespace {
constexpr const char* kModels_D046677585235[] = { "LCW004", "LCW005" };
constexpr ::zhc::EndpointLabel kEndpoints_D046677585235[] = { {"top", 11}, {"bottom", 12} };
const FzConverter* const kFz_D046677585235[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
};
const TzConverter* const kTz_D046677585235[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define LIGHT(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}, \
    {"color_temp_" l, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
     ExposeCategory::State, 153, 500, 1}, \
    {"color_temp_startup_" l, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
     ExposeCategory::Config, 153, 500, 1}, \
    {"color_x_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"color_y_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"hue_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"saturation_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"effect_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kHueEffectsColor, \
     sizeof(kHueEffectsColor) / sizeof(kHueEffectsColor[0])}, \
    {"effect_speed_" l, ExposeType::Numeric, Access::StateSet, nullptr, kExposeEffectSpeed.description, nullptr, 0, \
     ExposeCategory::State, 0, 1, 0}, \
    {"effect_color_" l, ExposeType::String, Access::Set, nullptr, kExposeEffectColor.description, nullptr, 0}
constexpr Expose kExposes_D046677585235[] = { LIGHT("top"), LIGHT("bottom") };
#undef LIGHT
constexpr BindingSpec kBindings_D046677585235[] = {
    {11, 0x0006}, {11, 0x0008}, {11, 0x0300},
    {12, 0x0006}, {12, 0x0008}, {12, 0x0300},
};
}  // namespace

extern const PreparedDefinition kDef_D046677585235{
    .zigbee_models           = kModels_D046677585235,
    .zigbee_models_count     = sizeof(kModels_D046677585235)/sizeof(kModels_D046677585235[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "046677585235",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposes_D046677585235,
    .exposes_count           = sizeof(kExposes_D046677585235)/sizeof(kExposes_D046677585235[0]),
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFz_D046677585235,
    .from_zigbee_count       = sizeof(kFz_D046677585235)/sizeof(kFz_D046677585235[0]),
    .to_zigbee               = kTz_D046677585235,
    .to_zigbee_count         = sizeof(kTz_D046677585235)/sizeof(kTz_D046677585235[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindings_D046677585235,
    .bindings_count          = sizeof(kBindings_D046677585235)/sizeof(kBindings_D046677585235[0]),
    .endpoint_map       = kEndpoints_D046677585235,
    .endpoint_map_count = sizeof(kEndpoints_D046677585235)/sizeof(kEndpoints_D046677585235[0]),
    .default_endpoint   = 11,   // a bare key goes to the top light, z2m's first endpoint (no endpoint 1)
};

}  // namespace zhc::devices::philips
