// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ecodim ED-10012 — wall remote (hand-rewritten, 2026-04-28q).
// Zigbee 4 button wall switch - white (2 endpoints).
// z2m-source: ecodim.ts #ED-10012 — fz.command_on/off/move/stop + fz.battery;
//   e.action(on_1/off_1/brightness_move_up_1/brightness_move_down_1/
//   brightness_stop_1 + the same for _2); meta:{multiEndpoint:true,
//   battery:{dontDividePercentage:true}}.
//   - dontDividePercentage flag is irrelevant in ZHC: kFzBattery emits
//     the raw u8 percentage attr 0x0021 (already pre-doubled by ZCL).
//
// PARITY FIX (lost per-button identity): the command decoders emit a bare
// `action` (a kAlwaysGlobalKey), collapsing both endpoints onto one key —
// z2m distinguishes them per endpoint (on_1 / on_2 / …). Set endpoint_map +
// endpoint_action_suffix so the dispatcher rewrites the key to action_1 /
// action_2 (same convention as robb ROB_200-007-0).
// No to_zigbee path — battery-powered genOnOff/genLevelCtrl client.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ecodim {
namespace {
static constexpr const auto& kFz_ED_10012 = ::zhc::shared_tables::kTbl_FzPtr_cdb660ffd97a;
constexpr const char* kModels_ED_10012[] = { "ED-10012" };

static constexpr const auto& kExposes_ED_10012 = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kBindings_ED_10012 = ::zhc::shared_tables::kTbl_BindingSpec_b05e98e4c516;

static constexpr const auto& kEndpoints_ED_10012 = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;

}  // namespace

extern const PreparedDefinition kDef_ED_10012{
    .zigbee_models=kModels_ED_10012, .zigbee_models_count=sizeof(kModels_ED_10012)/sizeof(kModels_ED_10012[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ED-10012", .vendor="Ecodim",
    .meta=nullptr, .exposes=kExposes_ED_10012, .exposes_count=sizeof(kExposes_ED_10012)/sizeof(kExposes_ED_10012[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ED_10012, .from_zigbee_count=sizeof(kFz_ED_10012)/sizeof(kFz_ED_10012[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ED_10012, .bindings_count=sizeof(kBindings_ED_10012)/sizeof(kBindings_ED_10012[0]),
    .endpoint_map       = kEndpoints_ED_10012,
    .endpoint_map_count = sizeof(kEndpoints_ED_10012)/sizeof(kEndpoints_ED_10012[0]),
    .endpoint_action_suffix = true,  // per-button: action_1/action_2 (z2m on_<n>/off_<n>/...)
};

}  // namespace zhc::devices::ecodim
