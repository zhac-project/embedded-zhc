// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Namron 4512726 — Zigbee 4 in 1 dimmer.
// W6-T7a: action as z2m (fz.command_* decoders; z2m postfixes the endpoint name on a multi-endpoint model: on_l1);
// the generated `state` expose + genOnOff state / write converters are gone (a remote: z2m has none).
// z2m-source: namron.ts #4512726
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::namron {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &g::kFzCommandOn, &g::kFzCommandOff, &g::kFzCommandMoveToLevel, &g::kFzCommandMoveToLevelWithOnOff,
    &g::kFzCommandMoveToColorTemp, &g::kFzCommandMoveToHue,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "4512726" };
constexpr const char* kActions[] = {
    "on", "off", "brightness_move_to_level", "color_temperature_move",
    "move_to_hue" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0000}, {1, 0x0001}, {1, 0x0003}, {1, 0x0B05}, {1, 0x0019} };
}  // namespace

extern const PreparedDefinition kDef_D4512726{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4512726", .vendor="Namron",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::namron
