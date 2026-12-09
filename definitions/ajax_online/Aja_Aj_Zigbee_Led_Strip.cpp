// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: AjaxOnline Aj_Zigbee_Led_Strip — hand-rewritten for parity (full colour).
// LED Strip
// z2m-source: ajax_online.ts #Aj_Zigbee_Led_Strip.
//
// z2m bundle: m.light({colorTemp: {range: undefined}, color: true}). The
//   color + colorTemp options add the lightingColorCtrl (0x0300) XY/HS
//   colour axis AND the colour-temperature axis (range undefined just lets
//   the device advertise its own mired bounds). The auto-port wired only
//   kFzOnOff + kFzBrightness and exposed state + brightness, dropping the
//   entire colour channel. Restored kFzColor / kFzColorTemperature +
//   kTzColor / kTzColorTemp, the colour + color_temp exposes, and the
//   0x0300 binding.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ajax_online {
namespace {
static constexpr const auto& kFz_Aj_Zigbee_Led_Strip = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_Aj_Zigbee_Led_Strip = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_Aj_Zigbee_Led_Strip[] = { "AJ-RGBCCT 5 in 1" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_Aj_Zigbee_Led_Strip{
    .zigbee_models=kModels_Aj_Zigbee_Led_Strip, .zigbee_models_count=sizeof(kModels_Aj_Zigbee_Led_Strip)/sizeof(kModels_Aj_Zigbee_Led_Strip[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Aj_Zigbee_Led_Strip", .vendor="AjaxOnline",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Aj_Zigbee_Led_Strip, .from_zigbee_count=sizeof(kFz_Aj_Zigbee_Led_Strip)/sizeof(kFz_Aj_Zigbee_Led_Strip[0]),
    .to_zigbee=kTz_Aj_Zigbee_Led_Strip, .to_zigbee_count=sizeof(kTz_Aj_Zigbee_Led_Strip)/sizeof(kTz_Aj_Zigbee_Led_Strip[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::ajax_online
