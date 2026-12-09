// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Robb ROB_200-081-0 — hand-rewritten from a wrong on/off bundle.
// 4-button wireless Zigbee switch.
// z2m-source: robb.ts #ROB_200-081-0 — m.battery() + m.commandsOnOff() +
//   m.commandsLevelCtrl() over endpoints 1..4.
//
// Bug fixed: the generator misread m.commandsOnOff/commandsLevelCtrl as a
// controllable m.onOff(), so the def lowered kFzOnOff + kTzOnOff and exposed
// a writable `state`. This is a *battery-powered wireless wall switch* — it
// is the genOnOff/genLevelCtrl CLIENT and only SENDS cluster commands; it has
// no addressable on/off state to read or write. We now wire the command
// decoders (on/off + brightness move/stop) and expose `action`. The per-button
// `_<n>` suffix is appended downstream from the endpoint_map.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::robb {
namespace {
static constexpr const auto& kFz_ROB_200_081_0 = ::zhc::shared_tables::kTbl_FzPtr_cdb660ffd97a;
constexpr const char* kModels_ROB_200_081_0[] = { "ROB_200-081-0" };

static constexpr const auto& kEndpoints_ROB_200_081_0 = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;

extern const PreparedDefinition kDef_ROB_200_081_0{
    .zigbee_models=kModels_ROB_200_081_0, .zigbee_models_count=sizeof(kModels_ROB_200_081_0)/sizeof(kModels_ROB_200_081_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-081-0", .vendor="Robb",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ROB_200_081_0, .from_zigbee_count=sizeof(kFz_ROB_200_081_0)/sizeof(kFz_ROB_200_081_0[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_ROB_200_081_0,
    .endpoint_map_count = sizeof(kEndpoints_ROB_200_081_0)/sizeof(kEndpoints_ROB_200_081_0[0]),
    .endpoint_action_suffix = true,  // per-button: action_1..action_4 (z2m on_<n>/off_<n>/...)
};

}  // namespace zhc::devices::robb
