// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Istar SCCV2403-2 — hand-rewritten CCT light bundle.
// Zigbee 3.0 LED controller, dimmable white spectrum.
// z2m extend: m.light({colorTemp: {range: [153, 370]}, turnsOffAtBrightness1: true})
//   → on/off + level + colorTemp. The colorTemp option adds the
//   lightingColorCtrl (0x0300) colour-temperature channel and a
//   color_temp expose (mireds, 153-370). The auto-port wired only
//   kFzOnOff + kFzBrightness and exposed state + brightness, dropping
//   the entire CCT channel. Restored kFzColorTemperature / kTzColorTemp,
//   the color_temp expose, and the 0x0300 binding.
// z2m-source: istar.ts #SCCV2403-2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::istar {
namespace {
static constexpr const auto& kFz_SCCV2403_2 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_SCCV2403_2 = ::zhc::shared_tables::kTbl_TzPtr_301d5eb49ea3;
constexpr const char* kModels_SCCV2403_2[] = { "iStar CCT Light" };

}  // namespace


// Hand-curated CCT surface (CT range 153–370 mired per z2m).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b83d0f050be3;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_SCCV2403_2{
    .zigbee_models=kModels_SCCV2403_2, .zigbee_models_count=sizeof(kModels_SCCV2403_2)/sizeof(kModels_SCCV2403_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SCCV2403-2", .vendor="Istar",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SCCV2403_2, .from_zigbee_count=sizeof(kFz_SCCV2403_2)/sizeof(kFz_SCCV2403_2[0]),
    .to_zigbee=kTz_SCCV2403_2, .to_zigbee_count=sizeof(kTz_SCCV2403_2)/sizeof(kTz_SCCV2403_2[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::istar
