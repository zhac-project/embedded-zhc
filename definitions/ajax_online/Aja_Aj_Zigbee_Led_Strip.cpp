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

namespace zhc::devices::ajax_online {
namespace {
const FzConverter* const kFz_Aj_Zigbee_Led_Strip[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_Aj_Zigbee_Led_Strip[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_Aj_Zigbee_Led_Strip[] = { "AJ-RGBCCT 5 in 1" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_x",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
};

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
