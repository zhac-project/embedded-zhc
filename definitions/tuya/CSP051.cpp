// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: ClickSmart+ CSP051 — 1 gang dimmer module.
// z2m-source: tuya.ts #CSP051
//   m.light(): on / off, brightness, effect, power_on_behavior (startUpOnOff), brightness_move / brightness_step; no reporting, no magic packet.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzBrightnessMove,
    &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kEnum0[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
constexpr const char* kEnum1[] = { "off", "on", "toggle", "previous" };
constexpr const char* kModels[] = { "TS110F" };
constexpr const char* kManus[] = {
    "_TZ3000_estfrmup", "_TZ3000_ktuoyvt5",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Lonsonho", "QS-Zigbee-D02-TRIAC-L"},
};
}  // namespace

extern const PreparedDefinition kDef_CSP051{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="CSP051", .vendor="ClickSmart+",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
