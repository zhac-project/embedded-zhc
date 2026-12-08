// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IST-CDZFB2AS007NA-MZN-01 — hand-rewritten for parity.
// ENKI LEXMAN E27 LED white
// z2m-source: adeo.ts #IST-CDZFB2AS007NA-MZN-01.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::adeo {
namespace {
const FzConverter* const kFz_IST_CDZFB2AS007NA_MZN_01[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_IST_CDZFB2AS007NA_MZN_01[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_IST_CDZFB2AS007NA_MZN_01[] = { "ZBEK-5" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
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

extern const PreparedDefinition kDef_IST_CDZFB2AS007NA_MZN_01{
    .zigbee_models=kModels_IST_CDZFB2AS007NA_MZN_01, .zigbee_models_count=sizeof(kModels_IST_CDZFB2AS007NA_MZN_01)/sizeof(kModels_IST_CDZFB2AS007NA_MZN_01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IST-CDZFB2AS007NA-MZN-01", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IST_CDZFB2AS007NA_MZN_01, .from_zigbee_count=sizeof(kFz_IST_CDZFB2AS007NA_MZN_01)/sizeof(kFz_IST_CDZFB2AS007NA_MZN_01[0]),
    .to_zigbee=kTz_IST_CDZFB2AS007NA_MZN_01, .to_zigbee_count=sizeof(kTz_IST_CDZFB2AS007NA_MZN_01)/sizeof(kTz_IST_CDZFB2AS007NA_MZN_01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
