// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG2836D5 — Zigbee smart remote.
// W6-T7a: action as z2m (m.commands* decoders); the generated `state` expose + genOnOff state / write converters
// are gone (a remote: z2m has none).
// z2m-source: sunricher.ts #SR-ZG2836D5
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_WINDOW_COVERING, ZHC_FZ_COMMANDS_COLOR_CTRL,
    ZHC_FZ_COMMANDS_SCENES,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "HK-ZRC-K5&RS-TL" };
constexpr const char* kActions[] = {
    "on", "off", "toggle", "brightness_move_to_level",
    "brightness_move_up", "brightness_move_down", "brightness_step_up", "brightness_step_down",
    "brightness_stop", "open", "close", "stop",
    "color_temperature_move_stop", "color_temperature_move_up", "color_temperature_move_down", "color_temperature_step_up",
    "color_temperature_step_down", "enhanced_move_to_hue_and_saturation", "move_to_hue_and_saturation", "color_hue_step_up",
    "color_hue_step_down", "color_saturation_step_up", "color_saturation_step_down", "color_loop_set",
    "color_temperature_move", "color_move", "hue_move", "hue_stop",
    "move_to_saturation", "move_to_hue", "stop_move_step", "recall",
    "store", "add", "remove", "remove_all" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0006}, {1, 0x0008}, {1, 0x0102}, {1, 0x0300}, {1, 0x0005} };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG2836D5{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG2836D5", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::sunricher
