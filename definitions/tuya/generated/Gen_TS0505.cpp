// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0505 GU10 zbeacon RGB+CCT bulb. z2m-source: tuya.ts #TS0505 (zigbeeModel TS0505).
// z2m = m.light({colorTemp: {range: [153, 500]}, color: {modes: ["xy", "hs"]}}) (tuya.ts:5615): state, brightness, color_temp
// 153..500 + color_temp_startup, colour as xy and hs, effect (the identify effects and colorloop), power_on_behavior
// {off, on, toggle, previous}. m.light is not tuyaLight: no genLevelCtrl 0xF000 brightness, no do_not_disturb, no
// color_power_on_behavior. configureReporting is off (no binds, no reporting); light.ts configure reads colorCapabilities and
// colorTempPhysicalMin / Max on every endpoint with lightingColorCtrl. color_mode is what fz.color_colortemp publishes (z2m
// has no expose for it; the hub lists it). Colour goes out as the plain kTzColor (m.light default applyRedFix false).
// This used to be the generator's stub: one `action` row (genOnOff on / off as a button), no writers.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor, &::zhc::generic::kFzColorTempStartup, &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup, &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
};
constexpr const char* kModels[] = { "TS0505" };
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorTemp153_500,
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature after cold power on of this light",
     nullptr, 0, ExposeCategory::Config, 153, 500, 1},
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::generic::kExposePowerOnBehavior,
};
}

extern const PreparedDefinition kDefGen_TS0505{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0505",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
