// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// W3-T2 fix round 1: colour handled here as z2m (applyRedFix: xy 0.701 / 0.299 goes out as 0.7006 / 0.2993),
// not by the hub fill-in, whose plain kTzColor cannot apply it.
// Tier 2: Tuya TS0503A RGB light (no CT). z2m-source: tuya.ts #TS0503A (tuya.ts:8691).
// z2m = tuyaLight({color: true}): on/off, brightness (+ tuya 0xF000 report), colour as xy only (applyRedFix: xy 0.701 / 0.299
// goes out as 0.7006 / 0.2993), effect with colorloop, do_not_disturb, color_power_on_behavior; no colour temperature. light.ts
// configure reads colorCapabilities and colorTempPhysicalMin / Max (kConfigReadLightColor). The genOnOff / genLevelCtrl /
// lightingColorCtrl binds stay (inert without reports; z2m binds nothing). color_mode is what fz.color_colortemp publishes (z2m
// has no expose for it; the hub lists it). Task 29: pinned to _TZ3000_obacbukl as z2m (tuya.ts:8691 fingerprint); every other TS0503A is
// TYZS1L (led_control_lights.cpp, tuya.ts:8698 zigbeeModel).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels[] = { "TS0503A" };
constexpr const char* kManus[] = { "_TZ3000_obacbukl" };
constexpr Expose kAutoExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
}

extern const PreparedDefinition kDefTS0503A{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManus,.manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0503A",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=::zhc::tuya::kFzTuyaLightColorNoCt,
    .from_zigbee_count=sizeof(::zhc::tuya::kFzTuyaLightColorNoCt)/sizeof(::zhc::tuya::kFzTuyaLightColorNoCt[0]),
    .to_zigbee=::zhc::tuya::kTzTuyaLightColorNoCt,
    .to_zigbee_count=sizeof(::zhc::tuya::kTzTuyaLightColorNoCt)/sizeof(::zhc::tuya::kTzTuyaLightColorNoCt[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
