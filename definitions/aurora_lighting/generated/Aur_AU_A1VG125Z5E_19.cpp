// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: AuroraLighting AU-A1VG125Z5E/19 — shared plain-light bundle.
// AOne 4W smart dimmable G125 lamp 1900K
// z2m-source: aurora_lighting.ts #AU-A1VG125Z5E/19  (m.light({turnsOffAtBrightness1:true}))
#include "definitions/aurora_lighting/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::aurora_lighting {
namespace {
constexpr const char* kModels_AU_A1VG125Z5E_19[] = { "FWG125Bulb50AU" };
}  // namespace

// W3-T2: kTzAuroraLight with this model's z2m m.light() meta / settings (turnsOffAtBrightness1).
const ::zhc::TzConverter* const kTzAuroraLight_AU_A1VG125Z5E_19[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_AU_A1VG125Z5E_19{
    .zigbee_models=kModels_AU_A1VG125Z5E_19,
    .zigbee_models_count=sizeof(kModels_AU_A1VG125Z5E_19)/sizeof(kModels_AU_A1VG125Z5E_19[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AU-A1VG125Z5E/19", .vendor="AuroraLighting",
    .meta=nullptr,
    .exposes=kExposesAuroraLight, .exposes_count=kExposesAuroraLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzAuroraLight, .from_zigbee_count=kFzAuroraLightCount,
    .to_zigbee=kTzAuroraLight_AU_A1VG125Z5E_19,   .to_zigbee_count=sizeof(kTzAuroraLight_AU_A1VG125Z5E_19) / sizeof(kTzAuroraLight_AU_A1VG125Z5E_19[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsAuroraLight, .bindings_count=kBindingsAuroraLightCount,
};

}  // namespace zhc::devices::aurora_lighting
