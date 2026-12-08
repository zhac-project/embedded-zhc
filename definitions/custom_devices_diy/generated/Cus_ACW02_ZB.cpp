// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: CustomDevicesDiy ACW02-ZB — ACW02 HVAC Thermostat Controller via Zigbee (Router).
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: custom_devices_diy.ts #ACW02-ZB.
#include "definitions/_generic/zcl_extend.hpp"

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

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"fan_only", 7}, {"dry", 8} };
constexpr ZclWriteLookup kLk_1[] = { {"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"dry", 8}, {"fan_only", 7} };
constexpr ZclWriteLookup kLk_2[] = { {"idle", 0}, {"cool", 3}, {"heat", 4}, {"fan_only", 7} };
constexpr ZclWriteLookup kLk_3[] = { {"", 0} };
constexpr ZclWriteLookup kLk_4[] = { {"auto", 0}, {"low", 1}, {"low-med", 2}, {"medium", 3}, {"med-high", 4}, {"high", 5}, {"quiet", 6} };
constexpr ZclAttrRow kRows0[] = { {0x0012, "occupied_heating_setpoint", 100}, {0x0011, "occupied_heating_setpoint", 100}, {0x0000, "local_temperature", 100}, {0x001C, "system_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x001E, "running_state", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("hvacThermostat", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0010, "error_text", 1, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genBasic", &kMap1), 1);
constexpr ZclAttrRow kRows2[] = { {0x0000, "ac_error_status", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genOnOff", &kMap2), 9);
constexpr ZclAttrRow kRows3[] = { {0x0000, "filter_clean_status", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genOnOff", &kMap3), 7);
constexpr ZclAttrRow kRows4[] = { {0x0000, "fan_mode", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = zcl_attr_fz("hvacFanCtrl", &kMap4);
constexpr ZclWriteSpec kSpec0{"occupied_heating_setpoint", 0x0012, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA0 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec0);
constexpr ZclWriteSpec kSpec1{"system_mode", 0x001C, 0x30, 0x0000, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec1);
constexpr ZclWriteSpec kSpec2{"fan_mode", 0x0000, 0x30, 0x0000, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("hvacFanCtrl", 0x0202, &kSpec2);
constexpr const char* kV_system_mode[] = { "off", "auto", "cool", "heat", "dry", "fan_only" };
constexpr const char* kV_running_state[] = { "idle", "heat", "cool", "fan_only" };
constexpr const char* kV_fan_mode[] = { "auto", "low", "low-med", "medium", "med-high", "high", "quiet" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
    &kTzA1,
    &kTzA2,
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 16, 31, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"error_text", ExposeType::String, Access::State, nullptr, "Error message from AC unit (read-only)", nullptr, 0, ExposeCategory::State},
    {"ac_error_status", ExposeType::Binary, Access::State, nullptr, "Error status indicator (read-only)", nullptr, 0, ExposeCategory::State},
    {"state_eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_swing_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_display", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_night_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_purifier", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"filter_clean_status", ExposeType::Binary, Access::State, nullptr, "Filter cleaning reminder (read-only)", nullptr, 0, ExposeCategory::State},
    {"state_mute", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Fan speed: Quiet=SILENT, Low=P20, Low-Med=P40, Medium=P60, Med-High=P80, High=P100, Auto=AUTO", kV_fan_mode, sizeof(kV_fan_mode) / sizeof(kV_fan_mode[0]), ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0000}, {1, 0x0201}, {1, 0x0202}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006}, {6, 0x0006}, {7, 0x0006}, {8, 0x0006}, {9, 0x0006} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 1, 300, 1, 0x0000},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {5, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {6, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {7, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {8, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {9, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x1E, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x10, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0202, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"default", 1}, {"eco_mode", 2}, {"swing_mode", 3}, {"display", 4}, {"night_mode", 5}, {"purifier", 6}, {"clean_sensor", 7}, {"mute", 8}, {"error_sensor", 9} };
constexpr const char* kSkip[] = { "ac_error_status", "error_text", "fan_mode", "filter_clean_status", "local_temperature", "occupied_heating_setpoint", "running_state", "system_mode" };
constexpr const char* kModels[] = { "acw02-z" };

}  // namespace

extern const PreparedDefinition kDef_ACW02_ZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ACW02-ZB", .vendor="CustomDevicesDiy",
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
