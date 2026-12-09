// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schneider 41ECSFWMZ-VW — graduated (W6-T6b).
// Wiser 40/300-Series Module AC Fan Controller
// z2m-source: schneider_electric.ts #41ECSFWMZ-VW.
// z2m: fz.fan (fan_mode by constants.fanMode + fan_state ON unless off), tzLocal.fan_mode (= tz.fan_mode, "on"
// written as low; keys fan_mode / fan_state), fanIndicatorMode / fanIndicatorOrientation (enumLookup on
// manuSpecificSchneiderFanSwitchConfiguration 0xFC04, code 0x105E), configure on endpoint 7.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::schneider {
namespace {
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

constexpr std::uint16_t kSchneiderCode = 0x105E;   // herdsman SCHNEIDER_ELECTRIC

// constants.fanMode
constexpr ZclWriteLookup kFanModeRead[] = {
    {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 4}, {"auto", 5}, {"smart", 6} };
// tzLocal.fan_mode: "on" goes out as low; getFromLookup takes any case.
constexpr ZclWriteLookup kFanModeWrite[] = {
    {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 1}, {"auto", 5}, {"smart", 6},
    {"OFF", 0}, {"LOW", 1}, {"MEDIUM", 2}, {"HIGH", 3}, {"ON", 1}, {"AUTO", 5}, {"SMART", 6} };
// fan_state: tz.fan_mode takes any mode word under either key (ON -> "on" -> low, OFF -> off, "medium" -> 2); the
// binary publishes / takes Bool too. ponytail: lower / upper case only; z2m lower-cases any mix ("On").
constexpr ZclWriteLookup kFanStateWrite[] = {
    {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0},
    {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 1}, {"auto", 5}, {"smart", 6},
    {"LOW", 1}, {"MEDIUM", 2}, {"HIGH", 3}, {"AUTO", 5}, {"SMART", 6} };
constexpr ZclAttrRow kFanRows[] = {
    {0x0000, "fan_mode", 1, kFanModeRead, sizeof(kFanModeRead) / sizeof(kFanModeRead[0])},
    {0x0000, "fan_state", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
};
constexpr ZclAttrMap kFanMap{kFanRows, sizeof(kFanRows) / sizeof(kFanRows[0])};
constexpr FzConverter kFzFan = zcl_attr_fz("hvacFanCtrl", &kFanMap);
constexpr ZclWriteSpec kFanModeSpec{"fan_mode", 0x0000, 0x30, 0, kFanModeWrite,
                                    sizeof(kFanModeWrite) / sizeof(kFanModeWrite[0])};
constexpr ::zhc::generic::ZclWriteLookup kH3Lk_kFanStateSpec_0[] = {{"ON", 1}, {"OFF", 0}, {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 1}, {"auto", 5}, {"smart", 6}, {"LOW", 1}, {"MEDIUM", 2}, {"HIGH", 3}, {"AUTO", 5}, {"SMART", 6}};   // W6-H3: z2m's words / values
constexpr ZclWriteSpec kFanStateSpec{"fan_state", 0x0000, 0x30, 0, kH3Lk_kFanStateSpec_0, sizeof(kH3Lk_kFanStateSpec_0) / sizeof(kH3Lk_kFanStateSpec_0[0])};
constexpr TzConverter kTzFanMode = zcl_write_tz("hvacFanCtrl", 0x0202, &kFanModeSpec);
constexpr TzConverter kTzFanState = zcl_write_tz("hvacFanCtrl", 0x0202, &kFanStateSpec);

constexpr ZclWriteLookup kIndicatorMode[] = {
    {"always_on", 3}, {"on_with_timeout_but_as_locator", 4}, {"on_with_timeout", 5} };
constexpr ZclWriteLookup kIndicatorOrientation[] = {
    {"horizontal_left", 2}, {"horizontal_right", 0}, {"vertical_top", 3}, {"vertical_bottom", 1} };
constexpr ZclAttrRow kCfgRows[] = {
    {0x0002, "indicator_mode", 1, kIndicatorMode, sizeof(kIndicatorMode) / sizeof(kIndicatorMode[0])},
    {0x0060, "indicator_orientation", 1, kIndicatorOrientation,
     sizeof(kIndicatorOrientation) / sizeof(kIndicatorOrientation[0])},
};
constexpr ZclAttrMap kCfgMap{kCfgRows, sizeof(kCfgRows) / sizeof(kCfgRows[0]), kSchneiderCode};
constexpr FzConverter kFzCfg = zcl_attr_fz("manuSpecificSchneiderFanSwitchConfiguration", &kCfgMap);
constexpr ZclWriteSpec kModeSpec{"indicator_mode", 0x0002, 0x20, kSchneiderCode, kIndicatorMode,
                                 sizeof(kIndicatorMode) / sizeof(kIndicatorMode[0])};
constexpr ZclWriteSpec kOrientSpec{"indicator_orientation", 0x0060, 0x20, kSchneiderCode, kIndicatorOrientation,
                                   sizeof(kIndicatorOrientation) / sizeof(kIndicatorOrientation[0])};
constexpr TzConverter kTzMode = zcl_write_tz("manuSpecificSchneiderFanSwitchConfiguration", 0xFC04, &kModeSpec);
constexpr TzConverter kTzOrient = zcl_write_tz("manuSpecificSchneiderFanSwitchConfiguration", 0xFC04, &kOrientSpec);

const FzConverter* const kFz[] = { &kFzFan, &kFzCfg };
const TzConverter* const kTz[] = { &kTzFanMode, &kTzFanState, &kTzMode, &kTzOrient };

constexpr const char* kFanModes[] = { "off", "low", "medium", "high", "on" };
constexpr const char* kVIndicatorMode[] = { "always_on", "on_with_timeout_but_as_locator", "on_with_timeout" };
constexpr const char* kVIndicatorOrientation[] = { "horizontal_left", "horizontal_right", "vertical_top", "vertical_bottom" };
constexpr Expose kExp[] = {
    {"fan_state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this fan", nullptr, 0, ExposeCategory::State},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this fan", kFanModes,
     sizeof(kFanModes) / sizeof(kFanModes[0]), ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set Indicator Mode.", kVIndicatorMode,
     sizeof(kVIndicatorMode) / sizeof(kVIndicatorMode[0]), ExposeCategory::State},
    {"indicator_orientation", ExposeType::Enum, Access::StateSet, nullptr, "Set Indicator Orientation.",
     kVIndicatorOrientation, sizeof(kVIndicatorOrientation) / sizeof(kVIndicatorOrientation[0]), ExposeCategory::State},
};

// configure (z2m): bind + fanMode reporting 0 / 3600 / 0 on endpoint 7; the enumLookups read their attributes.
constexpr BindingSpec kBind[] = { {7, 0x0202} };
constexpr ReportingSpec kRep[] = { {7, 0x0202, 0x0000, 0x30, 0, 3600, 0, 0x0000} };
constexpr std::uint8_t kReadMode[] = { 0x02, 0x00 };
constexpr std::uint8_t kReadOrient[] = { 0x60, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 7, 0xFC04, 0x00, 0, kReadMode, sizeof(kReadMode), 0, kSchneiderCode},
    {ConfigStepOp::Read, 7, 0xFC04, 0x00, 0, kReadOrient, sizeof(kReadOrient), 0, kSchneiderCode},
};
constexpr const char* kModels[] = { "CHFAN/SWITCH/1" };

}  // namespace

extern const PreparedDefinition kDef_D41ECSFWMZ_VW{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="41ECSFWMZ-VW", .vendor="Schneider",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .default_endpoint=7,
};

}  // namespace zhc::devices::schneider
