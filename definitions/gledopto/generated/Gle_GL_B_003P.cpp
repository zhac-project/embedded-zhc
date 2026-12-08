// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-B-003P — auto-generated.
// Zigbee 7W E26/E27 Bulb RGB+CCT (pro)
// z2m-source: gledopto.ts #GL-B-003P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_B_003P[] = { "GL-B-003P" };
}  // namespace

// W3-T2: kTzGledoptoCTLight with this model's z2m m.light() meta / settings (turnsOffAtBrightness1).
const ::zhc::TzConverter* const kTzGledoptoCTLight_GL_B_003P[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
};
// W3-T2: kExposesGledoptoCTLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoCTLight_GL_B_003P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzGledoptoCTLight_GL_B_003P[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_GL_B_003P{
    .zigbee_models=kModels_GL_B_003P,
    .zigbee_models_count=sizeof(kModels_GL_B_003P)/sizeof(kModels_GL_B_003P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-B-003P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoCTLight_GL_B_003P, .exposes_count=sizeof(kExposesGledoptoCTLight_GL_B_003P) / sizeof(kExposesGledoptoCTLight_GL_B_003P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoCTLight_GL_B_003P, .from_zigbee_count=sizeof(kFzGledoptoCTLight_GL_B_003P) / sizeof(kFzGledoptoCTLight_GL_B_003P[0]),
    .to_zigbee=kTzGledoptoCTLight_GL_B_003P,   .to_zigbee_count=sizeof(kTzGledoptoCTLight_GL_B_003P) / sizeof(kTzGledoptoCTLight_GL_B_003P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoCTLight, .bindings_count=kBindingsGledoptoCTLightCount,
};

}  // namespace zhc::devices::gledopto
