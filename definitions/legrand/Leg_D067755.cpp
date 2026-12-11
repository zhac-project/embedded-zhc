// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Legrand 067755 — batteryless scene remote, not an on/off switch.
//
// Wireless 4-scene pocket remote, no local relay. The generated def
// wired kFzOnOff + an on/off TZ (both dead). The device emits genScenes
// recall commands (client->server); z2m decodes them with
// fz.command_recall. Re-wired to the generic kFzCommandRecall decoder so
// scene presses surface as action recall_<scene>.
//
// z2m-source: legrand.ts #067755 —
//   fromZigbee: [fz.identify, fz.battery, fz.command_recall]
//   exposes: e.action(["identify","recall_1_1"]), e.battery()
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::legrand {
namespace {
static constexpr const auto& kFz_D067755 = ::zhc::shared_tables::kTbl_FzPtr_5587fc07db64;
constexpr const char* kModels_D067755[] = { " Pocket remote", " Wireless Scenes Command" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b78b827cda24;

}  // namespace

extern const PreparedDefinition kDef_D067755{
    .zigbee_models=kModels_D067755, .zigbee_models_count=sizeof(kModels_D067755)/sizeof(kModels_D067755[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="067755", .vendor="Legrand",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D067755, .from_zigbee_count=sizeof(kFz_D067755)/sizeof(kFz_D067755[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .publish_duplicate_transaction=true,   // z2m meta.publishDuplicateTransaction: a repeated transaction number publishes again
};

}  // namespace zhc::devices::legrand
