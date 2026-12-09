// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Konke KK-BS-J01W — IAS occupancy sensor (typed).
// z2m-source: konke.ts #KK-BS-J01W (fz.ias_occupancy_alarm_1_with_timeout).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::konke {
namespace {
static constexpr const auto& kFz_KK_BS_J01W = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_KK_BS_J01W[] = { "3AFE07010402100D", "3AFE08010402100D" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

}  // namespace

extern const PreparedDefinition kDef_KK_BS_J01W{
    .zigbee_models=kModels_KK_BS_J01W, .zigbee_models_count=sizeof(kModels_KK_BS_J01W)/sizeof(kModels_KK_BS_J01W[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="KK-BS-J01W", .vendor="Konke",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_KK_BS_J01W, .from_zigbee_count=sizeof(kFz_KK_BS_J01W)/sizeof(kFz_KK_BS_J01W[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m fz.ias_occupancy_alarm_1_with_timeout: the hub clears occupancy 90 s after the last motion.
    .occupancy_timeout = 90,
};

}  // namespace zhc::devices::konke
