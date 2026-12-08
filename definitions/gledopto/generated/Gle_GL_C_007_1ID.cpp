// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-007-1ID — auto-generated.
// Zigbee LED Controller RGBW (1 ID)
// z2m-source: gledopto.ts #GL-C-007-1ID.
// W5-T1 recognition: z2m has no zigbeeModel for it, only fingerprints modelID "GL-C-007" /
// manufacturerName "GLEDOPTO" told apart from GL-C-007-2ID and GL-C-008-2ID (same pair) by their endpoint
// layouts. The hub matches on modelID + manufacturerName only, so the pair goes to this definition, the first
// of the three in z2m's file (endpoint-layout identification of the other two deferred). The old zigbeeModel
// "GL-C-007-1ID" is the z2m model name, which no device sends. Light parity is a W3 row.
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr FingerprintPair kFp_GL_C_007_1ID[] = { {"GL-C-007", "GLEDOPTO"} };
}  // namespace

extern const PreparedDefinition kDef_GL_C_007_1ID{
    .zigbee_models=nullptr, .zigbee_models_count=0,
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
    .fingerprints=kFp_GL_C_007_1ID, .fingerprints_count=sizeof(kFp_GL_C_007_1ID)/sizeof(kFp_GL_C_007_1ID[0]),
};

}  // namespace zhc::devices::gledopto
