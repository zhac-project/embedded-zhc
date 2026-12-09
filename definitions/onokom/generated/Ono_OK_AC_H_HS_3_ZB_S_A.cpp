// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Onokom OK-AC-H-HS-3-ZB-S-A — Adapter for household Hisesnse systems.
// W6T6A2: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: onokom.ts #OK-AC-H-HS-3-ZB-S-A.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::onokom {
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

constexpr ZclWriteLookup kLk_0[] = { {"disconnected", 0}, {"invalid_data_recieved", 1}, {"connected_with_issues", 2}, {"connected", 3} };
constexpr ZclWriteLookup kLk_1[] = { {"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"fan_only", 7}, {"dry", 8} };
constexpr ZclWriteLookup kLk_3[] = { {"heat", 1}, {"cool", 2}, {"auto", 3}, {"dry", 4}, {"fan_only", 5} };
constexpr ZclWriteLookup kLk_5[] = { {"normal_mode", 0}, {"disabled_if_no_errors", 1}, {"disabled_untill_reboot", 2}, {"always_disabled", 3}, {"green_untill_reboot", 8}, {"red_untill_reboot", 9} };
constexpr ZclWriteLookup kLk_7[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclWriteLookup kLk_11[] = { {"disabled", 0}, {"ordinary", 1}, {"for_old", 2}, {"for_young", 3}, {"for_kids", 4} };
constexpr ZclWriteLookup kLk_14[] = { {"disabled", 0}, {"to_person", 1}, {"from_person", 2} };
constexpr ZclAttrRow kRows0[] = { {0x4734, "ac_connected", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0000, "current_temperature", 100}, {0x0011, "target_temperature", 100}, {0x001C, "system_mode", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x4703, "mode", 1, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])}, {0x0001, "outdoor_air_temperature", 100}, {0x4701, "vertical_vanes"}, {0x4700, "horizontal_vanes"}, {0x4702, "vanes_swing"}, {0x4704, "status_led", 1, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])}, {0x4727, "eco_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x4728, "sleep_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x4736, "smart_sleep_mode", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x4720, "ionization", 1, nullptr, 0, kZclAttrFlagBool}, {0x4735, "smart_eye", 1, kLk_14, sizeof(kLk_14) / sizeof(kLk_14[0])}, {0x4731, "screen_light", 1, nullptr, 0, kZclAttrFlagBool}, {0x4730, "beeper", 1, nullptr, 0, kZclAttrFlagBool}, {0x4740, "indoor_heat_exchanger_temperature"}, {0x4741, "outdoor_heat_exchanger_temperature"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("hvacThermostat", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0000, "zb_fan_speed"}, {0x4700, "fan_speed"}, {0x4701, "smart_fan_speed"}, {0x4710, "quiet_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x4711, "turbo_mode", 1, nullptr, 0, kZclAttrFlagBool}, {0x4721, "current_compressor_power"}, {0x4722, "target_compressor_power"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("hvacFanCtrl", &kMap1);
constexpr ZclWriteSpec kSpec0{"target_temperature", 0x0011, 0x29, 0x0000, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA0 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec0);
constexpr ZclWriteSpec kSpec1{"system_mode", 0x001C, 0x30, 0x0000, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec1);
constexpr ZclWriteSpec kSpec2{"mode", 0x4703, 0x30, 0x4703, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec2);
constexpr ZclWriteSpec kSpec3{"zb_fan_speed", 0x0000, 0x30, 0x0000, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("hvacFanCtrl", 0x0202, &kSpec3);
constexpr ZclWriteSpec kSpec4{"vertical_vanes", 0x4701, 0x30, 0x4703, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("hvacThermostat", 0x0201, &kSpec4);
constexpr ZclWriteSpec kSpec5{"horizontal_vanes", 0x4700, 0x30, 0x4703, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("hvacThermostat", 0x0201, &kSpec5);
constexpr ZclWriteSpec kSpec6{"fan_speed", 0x4700, 0x30, 0x4703, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("hvacFanCtrl", 0x0202, &kSpec6);
constexpr ZclWriteSpec kSpec7{"smart_fan_speed", 0x4701, 0x30, 0x4703, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("hvacFanCtrl", 0x0202, &kSpec7);
constexpr ZclWriteSpec kSpec8{"vanes_swing", 0x4702, 0x30, 0x4703, nullptr, 0};
constexpr TzConverter kTzA8 = type_range_write_tz("hvacThermostat", 0x0201, &kSpec8);
constexpr ZclWriteSpec kSpec9{"status_led", 0x4704, 0x30, 0x4703, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])};
constexpr TzConverter kTzA9 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec9);
constexpr ZclWriteSpec kSpec10{"quiet_mode", 0x4710, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA10 = zcl_write_tz("hvacFanCtrl", 0x0202, &kSpec10);
constexpr ZclWriteSpec kSpec11{"eco_mode", 0x4727, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA11 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec11);
constexpr ZclWriteSpec kSpec12{"turbo_mode", 0x4711, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA12 = zcl_write_tz("hvacFanCtrl", 0x0202, &kSpec12);
constexpr ZclWriteSpec kSpec13{"sleep_mode", 0x4728, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA13 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec13);
constexpr ZclWriteSpec kSpec14{"smart_sleep_mode", 0x4736, 0x30, 0x4703, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])};
constexpr TzConverter kTzA14 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec14);
constexpr ZclWriteSpec kSpec15{"ionization", 0x4720, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA15 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec15);
constexpr ZclWriteSpec kSpec16{"smart_eye", 0x4735, 0x30, 0x4703, kLk_14, sizeof(kLk_14) / sizeof(kLk_14[0])};
constexpr TzConverter kTzA16 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec16);
constexpr ZclWriteSpec kSpec17{"screen_light", 0x4731, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA17 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec17);
constexpr ZclWriteSpec kSpec18{"beeper", 0x4730, 0x10, 0x4703, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA18 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec18);
constexpr const char* kV_ac_connected[] = { "disconnected", "invalid_data_recieved", "connected_with_issues", "connected" };
constexpr const char* kV_system_mode[] = { "off", "auto", "cool", "heat", "fan_only", "dry" };
constexpr const char* kV_mode[] = { "heat", "cool", "auto", "dry", "fan_only" };
constexpr const char* kV_status_led[] = { "normal_mode", "disabled_if_no_errors", "disabled_untill_reboot", "always_disabled", "green_untill_reboot", "red_untill_reboot" };
constexpr const char* kV_smart_sleep_mode[] = { "disabled", "ordinary", "for_old", "for_young", "for_kids" };
constexpr const char* kV_smart_eye[] = { "disabled", "to_person", "from_person" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &kFzA1,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
    &kTzA9,
    &kTzA10,
    &kTzA11,
    &kTzA12,
    &kTzA13,
    &kTzA14,
    &kTzA15,
    &kTzA16,
    &kTzA17,
    &kTzA18,
};
constexpr Expose kExp[] = {
    {"ac_connected", ExposeType::Enum, Access::State, nullptr, "AC connected", kV_ac_connected, sizeof(kV_ac_connected) / sizeof(kV_ac_connected[0]), ExposeCategory::State},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state", nullptr, 0, ExposeCategory::State},
    {"current_temperature", ExposeType::Numeric, Access::State, "°C", "Indoor air temperature", nullptr, 0, ExposeCategory::State},
    {"target_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Target temperature", nullptr, 0, ExposeCategory::State, 16, 32, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Active mode", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode", kV_mode, sizeof(kV_mode) / sizeof(kV_mode[0]), ExposeCategory::State},
    {"outdoor_air_temperature", ExposeType::Numeric, Access::State, "°C", "Outdoor air temperature", nullptr, 0, ExposeCategory::State},
    {"zb_fan_speed", ExposeType::Numeric, Access::StateSet, nullptr, "Fan speed modes: Auto(5), Low(1), Medium(2), Maximum(3)", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"vertical_vanes", ExposeType::Numeric, Access::StateSet, nullptr, "Vertical vanes: Stopped(0), Swing(1), Leftmost position(2), Rightmost position(4)", nullptr, 0, ExposeCategory::State, 0, 4, 1},
    {"horizontal_vanes", ExposeType::Numeric, Access::StateSet, nullptr, "Horizontal vanes: Stopped(0), Swing(1), Lowest postion(2), Highest position(7)", nullptr, 0, ExposeCategory::State, 0, 7, 1},
    {"fan_speed", ExposeType::Numeric, Access::StateSet, nullptr, "Fan speed: Auto(0), First(1) - Maximum(5)", nullptr, 0, ExposeCategory::State, 0, 5, 1},
    {"smart_fan_speed", ExposeType::Numeric, Access::StateSet, nullptr, "Smart fan speed: Auto (0), Quiet mode (1), First (2) ... Maximum (6), Turbo(7)", nullptr, 0, ExposeCategory::State, 0, 7, 1},
    {"vanes_swing", ExposeType::Numeric, Access::StateSet, nullptr, "Vanes swing: Stopped(0), Horizontal and vertical swing(1), Horizontal swing(2), Vertical swing(3)", nullptr, 0, ExposeCategory::State, 0, 3, 1},
    {"status_led", ExposeType::Enum, Access::StateSet, nullptr, "Status LED", kV_status_led, sizeof(kV_status_led) / sizeof(kV_status_led[0]), ExposeCategory::State},
    {"quiet_mode", ExposeType::Binary, Access::StateSet, nullptr, "Quiet mode", nullptr, 0, ExposeCategory::State},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "Eco mode", nullptr, 0, ExposeCategory::State},
    {"turbo_mode", ExposeType::Binary, Access::StateSet, nullptr, "Turbo mode", nullptr, 0, ExposeCategory::State},
    {"sleep_mode", ExposeType::Binary, Access::StateSet, nullptr, "Sleep mode", nullptr, 0, ExposeCategory::State},
    {"smart_sleep_mode", ExposeType::Enum, Access::StateSet, nullptr, "Smart sleep mode", kV_smart_sleep_mode, sizeof(kV_smart_sleep_mode) / sizeof(kV_smart_sleep_mode[0]), ExposeCategory::State},
    {"ionization", ExposeType::Binary, Access::StateSet, nullptr, "Ionization", nullptr, 0, ExposeCategory::State},
    {"smart_eye", ExposeType::Enum, Access::StateSet, nullptr, "Smart eye", kV_smart_eye, sizeof(kV_smart_eye) / sizeof(kV_smart_eye[0]), ExposeCategory::State},
    {"screen_light", ExposeType::Binary, Access::StateSet, nullptr, "Screen light", nullptr, 0, ExposeCategory::State},
    {"beeper", ExposeType::Binary, Access::StateSet, nullptr, "Beeper", nullptr, 0, ExposeCategory::State},
    {"current_compressor_power", ExposeType::Numeric, Access::State, nullptr, "Current compressor power", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"target_compressor_power", ExposeType::Numeric, Access::State, nullptr, "Target compressor power", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"indoor_heat_exchanger_temperature", ExposeType::Numeric, Access::State, "°C", "Indoor heat exchanger temperature", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"outdoor_heat_exchanger_temperature", ExposeType::Numeric, Access::State, "°C", "Outdoor heat exchanger temperature", nullptr, 0, ExposeCategory::State, 0, 100, 1},
};
constexpr BindingSpec kBind[] = { {1, 0x0201}, {1, 0x0202}, {1, 0x0006} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x11, 0x00, 0x1C, 0x00, 0x03, 0x47, 0x01, 0x47, 0x00, 0x47, 0x02, 0x47, 0x04, 0x47, 0x27, 0x47, 0x28, 0x47, 0x36, 0x47, 0x20, 0x47, 0x35, 0x47, 0x31, 0x47, 0x30, 0x47 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x00, 0x47, 0x01, 0x47, 0x10, 0x47, 0x11, 0x47 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr const char* kModels[] = { "OK-AC-H-HS-3-ZB-S-A" };

}  // namespace

extern const PreparedDefinition kDef_OK_AC_H_HS_3_ZB_S_A{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="OK-AC-H-HS-3-ZB-S-A", .vendor="Onokom",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::onokom
