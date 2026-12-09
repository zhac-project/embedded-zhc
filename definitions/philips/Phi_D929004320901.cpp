// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Philips 929004320901 Hue Play table lamp (z2m v26.125.0 window).
// philips.m.light({colorTemp: [153, 500], color, gradient}) + m.identify(); Hue effects and the gradient keys as on 929004320801.
// z2m-source: philips.ts #929004320901
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::philips {
namespace {
const FzConverter* const kFz_D929004320901[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &kFzPhilips2State,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_D929004320901[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
    &kTzGradientScene,
    &kTzGradient,
    &kTzGradientStyle,
    &kTzGradientScale,
    &kTzGradientOffset,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_D929004320901[] = { "929004320901" };

constexpr Expose kExposes_D929004320901[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    kExposeGradientScene,
    kExposeGradient,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
    kExposeGradientStyle,
    kExposeGradientScale,
    kExposeGradientOffset,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

static constexpr const auto& kBindings_D929004320901 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_D929004320901{
    .zigbee_models=kModels_D929004320901, .zigbee_models_count=sizeof(kModels_D929004320901)/sizeof(kModels_D929004320901[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="929004320901", .vendor="Philips",
    .meta=nullptr, .exposes=kExposes_D929004320901, .exposes_count=sizeof(kExposes_D929004320901)/sizeof(kExposes_D929004320901[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D929004320901, .from_zigbee_count=sizeof(kFz_D929004320901)/sizeof(kFz_D929004320901[0]),
    .to_zigbee=kTz_D929004320901, .to_zigbee_count=sizeof(kTz_D929004320901)/sizeof(kTz_D929004320901[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D929004320901, .bindings_count=sizeof(kBindings_D929004320901)/sizeof(kBindings_D929004320901[0]),
};

}  // namespace zhc::devices::philips
