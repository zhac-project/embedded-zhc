// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Immax 07045L — hand-rewritten (contact via IAS zoneStatus bit 0).
// Magnetic contact sensor
// z2m-source: immax.ts #07045L.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::immax {
namespace {
static constexpr const auto& kFz_D07045L = ::zhc::shared_tables::kTbl_FzPtr_1683f0ab63fb;

constexpr const char* kModels_D07045L[] = { "DoorWindow-Sensor-ZB3.0" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_2501ed3d8556;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;

extern const PreparedDefinition kDef_D07045L{
    .zigbee_models=kModels_D07045L, .zigbee_models_count=sizeof(kModels_D07045L)/sizeof(kModels_D07045L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="07045L", .vendor="Immax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07045L, .from_zigbee_count=sizeof(kFz_D07045L)/sizeof(kFz_D07045L[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::immax
