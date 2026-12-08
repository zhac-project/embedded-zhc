// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Awox EGLO_ZM_RGB_W — RGB bulb with dedicated 3000 K white LED,
// uses awox/_shared ColorCTLight bundle (on/off + brightness + color_temp + color).
// z2m: m.light({colorTemp:{range:[333,333], startup:false}, color:{modes:["xy","hs"]}}).
// z2m-source: awox.ts #EGLO_ZM_RGB_W.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/awox/_shared.hpp"

namespace zhc::devices::awox {
namespace {

constexpr const char* kModels_EGLO_ZM_RGB_W[] = { "EGLO_ZM_RGB_W" };

// W3: not the AwoxColorCTLight bundle's light settings — z2m exposes power_on_behavior but no color_temp_startup for it.
const ::zhc::Expose kExposes_EGLO_ZM_RGB_W[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
const ::zhc::FzConverter* const kFz_EGLO_ZM_RGB_W[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const ::zhc::TzConverter* const kTz_EGLO_ZM_RGB_W[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
};
}  // namespace


constexpr WhiteLabel kWhiteLabels_EGLO_ZM_RGB_W[] = {
    {"EGLO","113135"},
};
extern const PreparedDefinition kDef_EGLO_ZM_RGB_W{
    .zigbee_models=kModels_EGLO_ZM_RGB_W,
    .zigbee_models_count=sizeof(kModels_EGLO_ZM_RGB_W)/sizeof(kModels_EGLO_ZM_RGB_W[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EGLO_ZM_RGB_W", .vendor="Awox",
    .meta=nullptr,
    .exposes=kExposes_EGLO_ZM_RGB_W, .exposes_count=sizeof(kExposes_EGLO_ZM_RGB_W) / sizeof(kExposes_EGLO_ZM_RGB_W[0]),
    .white_labels=kWhiteLabels_EGLO_ZM_RGB_W, .white_labels_count=sizeof(kWhiteLabels_EGLO_ZM_RGB_W)/sizeof(kWhiteLabels_EGLO_ZM_RGB_W[0]),
    .from_zigbee=kFz_EGLO_ZM_RGB_W, .from_zigbee_count=sizeof(kFz_EGLO_ZM_RGB_W) / sizeof(kFz_EGLO_ZM_RGB_W[0]),
    .to_zigbee=kTz_EGLO_ZM_RGB_W, .to_zigbee_count=sizeof(kTz_EGLO_ZM_RGB_W) / sizeof(kTz_EGLO_ZM_RGB_W[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsAwoxColorCTLight, .bindings_count=kBindingsAwoxColorCTLightCount,
};

}  // namespace zhc::devices::awox
