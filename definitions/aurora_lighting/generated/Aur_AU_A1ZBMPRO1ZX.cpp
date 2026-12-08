// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: AuroraLighting AU-A1ZBMPRO1ZX — shared CT-light bundle.
// AOne MPROZX fixed IP65 fire rated smart tuneable LED downlight
// z2m-source: aurora_lighting.ts #AU-A1ZBMPRO1ZX  (m.light({colorTemp:[200,455]}))
#include "definitions/aurora_lighting/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::aurora_lighting {
namespace {
constexpr const char* kModels_AU_A1ZBMPRO1ZX[] = { "TWMPROZXBulb50AU" };
// W3: not the AuroraCTLight bundle's light settings — z2m exposes color_temp_startup but no power_on_behavior for it.
const ::zhc::Expose kExposes_AU_A1ZBMPRO1ZX[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
};
const ::zhc::FzConverter* const kFz_AU_A1ZBMPRO1ZX[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
};
const ::zhc::TzConverter* const kTz_AU_A1ZBMPRO1ZX[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
};
}  // namespace

extern const PreparedDefinition kDef_AU_A1ZBMPRO1ZX{
    .zigbee_models=kModels_AU_A1ZBMPRO1ZX,
    .zigbee_models_count=sizeof(kModels_AU_A1ZBMPRO1ZX)/sizeof(kModels_AU_A1ZBMPRO1ZX[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AU-A1ZBMPRO1ZX", .vendor="AuroraLighting",
    .meta=nullptr,
    .exposes=kExposes_AU_A1ZBMPRO1ZX, .exposes_count=sizeof(kExposes_AU_A1ZBMPRO1ZX) / sizeof(kExposes_AU_A1ZBMPRO1ZX[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AU_A1ZBMPRO1ZX, .from_zigbee_count=sizeof(kFz_AU_A1ZBMPRO1ZX) / sizeof(kFz_AU_A1ZBMPRO1ZX[0]),
    .to_zigbee=kTz_AU_A1ZBMPRO1ZX,   .to_zigbee_count=sizeof(kTz_AU_A1ZBMPRO1ZX) / sizeof(kTz_AU_A1ZBMPRO1ZX[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsAuroraCTLight, .bindings_count=kBindingsAuroraCTLightCount,
};

}  // namespace zhc::devices::aurora_lighting
