// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0501A dimmable white light. z2m-source: tuya.ts #TS0501A.
// z2m = tuyaLight() (tuya.ts:5864): on/off and brightness (also from genLevelCtrl 0xF000, tuyaFz.brightness), the six identify
// effects, do_not_disturb; light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max (kConfigReadLightColor).
// The genOnOff + genLevelCtrl binds stay (inert without reports; z2m binds nothing).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb };
constexpr const char* kModels[] = { "TS0501A" };
constexpr Expose kAutoExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::tuya::kExposeDoNotDisturb,
};
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
}


constexpr WhiteLabel kWhiteLabels_TS0501A[] = {
    {"Lidl","HG06463A"},
    {"Lidl","HG06463B"},
    {"Lidl","HG06462A"},
};
extern const PreparedDefinition kDefTS0501A{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0501A",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_TS0501A, .white_labels_count=sizeof(kWhiteLabels_TS0501A)/sizeof(kWhiteLabels_TS0501A[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=nullptr,.reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}
