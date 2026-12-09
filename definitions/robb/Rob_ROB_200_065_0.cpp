// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: ROBB LED power supply & RGBW controller 24V 100W (z2m v26.92.0 parity).
// z2m-source: robb.ts #ROB_200-065-0 (added v26.91.0)
// Upstream colorTemp range [160, 450] mireds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::robb {
namespace {
static constexpr const auto& kFz_ROB_200_065_0 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_ROB_200_065_0 = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_ROB_200_065_0[] = { "ROB_200-065-0" };

static constexpr const auto& kExposes_ROB_200_065_0 = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kBindings_ROB_200_065_0 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

constexpr WhiteLabel kWhiteLabels_ROB_200_065_0[] = {
    {"Sunricher", "srp-zv9105-24-100cvf"},
};

}  // namespace

extern const PreparedDefinition kDef_ROB_200_065_0{
    .zigbee_models=kModels_ROB_200_065_0, .zigbee_models_count=sizeof(kModels_ROB_200_065_0)/sizeof(kModels_ROB_200_065_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-065-0", .vendor="ROBB",
    .meta=nullptr, .exposes=kExposes_ROB_200_065_0, .exposes_count=sizeof(kExposes_ROB_200_065_0)/sizeof(kExposes_ROB_200_065_0[0]),
    .white_labels=kWhiteLabels_ROB_200_065_0, .white_labels_count=sizeof(kWhiteLabels_ROB_200_065_0)/sizeof(kWhiteLabels_ROB_200_065_0[0]),
    .from_zigbee=kFz_ROB_200_065_0, .from_zigbee_count=sizeof(kFz_ROB_200_065_0)/sizeof(kFz_ROB_200_065_0[0]),
    .to_zigbee=kTz_ROB_200_065_0, .to_zigbee_count=sizeof(kTz_ROB_200_065_0)/sizeof(kTz_ROB_200_065_0[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ROB_200_065_0, .bindings_count=sizeof(kBindings_ROB_200_065_0)/sizeof(kBindings_ROB_200_065_0[0]),
};

}  // namespace zhc::devices::robb
