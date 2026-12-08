// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sengled Z01-A60EAE27 — auto-generated.
// Element Plus (A60)
// z2m-source: sengled.ts #Z01-A60EAE27.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sengled/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::sengled {
namespace {


constexpr const char* kModels_Z01_A60EAE27[] = { "Z01-A60EAE27" };

}  // namespace

// W3-T2: kTzSengledLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzSengledLight_Z01_A60EAE27[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
};
// W3-T2: kExposesSengledLight with this model's z2m m.light() meta / settings (ColorTempStartup).
const ::zhc::Expose kExposesSengledLight_Z01_A60EAE27[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
// W3-T2: kFzSengledLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzSengledLight_Z01_A60EAE27[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
// W3-T2: colour temperature now handled by the definition itself (color_temp_startup), so it binds 0x0300
// as the hub's fill-in did.
const ::zhc::BindingSpec kBindings_Z01_A60EAE27[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
extern const PreparedDefinition kDef_Z01_A60EAE27{
    .zigbee_models=kModels_Z01_A60EAE27, .zigbee_models_count=sizeof(kModels_Z01_A60EAE27)/sizeof(kModels_Z01_A60EAE27[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Z01-A60EAE27", .vendor="Sengled",
    .meta=nullptr, .exposes=kExposesSengledLight_Z01_A60EAE27, .exposes_count=sizeof(kExposesSengledLight_Z01_A60EAE27) / sizeof(kExposesSengledLight_Z01_A60EAE27[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzSengledLight_Z01_A60EAE27, .from_zigbee_count=sizeof(kFzSengledLight_Z01_A60EAE27) / sizeof(kFzSengledLight_Z01_A60EAE27[0]),
    .to_zigbee=kTzSengledLight_Z01_A60EAE27, .to_zigbee_count=sizeof(kTzSengledLight_Z01_A60EAE27) / sizeof(kTzSengledLight_Z01_A60EAE27[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindings_Z01_A60EAE27,
    .bindings_count           = sizeof(kBindings_Z01_A60EAE27) / sizeof(kBindings_Z01_A60EAE27[0]),
};

}  // namespace zhc::devices::sengled
