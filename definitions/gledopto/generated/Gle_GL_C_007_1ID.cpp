// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-007-1ID — auto-generated.
// Zigbee LED Controller RGBW (1 ID)
// z2m-source: gledopto.ts #GL-C-007-1ID.
// z2m picks GL-C-007-1ID / GL-C-007-2ID / GL-C-008-2ID from the one pair {GL-C-007, GLEDOPTO} by endpoint
// layout: the fingerprint rows below carry z2m's layouts (W6-T1), so the hub that passes the device's endpoints
// lands here on a fitting layout; without the endpoints the pair resolves to nothing, as before (R14).
#include "definitions/_generic/_shared.hpp"
#include "definitions/gledopto/_shared.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_007_1ID[] = { "GL-C-007-1ID" };
constexpr std::uint16_t kIn7[]  = {0, 3, 4, 5, 6, 8, 768};
constexpr std::uint16_t kIn8[]  = {0, 3, 4, 5, 6, 8, 768, 4096};
constexpr std::uint16_t kTl[]   = {4096};
constexpr std::uint16_t kOta[]  = {25};
constexpr std::uint16_t kGp[]   = {33};
constexpr EndpointFingerprint kA[] = {
    {11, 49246, 528, kIn7, 7, kNoClusters, 0}, {13, 49246, 528, kTl, 1, kTl, 1}};
constexpr EndpointFingerprint kB[] = {
    {11, 49246, 528, kIn7, 7, kNoClusters, 0}, {12, 260, 258, kIn7, 7, kNoClusters, 0},
    {13, 49246, 57694, kTl, 1, kTl, 1}};
constexpr EndpointFingerprint kC[] = {
    {11, 260, 269, kIn8, 8, kOta, 1}, {242, 41440, 97, kNoClusters, 0, kGp, 1}};
constexpr EndpointLayout kLayoutA{kA, sizeof(kA) / sizeof(kA[0])};
constexpr EndpointLayout kLayoutB{kB, sizeof(kB) / sizeof(kB[0])};
constexpr EndpointLayout kLayoutC{kC, sizeof(kC) / sizeof(kC[0])};
constexpr FingerprintPair kFingerprints[] = {
    {"GL-C-007", "GLEDOPTO", &kLayoutA}, {"GL-C-007", "GLEDOPTO", &kLayoutB}, {"GL-C-007", "GLEDOPTO", &kLayoutC}};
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
    .fingerprints=kFingerprints, .fingerprints_count=sizeof(kFingerprints)/sizeof(kFingerprints[0]),
};

}  // namespace zhc::devices::gledopto
