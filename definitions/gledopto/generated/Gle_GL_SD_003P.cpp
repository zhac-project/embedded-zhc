// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-SD-003P — auto-generated.
// Zigbee DIN Rail triac AC dimmer
// z2m-source: gledopto.ts #GL-SD-003P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_SD_003P[] = { "GL-SD-003P" };
}  // namespace

// W3-T2: kExposesGledoptoLight with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesGledoptoLight_GL_SD_003P[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzGledoptoLight with this model's z2m m.light() meta / settings (settings).
static constexpr const auto& kFzGledoptoLight_GL_SD_003P = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
// W3-T2: kTzGledoptoLight with this model's z2m m.light() meta / settings (settings).
static constexpr const auto& kTzGledoptoLight_GL_SD_003P = ::zhc::shared_tables::kTbl_TzPtr_c6df0dd1563c;
extern const PreparedDefinition kDef_GL_SD_003P{
    .zigbee_models=kModels_GL_SD_003P,
    .zigbee_models_count=sizeof(kModels_GL_SD_003P)/sizeof(kModels_GL_SD_003P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-SD-003P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoLight_GL_SD_003P, .exposes_count=sizeof(kExposesGledoptoLight_GL_SD_003P) / sizeof(kExposesGledoptoLight_GL_SD_003P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoLight_GL_SD_003P, .from_zigbee_count=sizeof(kFzGledoptoLight_GL_SD_003P) / sizeof(kFzGledoptoLight_GL_SD_003P[0]),
    .to_zigbee=kTzGledoptoLight_GL_SD_003P,   .to_zigbee_count=sizeof(kTzGledoptoLight_GL_SD_003P) / sizeof(kTzGledoptoLight_GL_SD_003P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoLight, .bindings_count=kBindingsGledoptoLightCount,
};

}  // namespace zhc::devices::gledopto
