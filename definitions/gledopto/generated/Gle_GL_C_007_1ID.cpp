// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-007-1ID — auto-generated.
// Zigbee LED Controller RGBW (1 ID)
// z2m-source: gledopto.ts #GL-C-007-1ID.
// W5-T1 fix round 2: not recognised from {GL-C-007, GLEDOPTO}. z2m picks GL-C-007-1ID / GL-C-007-2ID /
// GL-C-008-2ID from that one pair by endpoint layout (other layouts: no definition); the library's matching
// has modelID + manufacturerName only, so R14 stands (nothing rather than a wrong definition). Endpoint-layout
// matching is a W6 class item.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_007_1ID[] = { "GL-C-007-1ID" };
}  // namespace

extern const PreparedDefinition kDef_GL_C_007_1ID{
    .zigbee_models=kModels_GL_C_007_1ID,
    .zigbee_models_count=sizeof(kModels_GL_C_007_1ID)/sizeof(kModels_GL_C_007_1ID[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-C-007-1ID", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposesGledoptoColorCTLight, .exposes_count=kExposesGledoptoColorCTLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoColorCTLight, .from_zigbee_count=kFzGledoptoColorCTLightCount,
    .to_zigbee=kTzGledoptoColorCTLight,   .to_zigbee_count=kTzGledoptoColorCTLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoColorCTLight, .bindings_count=kBindingsGledoptoColorCTLightCount,
};

}  // namespace zhc::devices::gledopto
