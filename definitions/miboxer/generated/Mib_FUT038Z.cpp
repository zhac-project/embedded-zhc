// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: MiBoxer FUT038Z — RGBW LED controller.
//
// z2m-source: miboxer.ts #FUT038Z
// z2m = tuya.modernExtend.tuyaLight({colorTemp: {range: [153, 500]}, color: true}) (lib/tuya.ts:5034): on/off,
// brightness (+ tuya 0xF000 report), colour temperature 153..500 mired, colour as xy only (applyRedFix, no hue /
// saturation), effect with colorloop, do_not_disturb and color_power_on_behavior. configureReporting is off: no binds,
// no reporting; light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max.
// color_mode is what fz.color_colortemp publishes (z2m has no expose for it; the hub lists it).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"

namespace zhc::devices::miboxer {
namespace {

constexpr const char* kModels_FUT038Z[] = { "TS0504B" };
constexpr const char* kManus_FUT038Z[]  = { "_TZ3210_ttkgurpb" };

constexpr Expose kExposes_FUT038Z[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorTemp153_500,
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightColorMode,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};

}  // namespace

extern const PreparedDefinition kDef_FUT038Z{
    .zigbee_models            = kModels_FUT038Z,
    .zigbee_models_count      = sizeof(kModels_FUT038Z)/sizeof(kModels_FUT038Z[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = kManus_FUT038Z,
    .manufacturer_names_count = sizeof(kManus_FUT038Z)/sizeof(kManus_FUT038Z[0]),
    .model                    = "FUT038Z",
    .vendor                   = "MiBoxer",
    .meta                     = nullptr,
    .exposes                  = kExposes_FUT038Z,
    .exposes_count            = sizeof(kExposes_FUT038Z)/sizeof(kExposes_FUT038Z[0]),
    .white_labels             = nullptr,
    .white_labels_count       = 0,
    .from_zigbee              = ::zhc::tuya::kFzTuyaLightColor,
    .from_zigbee_count        = sizeof(::zhc::tuya::kFzTuyaLightColor)/sizeof(::zhc::tuya::kFzTuyaLightColor[0]),
    .to_zigbee                = ::zhc::tuya::kTzTuyaLightColor,
    .to_zigbee_count          = sizeof(::zhc::tuya::kTzTuyaLightColor)/sizeof(::zhc::tuya::kTzTuyaLightColor[0]),
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = nullptr,
    .bindings_count           = 0,
    .reports                  = nullptr,
    .reports_count            = 0,
    .config_steps             = ::zhc::generic::kConfigReadLightColor,
    .config_steps_count       = ::zhc::generic::kConfigReadLightColorCount,
};

}  // namespace zhc::devices::miboxer
