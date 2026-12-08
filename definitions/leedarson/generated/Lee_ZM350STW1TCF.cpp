// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Leedarson ZM350STW1TCF - hand-rewritten 2026-04-29.
// LED PAR16 50 GU10 tunable white
// z2m-source: leedarson.ts #ZM350STW1TCF.
// Mapping: m.light({colorTemp: {range: undefined, startup: false}})
//          -> kFz/kTz/kExposes/kBindings LeedarsonCTLight (OnOff+Brightness+ColorTemp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/leedarson/_shared.hpp"

namespace zhc::devices::leedarson {
namespace {
constexpr const char* kModels_ZM350STW1TCF[] = { "LED_GU10_OWDT" };
// W3: not the LeedarsonCTLight bundle's light settings — z2m exposes power_on_behavior but no color_temp_startup for it.
const ::zhc::Expose kExposes_ZM350STW1TCF[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
const ::zhc::FzConverter* const kFz_ZM350STW1TCF[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const ::zhc::TzConverter* const kTz_ZM350STW1TCF[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
};
}  // namespace

extern const PreparedDefinition kDef_ZM350STW1TCF{
    .zigbee_models=kModels_ZM350STW1TCF, .zigbee_models_count=sizeof(kModels_ZM350STW1TCF)/sizeof(kModels_ZM350STW1TCF[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZM350STW1TCF", .vendor="Leedarson",
    .meta=nullptr,
    .exposes=kExposes_ZM350STW1TCF, .exposes_count=sizeof(kExposes_ZM350STW1TCF) / sizeof(kExposes_ZM350STW1TCF[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZM350STW1TCF, .from_zigbee_count=sizeof(kFz_ZM350STW1TCF) / sizeof(kFz_ZM350STW1TCF[0]),
    .to_zigbee=kTz_ZM350STW1TCF, .to_zigbee_count=sizeof(kTz_ZM350STW1TCF) / sizeof(kTz_ZM350STW1TCF[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsLeedarsonCTLight, .bindings_count=kBindingsLeedarsonCTLightCount,
};

}  // namespace zhc::devices::leedarson
