// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-D-001P — auto-generated.
// Zigbee 9W Downlight RGB+CCT 350-450 lm
// z2m-source: gledopto.ts #GL-D-001P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_D_001P[] = { "GL-D-001P" };
}  // namespace

// W3-T2: kTzGledoptoColorCTLight with this model's z2m m.light() meta / settings (enhancedHue).
static constexpr const auto& kTzGledoptoColorCTLight_GL_D_001P = ::zhc::shared_tables::kTbl_TzPtr_77c1cb326aa4;
extern const PreparedDefinition kDef_GL_D_001P{
    .zigbee_models=kModels_GL_D_001P,
    .zigbee_models_count=sizeof(kModels_GL_D_001P)/sizeof(kModels_GL_D_001P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-D-001P", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoColorCTLight, .exposes_count=kExposesGledoptoColorCTLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoColorCTLight, .from_zigbee_count=kFzGledoptoColorCTLightCount,
    .to_zigbee=kTzGledoptoColorCTLight_GL_D_001P,   .to_zigbee_count=sizeof(kTzGledoptoColorCTLight_GL_D_001P) / sizeof(kTzGledoptoColorCTLight_GL_D_001P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoColorCTLight, .bindings_count=kBindingsGledoptoColorCTLightCount,
};

}  // namespace zhc::devices::gledopto
