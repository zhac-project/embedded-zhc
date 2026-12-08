// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IM-CDZDGAAA0005KA_MAN — hand-rewritten for parity.
// ENKI LEXMAN RGBTW GU10 Bulb
// z2m-source: adeo.ts #IM-CDZDGAAA0005KA_MAN.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::adeo {
namespace {
const FzConverter* const kFz_IM_CDZDGAAA0005KA_MAN[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
const TzConverter* const kTz_IM_CDZDGAAA0005KA_MAN[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_IM_CDZDGAAA0005KA_MAN[] = { "ZBEK-4" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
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

extern const PreparedDefinition kDef_IM_CDZDGAAA0005KA_MAN{
    .zigbee_models=kModels_IM_CDZDGAAA0005KA_MAN, .zigbee_models_count=sizeof(kModels_IM_CDZDGAAA0005KA_MAN)/sizeof(kModels_IM_CDZDGAAA0005KA_MAN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IM-CDZDGAAA0005KA_MAN", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IM_CDZDGAAA0005KA_MAN, .from_zigbee_count=sizeof(kFz_IM_CDZDGAAA0005KA_MAN)/sizeof(kFz_IM_CDZDGAAA0005KA_MAN[0]),
    .to_zigbee=kTz_IM_CDZDGAAA0005KA_MAN, .to_zigbee_count=sizeof(kTz_IM_CDZDGAAA0005KA_MAN)/sizeof(kTz_IM_CDZDGAAA0005KA_MAN[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
