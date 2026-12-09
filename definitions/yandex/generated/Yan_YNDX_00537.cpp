// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX_00537 — single relay (hand port of the generated copy).
// z2m-source: yandex.ts #YNDX_00537  (zigbeeModel ["YNDX-00537"])
//   m.deviceEndpoints({"1": 1, "": 2}), m.onOff({endpointNames: ["1"]}) → state_N, power_on_behavior_N
//   (startUpOnOff 0x4003); m.commandsOnOff({endpointNames: [""]}) → action;
//   power_type (low / medium / high), switch_type_1 (set commands). The button endpoint 2 is named "", so
//   z2m publishes its actions unpostfixed (on / off / toggle; its expose lists "on_" …).
//   configure: m.onOff binds genOnOff and reports onOff {0, MAX, 1} on each relay; commandsOnOff binds the
//   button endpoints' genOnOff.
//
// Settings decode from manuSpecificYandex (0xFC03, code 0x140A) reports; per-relay ones come out with the
// relay's endpoint name, the device-wide ones bare (skip keys). Not ported: z2m's read-back after a set
// command, reinterview() (re-interview on deviceAnnounce). The generated manuSpecificYandex bind on 1 is
// gone (W6-T3, z2m binds no manuSpecificYandex).
#include "definitions/_generic/_shared.hpp"
#include "definitions/yandex/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yandex {
namespace {
const FzConverter* const kFz_YNDX_00537[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::yandex::kFzYxSwitchConfig,
};
const TzConverter* const kTz_YNDX_00537[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::yandex::kTzYxSetPowerType,
    &::zhc::yandex::kTzYxSetSwitchType,
};
constexpr const char* kModels_YNDX_00537[] = { "YNDX-00537" };
static constexpr const auto& kEndpoints_YNDX_00537 = ::zhc::shared_tables::kTbl_EndpointLabel_211386272b94;
constexpr const char* kSkip_YNDX_00537[] = { "power_type" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kSwitchTypes[] = { "rocker", "button", "decoupled" };
constexpr const char* kPowerTypes[] = { "low", "medium", "high" };
constexpr const char* kActions[] = { "on", "off", "toggle" };
constexpr Expose kExposes_YNDX_00537[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_type", ExposeType::Enum, Access::StateSet, nullptr, "Power supply type", kPowerTypes,
     sizeof(kPowerTypes) / sizeof(kPowerTypes[0]), ExposeCategory::Config},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "External switch type 1", kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};

static constexpr const auto& kBindings_YNDX_00537 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_YNDX_00537 = ::zhc::shared_tables::kTbl_ReportingSpec_bf90b87791e1;
}  // namespace

extern const PreparedDefinition kDef_YNDX_00537{
    .zigbee_models=kModels_YNDX_00537, .zigbee_models_count=sizeof(kModels_YNDX_00537)/sizeof(kModels_YNDX_00537[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX_00537", .vendor="Yandex",
    .meta=nullptr, .exposes=kExposes_YNDX_00537, .exposes_count=sizeof(kExposes_YNDX_00537)/sizeof(kExposes_YNDX_00537[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00537, .from_zigbee_count=sizeof(kFz_YNDX_00537)/sizeof(kFz_YNDX_00537[0]),
    .to_zigbee=kTz_YNDX_00537, .to_zigbee_count=sizeof(kTz_YNDX_00537)/sizeof(kTz_YNDX_00537[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_YNDX_00537, .bindings_count=sizeof(kBindings_YNDX_00537)/sizeof(kBindings_YNDX_00537[0]),
    .reports=kReports_YNDX_00537, .reports_count=sizeof(kReports_YNDX_00537)/sizeof(kReports_YNDX_00537[0]),
    .endpoint_map       = kEndpoints_YNDX_00537,
    .endpoint_map_count = sizeof(kEndpoints_YNDX_00537)/sizeof(kEndpoints_YNDX_00537[0]),
    .endpoint_skip_keys=kSkip_YNDX_00537, .endpoint_skip_keys_count=sizeof(kSkip_YNDX_00537)/sizeof(kSkip_YNDX_00537[0]),
    .endpoint_action_value_suffix=false,
};

}  // namespace zhc::devices::yandex
