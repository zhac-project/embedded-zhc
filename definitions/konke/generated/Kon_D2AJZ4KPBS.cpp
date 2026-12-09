// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Konke 2AJZ4KPBS — IAS motion sensor (typed).
// z2m-source: konke.ts #2AJZ4KPBS (fz.ias_occupancy_alarm_1_with_timeout).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::konke {
namespace {
static constexpr const auto& kFz_D2AJZ4KPBS = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_D2AJZ4KPBS[] = { "3AFE14010402000D", "3AFE27010402000D", "3AFE28010402000D" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

}  // namespace

extern const PreparedDefinition kDef_D2AJZ4KPBS{
    .zigbee_models=kModels_D2AJZ4KPBS, .zigbee_models_count=sizeof(kModels_D2AJZ4KPBS)/sizeof(kModels_D2AJZ4KPBS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="2AJZ4KPBS", .vendor="Konke",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D2AJZ4KPBS, .from_zigbee_count=sizeof(kFz_D2AJZ4KPBS)/sizeof(kFz_D2AJZ4KPBS[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m fz.ias_occupancy_alarm_1_with_timeout: the hub clears occupancy 90 s after the last motion.
    .occupancy_timeout = 90,
};

}  // namespace zhc::devices::konke
