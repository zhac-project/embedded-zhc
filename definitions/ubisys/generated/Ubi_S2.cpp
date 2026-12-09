// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ubisys S2 power switch (S2 5502 / S2-R 5602): relays l1 / l2 (endpoints 1 / 2), inputs s1 / s2
// (endpoints 3 / 4), meter on endpoint 5.
// z2m-source: ubisys.ts #S2
//   fromZigbee: fz.on_off, fz.metering, fz.command_toggle / _on / _off / _recall / _move / _stop,
//   fz.power_on_behavior; toZigbee: tz.on_off, tz.power_on_behavior (+ metering reads, device setup)
//   endpoint {l1: 1, l2: 2, s1: 3, s2: 4}, meta {multiEndpoint, multiEndpointSkip: ["power", "energy"]}
//   configure: bind seMetering on 5, read its multiplier / divisor, reporting.instantaneousDemand on 5.
//
// state_lN and power_on_behavior_lN (startUpOnOff 0x4003; e.power_on_behavior() offers off / previous / on)
// per relay; the inputs' commands come out as `action` with the input in the value (toggle_s1, off_s2 …).
// power / energy come from endpoint 5, which has no label, so they stay bare (multiEndpointSkip), scaled by
// the multiplier / divisor configure reads there (metering.hpp); pollCurrentSummDelivered(5): the hub reads
// currentSummDelivered every 60 s on the endpoint that has seMetering (meter_poll). Deferred: identify_l1 /
// _l2 (round-level class), the input configuration (ubisys.tz.configure_device_setup, not exposed). The
// generated genOnOff bind on 1 is gone (W6-T3, z2m binds none); its seMetering bind on 1 moved to 5, where z2m
// binds it (endpoint 1 has no meter).
#include "definitions/_generic/_shared.hpp"
#include "definitions/ubisys/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ubisys {
namespace {
const FzConverter* const kFz_S2[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
static constexpr const auto& kTz_S2 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_S2[] = { "S2 (5502)", "S2-R (5602)" };
constexpr ::zhc::EndpointLabel kEndpoints_S2[] = { {"l1", 1}, {"l2", 2}, {"s1", 3}, {"s2", 4} };

constexpr const char* kAction_S2[] = {"toggle_s1", "toggle_s2", "on_s1", "on_s2", "off_s1", "off_s2", "recall_*_s1", "recal_*_s2", "brightness_move_up_s1", "brightness_move_up_s2", "brightness_move_down_s1", "brightness_move_down_s2", "brightness_stop_s1", "brightness_stop_s2"};
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes_S2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAction_S2, sizeof(kAction_S2) / sizeof(kAction_S2[0])},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};

constexpr BindingSpec kBindings_S2[] = {
    {5, 0x0702},
};
// reporting.instantaneousDemand {5 s, 1 h, 1} (int24).
constexpr ReportingSpec kReports_S2[] = {
    {5, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr std::uint8_t kReadMetering[] = { 0x01, 0x03, 0x02, 0x03 };   // readMeteringMultiplierDivisor
constexpr ConfigStep kSteps_S2[] = {
    {ConfigStepOp::Read, 5, 0x0702, 0, 0, kReadMetering, sizeof(kReadMetering), 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_S2{
    .zigbee_models=kModels_S2, .zigbee_models_count=sizeof(kModels_S2)/sizeof(kModels_S2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S2", .vendor="Ubisys",
    .meta=nullptr, .exposes=kExposes_S2, .exposes_count=sizeof(kExposes_S2)/sizeof(kExposes_S2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_S2, .from_zigbee_count=sizeof(kFz_S2)/sizeof(kFz_S2[0]),
    .to_zigbee=kTz_S2, .to_zigbee_count=sizeof(kTz_S2)/sizeof(kTz_S2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_S2, .bindings_count=sizeof(kBindings_S2)/sizeof(kBindings_S2[0]),
    .reports=kReports_S2, .reports_count=sizeof(kReports_S2)/sizeof(kReports_S2[0]),
    .config_steps=kSteps_S2, .config_steps_count=sizeof(kSteps_S2)/sizeof(kSteps_S2[0]),
    .endpoint_map=kEndpoints_S2, .endpoint_map_count=sizeof(kEndpoints_S2)/sizeof(kEndpoints_S2[0]),
    .endpoint_action_value_suffix=true,
    .meter_poll=::zhc::kMeterPollMetering,   // ubisys pollCurrentSummDelivered(5): seMetering's endpoint
};

}  // namespace zhc::devices::ubisys
