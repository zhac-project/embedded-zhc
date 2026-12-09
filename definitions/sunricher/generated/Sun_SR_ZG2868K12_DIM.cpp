// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher SR-ZG2868K12-DIM — auto-generated.
// SR-ZG2868K12-DIM (remote / scene emitter — no toZigbee).
// z2m-source: sunricher.ts #SR-ZG2868K12-DIM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG2868K12_DIM[] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
};

constexpr const char* kModels_SR_ZG2868K12_DIM[] = { "ZGRC-KEY-047" };

constexpr const char* kActions_SR_ZG2868K12_DIM[] = {
    "on",
    "off",
    "brightness_step_up",
    "brightness_step_down",
    "brightness_move_up",
    "brightness_move_down",
    "brightness_stop",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_SR_ZG2868K12_DIM, sizeof(kActions_SR_ZG2868K12_DIM)/sizeof(kActions_SR_ZG2868K12_DIM[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_71d2bdbf88b1;

static constexpr const auto& kEndpoints_SR_ZG2868K12_DIM = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;

}  // namespace

extern const PreparedDefinition kDef_SR_ZG2868K12_DIM{
    .zigbee_models=kModels_SR_ZG2868K12_DIM, .zigbee_models_count=sizeof(kModels_SR_ZG2868K12_DIM)/sizeof(kModels_SR_ZG2868K12_DIM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG2868K12-DIM", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG2868K12_DIM, .from_zigbee_count=sizeof(kFz_SR_ZG2868K12_DIM)/sizeof(kFz_SR_ZG2868K12_DIM[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_SR_ZG2868K12_DIM,
    .endpoint_map_count = sizeof(kEndpoints_SR_ZG2868K12_DIM)/sizeof(kEndpoints_SR_ZG2868K12_DIM[0]),
};

}  // namespace zhc::devices::sunricher
