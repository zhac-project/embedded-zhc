// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Envilar ZG50CC-CCT-DRIVER — hand-rewritten for parity.
// Zigbee CCT LED driver
// z2m-source: envilar.ts #ZG50CC-CCT-DRIVER.
//
// z2m bundle: m.light({colorTemp: {range: [160, 450]}}). The colorTemp
//   option adds the lightingColorCtrl (0x0300) color-temperature channel
//   and a color_temp expose (mireds, 160-450). The previous auto-port
//   wired only kFzOnOff + kFzBrightness and exposed state + brightness,
//   dropping the entire CCT channel. Restored kFzColorTemperature /
//   kTzColorTemp, the color_temp expose, and the 0x0300 binding.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::envilar {
namespace {
const FzConverter* const kFz_ZG50CC_CCT_DRIVER[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_ZG50CC_CCT_DRIVER[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_ZG50CC_CCT_DRIVER[] = { "ZG50CC-CCT-DRIVER", "HK-CCT" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 160, 450, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
};

extern const PreparedDefinition kDef_ZG50CC_CCT_DRIVER{
    .zigbee_models=kModels_ZG50CC_CCT_DRIVER, .zigbee_models_count=sizeof(kModels_ZG50CC_CCT_DRIVER)/sizeof(kModels_ZG50CC_CCT_DRIVER[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZG50CC-CCT-DRIVER", .vendor="Envilar",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZG50CC_CCT_DRIVER, .from_zigbee_count=sizeof(kFz_ZG50CC_CCT_DRIVER)/sizeof(kFz_ZG50CC_CCT_DRIVER[0]),
    .to_zigbee=kTz_ZG50CC_CCT_DRIVER, .to_zigbee_count=sizeof(kTz_ZG50CC_CCT_DRIVER)/sizeof(kTz_ZG50CC_CCT_DRIVER[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::envilar
