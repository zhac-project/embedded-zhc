// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SlackyDiy TSM1-SlD — Tuya switch module 1 gang with custom firmware.
// T7b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7b: action from the shared localActionExtend decoder (slacky_diy/_actions.hpp) and z2m's command
// decoders (m.commandsOnOff / LevelCtrl / ColorCtrl / Scenes); the generator's genMultistateInput action rows
// (sweep artefacts) dropped.
// z2m-source: slacky_diy.ts #TSM1-SlD.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/slacky_diy/_actions.hpp"

namespace zhc::devices::slacky_diy {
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

constexpr ZclWriteLookup kLk_2[] = { {"off", 0}, {"on", 1} };
constexpr ZclWriteLookup kLk_4[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2}, {"brightness_level", 3} };
constexpr ZclWriteLookup kLk_6[] = { {"control_relay", 0}, {"decoupled", 1} };
constexpr ZclAttrRow kRows0[] = { {0x000E, "model_number"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genBasic", &kMap0);
constexpr ZclAttrRow kRows2[] = { {0x0010, "switch_actions", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0xF000, "switch_type", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])}, {0xF001, "operation_mode", 1, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genOnOffSwitchCfg", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("genLevelCtrl", &kMap3);
constexpr ZclWriteSpec kSpec1{"switch_actions", 0x0010, 0x30, 0x0000, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec1);
constexpr ZclWriteSpec kSpec2{"switch_type", 0xF000, 0x30, 0x0000, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec2);
constexpr ZclWriteSpec kSpec3{"operation_mode", 0xF001, 0x30, 0x0000, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA3 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec3);
constexpr ZclWriteSpec kSpec4{"min_level", 0x0002, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec4);
constexpr ZclWriteSpec kSpec5{"max_level", 0x0003, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec5);
constexpr const char* kV_power_on_behavior[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_switch_actions[] = { "off", "on" };
constexpr const char* kV_switch_type[] = { "toggle", "momentary", "multifunction", "brightness_level" };
constexpr const char* kV_operation_mode[] = { "control_relay", "decoupled" };
constexpr const char* kV_action[] = { "on", "off", "toggle", "hold", "single", "double", "triple", "quadruple", "quintuple", "release", "brightness_move_to_level", "brightness_move_up", "brightness_move_down", "brightness_step_up", "brightness_step_down", "brightness_stop" };
const FzConverter* const kFz[] = {
    &kFzSlackyLocalAction,
    ZHC_FZ_COMMANDS_ON_OFF,
    ZHC_FZ_COMMANDS_LEVEL_CTRL,
    &::zhc::generic::kFzOnOff,
    &kFzA0,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzA2,
    &kFzA3,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
};
constexpr Expose kExp[] = {
    {"model_number", ExposeType::String, Access::State, nullptr, "Switch model number", nullptr, 0, ExposeCategory::State},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior, sizeof(kV_power_on_behavior) / sizeof(kV_power_on_behavior[0]), ExposeCategory::Config},
    {"switch_actions", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions, sizeof(kV_switch_actions) / sizeof(kV_switch_actions[0]), ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type, sizeof(kV_switch_type) / sizeof(kV_switch_type[0]), ExposeCategory::State},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay decoupled", kV_operation_mode, sizeof(kV_operation_mode) / sizeof(kV_operation_mode[0]), ExposeCategory::State},
    {"min_level", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0])},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0012}, {1, 0x0008}, {1, 0x0007} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0E, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead2[] = { 0x10, 0x00, 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x02, 0x00, 0x03, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0007, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "TSM1-0025-SlD", "TSM1-SlD" };

}  // namespace

extern const PreparedDefinition kDef_TSM1_SlD{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TSM1-SlD", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::slacky_diy
