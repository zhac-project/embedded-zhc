// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Calex 421792 — graduated from generated/ for a parity fix.
// LED A60 Zigbee RGB lamp.
//
// Parity fix (was on/off + brightness only): z2m drives this with
// `m.light({colorTemp: {range: [153, 370]}, color: {modes: ["xy", "hs"]}})`,
// which exposes the full colour axis (color_xy + color_hs) AND color_temp.
// The auto-port dropped the entire lightingColorCtrl (0x0300) channel — no
// hue/saturation/color_x/color_y/color_temp decode, no colour toZigbee path,
// no 0x0300 binding. Restored kFzColor + kFzColorTemperature (and the matching
// kTzColor + kTzColorTemp) plus the colour exposes and the 0x0300 binding.
// z2m-source: calex.ts #421792.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::calex {
namespace {
static constexpr const auto& kFz_D421792 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_D421792 = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_D421792[] = { "EC-Z3.0-RGBW" };

constexpr Expose kExposes_D421792[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    // colour: modes ["xy","hs"] → hue/saturation + color_x/color_y.
    {"hue",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_x",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    // colorTemp range [153, 370] mireds.
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

static constexpr const auto& kBindings_D421792 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace


extern const PreparedDefinition kDef_D421792{
    .zigbee_models=kModels_D421792, .zigbee_models_count=sizeof(kModels_D421792)/sizeof(kModels_D421792[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="421792", .vendor="Calex",
    .meta=nullptr, .exposes=kExposes_D421792, .exposes_count=sizeof(kExposes_D421792)/sizeof(kExposes_D421792[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D421792, .from_zigbee_count=sizeof(kFz_D421792)/sizeof(kFz_D421792[0]),
    .to_zigbee=kTz_D421792, .to_zigbee_count=sizeof(kTz_D421792)/sizeof(kTz_D421792[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kBindings_D421792,.bindings_count=sizeof(kBindings_D421792)/sizeof(kBindings_D421792[0]),
};

}  // namespace zhc::devices::calex
