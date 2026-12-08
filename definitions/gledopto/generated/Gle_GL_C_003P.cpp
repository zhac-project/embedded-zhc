// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-003P — auto-generated.
// Zigbee LED Controller RGB (pro)
// z2m-source: gledopto.ts #GL-C-003P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_003P[] = { "GL-C-003P" };
}  // namespace

// W3-T2: kTzGledoptoColorLight with this model's z2m m.light() meta / settings (enhancedHue).
const ::zhc::TzConverter* const kTzGledoptoColorLight_GL_C_003P[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
};
// W3-T2: kExposesGledoptoColorLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoColorLight_GL_C_003P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoColorLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzGledoptoColorLight_GL_C_003P[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_GL_C_003P{
    .zigbee_models=kModels_GL_C_003P,
    .zigbee_models_count=sizeof(kModels_GL_C_003P)/sizeof(kModels_GL_C_003P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-C-003P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoColorLight_GL_C_003P, .exposes_count=sizeof(kExposesGledoptoColorLight_GL_C_003P) / sizeof(kExposesGledoptoColorLight_GL_C_003P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoColorLight_GL_C_003P, .from_zigbee_count=sizeof(kFzGledoptoColorLight_GL_C_003P) / sizeof(kFzGledoptoColorLight_GL_C_003P[0]),
    .to_zigbee=kTzGledoptoColorLight_GL_C_003P,   .to_zigbee_count=sizeof(kTzGledoptoColorLight_GL_C_003P) / sizeof(kTzGledoptoColorLight_GL_C_003P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoColorLight, .bindings_count=kBindingsGledoptoColorLightCount,
};

}  // namespace zhc::devices::gledopto
