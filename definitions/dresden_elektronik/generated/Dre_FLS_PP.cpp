// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DresdenElektronik FLS-PP — hand-edited 2026-04-29c, per-endpoint port W6-T7c2.
// Zigbee Light Link wireless electronic ballast (RGB + white channel).
// z2m: m.deviceEndpoints({rgb: 10, white: 11}) +
//      m.light({colorTemp: [153, 500], color: true, endpointNames: ["rgb", "white"]}):
//      per endpoint state, brightness, color_temp, color_temp_startup, colour (xy), effect (with colorloop),
//      power_on_behavior (startUpOnOff, 4 values). The endpoint map suffixes keys `_rgb` / `_white` and routes
//      writes (endpoints 10 / 11 as z2m; before: 1 / 2 and the shared bundle's bare keys).
// Configure as z2m's dump: no binds; light.ts reads colorCapabilities / colorTempPhysicalMin / Max on every
// colour endpoint.
// z2m-source: dresden_elektronik.ts #FLS-PP
#include "definitions/dresden_elektronik/_shared.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"

namespace zhc::devices::dresden_elektronik {
namespace {
using namespace ::zhc::generic;
constexpr const char* kModels_FLS_PP[] = { "FLS-PP3", "FLS-PP3 White" };
constexpr ::zhc::EndpointLabel kEndpoints_FLS_PP[] = { {"rgb", 10}, {"white", 11} };
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
const FzConverter* const kFz_FLS_PP[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &kFzColorTempStartup, &kFzPowerOnBehavior1 };
const TzConverter* const kTz_FLS_PP[] = {
    &kTzOnOff, &kTzBrightness, &kTzColorTemp, &kTzColor, &kTzColorTempStartup, &kTzEffect, &kTzEffectColorLoop,
    &kTzPowerOnBehavior1 };
#define FLS_CHANNEL(n) \
    {"state_" n,      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1}, \
    {"color_temp_" n, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1}, \
    {"color_temp_startup_" n, ExposeType::Numeric, Access::StateSet, "mired", \
     "Color temperature after cold power on of this light", nullptr, 0, ExposeCategory::Config, 153, 500, 1}, \
    {"color_x_" n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"color_y_" n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"effect_" n, ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kEffects, \
     sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" n, ExposeType::Enum, Access::StateSet, nullptr, \
     "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorValues, \
     sizeof(kPowerOnBehaviorValues) / sizeof(kPowerOnBehaviorValues[0]), ExposeCategory::Config}
constexpr Expose kExposes_FLS_PP[] = { FLS_CHANNEL("rgb"), FLS_CHANNEL("white") };
#undef FLS_CHANNEL
}  // namespace

extern const PreparedDefinition kDef_FLS_PP{
    .zigbee_models=kModels_FLS_PP, .zigbee_models_count=sizeof(kModels_FLS_PP)/sizeof(kModels_FLS_PP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FLS-PP", .vendor="DresdenElektronik",
    .meta=nullptr,
    .exposes=kExposes_FLS_PP, .exposes_count=sizeof(kExposes_FLS_PP)/sizeof(kExposes_FLS_PP[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_FLS_PP, .from_zigbee_count=sizeof(kFz_FLS_PP)/sizeof(kFz_FLS_PP[0]),
    .to_zigbee=kTz_FLS_PP, .to_zigbee_count=sizeof(kTz_FLS_PP)/sizeof(kTz_FLS_PP[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .endpoint_map       = kEndpoints_FLS_PP,
    .endpoint_map_count = sizeof(kEndpoints_FLS_PP)/sizeof(kEndpoints_FLS_PP[0]),
};

}  // namespace zhc::devices::dresden_elektronik
