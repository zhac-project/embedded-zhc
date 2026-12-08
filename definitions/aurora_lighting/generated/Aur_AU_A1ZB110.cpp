// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: AuroraLighting AU-A1ZB110 — shared plain-light bundle.
// AOne 1-10V in-line dimmer
// z2m-source: aurora_lighting.ts #AU-A1ZB110  (m.identify(), m.light({powerOnBehavior:false}))
#include "definitions/aurora_lighting/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::aurora_lighting {
namespace {
constexpr const char* kModels_AU_A1ZB110[] = { "NPD3032" };
// W3: not the AuroraLight bundle's light settings — z2m m.light({powerOnBehavior: false}).
const ::zhc::Expose kExposes_AU_A1ZB110[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
const ::zhc::FzConverter* const kFz_AU_A1ZB110[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
};
const ::zhc::TzConverter* const kTz_AU_A1ZB110[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
};
}  // namespace

extern const PreparedDefinition kDef_AU_A1ZB110{
    .zigbee_models=kModels_AU_A1ZB110,
    .zigbee_models_count=sizeof(kModels_AU_A1ZB110)/sizeof(kModels_AU_A1ZB110[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AU-A1ZB110", .vendor="AuroraLighting",
    .meta=nullptr,
    .exposes=kExposes_AU_A1ZB110, .exposes_count=sizeof(kExposes_AU_A1ZB110) / sizeof(kExposes_AU_A1ZB110[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AU_A1ZB110, .from_zigbee_count=sizeof(kFz_AU_A1ZB110) / sizeof(kFz_AU_A1ZB110[0]),
    .to_zigbee=kTz_AU_A1ZB110,   .to_zigbee_count=sizeof(kTz_AU_A1ZB110) / sizeof(kTz_AU_A1ZB110[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsAuroraLight, .bindings_count=kBindingsAuroraLightCount,
};

}  // namespace zhc::devices::aurora_lighting
