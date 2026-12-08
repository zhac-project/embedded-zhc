// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ubisys LD6 LED controller (one to six output channels).
// z2m: the light(s) and their exposes come from the output configuration written to the device (endpoints with
//   genOnOff + genLevelCtrl; colour temperature / xy from each endpoint's colorCapabilities). A unit wired as a
//   single light publishes bare keys; z2m's documented (dummy-device) layout is that single light at full
//   capability: state, brightness, color_temp + color_temp_startup (153-500 mired fallback), colour (xy:
//   color_x / color_y), effect (+ colorloop), power_on_behavior, ballast_minimum_level / ballast_maximum_level
//   (lightingBallastCfg minLevel / maxLevel, 1-254). Inputs s1 / s2 / s3 on endpoints 2..4: m.commandsOnOff /
//   m.commandsLevelCtrl / m.commandsScenes with the endpoint name in the action value (on_s1, recall_*_s1 ...).
//   Configure: bind genOnOff + genLevelCtrl on the light endpoint and report onOff {0, 1 h, 0}, currentLevel
//   {1, 1 h, 1}; read the ballast levels, startUpOnOff and startUpColorTemperature; the command extends bind their
//   clusters (output) on the input endpoints.
// Ported: that single-light layout on endpoint 1.
// Deferred: multi-light units (l1..lN) and capability-derived exposes (the hub's definitions are static; the layout
//   depends on the device's output configuration), configure_device_setup / output_configuration (Ubisys
//   setup-cluster writes of raw input / output configuration arrays, no expose), the colour-capability reads,
//   identify, OTA.
// z2m-source: ubisys.ts #LD6
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::ubisys {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kBallastRows[] = { {0x0010, "ballast_minimum_level"}, {0x0011, "ballast_maximum_level"} };
constexpr g::ZclAttrMap kBallastMap{ kBallastRows, 2 };
constexpr FzConverter kFzBallast = g::zcl_attr_fz("lightingBallastCfg", &kBallastMap);
constexpr g::ZclWriteSpec kBallastSpecs[] = {
    {"ballast_minimum_level", 0x0010, 0x20, 0, nullptr, 0}, {"ballast_maximum_level", 0x0011, 0x20, 0, nullptr, 0} };
constexpr TzConverter kTzBallast[] = {
    g::zcl_write_tz("lightingBallastCfg", 0x0301, &kBallastSpecs[0]),
    g::zcl_write_tz("lightingBallastCfg", 0x0301, &kBallastSpecs[1]) };
const FzConverter* const kFz[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzColor, &g::kFzColorTempStartup, &g::kFzPowerOnBehavior1, &kFzBallast,
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, &g::kFzCommandRecall, &g::kFzCommandStore };
const TzConverter* const kTz[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzColorTemp, &g::kTzColorTempStartup, &g::kTzColor, &g::kTzEffect,
    &g::kTzEffectColorLoop, &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzColorTempMove, &g::kTzColorTempStep,
    &g::kTzHueSatMove, &g::kTzHueSatStep, &g::kTzPowerOnBehavior1, &kTzBallast[0], &kTzBallast[1] };
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
#define INPUT(e) ZHC_ACTIONS_ON_OFF(e), ZHC_ACTIONS_LEVEL_CTRL(e), "recall_" e, "store_" e, "add_" e, "remove_" e, \
    "remove_all_" e
constexpr const char* kActions[] = { INPUT("s1"), INPUT("s2"), INPUT("s3") };
#undef INPUT
#define N(a) a, sizeof(a) / sizeof(a[0])
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254,
     0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500,
     0},
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
     ExposeCategory::Config, 153, 500, 0},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kEffects)},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(g::kPowerOnBehaviorValues),
     ExposeCategory::Config},
    {"ballast_minimum_level", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the minimum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"ballast_maximum_level", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the maximum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", N(kActions)},
};
#undef N
constexpr EndpointLabel kEp[] = { {"s1", 2}, {"s2", 3}, {"s3", 4} };
constexpr BindingSpec kBind[] = {
    {1, 0x0006}, {1, 0x0008},
    {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {2, 0x0008}, {3, 0x0008}, {4, 0x0008}, {2, 0x0005}, {3, 0x0005}, {4, 0x0005} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0}, {1, 0x0008, 0x0000, 0x20, 1, 3600, 1, 0} };
constexpr std::uint8_t kReadBallast[] = { 0x10, 0x00, 0x11, 0x00 };
constexpr std::uint8_t kReadStartUp[] = { 0x03, 0x40 };
constexpr std::uint8_t kReadStartUpCt[] = { 0x10, 0x40 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0301, 0, 0, kReadBallast, sizeof(kReadBallast), 0, 0},
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadStartUp, sizeof(kReadStartUp), 0, 0},
    {ConfigStepOp::Read, 1, 0x0300, 0, 0, kReadStartUpCt, sizeof(kReadStartUpCt), 0, 0},
};
constexpr const char* kModels[] = { "LD6" };
}  // namespace

extern const PreparedDefinition kDef_LD6{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LD6", .vendor="Ubisys",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
    .endpoint_action_value_suffix=true,
    .default_endpoint=1,
};

}  // namespace zhc::devices::ubisys
