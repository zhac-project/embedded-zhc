// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher SR-ZG2819S-DIM — auto-generated.
// SR-ZG2819S-DIM (remote / scene emitter — no toZigbee).
// z2m-source: sunricher.ts #SR-ZG2819S-DIM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
static constexpr const auto& kFz_SR_ZG2819S_DIM = ::zhc::shared_tables::kTbl_FzPtr_3e0e4bc45df7;

constexpr const char* kModels_SR_ZG2819S_DIM[] = { "ZG2819S-DIM" };

constexpr const char* kActions_SR_ZG2819S_DIM[] = {
    "on_1",
    "off_1",
    "on_2",
    "off_2",
    "on_3",
    "off_3",
    "on_4",
    "off_4",
    "brightness_step_up",
    "brightness_step_down",
    "brightness_move_up",
    "brightness_move_down",
    "brightness_stop",
    "color_temperature_move",
    "hue_move",
    "color_move",
    "recall_*",
    "store_*",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_SR_ZG2819S_DIM, sizeof(kActions_SR_ZG2819S_DIM)/sizeof(kActions_SR_ZG2819S_DIM[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_3ff8ca592a49;

static constexpr const auto& kEndpoints_SR_ZG2819S_DIM = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;

}  // namespace

extern const PreparedDefinition kDef_SR_ZG2819S_DIM{
    .zigbee_models=kModels_SR_ZG2819S_DIM, .zigbee_models_count=sizeof(kModels_SR_ZG2819S_DIM)/sizeof(kModels_SR_ZG2819S_DIM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG2819S-DIM", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG2819S_DIM, .from_zigbee_count=sizeof(kFz_SR_ZG2819S_DIM)/sizeof(kFz_SR_ZG2819S_DIM[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_SR_ZG2819S_DIM,
    .endpoint_map_count = sizeof(kEndpoints_SR_ZG2819S_DIM)/sizeof(kEndpoints_SR_ZG2819S_DIM[0]),
};

}  // namespace zhc::devices::sunricher
