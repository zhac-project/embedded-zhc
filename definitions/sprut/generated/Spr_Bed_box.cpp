// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sprut Bed.box — Sprut bed.box ergomotion controller.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: sprut.ts #Bed.box.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::sprut {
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

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"one", 1}, {"two", 2}, {"three", 3}, {"four", 4}, {"five", 5} };
constexpr ZclWriteLookup kLk_4[] = { {"off", 0}, {"ten_min", 1}, {"twenty_min", 2}, {"thirty_min", 3} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "head_position"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap0), 2);
constexpr ZclAttrRow kRows1[] = { {0x0055, "foot_position"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap1), 3);
constexpr ZclAttrRow kRows2[] = { {0x0055, "current_head_position"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genMultistateOutput", &kMap2), 11);
constexpr ZclAttrRow kRows3[] = { {0x0055, "current_foot_position"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genMultistateOutput", &kMap3), 12);
constexpr ZclAttrRow kRows4[] = { {0x0055, "head_massage_intensity", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap4), 4);
constexpr ZclAttrRow kRows5[] = { {0x0055, "foot_massage_intensity", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x0000};
constexpr FzConverter kFzA5 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap5), 5);
constexpr ZclAttrRow kRows6[] = { {0x0055, "massage_duration", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap6), 6);
constexpr ZclWriteSpec kSpec0{"head_position", 0x0055, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = ::zhc::generic::type_range_write_tz("genMultistateInput", 0x0012, &kSpec0);
constexpr ZclWriteSpec kSpec1{"foot_position", 0x0055, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = ::zhc::generic::type_range_write_tz("genMultistateInput", 0x0012, &kSpec1);
constexpr ZclWriteSpec kSpec2{"head_massage_intensity", 0x0055, 0x21, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("genMultistateInput", 0x0012, &kSpec2);
constexpr ZclWriteSpec kSpec3{"foot_massage_intensity", 0x0055, 0x21, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA3 = zcl_write_tz("genMultistateInput", 0x0012, &kSpec3);
constexpr ZclWriteSpec kSpec4{"massage_duration", 0x0055, 0x21, 0x0000, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA4 = zcl_write_tz("genMultistateInput", 0x0012, &kSpec4);
constexpr const char* kV_head_massage_intensity_head_massage_intensity[] = { "off", "one", "two", "three", "four", "five" };
constexpr const char* kV_foot_massage_intensity_foot_massage_intensity[] = { "off", "one", "two", "three", "four", "five" };
constexpr const char* kV_massage_duration_massage_duration[] = { "off", "ten_min", "twenty_min", "thirty_min" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
};
constexpr Expose kExp[] = {
    {"head_position_head_control", ExposeType::Numeric, Access::StateSet, "%", "Head position (0-100%)", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"foot_position_foot_control", ExposeType::Numeric, Access::StateSet, "%", "Foot position (0-100%)", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"current_head_position_head_feedback", ExposeType::Numeric, Access::State, "%", "Current head position", nullptr, 0, ExposeCategory::State},
    {"current_foot_position_foot_feedback", ExposeType::Numeric, Access::State, "%", "Current foot position", nullptr, 0, ExposeCategory::State},
    {"head_massage_intensity_head_massage_intensity", ExposeType::Enum, Access::StateSet, nullptr, "Head massage intensity (0-6)", kV_head_massage_intensity_head_massage_intensity, sizeof(kV_head_massage_intensity_head_massage_intensity) / sizeof(kV_head_massage_intensity_head_massage_intensity[0]), ExposeCategory::State},
    {"foot_massage_intensity_foot_massage_intensity", ExposeType::Enum, Access::StateSet, nullptr, "Foot massage intensity (0-6)", kV_foot_massage_intensity_foot_massage_intensity, sizeof(kV_foot_massage_intensity_foot_massage_intensity) / sizeof(kV_foot_massage_intensity_foot_massage_intensity[0]), ExposeCategory::State},
    {"massage_duration_massage_duration", ExposeType::Enum, Access::StateSet, nullptr, "Massage duration (0=off, 1=10min, 2=20min, 3=30min)", kV_massage_duration_massage_duration, sizeof(kV_massage_duration_massage_duration) / sizeof(kV_massage_duration_massage_duration[0]), ExposeCategory::State},
    {"state_light", ExposeType::Binary, Access::StateSet, nullptr, "Backlight", nullptr, 0, ExposeCategory::State},
    {"state_flat", ExposeType::Binary, Access::StateSet, nullptr, "Flat mode", nullptr, 0, ExposeCategory::State},
    {"state_zero_gravity", ExposeType::Binary, Access::StateSet, nullptr, "Zero gravity mode", nullptr, 0, ExposeCategory::State},
    {"state_reading", ExposeType::Binary, Access::StateSet, nullptr, "Reading mode", nullptr, 0, ExposeCategory::State},
    {"state_tv", ExposeType::Binary, Access::StateSet, nullptr, "TV mode", nullptr, 0, ExposeCategory::State},
    {"state_clear_angles_settings", ExposeType::Binary, Access::StateSet, nullptr, "Clear angle settings", nullptr, 0, ExposeCategory::State},
    {"state_massage", ExposeType::Binary, Access::StateSet, nullptr, "Massage", nullptr, 0, ExposeCategory::State},
    {"state_anti_snoring", ExposeType::Binary, Access::StateSet, nullptr, "Anti snoring mode", nullptr, 0, ExposeCategory::State},
    {"state_move", ExposeType::Binary, Access::StateSet, nullptr, "Move", nullptr, 0, ExposeCategory::State},
    {"state_stop", ExposeType::Binary, Access::StateSet, nullptr, "Stop", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0000}, {0, 0x0006}, {2, 0x0012}, {3, 0x0012}, {4, 0x0012}, {5, 0x0012}, {6, 0x0012}, {11, 0x0013}, {12, 0x0013} };
constexpr ReportingSpec kRep[] = {
    {2, 0x0012, 0x0055, 0x21, 1, 100, 1, 0x0000},
    {3, 0x0012, 0x0055, 0x21, 1, 100, 1, 0x0000},
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead6[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 2, 0x0012, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0012, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 11, 0x0013, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 12, 0x0013, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 4, 0x0012, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 5, 0x0012, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x0000},
    {ConfigStepOp::Read, 6, 0x0012, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead7, sizeof(kRead7), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"light", 1}, {"head_control", 2}, {"foot_control", 3}, {"head_massage_intensity", 4}, {"foot_massage_intensity", 5}, {"massage_duration", 6}, {"flat", 7}, {"zero_gravity", 8}, {"reading", 9}, {"tv", 10}, {"head_feedback", 11}, {"foot_feedback", 12}, {"clear_angles_settings", 16}, {"massage", 21}, {"anti_snoring", 24}, {"move", 26}, {"stop", 27} };
constexpr const char* kModels[] = { "Bed.box" };

}  // namespace

extern const PreparedDefinition kDef_Bed_box{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Bed.box", .vendor="Sprut",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::sprut
