// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Datek HSE2936T — hand-upgraded for full z2m parity.
// Contact-switch (door/window) — IAS contact alarm + temperature.
// z2m-source: datek.ts #HSE2936T.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::datek {
namespace {
static constexpr const auto& kFz_HSE2936T = ::zhc::shared_tables::kTbl_FzPtr_9eb04764ca59;

constexpr const char* kModels_HSE2936T[] = { "Contact Switch" };

}  // namespace


// --- hand-curated exposes/bindings (z2m parity) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_5b8d5db8536e;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_68cc9f6d1bc8;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_HSE2936T{
    .zigbee_models=kModels_HSE2936T, .zigbee_models_count=sizeof(kModels_HSE2936T)/sizeof(kModels_HSE2936T[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HSE2936T", .vendor="Datek",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HSE2936T, .from_zigbee_count=sizeof(kFz_HSE2936T)/sizeof(kFz_HSE2936T[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::datek
