// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ikea E2489 — BILRESA remote control with buttons.
// W6-T7a: action as z2m (ikea.ts decoders in ikea/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none).
// m.commandsOnOff({commands:["on","off"]}), m.commandsLevelCtrl({brightness_move_up / _down / stop}),
// ikeaBilresaDouble (genScenes 0x07: off_double / on_double).
// z2m-source: ikea.ts #E2489
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ikea {
namespace {
const FzConverter* const kFz[] = {
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, &kFzIkeaBilresaDouble,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kModels[] = { "09B9" };
constexpr const char* kActions[] = {
    "on", "off", "brightness_move_up", "brightness_move_down", "brightness_stop",
    "off_double", "on_double" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;
}  // namespace

extern const PreparedDefinition kDef_E2489{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2489", .vendor="Ikea",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::ikea
