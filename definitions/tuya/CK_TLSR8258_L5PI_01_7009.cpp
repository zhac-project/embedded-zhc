// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: eWeLink CK-TLSR8258-L5PI-01(7009) 18 W RGBCW E27 bulb (z2m v26.115.1 window).
// z2m m.light({colorTemp: [153, 370], effect, powerOnBehavior, color: xy/hs}).
// m.light without configureReporting: no binds, no reporting; light.ts configure reads colorCapabilities and colorTempPhysicalMin /
// Max (kConfigReadLightColor). color_temp_startup carries the colour-temperature range (withColorTempStartup(colorTemp.range)).
// z2m-source: tuya.ts #CK-TLSR8258-L5PI-01(7009).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/light_rows.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzEffectColorLoop,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr Expose kExp[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::tuya::kExposeLightEffectColor,
    ::zhc::generic::kExposePowerOnBehavior,
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature after cold power on of this light",
     nullptr, 0, ExposeCategory::Config, 153, 370, 1},
};
constexpr const char* kM[] = { "CK-TLSR8258-L5PI-01(7009)" };
}  // namespace

extern const PreparedDefinition kDef_CK_TLSR8258_L5PI_01_7009{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CK-TLSR8258-L5PI-01(7009)", .vendor="eWeLink",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
    .reports=nullptr, .reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor, .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

}  // namespace zhc::devices::tuya
