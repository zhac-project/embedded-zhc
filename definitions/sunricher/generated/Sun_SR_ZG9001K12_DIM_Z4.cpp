// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher SR-ZG9001K12-DIM-Z4 — auto-generated.
// SR-ZG9001K12-DIM-Z4 (remote / scene emitter — no toZigbee).
// z2m-source: sunricher.ts #SR-ZG9001K12-DIM-Z4.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG9001K12_DIM_Z4[] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandRecall,
};

constexpr const char* kModels_SR_ZG9001K12_DIM_Z4[] = { "ZGRC-KEY-013" };

constexpr const char* kActions_SR_ZG9001K12_DIM_Z4[] = {
    "brightness_move_up",
    "brightness_move_down",
    "brightness_stop",
    "on",
    "off",
    "recall_*",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_SR_ZG9001K12_DIM_Z4, sizeof(kActions_SR_ZG9001K12_DIM_Z4)/sizeof(kActions_SR_ZG9001K12_DIM_Z4[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_7e36563eca51;

}  // namespace


static constexpr const auto& kWhiteLabels_SR_ZG9001K12_DIM_Z4 = ::zhc::shared_tables::kTbl_WhiteLabel_0000e6801dd2;
extern const PreparedDefinition kDef_SR_ZG9001K12_DIM_Z4{
    .zigbee_models=kModels_SR_ZG9001K12_DIM_Z4, .zigbee_models_count=sizeof(kModels_SR_ZG9001K12_DIM_Z4)/sizeof(kModels_SR_ZG9001K12_DIM_Z4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9001K12-DIM-Z4", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_SR_ZG9001K12_DIM_Z4, .white_labels_count=sizeof(kWhiteLabels_SR_ZG9001K12_DIM_Z4)/sizeof(kWhiteLabels_SR_ZG9001K12_DIM_Z4[0]),
    .from_zigbee=kFz_SR_ZG9001K12_DIM_Z4, .from_zigbee_count=sizeof(kFz_SR_ZG9001K12_DIM_Z4)/sizeof(kFz_SR_ZG9001K12_DIM_Z4[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::sunricher
