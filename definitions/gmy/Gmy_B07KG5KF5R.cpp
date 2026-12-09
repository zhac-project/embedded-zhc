// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Gmy B07KG5KF5R — hand-rewritten ColorTempLight bundle.
// GMY Smart bulb, 470lm, vintage dimmable, 2700-6500k, E27
// z2m extend: m.light({colorTemp: {range: undefined}})
//   → on/off + level + colorTemp (mireds, CCT-only, no xy/hs color).
//   range: undefined = device-default colorTemp range (2700-6500K per descr).
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the colorTemp axis — this file restores it. Model "CCT box"
// (correlated colour temperature) confirms a tunable-white bulb.
// z2m-source: gmy.ts #B07KG5KF5R.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gmy {
namespace {
static constexpr const auto& kFz_B07KG5KF5R = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_B07KG5KF5R = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_B07KG5KF5R[] = { "CCT box" };

}  // namespace


// Hand-curated ColorTempLight surface (CCT-only, device-default mired range).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_B07KG5KF5R{
    .zigbee_models=kModels_B07KG5KF5R, .zigbee_models_count=sizeof(kModels_B07KG5KF5R)/sizeof(kModels_B07KG5KF5R[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="B07KG5KF5R", .vendor="Gmy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_B07KG5KF5R, .from_zigbee_count=sizeof(kFz_B07KG5KF5R)/sizeof(kFz_B07KG5KF5R[0]),
    .to_zigbee=kTz_B07KG5KF5R, .to_zigbee_count=sizeof(kTz_B07KG5KF5R)/sizeof(kTz_B07KG5KF5R[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::gmy
