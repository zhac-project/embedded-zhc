// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Bacchus Presence_Sensor_v2.6 — Bacchus presence sensor with illuminance.
// W6-T7b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7b hand parts: local_time / min_time / max_time through the text decoder (timeHHMM: seconds -> "HH:MM",
// written back as seconds; the generator had sampled them into a lookup table), sensor (binaryWithOnOffCommand: the
// genOnOff command + an onOff read-back), target_distance / target_type (msOccupancySensing 0xF005 / 0xF006).
// z2m-source: bacchus.ts #Presence_Sensor_v2.6.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/text_attrs.hpp"
#include "definitions/bacchus/_onoff_command.hpp"

namespace zhc::devices::bacchus {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_1[] = { {"Always", 0}, {"Never", 1}, {"Night", 2} };
constexpr ::zhc::generic::TextAttrRow kTimeRows[] = {
    {0x0007, "local_time", ::zhc::generic::TextAttr::HourMinute}, {0x0003, "min_time", ::zhc::generic::TextAttr::HourMinute},
    {0x0004, "max_time", ::zhc::generic::TextAttr::HourMinute} };
constexpr ::zhc::generic::TextAttrMap kTimeMap{kTimeRows, sizeof(kTimeRows) / sizeof(kTimeRows[0])};
constexpr FzConverter kFzA0 = ::zhc::generic::text_attr_fz("genTime", &kTimeMap);
constexpr ZclAttrRow kSensorRows[] = { {0x0000, "sensor", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kSensorMap{kSensorRows, sizeof(kSensorRows) / sizeof(kSensorRows[0]), 0x0000};
constexpr FzConverter kFzSensor = on_endpoint(zcl_attr_fz("genOnOff", &kSensorMap), 1);
constexpr ::zhc::generic::HourMinuteWrite kMinTime{"min_time", 0x0003, 0x23};
constexpr ::zhc::generic::HourMinuteWrite kMaxTime{"max_time", 0x0004, 0x23};
constexpr TzConverter kTzMinTime = ::zhc::generic::hour_minute_write_tz("genTime", 0x000A, &kMinTime);
constexpr TzConverter kTzMaxTime = ::zhc::generic::hour_minute_write_tz("genTime", 0x000A, &kMaxTime);
constexpr TzConverter kTzSensor = onoff_command_tz("sensor");
constexpr ZclAttrRow kRows1[] = { {0xF004, "led_mode", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x0000, "night_output", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genOnOff", &kMap1), 3);
constexpr ZclAttrRow kRows2[] = { {0xF001, "illuminance_threshold"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("msIlluminanceMeasurement", &kMap2);
constexpr ZclWriteLookup kTargetTypes[] = { {"None", 0}, {"Moving", 1}, {"Stationary", 2}, {"Moving and stationary", 3} };
constexpr ZclAttrRow kRows3[] = { {0xF007, "measurement_period"}, {0xF005, "target_distance"},
    {0xF006, "target_type", 1, kTargetTypes, sizeof(kTargetTypes) / sizeof(kTargetTypes[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("msOccupancySensing", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x0000, "day_output", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = on_endpoint(zcl_attr_fz("genOnOff", &kMap4), 2);
constexpr ZclWriteSpec kSpec0{"led_mode", 0xF004, 0x30, 0x0000, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOff", 0x0006, &kSpec0);
constexpr ZclWriteSpec kSpec1{"illuminance_threshold", 0xF001, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = type_range_write_tz("msIlluminanceMeasurement", 0x0400, &kSpec1);
constexpr ZclWriteSpec kSpec2{"measurement_period", 0xF007, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("msOccupancySensing", 0x0406, &kSpec2);
constexpr const char* kV_target_type[] = { "None", "Moving", "Stationary", "Moving and stationary" };
constexpr const char* kV_led_mode_3[] = { "Always", "Never", "Night" };
const FzConverter* const kFz[] = {
    &kFzSensor,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzIlluminance,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
};
const TzConverter* const kTz[] = {
    &kTzSensor,
    &kTzMinTime,
    &kTzMaxTime,
    &kTzA0,
    &kTzA1,
    &kTzA2,
};
constexpr Expose kExp[] = {
    {"occupancy_1", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"target_distance", ExposeType::Numeric, Access::State, "cm", "Target distance", nullptr, 0, ExposeCategory::State},
    {"target_type", ExposeType::Enum, Access::State, nullptr, "Target type", kV_target_type, sizeof(kV_target_type) / sizeof(kV_target_type[0]), ExposeCategory::State},
    {"local_time", ExposeType::String, Access::State, nullptr, "Local time", nullptr, 0, ExposeCategory::State},
    {"led_mode_3", ExposeType::Enum, Access::StateSet, nullptr, "Led working mode", kV_led_mode_3, sizeof(kV_led_mode_3) / sizeof(kV_led_mode_3[0]), ExposeCategory::State},
    {"illuminance_threshold", ExposeType::Numeric, Access::StateSet, "raw", "Illuminance threshold", nullptr, 0, ExposeCategory::State, 0, 50000, 0},
    {"measurement_period", ExposeType::Numeric, Access::StateSet, "sec", "Illuminance threshold", nullptr, 0, ExposeCategory::State, 0, 30, 0},
    {"min_time", ExposeType::String, Access::StateSet, nullptr, "Day start", nullptr, 0, ExposeCategory::State},
    {"max_time", ExposeType::String, Access::StateSet, nullptr, "Day end", nullptr, 0, ExposeCategory::State},
    {"sensor_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable sensor", nullptr, 0, ExposeCategory::State},
    {"day_output_2", ExposeType::Binary, Access::State, nullptr, "Day binding output", nullptr, 0, ExposeCategory::State},
    {"night_output_3", ExposeType::Binary, Access::State, nullptr, "Night binding output", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {0, 0x0006}, {0, 0x0406}, {0, 0x0400}, {0, 0x000A} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0x0000},
    {0, 0x0400, 0x0000, 0x21, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x04, 0x00, 0x03, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x01, 0xF0, 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x07, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x04, 0xF0 };
constexpr std::uint8_t kRead5[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x000A, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0400, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0406, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0006, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0406, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 1}, {"2", 2}, {"3", 3} };
constexpr const char* kSkip[] = { "illuminance", "illuminance_threshold", "local_time", "measurement_period", "min_time", "max_time", "target_distance", "target_type" };
constexpr const char* kModels[] = { "Presence_Sensor_v2.6" };

}  // namespace

extern const PreparedDefinition kDef_Presence_Sensor_v2_6{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Presence_Sensor_v2.6", .vendor="Bacchus",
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

}  // namespace zhc::devices::bacchus
