// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0504A RGBW light. z2m-source: tuya.ts #TS0504A (tuya.ts:8773).
// z2m = tuyaLight({colorTemp: {range: undefined}, color: true}): on/off, brightness (+ tuya 0xF000 report), color_temp 150..500
// (exposes.ts default range), colour as xy only (applyRedFix: xy 0.701 / 0.299 goes out as 0.7006 / 0.2993), effect with colorloop,
// do_not_disturb, color_power_on_behavior. light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max
// (kConfigReadLightColor). The genOnOff / genLevelCtrl / lightingColorCtrl binds stay (inert without reports; z2m binds nothing).
// color_mode is what fz.color_colortemp publishes (z2m has no expose for it; the hub lists it).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels[] = { "TS0504A" };
constexpr Expose kAutoExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0, ExposeCategory::State, 150, 500, 0},
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
}

extern const PreparedDefinition kDefTS0504A{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0504A",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=::zhc::tuya::kFzTuyaLightColor,
    .from_zigbee_count=sizeof(::zhc::tuya::kFzTuyaLightColor)/sizeof(::zhc::tuya::kFzTuyaLightColor[0]),
    .to_zigbee=::zhc::tuya::kTzTuyaLightColor,
    .to_zigbee_count=sizeof(::zhc::tuya::kTzTuyaLightColor)/sizeof(::zhc::tuya::kTzTuyaLightColor[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
