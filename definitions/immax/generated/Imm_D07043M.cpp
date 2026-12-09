// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Immax 07043M — hand-rewritten (motion via IAS zoneStatus bit 0).
// Motion sensor
// z2m-source: immax.ts #07043M.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::immax {
namespace {
static constexpr const auto& kFz_D07043M = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_D07043M[] = { "Motion-Sensor-ZB3.0" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_D07043M{
    .zigbee_models=kModels_D07043M, .zigbee_models_count=sizeof(kModels_D07043M)/sizeof(kModels_D07043M[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="07043M", .vendor="Immax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07043M, .from_zigbee_count=sizeof(kFz_D07043M)/sizeof(kFz_D07043M[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::immax
