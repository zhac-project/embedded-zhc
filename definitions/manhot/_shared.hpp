// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Manhot MH03-xZ-OLED screen switches (1/2/3/4/6/8 gangs): one Tuya datapoint layout, the gang count
// decides how many relays, timers and names a model has.
//   state_lN:    DP N (1..6), l7 / l8 DP 114 / 115 (onOff)
//   countdown_N: DP 6+N (7..12), 7 / 8 DP 116 / 117 (raw seconds)
//   relay_status DP14, light_mode DP15, backlight_switch DP16, backlight_lightness DP101, on_color DP102,
//   off_color DP103, displayoff_delay DP104, child_lock DP105, swN_name DP 105+N (text),
//   press_on_fun DP118 / press_off_fun DP119 (multi-gang only: disable 0, press_switch_N N).
// z2m-source: manhot.ts #MH03-1Z-OLED … #MH03-8Z-OLED

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::manhot {

inline constexpr ::zhc::tuya::TuyaEnumEntry kRelayStatus[] = { {0, "off"}, {1, "on"}, {2, "memory"} };
inline constexpr ::zhc::tuya::TuyaEnumEntry kLightMode[] = { {0, "none"}, {1, "relay"}, {2, "pos"} };
inline constexpr ::zhc::tuya::TuyaEnumEntry kColors[] = {
    {0, "red"}, {1, "orange"}, {2, "green"}, {3, "cyan"}, {4, "blue"}, {5, "purple"}, {6, "magenta"},
    {7, "cold_white"}, {8, "warm_yellow"} };
inline constexpr ::zhc::tuya::TuyaEnumEntry kPressFun[] = {
    {0, "disable"}, {1, "press_switch_1"}, {2, "press_switch_2"}, {3, "press_switch_3"}, {4, "press_switch_4"},
    {5, "press_switch_5"}, {6, "press_switch_6"}, {7, "press_switch_7"}, {8, "press_switch_8"} };

inline constexpr const char* kRelayStatusValues[] = { "off", "on", "memory" };
inline constexpr const char* kLightModeValues[] = { "none", "relay", "pos" };
inline constexpr const char* kColorValues[] = {
    "red", "orange", "green", "cyan", "blue", "purple", "magenta", "cold_white", "warm_yellow" };
// z2m lists disable + press_switch_1 … press_switch_<gangs>: the first gangs + 1 values.
inline constexpr const char* kPressFunValues[] = {
    "disable", "press_switch_1", "press_switch_2", "press_switch_3", "press_switch_4", "press_switch_5",
    "press_switch_6", "press_switch_7", "press_switch_8" };

}  // namespace zhc::devices::manhot

// Datapoint rows.
#define MANHOT_DP_GANG(n, state_dp, countdown_dp)                                                   \
    ::zhc::tuya::dp::binary(state_dp, "state_l" #n),                                                \
    ::zhc::tuya::dp::numeric(countdown_dp, "countdown_" #n),                                        \
    ::zhc::tuya::dp::text(105 + n, "sw" #n "_name")
#define MANHOT_DP_COMMON                                                                            \
    ::zhc::tuya::dp::enum_lookup(14, "relay_status", ::zhc::devices::manhot::kRelayStatus, sizeof(::zhc::devices::manhot::kRelayStatus) / sizeof(::zhc::devices::manhot::kRelayStatus[0])),       \
    ::zhc::tuya::dp::enum_lookup(15, "light_mode", ::zhc::devices::manhot::kLightMode, sizeof(::zhc::devices::manhot::kLightMode) / sizeof(::zhc::devices::manhot::kLightMode[0])),           \
    ::zhc::tuya::dp::binary(16, "backlight_switch"),                                                \
    ::zhc::tuya::dp::numeric(101, "backlight_lightness"),                                           \
    ::zhc::tuya::dp::enum_lookup(102, "on_color", ::zhc::devices::manhot::kColors, sizeof(::zhc::devices::manhot::kColors) / sizeof(::zhc::devices::manhot::kColors[0])),              \
    ::zhc::tuya::dp::enum_lookup(103, "off_color", ::zhc::devices::manhot::kColors, sizeof(::zhc::devices::manhot::kColors) / sizeof(::zhc::devices::manhot::kColors[0])),             \
    ::zhc::tuya::dp::numeric(104, "displayoff_delay"),                                              \
    ::zhc::tuya::dp::binary(105, "child_lock")
#define MANHOT_DP_PRESS(gangs)                                                                      \
    ::zhc::tuya::dp::enum_lookup(118, "press_on_fun", ::zhc::devices::manhot::kPressFun, gangs + 1), \
    ::zhc::tuya::dp::enum_lookup(119, "press_off_fun", ::zhc::devices::manhot::kPressFun, gangs + 1)

// Expose rows.
#define MANHOT_EXP_GANG(n)                                                                          \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0}, \
    {"countdown_" #n, ExposeType::Numeric, Access::StateSet, "s", "Timer for switch " #n, nullptr, 0,       \
     ExposeCategory::State, 0, 43200, 0},                                                           \
    {"sw" #n "_name", ExposeType::String, Access::StateSet, nullptr, "Set switch " #n " name", nullptr, 0}
#define MANHOT_EXP_COMMON                                                                           \
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Child lock", nullptr, 0},         \
    {"backlight_switch", ExposeType::Binary, Access::StateSet, nullptr, "Backlight switch", nullptr, 0}, \
    {"backlight_lightness", ExposeType::Numeric, Access::StateSet, nullptr, "Backlight brightness %", nullptr, 0, \
     ExposeCategory::State, 1, 100, 0},                                                             \
    {"displayoff_delay", ExposeType::Numeric, Access::StateSet, "s", "Screen off delay", nullptr, 0, \
     ExposeCategory::State, 10, 180, 0},                                                            \
    {"relay_status", ExposeType::Enum, Access::StateSet, nullptr, "Power-on state",                 \
     ::zhc::devices::manhot::kRelayStatusValues, sizeof(::zhc::devices::manhot::kRelayStatusValues) / sizeof(::zhc::devices::manhot::kRelayStatusValues[0])},                                                \
    {"light_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicator light state",            \
     ::zhc::devices::manhot::kLightModeValues, sizeof(::zhc::devices::manhot::kLightModeValues) / sizeof(::zhc::devices::manhot::kLightModeValues[0])},                                                  \
    {"on_color", ExposeType::Enum, Access::StateSet, nullptr, "Light-on color",                     \
     ::zhc::devices::manhot::kColorValues, sizeof(::zhc::devices::manhot::kColorValues) / sizeof(::zhc::devices::manhot::kColorValues[0])},                                                      \
    {"off_color", ExposeType::Enum, Access::StateSet, nullptr, "Light-off color",                   \
     ::zhc::devices::manhot::kColorValues, sizeof(::zhc::devices::manhot::kColorValues) / sizeof(::zhc::devices::manhot::kColorValues[0])}
#define MANHOT_EXP_PRESS(gangs)                                                                     \
    {"press_on_fun", ExposeType::Enum, Access::StateSet, nullptr, "Long press all on channel",      \
     ::zhc::devices::manhot::kPressFunValues, gangs + 1},                                           \
    {"press_off_fun", ExposeType::Enum, Access::StateSet, nullptr, "Long press all off channel",    \
     ::zhc::devices::manhot::kPressFunValues, gangs + 1}

// One switch definition: DEF symbol, z2m model, the namespace holding its cfg / FX / kExp / kManus.
#define MANHOT_SWITCH_DEF(sym, model_str, ns)                                                       \
    extern const PreparedDefinition sym{                                                            \
        .zigbee_models = kTs0601, .zigbee_models_count = sizeof(kTs0601) / sizeof(kTs0601[0]),      \
        .manufacturer_name_prefix = nullptr,                                                        \
        .manufacturer_names = ns::kManus,                                                           \
        .manufacturer_names_count = sizeof(ns::kManus) / sizeof(ns::kManus[0]),                     \
        .model = model_str, .vendor = "Manhot",                                                     \
        .meta = nullptr, .exposes = ns::kExp, .exposes_count = sizeof(ns::kExp) / sizeof(ns::kExp[0]), \
        .white_labels = nullptr, .white_labels_count = 0,                                           \
        .from_zigbee = ns::FX::fz_list, .from_zigbee_count = ns::FX::fz_count,                      \
        .to_zigbee = ns::FX::tz_list, .to_zigbee_count = ns::FX::tz_count,                          \
        .configure = ::zhc::tuya::extend::tuya_base_configure(), .on_event = nullptr,               \
        .config_steps = ::zhc::tuya::kConfigStepsTuyaMagicPacket,                                   \
        .config_steps_count = ::zhc::tuya::kConfigStepsTuyaMagicPacketCount,                        \
    }
