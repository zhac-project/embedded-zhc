// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX_00531 — single gang switch (hand port of the generated copy).
// z2m-source: yandex.ts #YNDX_00531  (zigbeeModel ["YNDX-00531"])
//   m.deviceEndpoints({"1": 1, down: 2, up: 3}), m.onOff({endpointNames: ["1"]}) → state_N, power_on_behavior_N
//   (startUpOnOff 0x4003); m.commandsOnOff({endpointNames: ["up", "down"]}) → action;
//   power_type (full / low / medium / high), operation_mode_1 (set commands), led_indicator (m.binary).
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
const FzConverter* const kFz_YNDX_00531[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::yandex::kFzYxSwitchConfig,
};
const TzConverter* const kTz_YNDX_00531[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::yandex::kTzYxSetPowerTypeFull,
    &::zhc::yandex::kTzYxSetSwitchMode,
    &::zhc::yandex::kTzYxLedIndicator,
};
constexpr const char* kModels_YNDX_00531[] = { "YNDX-00531" };
constexpr ::zhc::EndpointLabel kEndpoints_YNDX_00531[] = { {"1", 1}, {"down", 2}, {"up", 3} };
constexpr const char* kSkip_YNDX_00531[] = { "power_type", "led_indicator" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kModes[] = { "control_relay", "up_decoupled", "decoupled", "down_decoupled" };
constexpr const char* kPowerTypes[] = { "full", "low", "medium", "high" };
constexpr const char* kActions[] = { "on_up", "on_down", "off_up", "off_down", "toggle_up", "toggle_down" };
constexpr Expose kExposes_YNDX_00531[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_type", ExposeType::Enum, Access::StateSet, nullptr, "Power supply type", kPowerTypes,
     sizeof(kPowerTypes) / sizeof(kPowerTypes[0]), ExposeCategory::Config},
    {"operation_mode_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kModes,
     sizeof(kModes) / sizeof(kModes[0]), ExposeCategory::Config},
    {"led_indicator", ExposeType::Binary, Access::StateSet, nullptr, "Led indicator", nullptr, 0, ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};

static constexpr const auto& kBindings_YNDX_00531 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_YNDX_00531 = ::zhc::shared_tables::kTbl_ReportingSpec_bf90b87791e1;
}  // namespace

extern const PreparedDefinition kDef_YNDX_00531{
    .zigbee_models=kModels_YNDX_00531, .zigbee_models_count=sizeof(kModels_YNDX_00531)/sizeof(kModels_YNDX_00531[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX_00531", .vendor="Yandex",
    .meta=nullptr, .exposes=kExposes_YNDX_00531, .exposes_count=sizeof(kExposes_YNDX_00531)/sizeof(kExposes_YNDX_00531[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00531, .from_zigbee_count=sizeof(kFz_YNDX_00531)/sizeof(kFz_YNDX_00531[0]),
    .to_zigbee=kTz_YNDX_00531, .to_zigbee_count=sizeof(kTz_YNDX_00531)/sizeof(kTz_YNDX_00531[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_YNDX_00531, .bindings_count=sizeof(kBindings_YNDX_00531)/sizeof(kBindings_YNDX_00531[0]),
    .reports=kReports_YNDX_00531, .reports_count=sizeof(kReports_YNDX_00531)/sizeof(kReports_YNDX_00531[0]),
    .endpoint_map       = kEndpoints_YNDX_00531,
    .endpoint_map_count = sizeof(kEndpoints_YNDX_00531)/sizeof(kEndpoints_YNDX_00531[0]),
    .endpoint_skip_keys=kSkip_YNDX_00531, .endpoint_skip_keys_count=sizeof(kSkip_YNDX_00531)/sizeof(kSkip_YNDX_00531[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::yandex
