// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a WL-SD001-9W — hand-rewritten 2026-04-28.
// 9W RGB+CCT LED downlight.
// z2m-source: nue_3a.ts #WL-SD001-9W.
//
// z2m extend: m.light({colorTemp: {range: [153, 370]}, color: true}).
// The mired range narrows the colour-temperature limits but the framework
// uses the same kTzColorTemp converter regardless.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_WL_SD001_9W = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_WL_SD001_9W = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_WL_SD001_9W[] = { "LXN60-LS27-Z30", "FEB56-ZCW2CLX1.0" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_WL_SD001_9W{
    .zigbee_models=kModels_WL_SD001_9W, .zigbee_models_count=sizeof(kModels_WL_SD001_9W)/sizeof(kModels_WL_SD001_9W[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WL-SD001-9W", .vendor="Nue3a",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WL_SD001_9W, .from_zigbee_count=sizeof(kFz_WL_SD001_9W)/sizeof(kFz_WL_SD001_9W[0]),
    .to_zigbee=kTz_WL_SD001_9W, .to_zigbee_count=sizeof(kTz_WL_SD001_9W)/sizeof(kTz_WL_SD001_9W[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::nue_3a
