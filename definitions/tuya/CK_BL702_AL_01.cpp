// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya CK-BL702-AL-01(7008_Z102LG01-1) LED bulb, graduated from the
// generated stub (which wired Tuya on/off actions onto a ZCL light).
// z2m v26.115.1 adds zigbeeModel CK-BL702-AL-02(7008)-1. z2m: tuyaBase + tuyaLight
// ({colorTemp: [142, 500], color: true}) + fz/tz.power_on_behavior; meta
// moveToLevelWithOnOffDisable -> kTzBrightnessMoveToLevel.
// tuyaLight: brightness also from genLevelCtrl 0xF000 (tuyaFz.brightness), effect (the identify effects and colorloop), do_not_disturb,
// color_power_on_behavior; colour is xy only (applyRedFix), so no hue / saturation rows. Configure as z2m: tuyaBase's magic packet
// first, then light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max (configureReporting false: no binds, no reports).
// z2m-source: tuya.ts #CK-BL702-AL-01(7008_Z102LG01-1).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor, &::zhc::generic::kFzPowerOnBehavior1, &::zhc::tuya::kFzTuyaBrightness,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessMoveToLevel,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
    &::zhc::tuya::kTzTuyaColorPowerOnBehavior,
};
constexpr Expose kExp[] = {
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0, ExposeCategory::State, 142, 500, 1},
    ::zhc::tuya::kExposeLightColorX,
    ::zhc::tuya::kExposeLightColorY,
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::tuya::kExposeDoNotDisturb,
    ::zhc::tuya::kExposeColorPowerOnBehavior,
};
constexpr const char* kM[] = { "CK-BL702-AL-01(7008_Z102LG01-1)", "CK-BL702-AL-02(7008)-1" };
}  // namespace

extern const PreparedDefinition kDef_CK_BL702_AL_01_Z102{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CK-BL702-AL-01(7008_Z102LG01-1)", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
    .reports=nullptr, .reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor, .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
    .configure_first=true,
};

}  // namespace zhc::devices::tuya
