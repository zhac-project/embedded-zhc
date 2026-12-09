// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher ZG2858A — Zigbee handheld remote RGBCCT 3 channels.
// W6-T7a: action as z2m (m.commands* decoders); the generated `state` expose + genOnOff state / write converters
// are gone (a remote: z2m has none).
// z2m postfixes the endpoint name (on_1, scene_3_2); genBasic write 0x4005 → scene_<n> (kFzTintScene).
// z2m-source: sunricher.ts #ZG2858A
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL, ZHC_FZ_COMMANDS_SCENES,
    &g::kFzTintScene,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "ZG2858A" };
constexpr const char* kActions[] = {
    "on", "off", "brightness_step_up", "brightness_step_down",
    "brightness_move_up", "brightness_move_down", "brightness_stop", "brightness_move_to_level",
    "color_temperature_move", "move_to_hue_and_saturation", "recall", "store",
    "scene_1", "scene_2", "scene_3", "scene_4",
    "scene_5", "scene_6" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {1, 0x0008}, {2, 0x0008}, {3, 0x0008}, {1, 0x0300}, {2, 0x0300}, {3, 0x0300}, {1, 0x0005}, {2, 0x0005}, {3, 0x0005}, {1, 0x0000}, {2, 0x0000}, {3, 0x0000} };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
}  // namespace

extern const PreparedDefinition kDef_ZG2858A{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZG2858A", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
