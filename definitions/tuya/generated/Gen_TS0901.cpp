// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0901 "Battery powered light" (zigbeeModel TS0901), hand-ported. It was a generated stub with one `action` row (a genOnOff
// command from the device), no writers.
// z2m-source: tuya.ts #TS0901 (tuya.ts:26090) = m.battery() + m.light():
//   state, brightness 0..254, effect (the six identify effects), power_on_behavior {off, on, toggle, previous} (genOnOff startUpOnOff 0x4003),
//   brightness_move / brightness_step; no `action`, no binds or reporting for the light part. The battery (genPowerCfg: battery, voltage,
//   bind + report) is the hub supplement's, which stays on this cluster because the definition names neither a genPowerCfg decoder nor a
//   battery key. Not ported: z2m's battery reporting {1 h, MAX, 10} and power source "Battery" (Task 34).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzBrightnessMove, &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr const char* kModels[] = { "TS0901" };
}  // namespace

extern const PreparedDefinition kDefGen_TS0901{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0901",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}
