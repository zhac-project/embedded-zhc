// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schwaiger HAL550 — hand-rewritten for parity (full CT+color).
// Smart light bulb LED RGB dimmable GU10.
// z2m drives it via m.light({colorTemp:{range:[153,555]},
// color:{modes:["xy","hs"], enhancedHue:true}}) — both the
// lightingColorCtrl 0x0300 colour-temperature axis AND the XY/HS colour
// axis. The auto-port wired only kFzOnOff + kFzBrightness, dropping the
// entire colour channel. Restored kFzColor + kFzColorTemperature /
// kTzColor + kTzColorTemp + the colour/CT exposes + the 0x0300 binding.
// z2m-source: schwaiger.ts #HAL550.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schwaiger {
namespace {
static constexpr const auto& kFz_HAL550 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
const TzConverter* const kTz_HAL550[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_HAL550[] = { "ZBT-RGBWLight-GU100114" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_HAL550{
    .zigbee_models=kModels_HAL550, .zigbee_models_count=sizeof(kModels_HAL550)/sizeof(kModels_HAL550[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HAL550", .vendor="Schwaiger",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HAL550, .from_zigbee_count=sizeof(kFz_HAL550)/sizeof(kFz_HAL550[0]),
    .to_zigbee=kTz_HAL550, .to_zigbee_count=sizeof(kTz_HAL550)/sizeof(kTz_HAL550[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::schwaiger
