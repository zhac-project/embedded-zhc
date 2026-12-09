// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Immax 07046L — keyfob action via ssIasAce arm / panic commands.
// 4-Touch single click buttons
// z2m-source: immax.ts #07046L — fromZigbee: [fz.command_arm, fz.command_panic],
//   exposes: e.action(["disarm","arm_stay","arm_away","panic"]).
//
// Was generated with kFzCommandRecall (genScenes 0x0005 commandRecall →
// "recall_<scene>"), which never matches: this key fob sends IAS ACE
// (ssIasAce 0x0501) commandArm (0x00) + commandPanic (0x04), not scene
// recalls. Re-point at the generic kFzIasAceArm + kFzIasAcePanic decoders
// (the direct equivalents of fz.command_arm / fz.command_panic) and bind
// ssIasAce (0x0501) so the action actually reaches the shadow.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::immax {
namespace {
static constexpr const auto& kFz_D07046L = ::zhc::shared_tables::kTbl_FzPtr_194d04d6b4d7;
constexpr const char* kModels_D07046L[] = { "Keyfob-ZB3.0" };

}  // namespace


static constexpr const char* kActionOpts_Imm_D07046L[] = {"disarm", "arm_stay", "arm_away", "panic"};
constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActionOpts_Imm_D07046L, 4},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_1b578faa9af9;

extern const PreparedDefinition kDef_D07046L{
    .zigbee_models=kModels_D07046L, .zigbee_models_count=sizeof(kModels_D07046L)/sizeof(kModels_D07046L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="07046L", .vendor="Immax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07046L, .from_zigbee_count=sizeof(kFz_D07046L)/sizeof(kFz_D07046L[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::immax
