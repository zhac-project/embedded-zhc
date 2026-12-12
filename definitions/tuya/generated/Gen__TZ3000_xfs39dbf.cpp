// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS1101 dimmer module, 1 channel (TS1101 / _TZ3000_xfs39dbf), hand-ported. It was the battery-switch stub
// (state / battery / voltage, no writers).
// z2m-source: tuya.ts #TS1101_dimmer_module_1ch (tuya.ts:14664) = tuyaLight({minBrightness: "attribute"}):
//   state, brightness 0..254 (moveToLevelWithOnOff), min_brightness 1..255 (genLevelCtrl 0xFC00 = min << 8 | 0xFF), effect (the six
//   identify effects), do_not_disturb (lightingColorCtrl 0xFA), tuyaFz.brightness (genLevelCtrl 0xF000), m.light's brightness_move /
//   brightness_step. No power_on_behavior, no switch_type (the TS0052 siblings have them). configure: nothing — no bind, no reporting,
//   no magic packet, and the module lists no lightingColorCtrl for light.ts' colour reads (oracle: no calls).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaBrightness, &::zhc::tuya::kFzTuyaMinBrightness,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzBrightnessMove, &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaMinBrightness,
};
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::tuya::kExposeDoNotDisturb,
};
constexpr const char* kModels[] = { "TS1101" };
constexpr const char* kManus[]  = { "_TZ3000_xfs39dbf" };
}  // namespace

extern const PreparedDefinition kDefGen__TZ3000_xfs39dbf{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus,.manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS1101_dimmer_module_1ch",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .power_source_when_unknown=0x01,
};
}
