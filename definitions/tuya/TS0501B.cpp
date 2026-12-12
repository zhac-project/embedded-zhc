// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0501B single-colour light (MiBoxer FUT036Z, Mercator SMFL20W-ZB).
// z2m-source: tuya.ts #TS0501B.
//
// z2m = tuyaLight({doNotDisturb: true}): on/off and brightness only (no colour temperature, no colour), effect
// (the six identify effects), do_not_disturb; brightness also from genLevelCtrl 0xF000 (tuyaFz.brightness).
// meta.moveToLevelWithOnOffDisable for _TZ3218_ofguu6mz: its brightness goes out as moveToLevel — second
// registration, picked by the manufacturer name (as TS0505B_moveToLevel).
// Configure as z2m (configureReporting false): no binds, no reporting; light.ts configure reads colorCapabilities
// and colorTempPhysicalMin / Max on every endpoint with lightingColorCtrl.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzEffect,
    &::zhc::tuya::kTzTuyaDoNotDisturb };
const TzConverter* const kTzMoveToLevel[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightnessMoveToLevel, &::zhc::generic::kTzEffect,
    &::zhc::tuya::kTzTuyaDoNotDisturb };
constexpr const char* kModels[] = { "TS0501B" };
constexpr const char* kManusMoveToLevel[] = { "_TZ3218_ofguu6mz" };
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::tuya::kExposeDoNotDisturb,
};
constexpr WhiteLabel kWhiteLabels_TS0501B[] = {
    {"MiBoxer","FUT036Z"},
    {"Mercator Ikuü","SMFL20W-ZB"},
};
}  // namespace

extern const PreparedDefinition kDefTS0501B{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0501B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0501B, .white_labels_count=sizeof(kWhiteLabels_TS0501B)/sizeof(kWhiteLabels_TS0501B[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

extern const PreparedDefinition kDefTS0501B_moveToLevel{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusMoveToLevel,
    .manufacturer_names_count=sizeof(kManusMoveToLevel)/sizeof(kManusMoveToLevel[0]),
    .model="TS0501B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzMoveToLevel,.to_zigbee_count=sizeof(kTzMoveToLevel)/sizeof(kTzMoveToLevel[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
};
}
