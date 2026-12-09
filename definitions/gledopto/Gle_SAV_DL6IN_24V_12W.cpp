// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Savolar SAV-DL6IN-24V-12W 12W downlight RGB+CCT (z2m v26.92.0 parity).
// z2m-source: gledopto.ts #SAV-DL6IN-24V-12W (added v26.88.0)
// Upstream colorTemp range [158, 495] mireds.
// Upstream wraps this in gledoptoLight(); the Gledopto-specific quirks it
// adds are transport workarounds, so the device is modelled here on the
// standard ZCL light clusters plus power-on behaviour.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gledopto {
namespace {
static constexpr const auto& kFz_SAV_DL6IN_24V_12W = ::zhc::shared_tables::kTbl_FzPtr_fe037144ceea;
static constexpr const auto& kTz_SAV_DL6IN_24V_12W = ::zhc::shared_tables::kTbl_TzPtr_4024a06dfcef;
constexpr const char* kModels_SAV_DL6IN_24V_12W[] = { "SAV-DL6IN-24V-12W" };

static constexpr const auto& kExposes_SAV_DL6IN_24V_12W = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kBindings_SAV_DL6IN_24V_12W = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_SAV_DL6IN_24V_12W{
    .zigbee_models=kModels_SAV_DL6IN_24V_12W, .zigbee_models_count=sizeof(kModels_SAV_DL6IN_24V_12W)/sizeof(kModels_SAV_DL6IN_24V_12W[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SAV-DL6IN-24V-12W", .vendor="Savolar",
    .meta=nullptr, .exposes=kExposes_SAV_DL6IN_24V_12W, .exposes_count=sizeof(kExposes_SAV_DL6IN_24V_12W)/sizeof(kExposes_SAV_DL6IN_24V_12W[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SAV_DL6IN_24V_12W, .from_zigbee_count=sizeof(kFz_SAV_DL6IN_24V_12W)/sizeof(kFz_SAV_DL6IN_24V_12W[0]),
    .to_zigbee=kTz_SAV_DL6IN_24V_12W, .to_zigbee_count=sizeof(kTz_SAV_DL6IN_24V_12W)/sizeof(kTz_SAV_DL6IN_24V_12W[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SAV_DL6IN_24V_12W, .bindings_count=sizeof(kBindings_SAV_DL6IN_24V_12W)/sizeof(kBindings_SAV_DL6IN_24V_12W[0]),
};

}  // namespace zhc::devices::gledopto
