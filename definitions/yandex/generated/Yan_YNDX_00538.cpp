// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX_00538 — double relay (hand port of the generated copy).
// z2m-source: yandex.ts #YNDX_00538  (zigbeeModel ["YNDX-00538"])
//   m.deviceEndpoints({"1": 1, "2": 2, b1: 3, b2: 4}), m.onOff({endpointNames: ["1", "2"]}) → state_N, power_on_behavior_N
//   (startUpOnOff 0x4003); m.commandsOnOff({endpointNames: ["b1", "b2"]}) → action;
//   power_type (low / medium / high), interlock, switch_type_1 / _2 (set commands).
//   configure: m.onOff binds genOnOff and reports onOff {0, MAX, 1} on each relay; commandsOnOff binds the
//   button endpoints' genOnOff.
//
// Settings decode from manuSpecificYandex (0xFC03, code 0x140A) reports; per-relay ones come out with the
// relay's endpoint name, the device-wide ones bare (skip keys). Not ported: z2m's read-back after a set
// command, reinterview() (re-interview on deviceAnnounce). The generated manuSpecificYandex bind on 1 is
// kept (W6 cleanup pass).
#include "definitions/_generic/_shared.hpp"
#include "definitions/yandex/_shared.hpp"

namespace zhc::devices::yandex {
namespace {
const FzConverter* const kFz_YNDX_00538[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::yandex::kFzYxSwitchConfig,
};
const TzConverter* const kTz_YNDX_00538[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::yandex::kTzYxSetPowerType,
    &::zhc::yandex::kTzYxSetInterlock,
    &::zhc::yandex::kTzYxSetSwitchType,
};
constexpr const char* kModels_YNDX_00538[] = { "YNDX-00538" };
constexpr ::zhc::EndpointLabel kEndpoints_YNDX_00538[] = { {"1", 1}, {"2", 2}, {"b1", 3}, {"b2", 4} };
constexpr const char* kSkip_YNDX_00538[] = { "power_type", "interlock" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kSwitchTypes[] = { "rocker", "button", "decoupled" };
constexpr const char* kPowerTypes[] = { "low", "medium", "high" };
constexpr const char* kActions[] = { "on_b1", "on_b2", "off_b1", "off_b2", "toggle_b1", "toggle_b2" };
constexpr Expose kExposes_YNDX_00538[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_type", ExposeType::Enum, Access::StateSet, nullptr, "Power supply type", kPowerTypes,
     sizeof(kPowerTypes) / sizeof(kPowerTypes[0]), ExposeCategory::Config},
    {"interlock", ExposeType::Binary, Access::StateSet, nullptr, "Interlock", nullptr, 0, ExposeCategory::Config},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "External switch type 1", kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
    {"switch_type_2", ExposeType::Enum, Access::StateSet, nullptr, "External switch type 2", kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};

constexpr BindingSpec kBindings_YNDX_00538[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
    {1, 0xFC03},  // manuSpecificYandex
};
constexpr ReportingSpec kReports_YNDX_00538[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_YNDX_00538{
    .zigbee_models=kModels_YNDX_00538, .zigbee_models_count=sizeof(kModels_YNDX_00538)/sizeof(kModels_YNDX_00538[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX_00538", .vendor="Yandex",
    .meta=nullptr, .exposes=kExposes_YNDX_00538, .exposes_count=sizeof(kExposes_YNDX_00538)/sizeof(kExposes_YNDX_00538[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00538, .from_zigbee_count=sizeof(kFz_YNDX_00538)/sizeof(kFz_YNDX_00538[0]),
    .to_zigbee=kTz_YNDX_00538, .to_zigbee_count=sizeof(kTz_YNDX_00538)/sizeof(kTz_YNDX_00538[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_YNDX_00538, .bindings_count=sizeof(kBindings_YNDX_00538)/sizeof(kBindings_YNDX_00538[0]),
    .reports=kReports_YNDX_00538, .reports_count=sizeof(kReports_YNDX_00538)/sizeof(kReports_YNDX_00538[0]),
    .endpoint_map       = kEndpoints_YNDX_00538,
    .endpoint_map_count = sizeof(kEndpoints_YNDX_00538)/sizeof(kEndpoints_YNDX_00538[0]),
    .endpoint_skip_keys=kSkip_YNDX_00538, .endpoint_skip_keys_count=sizeof(kSkip_YNDX_00538)/sizeof(kSkip_YNDX_00538[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::yandex
