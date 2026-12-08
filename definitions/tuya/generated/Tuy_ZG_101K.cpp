// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZG-101K — Scene switch.
// W6-T7a: action as z2m (tuya single / double / hold / rotate + on / off / step / move_to_level / colour temp
// commands), operation_mode as z2m;
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// Not ported here: the Tuya time-sync answers z2m sends.
// z2m-source: tuya.ts #ZG-101K
#include "definitions/_generic/command_actions.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::tuya {
namespace {
namespace g = ::zhc::generic;
constexpr const char* kOperationModes[] = { "command", "event" };
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaActionFlat, &g::kFzCommandStep, &g::kFzCommandStepWithOnOff, &g::kFzCommandMoveToLevel,
    &g::kFzCommandMoveToLevelWithOnOff, &g::kFzCommandMoveToColorTemp, &::zhc::tuya::kFzTuyaOperationMode,
    &g::kFzBattery,
};
const TzConverter* const kTz[] = { &::zhc::tuya::kTzTuyaOperationMode };
constexpr const char* kModels[] = { "Excellux" };
constexpr const char* kManus[] = { "DSS0010" };
constexpr const char* kActions[] = {
    "single", "double", "hold", "brightness_move_to_level",
    "color_temperature_move", "brightness_step_up", "brightness_step_down", "on",
    "off" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Operation mode: \"command\" - for group control, \"event\" - for clicks", kOperationModes,
     sizeof(kOperationModes) / sizeof(kOperationModes[0])},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_ZG_101K{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZG-101K", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::tuya
