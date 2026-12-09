// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ls 756200030 — hand-ported (LS sweep, 2026-04-29c; W6-T7c2 per-endpoint settings).
// Mec Driver module 4-channel Zigbee (12V)
// z2m-source: ls.ts #756200030.
//
// z2m fingerprint match: modelID= + softwareBuildID
//   in {"3.12.25-026", "4.09.03-027"}. ZHC matches on modelID alone;
//   the same modelID is also used by 756200027 (1-channel), so the
//   4-channel binding/expose surface lands as a strict superset and
//   the 1-channel device's exposes/bindings remain a no-op subset.
//
// z2m extend chain:
//   m.deviceEndpoints({endpoints: {11:11,12:12,13:13,14:14}})
//   m.light({endpointNames:["11","12","13","14"], colorTemp:{range:[153,500]}})
//
// ZHC: endpoint_map labels "11".."14" (z2m's endpoint names), so the dispatcher suffixes keys `_11`..`_14`
// as z2m's withEndpoint("11"). m.light defaults: color_temp_startup, effect (identify effects, no colour),
// power_on_behavior (startUpOnOff, 4 values). Configure as z2m's dump: no binds; light.ts reads
// colorCapabilities / colorTempPhysicalMin / Max on every colour endpoint (W6-T7c2).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"

namespace zhc::devices::ls {
namespace {
using ::zhc::generic::kPowerOnBehaviorValues;
using ::zhc::generic::kIdentifyEffectValues;
const FzConverter* const kFz_D756200030[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D756200030[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D756200030[] = { "Mec Driver module" };

constexpr ::zhc::EndpointLabel kEndpoints_D756200030[] = {
    {"11", 11}, {"12", 12}, {"13", 13}, {"14", 14},
};

#define LS_CHANNEL(n) \
    {"state_" #n,      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1}, \
    {"color_temp_" #n, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1}, \
    {"color_temp_startup_" #n, ExposeType::Numeric, Access::StateSet, "mired", \
     "Color temperature after cold power on of this light", nullptr, 0, ExposeCategory::Config, 153, 500, 1}, \
    {"effect_" #n, ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kIdentifyEffectValues, \
     sizeof(kIdentifyEffectValues) / sizeof(kIdentifyEffectValues[0])}, \
    {"power_on_behavior_" #n, ExposeType::Enum, Access::StateSet, nullptr, \
     "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorValues, \
     sizeof(kPowerOnBehaviorValues) / sizeof(kPowerOnBehaviorValues[0]), ExposeCategory::Config}
constexpr Expose kExposes_D756200030[] = { LS_CHANNEL(11), LS_CHANNEL(12), LS_CHANNEL(13), LS_CHANNEL(14) };
#undef LS_CHANNEL

constexpr WhiteLabel kWhiteLabels_D756200030[] = {
    {"L&S Lighting", "756200031"},   // 24V Mec Driver 4ch variant
};

}  // namespace

extern const PreparedDefinition kDef_D756200030{
    .zigbee_models=kModels_D756200030, .zigbee_models_count=sizeof(kModels_D756200030)/sizeof(kModels_D756200030[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="756200030", .vendor="Ls",
    .meta=nullptr, .exposes=kExposes_D756200030, .exposes_count=sizeof(kExposes_D756200030)/sizeof(kExposes_D756200030[0]),
    .white_labels=kWhiteLabels_D756200030, .white_labels_count=sizeof(kWhiteLabels_D756200030)/sizeof(kWhiteLabels_D756200030[0]),
    .from_zigbee=kFz_D756200030, .from_zigbee_count=sizeof(kFz_D756200030)/sizeof(kFz_D756200030[0]),
    .to_zigbee=kTz_D756200030, .to_zigbee_count=sizeof(kTz_D756200030)/sizeof(kTz_D756200030[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::generic::kConfigReadLightColor, .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .endpoint_map       = kEndpoints_D756200030,
    .endpoint_map_count = sizeof(kEndpoints_D756200030)/sizeof(kEndpoints_D756200030[0]),
};

}  // namespace zhc::devices::ls
