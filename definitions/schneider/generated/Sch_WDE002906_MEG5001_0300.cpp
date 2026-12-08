// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schneider WDE002906/MEG5001-0300 — Wiser wireless switch 1-gang or 2-gang.
// W6-T7a: action as z2m (command decoders; z2m postfixes the endpoint name: on_top, brightness_stop_left); the
// generated `state` expose + genOnOff state / write converters are gone (a remote: z2m has none).
// Not in this slice: z2m switch_actions_right / _left (manuSpecificSchneiderLightSwitchConfiguration setting).
// z2m-source: schneider.ts #WDE002906/MEG5001-0300
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::schneider {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "FLS/SYSTEM-M/4" };
constexpr const char* kActions[] = {
    "on_right", "on_left", "off_right", "off_left",
    "toggle_right", "toggle_left", "brightness_move_to_level_right", "brightness_move_to_level_left",
    "brightness_move_up_right", "brightness_move_up_left", "brightness_move_down_right", "brightness_move_down_left",
    "brightness_step_up_right", "brightness_step_up_left", "brightness_step_down_right", "brightness_step_down_left",
    "brightness_stop_right", "brightness_stop_left" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0001}, {21, 0x0006}, {22, 0x0006}, {21, 0x0008}, {22, 0x0008} };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"right", 21}, {"left", 22} };
}  // namespace

extern const PreparedDefinition kDef_WDE002906_MEG5001_0300{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WDE002906/MEG5001-0300", .vendor="Schneider",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::schneider
