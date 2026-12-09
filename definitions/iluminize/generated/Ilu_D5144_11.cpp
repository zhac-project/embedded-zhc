// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Iluminize 5144.11 — hand-rewritten battery-powered wall remote.
// Zigbee 3.0 wall dimmer with switches (zigbeeModel "ZGRC-KEY-001").
// z2m extend: m.battery({percentageReporting:false}), m.identify(),
//             m.commandsOnOff(), m.commandsLevelCtrl(). No colour cluster.
// z2m-source: iluminize.ts #5144.11.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::iluminize {
namespace {

const FzConverter* const kFz_D5144_11[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
};

static constexpr const auto& kExposes_D5144_11 = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kBindings_D5144_11 = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;

constexpr const char* kModels_D5144_11[] = { "ZGRC-KEY-001" };

}  // namespace

extern const PreparedDefinition kDef_D5144_11{
    .zigbee_models=kModels_D5144_11,
    .zigbee_models_count=sizeof(kModels_D5144_11)/sizeof(kModels_D5144_11[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="5144.11", .vendor="Iluminize",
    .meta=nullptr,
    .exposes=kExposes_D5144_11,
    .exposes_count=sizeof(kExposes_D5144_11)/sizeof(kExposes_D5144_11[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D5144_11,
    .from_zigbee_count=sizeof(kFz_D5144_11)/sizeof(kFz_D5144_11[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D5144_11,
    .bindings_count=sizeof(kBindings_D5144_11)/sizeof(kBindings_D5144_11[0]),
};

}  // namespace zhc::devices::iluminize
