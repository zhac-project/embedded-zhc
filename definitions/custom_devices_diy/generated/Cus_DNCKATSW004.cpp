// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: CustomDevicesDiy DNCKATSW004 — DNCKAT quadruple key wired wall light switch.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: custom_devices_diy.ts #DNCKATSW004.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"on", 1}, {"toggle", 2}, {"previous", 255} };
constexpr ZclWriteLookup kLk_8[] = { {"hold_bottom_left", 0} };
constexpr ZclWriteLookup kLk_9[] = { {"hold_bottom_right", 0} };
constexpr ZclWriteLookup kLk_10[] = { {"hold_top_left", 0} };
constexpr ZclWriteLookup kLk_11[] = { {"hold_top_right", 0} };
constexpr ZclWriteLookup kLk_24[] = { {"hold_bottom_left", 0}, {"release_bottom_left", 1} };
constexpr ZclWriteLookup kLk_25[] = { {"hold_bottom_right", 0}, {"release_bottom_right", 1} };
constexpr ZclWriteLookup kLk_26[] = { {"hold_top_left", 0}, {"release_top_left", 1} };
constexpr ZclWriteLookup kLk_27[] = { {"hold_top_right", 0}, {"release_top_right", 1} };
constexpr ZclAttrRow kRows0[] = { {0x4003, "power_on_behavior", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x4000, "action", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x4001, "action", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x4002, "action", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x4003, "action", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0000, "action", 1, kLk_24, sizeof(kLk_24) / sizeof(kLk_24[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genOnOff", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0x4003, "power_on_behavior", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x4000, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x4001, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x4002, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x4003, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x0000, "action", 1, kLk_25, sizeof(kLk_25) / sizeof(kLk_25[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genOnOff", &kMap1), 2);
constexpr ZclAttrRow kRows2[] = { {0x4003, "power_on_behavior", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x4000, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x4001, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x4002, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x4003, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x0000, "action", 1, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genOnOff", &kMap2), 3);
constexpr ZclAttrRow kRows3[] = { {0x4003, "power_on_behavior", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x4000, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x4001, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x4002, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x4003, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0000, "action", 1, kLk_27, sizeof(kLk_27) / sizeof(kLk_27[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genOnOff", &kMap3), 4);
constexpr ZclWriteSpec kSpec0{"power_on_behavior", 0x4003, 0x30, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOff", 0x0006, &kSpec0);
constexpr const char* kV_power_on_behavior_bottom_left[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_power_on_behavior_bottom_right[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_power_on_behavior_top_left[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_power_on_behavior_top_right[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_action[] = { "release_bottom_left", "hold_bottom_left", "release_bottom_right", "hold_bottom_right", "release_top_left", "hold_top_left", "release_top_right", "hold_top_right" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
};
constexpr Expose kExp[] = {
    {"state_bottom_left", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_bottom_right", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_top_left", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_top_right", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_bottom_left", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_bottom_left, sizeof(kV_power_on_behavior_bottom_left) / sizeof(kV_power_on_behavior_bottom_left[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom_right", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_bottom_right, sizeof(kV_power_on_behavior_bottom_right) / sizeof(kV_power_on_behavior_bottom_right[0]), ExposeCategory::Config},
    {"power_on_behavior_top_left", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_top_left, sizeof(kV_power_on_behavior_top_left) / sizeof(kV_power_on_behavior_top_left[0]), ExposeCategory::Config},
    {"power_on_behavior_top_right", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior_top_right, sizeof(kV_power_on_behavior_top_right) / sizeof(kV_power_on_behavior_top_right[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0]), ExposeCategory::Diagnostic},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_5f2ed21337ae;
constexpr ReportingSpec kRep[] = {
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"bottom_left", 1}, {"bottom_right", 2}, {"top_left", 3}, {"top_right", 4} };
constexpr const char* kSkip[] = { "action" };
constexpr const char* kModels[] = { "DNCKAT_S004" };

}  // namespace

extern const PreparedDefinition kDef_DNCKATSW004{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DNCKATSW004", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::custom_devices_diy
