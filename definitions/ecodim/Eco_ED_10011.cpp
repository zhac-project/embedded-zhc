// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ecodim ED-10011 — wall remote (hand-rewritten, 2026-04-28q).
// Zigbee 2 button wall switch - black.
// z2m-source: ecodim.ts #ED-10011 — fz.command_on/off/move/stop + fz.battery;
//   e.action(["on_1","off_1","brightness_move_up_1","brightness_move_down_1",
//   "brightness_stop_1"]).
//
// PARITY FIX (lost per-button identity): the command decoders emit a bare
// `action` ("on", "brightness_move_up", …) which is a kAlwaysGlobalKey, so the
// originating endpoint was thrown away — z2m instead suffixes the action per
// endpoint (on_1 / … / brightness_stop_1). Set endpoint_map + endpoint_action_
// suffix so the dispatcher rewrites the key to `action_1` (same convention as
// robb ROB_200-007-0). One button-pair lands on EP1, but z2m still uses the
// `_1` suffix so a 1-entry map is required to match.
// No to_zigbee path — this is a battery-powered genOnOff/genLevelCtrl client.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ecodim {
namespace {
static constexpr const auto& kFz_ED_10011 = ::zhc::shared_tables::kTbl_FzPtr_cdb660ffd97a;
constexpr const char* kModels_ED_10011[] = { "ED-10011" };

static constexpr const auto& kExposes_ED_10011 = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kBindings_ED_10011 = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;

static constexpr const auto& kEndpoints_ED_10011 = ::zhc::shared_tables::kTbl_EndpointLabel_211386272b94;

}  // namespace

extern const PreparedDefinition kDef_ED_10011{
    .zigbee_models=kModels_ED_10011, .zigbee_models_count=sizeof(kModels_ED_10011)/sizeof(kModels_ED_10011[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ED-10011", .vendor="Ecodim",
    .meta=nullptr, .exposes=kExposes_ED_10011, .exposes_count=sizeof(kExposes_ED_10011)/sizeof(kExposes_ED_10011[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ED_10011, .from_zigbee_count=sizeof(kFz_ED_10011)/sizeof(kFz_ED_10011[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ED_10011, .bindings_count=sizeof(kBindings_ED_10011)/sizeof(kBindings_ED_10011[0]),
    .endpoint_map       = kEndpoints_ED_10011,
    .endpoint_map_count = sizeof(kEndpoints_ED_10011)/sizeof(kEndpoints_ED_10011[0]),
    .endpoint_action_suffix = true,  // per-button: action_1 (z2m on_1/off_1/...)
};

}  // namespace zhc::devices::ecodim
