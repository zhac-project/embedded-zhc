// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Giderwel GD-ZCRGB012 — hand-fixed for parity (dropped colour axis).
// Smart Zigbee RGB LED strip controller.
// z2m: m.light({color: {modes: ["xy", "hs"]}}) — RGB controller exposing
// on/off + brightness + colour (xy/hs) on lightingColorCtrl 0x0300. The
// auto-port dropped the entire colour axis (no kFzColor/kTzColor, no
// color_xy expose, no 0x0300 binding); restored here. No colorTemp axis
// (z2m declares only xy/hs modes).
// z2m-source: giderwel.ts #GD-ZCRGB012.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::giderwel {
namespace {
const FzConverter* const kFz_GD_ZCRGB012[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_GD_ZCRGB012[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_GD_ZCRGB012[] = { "A10" };

}  // namespace


// --- exposes + bindings (colour axis restored; mirrors z2m m.light color) ---
constexpr Expose kAutoExposes[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_xy",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
};
// --- end block ---

extern const PreparedDefinition kDef_GD_ZCRGB012{
    .zigbee_models=kModels_GD_ZCRGB012, .zigbee_models_count=sizeof(kModels_GD_ZCRGB012)/sizeof(kModels_GD_ZCRGB012[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GD-ZCRGB012", .vendor="Giderwel",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_GD_ZCRGB012, .from_zigbee_count=sizeof(kFz_GD_ZCRGB012)/sizeof(kFz_GD_ZCRGB012[0]),
    .to_zigbee=kTz_GD_ZCRGB012, .to_zigbee_count=sizeof(kTz_GD_ZCRGB012)/sizeof(kTz_GD_ZCRGB012[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::giderwel
