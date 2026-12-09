// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Immax 07047L — hand-rewritten (4-in-1: motion + temp + humidity + lux).
// Intelligent motion sensor
// z2m-source: immax.ts #07047L.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::immax {
namespace {
static constexpr const auto& kFz_D07047L = ::zhc::shared_tables::kTbl_FzPtr_b14bb8124d95;

constexpr const char* kModels_D07047L[] = { "4in1-Sensor-ZB3.0" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_c368c3e882c0;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_df4c3890d4dd;

extern const PreparedDefinition kDef_D07047L{
    .zigbee_models=kModels_D07047L, .zigbee_models_count=sizeof(kModels_D07047L)/sizeof(kModels_D07047L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="07047L", .vendor="Immax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D07047L, .from_zigbee_count=sizeof(kFz_D07047L)/sizeof(kFz_D07047L[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::immax
