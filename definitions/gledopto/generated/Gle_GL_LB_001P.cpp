// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-LB-001P — auto-generated.
// Zigbee USB LED bar RGB+CCT (pro)
// z2m-source: gledopto.ts #GL-LB-001P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_LB_001P[] = { "GL-LB-001P" };
}  // namespace

// W3-T2: kExposesGledoptoColorCTLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoColorCTLight_GL_LB_001P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoColorCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzGledoptoColorCTLight_GL_LB_001P[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
// W3-T2: kTzGledoptoColorCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzGledoptoColorCTLight_GL_LB_001P[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_GL_LB_001P{
    .zigbee_models=kModels_GL_LB_001P,
    .zigbee_models_count=sizeof(kModels_GL_LB_001P)/sizeof(kModels_GL_LB_001P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-LB-001P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoColorCTLight_GL_LB_001P, .exposes_count=sizeof(kExposesGledoptoColorCTLight_GL_LB_001P) / sizeof(kExposesGledoptoColorCTLight_GL_LB_001P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoColorCTLight_GL_LB_001P, .from_zigbee_count=sizeof(kFzGledoptoColorCTLight_GL_LB_001P) / sizeof(kFzGledoptoColorCTLight_GL_LB_001P[0]),
    .to_zigbee=kTzGledoptoColorCTLight_GL_LB_001P,   .to_zigbee_count=sizeof(kTzGledoptoColorCTLight_GL_LB_001P) / sizeof(kTzGledoptoColorCTLight_GL_LB_001P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoColorCTLight, .bindings_count=kBindingsGledoptoColorCTLightCount,
};

}  // namespace zhc::devices::gledopto
