// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Light Solutions 5-in-1 RGBCCT LED controller (z2m v26.92.0 parity).
// z2m-source: lightsolutions.ts #91-943-PRO-RGBCW (added v26.86.0)
// Upstream colorTemp range [158, 500] mireds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lightsolutions {
namespace {
static constexpr const auto& kFz_D91_943_PRO_RGBCW = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_D91_943_PRO_RGBCW = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_D91_943_PRO_RGBCW[] = { "91-943-PRO-RGBCW" };

static constexpr const auto& kExposes_D91_943_PRO_RGBCW = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kBindings_D91_943_PRO_RGBCW = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_D91_943_PRO_RGBCW{
    .zigbee_models=kModels_D91_943_PRO_RGBCW, .zigbee_models_count=sizeof(kModels_D91_943_PRO_RGBCW)/sizeof(kModels_D91_943_PRO_RGBCW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="91-943-PRO-RGBCW", .vendor="Light Solutions",
    .meta=nullptr, .exposes=kExposes_D91_943_PRO_RGBCW, .exposes_count=sizeof(kExposes_D91_943_PRO_RGBCW)/sizeof(kExposes_D91_943_PRO_RGBCW[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D91_943_PRO_RGBCW, .from_zigbee_count=sizeof(kFz_D91_943_PRO_RGBCW)/sizeof(kFz_D91_943_PRO_RGBCW[0]),
    .to_zigbee=kTz_D91_943_PRO_RGBCW, .to_zigbee_count=sizeof(kTz_D91_943_PRO_RGBCW)/sizeof(kTz_D91_943_PRO_RGBCW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D91_943_PRO_RGBCW, .bindings_count=sizeof(kBindings_D91_943_PRO_RGBCW)/sizeof(kBindings_D91_943_PRO_RGBCW[0]),
};

}  // namespace zhc::devices::lightsolutions
