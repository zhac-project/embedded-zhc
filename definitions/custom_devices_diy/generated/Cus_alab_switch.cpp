// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy alab.switch — per-channel hand port (z2m v26.139.0 parity).
// Four channel relay board with four inputs
// z2m-source: custom_devices_diy.ts #alab.switch
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, in1: 5, in2: 6, in3: 7, in4: 8}})
//   m.onOff({powerOnBehavior: false, configureReporting: false, endpointNames: ["l1" .. "l4"]})
//   m.commandsOnOff({endpointNames: ["l1" .. "l4"]})            -> action on_l1 … toggle_l4
//   m.numeric({name: "input_state", cluster: "genAnalogInput", attribute: "presentValue",
//              valueMin: 0, valueMax: 1, endpointNames: ["in1" .. "in4"]})
//
// The inputs are endpoints 5-8 (the port had them on 1-4, on top of the relays).
// commandsOnOff binds genOnOff (output) on the relay endpoints; nothing reports.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
constexpr ::zhc::generic::ZclAttrRow kInputRows[] = { {0x0055, "input_state"} };
constexpr ::zhc::generic::ZclAttrMap kInputMap{kInputRows, 1};
constexpr FzConverter kFzInputState = ::zhc::generic::zcl_attr_fz("genAnalogInput", &kInputMap);
// m.numeric writes presentValue (single float) on the input's endpoint.
constexpr ::zhc::generic::ZclWriteSpec kInputSpec{"input_state", 0x0055, 0x39, 0, nullptr, 0};
constexpr TzConverter kTzInputState = ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kInputSpec);

const FzConverter* const kFz_alab_switch[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
    &kFzInputState,
};
const TzConverter* const kTz_alab_switch[] = {
    &::zhc::generic::kTzOnOff,
    &kTzInputState,
};
constexpr const char* kModels_alab_switch[] = { "alab.switch" };

constexpr ::zhc::EndpointLabel kEndpoints_alab_switch[] = {
    {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"in1", 5}, {"in2", 6}, {"in3", 7}, {"in4", 8},
};

// commands.flatMap((c) => endpointNames.map((e) => `${c}_${e}`)).
constexpr const char* kActions_alab_switch[] = {
    "on_l1", "on_l2", "on_l3", "on_l4", "off_l1", "off_l2", "off_l3", "off_l4",
    "toggle_l1", "toggle_l2", "toggle_l3", "toggle_l4",
};
#define ALAB_INPUT(name) \
    {name, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 1}
constexpr Expose kExposes_alab_switch[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ALAB_INPUT("input_state_in1"),
    ALAB_INPUT("input_state_in2"),
    ALAB_INPUT("input_state_in3"),
    ALAB_INPUT("input_state_in4"),
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_alab_switch,
     sizeof(kActions_alab_switch) / sizeof(kActions_alab_switch[0])},
};
#undef ALAB_INPUT

static constexpr const auto& kBindings_alab_switch = ::zhc::shared_tables::kTbl_BindingSpec_226d2c4285c2;

}  // namespace

extern const PreparedDefinition kDef_alab_switch{
    .zigbee_models=kModels_alab_switch, .zigbee_models_count=sizeof(kModels_alab_switch)/sizeof(kModels_alab_switch[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="alab.switch", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExposes_alab_switch, .exposes_count=sizeof(kExposes_alab_switch)/sizeof(kExposes_alab_switch[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_alab_switch, .from_zigbee_count=sizeof(kFz_alab_switch)/sizeof(kFz_alab_switch[0]),
    .to_zigbee=kTz_alab_switch, .to_zigbee_count=sizeof(kTz_alab_switch)/sizeof(kTz_alab_switch[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_alab_switch, .bindings_count=sizeof(kBindings_alab_switch)/sizeof(kBindings_alab_switch[0]),
    .endpoint_map       = kEndpoints_alab_switch,
    .endpoint_map_count = sizeof(kEndpoints_alab_switch)/sizeof(kEndpoints_alab_switch[0]),
    .endpoint_action_value_suffix = true,
};

}  // namespace zhc::devices::custom_devices_diy
