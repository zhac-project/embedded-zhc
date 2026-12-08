// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schneider 550D6001 — LK FUGA wiser wireless battery 4 button switch.
// W6-T7a: action as z2m (command decoders; z2m postfixes the endpoint name: on_top, brightness_stop_left); the
// generated `state` expose + genOnOff state / write converters are gone (a remote: z2m has none).
// z2m-source: schneider.ts #550D6001
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::schneider {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &g::kFzCommandOn, &g::kFzCommandOff, &g::kFzCommandMove, &g::kFzCommandMoveWithOnOff, &g::kFzCommandStop,
    &g::kFzCommandStopWithOnOff,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "FLS/AIRLINK/4" };
constexpr const char* kActions[] = {
    "on_top", "off_top", "on_bottom", "off_bottom",
    "brightness_move_up_top", "brightness_stop_top", "brightness_move_down_top", "brightness_stop_top",
    "brightness_move_up_bottom", "brightness_stop_bottom", "brightness_move_down_bottom", "brightness_stop_bottom" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {21, 0x0006}, {22, 0x0006}, {21, 0x0008}, {22, 0x0008}, {21, 0x0001} };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"top", 21}, {"bottom", 22} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"Elko","EKO07117"},
};
}  // namespace

extern const PreparedDefinition kDef_D550D6001{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="550D6001", .vendor="Schneider",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::schneider
