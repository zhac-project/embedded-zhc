// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Slv 1005314 — graduated override (color_temp axis restored).
// QPAR111 GU10 tunable smart
// z2m-source: slv.ts #1005314 — m.light({colorTemp:{range:[153,370]}}).
// Gap: auto-port dropped the color_temp axis (lightingColorCtrl 0x0300);
// it carried only on/off + brightness.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::slv {
namespace {
const FzConverter* const kFz_D1005314[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_D1005314[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_D1005314[] = { "1005314" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
};

extern const PreparedDefinition kDef_D1005314{
    .zigbee_models=kModels_D1005314, .zigbee_models_count=sizeof(kModels_D1005314)/sizeof(kModels_D1005314[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1005314", .vendor="Slv",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1005314, .from_zigbee_count=sizeof(kFz_D1005314)/sizeof(kFz_D1005314[0]),
    .to_zigbee=kTz_D1005314, .to_zigbee_count=sizeof(kTz_D1005314)/sizeof(kTz_D1005314[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::slv
