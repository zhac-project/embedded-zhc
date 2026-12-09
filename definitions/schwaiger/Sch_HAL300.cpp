// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schwaiger HAL300 — hand-rewritten for parity (full CT+color).
// Tint LED bulb E27 806 lumen, dimmable, color, white 1800-6500K.
// z2m drives it via m.light({colorTemp:{range:undefined}, color:true}) —
// both the lightingColorCtrl 0x0300 colour-temperature axis AND the
// XY/HS colour axis. The auto-port wired only kFzOnOff + kFzBrightness,
// dropping the entire colour channel. Restored kFzColor +
// kFzColorTemperature / kTzColor + kTzColorTemp + the colour/CT exposes +
// the 0x0300 binding.
// z2m-source: schwaiger.ts #HAL300.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schwaiger {
namespace {
static constexpr const auto& kFz_HAL300 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_HAL300 = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_HAL300[] = { "ZBT-RGBWLight-GLS0844", "HAL300" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_HAL300{
    .zigbee_models=kModels_HAL300, .zigbee_models_count=sizeof(kModels_HAL300)/sizeof(kModels_HAL300[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HAL300", .vendor="Schwaiger",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HAL300, .from_zigbee_count=sizeof(kFz_HAL300)/sizeof(kFz_HAL300[0]),
    .to_zigbee=kTz_HAL300, .to_zigbee_count=sizeof(kTz_HAL300)/sizeof(kTz_HAL300[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::schwaiger
