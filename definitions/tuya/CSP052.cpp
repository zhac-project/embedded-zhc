// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: ClickSmart+ CSP052 — 2 gang dimmer module.
// z2m-source: tuya.ts #CSP052
//   m.deviceEndpoints {l1: 1, l2: 2} + m.light({powerOnBehavior: false, l1 / l2, configureReporting}): bind genOnOff +
//   genLevelCtrl, onOff {0, MAX, 1} / currentLevel {5, MAX, 1} per gang.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzBrightnessMove,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
constexpr const char* kModels[] = { "TS110F" };
constexpr const char* kManus[] = {
    "_TZ3000_hexqj6ls",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"effect_l1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"effect_l2", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_CSP052{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="CSP052", .vendor="ClickSmart+",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};
}  // namespace zhc::devices::tuya
