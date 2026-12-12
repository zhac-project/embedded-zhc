// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0503B RGB light v2 (MiBoxer FUT037Z). z2m-source: tuya.ts #TS0503B.
// z2m = tuyaLight({color: true}) (lib/tuya.ts:5034): on/off, brightness (+ tuya 0xF000 report), colour as xy only
// (applyRedFix: xy 0.701 / 0.299 goes out as 0.7006 / 0.2993), effect with colorloop, do_not_disturb and
// color_power_on_behavior; no colour temperature. configureReporting is off: no binds, no reporting; light.ts configure
// reads colorCapabilities and colorTempPhysicalMin / Max (kConfigReadLightColor).
// color_mode is what fz.color_colortemp publishes (z2m has no expose for it; the hub lists it).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels[] = { "TS0503B" };

constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};

constexpr WhiteLabel kWhiteLabels_TS0503B[] = {
    {"MiBoxer","FUT037Z"},
    {"BTF-Lighting","C03Z"},
};
}  // namespace

extern const PreparedDefinition kDefTS0503B{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0503B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0503B, .white_labels_count=sizeof(kWhiteLabels_TS0503B)/sizeof(kWhiteLabels_TS0503B[0]),
    .from_zigbee=::zhc::tuya::kFzTuyaLightColorNoCt,
    .from_zigbee_count=sizeof(::zhc::tuya::kFzTuyaLightColorNoCt)/sizeof(::zhc::tuya::kFzTuyaLightColorNoCt[0]),
    .to_zigbee=::zhc::tuya::kTzTuyaLightColorNoCt,
    .to_zigbee_count=sizeof(::zhc::tuya::kTzTuyaLightColorNoCt)/sizeof(::zhc::tuya::kTzTuyaLightColorNoCt[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
