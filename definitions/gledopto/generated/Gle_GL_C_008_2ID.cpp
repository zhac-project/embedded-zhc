// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Gledopto GL-C-008-2ID — auto-generated.
// Zigbee LED Controller RGB+CCT (2 ID)
// z2m-source: gledopto.ts #GL-C-008-2ID.
// W6-T1: z2m's two {GL-C-007, GLEDOPTO} fingerprints with their endpoint layouts (the hub that passes the
// device's endpoints lands here on a fitting layout; without them the pair resolves to nothing, as before), the
// endpoint map rgb 11 / cct 15 and z2m's rgb (state, brightness, colour xy) and cct (state, brightness,
// color_temp 158..495, color_temp_startup) lights next to the bare light keys.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kExposeColorTempStartup
#include "definitions/gledopto/_shared.hpp"

namespace zhc::devices::gledopto {
namespace {
constexpr const char* kModels_GL_C_008_2ID[] = { "GL-C-008-2ID" };
constexpr std::uint16_t kIn7[] = {0, 3, 4, 5, 6, 8, 768};
constexpr std::uint16_t kTl[]  = {4096};
constexpr EndpointFingerprint kA[] = {
    {11, 49246, 528, kIn7, 7, kNoClusters, 0}, {13, 49246, 57694, kTl, 1, kTl, 1},
    {15, 49246, 544, kIn7, 7, kNoClusters, 0}};
constexpr EndpointFingerprint kB[] = {
    {11, 49246, 528, kIn7, 7, kNoClusters, 0}, {12, 260, 258, kIn7, 7, kNoClusters, 0},
    {13, 49246, 57694, kTl, 1, kTl, 1}, {15, 49246, 256, kIn7, 7, kNoClusters, 0}};
constexpr EndpointLayout kLayoutA{kA, sizeof(kA) / sizeof(kA[0])};
constexpr EndpointLayout kLayoutB{kB, sizeof(kB) / sizeof(kB[0])};
constexpr FingerprintPair kFingerprints[] = { {"GL-C-007", "GLEDOPTO", &kLayoutA}, {"GL-C-007", "GLEDOPTO", &kLayoutB} };
constexpr EndpointLabel kEndpoints[] = { {"rgb", 11}, {"cct", 15} };
constexpr Expose kExposes[] = {
    {"state_rgb",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_rgb", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_x_rgb",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y_rgb",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_cct",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_cct", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp_cct", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 158, 495, 1},
    {"color_temp_startup_cct", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature after cold power on of this light", nullptr, 0},
    { "state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
};
}  // namespace

extern const PreparedDefinition kDef_GL_C_008_2ID{
    .zigbee_models=kModels_GL_C_008_2ID,
    .zigbee_models_count=sizeof(kModels_GL_C_008_2ID)/sizeof(kModels_GL_C_008_2ID[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GL-C-008-2ID", .vendor="Gledopto",
    .meta=nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGledoptoColorCTLight, .from_zigbee_count=kFzGledoptoColorCTLightCount,
    .to_zigbee=kTzGledoptoColorCTLight,   .to_zigbee_count=kTzGledoptoColorCTLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsGledoptoColorCTLight, .bindings_count=kBindingsGledoptoColorCTLightCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .fingerprints=kFingerprints, .fingerprints_count=sizeof(kFingerprints)/sizeof(kFingerprints[0]),
};

}  // namespace zhc::devices::gledopto
