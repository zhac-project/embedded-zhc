// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Namron 4512773 — Zigbee 8 channel switch black.
// W6-T7a: action as z2m (fz.command_* decoders; z2m postfixes the endpoint name on a multi-endpoint model: on_l1);
// the generated `state` expose + genOnOff state / write converters are gone (a remote: z2m has none).
// z2m-source: namron.ts #4512773
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::namron {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &g::kFzCommandOn, &g::kFzCommandOff, &g::kFzCommandMove, &g::kFzCommandMoveWithOnOff, &g::kFzCommandStop,
    &g::kFzCommandStopWithOnOff,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "4512772", "4512773" };
constexpr const char* kActions[] = {
    "on_l1", "off_l1", "brightness_move_up_l1", "brightness_move_down_l1",
    "brightness_stop_l1", "on_l2", "off_l2", "brightness_move_up_l2",
    "brightness_move_down_l2", "brightness_stop_l2", "on_l3", "off_l3",
    "brightness_move_up_l3", "brightness_move_down_l3", "brightness_stop_l3", "on_l4",
    "off_l4", "brightness_move_up_l4", "brightness_move_down_l4", "brightness_stop_l4" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure binds nothing (the remote sends to its group / the coordinator).
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9a8d3146e983;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Namron","4512772"},
};
}  // namespace

extern const PreparedDefinition kDef_D4512773{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4512773", .vendor="Namron",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::namron
