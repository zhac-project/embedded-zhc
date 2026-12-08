// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-006P — auto-generated.
// Zigbee LED Controller WW/CW (pro)
// z2m-source: gledopto.ts #GL-C-006P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_006P[] = { "GL-C-006P" };
}  // namespace


constexpr WhiteLabel kWhiteLabels_GL_C_006P[] = {
    {"Gledopto","GL-C-006P_mini"},
    {"Gledopto","GL-C-003P_1"},
    {"Gledopto","GL-C-203P"},
};
// W3-T2: kExposesGledoptoCTLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoCTLight_GL_C_006P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzGledoptoCTLight_GL_C_006P[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
// W3-T2: kTzGledoptoCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzGledoptoCTLight_GL_C_006P[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_GL_C_006P{
    .zigbee_models=kModels_GL_C_006P,
    .zigbee_models_count=sizeof(kModels_GL_C_006P)/sizeof(kModels_GL_C_006P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-C-006P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoCTLight_GL_C_006P, .exposes_count=sizeof(kExposesGledoptoCTLight_GL_C_006P) / sizeof(kExposesGledoptoCTLight_GL_C_006P[0]),
    .white_labels=kWhiteLabels_GL_C_006P, .white_labels_count=sizeof(kWhiteLabels_GL_C_006P)/sizeof(kWhiteLabels_GL_C_006P[0]),
    .from_zigbee=kFzGledoptoCTLight_GL_C_006P, .from_zigbee_count=sizeof(kFzGledoptoCTLight_GL_C_006P) / sizeof(kFzGledoptoCTLight_GL_C_006P[0]),
    .to_zigbee=kTzGledoptoCTLight_GL_C_006P,   .to_zigbee_count=sizeof(kTzGledoptoCTLight_GL_C_006P) / sizeof(kTzGledoptoCTLight_GL_C_006P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoCTLight, .bindings_count=kBindingsGledoptoCTLightCount,
};

}  // namespace zhc::devices::gledopto
