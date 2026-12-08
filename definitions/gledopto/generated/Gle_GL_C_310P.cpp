// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-310P — auto-generated.
// Zigbee relay switch
// z2m-source: gledopto.ts #GL-C-310P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_310P[] = { "GL-C-310P" };
}  // namespace

// W3-T2: kExposesGledoptoLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoLight_GL_C_310P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzGledoptoLight_GL_C_310P[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
// W3-T2: kTzGledoptoLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzGledoptoLight_GL_C_310P[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_GL_C_310P{
    .zigbee_models=kModels_GL_C_310P,
    .zigbee_models_count=sizeof(kModels_GL_C_310P)/sizeof(kModels_GL_C_310P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-C-310P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoLight_GL_C_310P, .exposes_count=sizeof(kExposesGledoptoLight_GL_C_310P) / sizeof(kExposesGledoptoLight_GL_C_310P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoLight_GL_C_310P, .from_zigbee_count=sizeof(kFzGledoptoLight_GL_C_310P) / sizeof(kFzGledoptoLight_GL_C_310P[0]),
    .to_zigbee=kTzGledoptoLight_GL_C_310P,   .to_zigbee_count=sizeof(kTzGledoptoLight_GL_C_310P) / sizeof(kTzGledoptoLight_GL_C_310P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoLight, .bindings_count=kBindingsGledoptoLightCount,
};

}  // namespace zhc::devices::gledopto
