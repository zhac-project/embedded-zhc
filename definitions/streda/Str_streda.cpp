// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: STREDA (Isolectra, manufacturerName "TKHTechnology") modular in-wall system — nine z2m definitions.
// z2m (streda.ts):
//   rockerButtons(names) = m.actionEnumLookup on genMultistateInput presentValue {single_up 1, double_up 2,
//     release_up 3, hold_up 4, single_down 11, double_down 12, release_down 13, hold_down 14}, the action postfixed
//     with the endpoint name (single_up_button_1); values per action, per endpoint name, z2m's order.
//   indicatorLeds(names) = m.light({endpointNames, color: {modes: ["hs"]}}): state, brightness, hue / saturation
//     (color_<name> flattened), effect (identify effects + colorloop), power_on_behavior; no configure binds.
//   batteryLow() = m.binary battery_low on genPowerCfg batteryAlarmMask (valueOn 1).
//   m.battery({voltageToPercentage: "3V_2100", voltage: true}): battery from the voltage curve (legrand's
//     kFzBattery3V2100 after the generic decoder, so a voltage beats a percentage in one frame as in z2m);
//     configure binds genPowerCfg, reports batteryPercentageRemaining {1 h, MAX, 10}.
//   m.onOff({endpointNames, powerOnBehavior: false}): binds + reports onOff {0, MAX, 1} on every endpoint
//     with genOnOff (endpoint 0 rows).
//   m.light({endpointNames: ["dimmer"], powerOnBehavior: false, levelConfig: {}}): level_config flattened.
//   tzLocal.doorbell: genOnOff "on" to endpoint 6, nothing published.
// Deferred: OTA; the light configure read of the colour capabilities; configure reads of reported attributes.
// z2m-source: streda.ts #BN0-S-03/PW #BN0-T-03/PW #BN1-1-03/PW #BN3-110-03/PW #DF3-11R-03/PW #BN1-C-03/PW
//   #SN2-E-03/PW #SN3-1TB5-03/PW #SN3-1TB5K-03/PW
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/legrand/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::streda {
namespace {
namespace g = ::zhc::generic;

// ── rocker buttons ──────────────────────────────────────────────────
#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclWriteLookup kRocker[] = {
    {"single_up", 1}, {"double_up", 2}, {"release_up", 3}, {"hold_up", 4},
    {"single_down", 11}, {"double_down", 12}, {"release_down", 13}, {"hold_down", 14} };
constexpr g::ZclAttrRow kRockerRows[] = { {0x0055, "action", 1, LK(kRocker)} };
constexpr g::ZclAttrMap kRockerMap{ kRockerRows, 1 };
constexpr FzConverter kFzRocker = g::zcl_attr_fz("genMultistateInput", &kRockerMap);
constexpr g::ZclAttrRow kLowRows[] = { {0x0035, "battery_low", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kLowMap{ kLowRows, 1 };
constexpr FzConverter kFzBatteryLow = g::zcl_attr_fz("genPowerCfg", &kLowMap);
#undef LK

#define ROCKER(b) "single_up_" b, "double_up_" b, "release_up_" b, "hold_up_" b, "single_down_" b, "double_down_" b, \
    "release_down_" b, "hold_down_" b
// z2m order: per action, per endpoint name.
#define ROCKER2(a, b) "single_up_" a, "single_up_" b, "double_up_" a, "double_up_" b, "release_up_" a, \
    "release_up_" b, "hold_up_" a, "hold_up_" b, "single_down_" a, "single_down_" b, "double_down_" a, \
    "double_down_" b, "release_down_" a, "release_down_" b, "hold_down_" a, "hold_down_" b
#define ROCKER3(a, b, c) "single_up_" a, "single_up_" b, "single_up_" c, "double_up_" a, "double_up_" b, \
    "double_up_" c, "release_up_" a, "release_up_" b, "release_up_" c, "hold_up_" a, "hold_up_" b, "hold_up_" c, \
    "single_down_" a, "single_down_" b, "single_down_" c, "double_down_" a, "double_down_" b, "double_down_" c, \
    "release_down_" a, "release_down_" b, "release_down_" c, "hold_down_" a, "hold_down_" b, "hold_down_" c
constexpr const char* kActions1[] = { ROCKER("button_1") };
constexpr const char* kActions2[] = { ROCKER2("button_1", "button_2") };
constexpr const char* kActions3[] = { ROCKER3("button_1", "button_2", "doorbell_button") };
#undef ROCKER
#undef ROCKER2
#undef ROCKER3

// ── doorbell buzzer (endpoint 6) ────────────────────────────────────
bool tz_doorbell(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                 std::span<std::uint8_t> out, std::size_t& n) {
    if (out.size() < 3) return false;
    out[0] = 0x01;                 // cluster-specific, client to server
    out[1] = 0x00;                 // tsn (the hub's)
    out[2] = 0x01;                 // on
    n = 3;
    return true;
}
constexpr TzConverter kTzDoorbell{
    .key = "doorbell", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01, .fn = tz_doorbell,
    .user_config = nullptr, .endpoint = 6 };

#define N(a) a, sizeof(a) / sizeof(a[0])
constexpr auto& kPob = g::kPowerOnBehaviorValues;
constexpr const char* kLedEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr auto& kDimEffects = g::kIdentifyEffectValues;
constexpr const char* kDoorbell[] = { "ring" };
#define LED(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, \
     0, 254, 0}, \
    {"hue_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"saturation_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, nullptr, N(kLedEffects)}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kPob), ExposeCategory::Config}
#define BATTERY \
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
     ExposeCategory::Diagnostic, 0, 100, 0}, \
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"battery_low", ExposeType::Binary, Access::State, nullptr, \
     "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic}
#define RELAY(l) {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define DOORBELL {"doorbell", ExposeType::Enum, Access::Set, nullptr, "Sounds the doorbell buzzer", N(kDoorbell)}
#define ACTION(a) {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", N(a)}

constexpr Expose kExpBN0S[] = { BATTERY, ACTION(kActions1) };
constexpr Expose kExpBN0T[] = { BATTERY, ACTION(kActions2) };
constexpr Expose kExpLed[] = { LED("led") };
constexpr Expose kExpLed2[] = { LED("led"), LED("led_2") };
constexpr Expose kExpBN1C[] = { RELAY("outlet"), LED("led"), LED("led_2") };
constexpr Expose kExpSN2E[] = {
    {"state_dimmer", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_dimmer", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State,
     0, 254, 0},
    {"on_off_transition_time_dimmer", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"on_transition_time_dimmer", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"off_transition_time_dimmer", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"execute_if_off_dimmer", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"on_level_dimmer", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config,
     1, 254, 0},
    {"current_level_startup_dimmer", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config, 1, 254, 0},
    {"effect_dimmer", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kDimEffects)},
    LED("led"), LED("led_2") };
constexpr Expose kExpSN3[] = { DOORBELL, RELAY("socket"), RELAY("light"), LED("led"), ACTION(kActions2) };
constexpr Expose kExpSN3K[] = { DOORBELL, RELAY("socket"), RELAY("light"), LED("led"), ACTION(kActions3) };
#undef LED
#undef BATTERY
#undef RELAY
#undef DOORBELL
#undef ACTION
#undef N

const FzConverter* const kFzButtons[] = { &g::kFzBattery, &::zhc::legrand::kFzBattery3V2100, &kFzBatteryLow, &kFzRocker };
const FzConverter* const kFzLight[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzColor, &g::kFzPowerOnBehavior1 };
const FzConverter* const kFzDimmer[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzLevelConfig, &g::kFzColor, &g::kFzPowerOnBehavior1 };
const FzConverter* const kFzRelays[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzColor, &g::kFzPowerOnBehavior1, &kFzRocker };
const TzConverter* const kTzLight[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzColor, &g::kTzEffect, &g::kTzEffectColorLoop, &g::kTzBrightnessMove,
    &g::kTzBrightnessStep, &g::kTzHueSatMove, &g::kTzHueSatStep, &g::kTzPowerOnBehavior1 };
const TzConverter* const kTzDimmer[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzLevelConfig, &g::kTzColor, &g::kTzEffect, &g::kTzEffectColorLoop,
    &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzHueSatMove, &g::kTzHueSatStep, &g::kTzPowerOnBehavior1 };
const TzConverter* const kTzRelays[] = {
    &kTzDoorbell, &g::kTzOnOff, &g::kTzBrightness, &g::kTzColor, &g::kTzEffect, &g::kTzEffectColorLoop,
    &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzHueSatMove, &g::kTzHueSatStep, &g::kTzPowerOnBehavior1 };

constexpr EndpointLabel kEpBN0S[] = { {"button_1", 3} };
constexpr EndpointLabel kEpBN0T[] = { {"button_1", 3}, {"button_2", 4} };
constexpr EndpointLabel kEpLed[] = { {"led", 2} };
constexpr EndpointLabel kEpLed2[] = { {"led", 2}, {"led_2", 4} };
constexpr EndpointLabel kEpBN1C[] = { {"led", 2}, {"outlet", 3}, {"led_2", 4} };
constexpr EndpointLabel kEpSN2E[] = { {"led", 2}, {"dimmer", 3}, {"led_2", 4} };
constexpr EndpointLabel kEpSN3[] = { {"led", 2}, {"socket", 3}, {"button_1", 4}, {"button_2", 5}, {"light", 7} };
constexpr EndpointLabel kEpSN3K[] = {
    {"led", 2}, {"socket", 3}, {"button_1", 4}, {"button_2", 5}, {"light", 7}, {"doorbell_button", 8} };

static constexpr const auto& kBindBattery = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kRepBattery = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
static constexpr const auto& kBindOnOff = ::zhc::shared_tables::kTbl_BindingSpec_5f2ed21337ae;
static constexpr const auto& kRepOnOff = ::zhc::shared_tables::kTbl_ReportingSpec_82a67028f1c3;

constexpr const char* kMBN0S[] = { "BN0-S-03/PW" };
constexpr const char* kMBN0T[] = { "BN0-T-03/PW" };
constexpr const char* kMBN1_1[] = { "BN1-1-03/PW" };
constexpr const char* kMBN3[] = { "BN3-110-03/PW" };
constexpr const char* kMDF3[] = { "DF3-11R-03/PW" };
constexpr const char* kMBN1C[] = { "BN1-C-03/PW", "HN1-CW-4-03/PW" };
constexpr const char* kMSN2E[] = { "SN2-E-03/PW" };
constexpr const char* kMSN3[] = { "SN3-1TB5-03/PW", "HNB-W-1TB5-03/PW" };
constexpr const char* kMSN3K[] = { "SN3-1TB5K-03/PW", "HNB-W-1TB5K-03/PW" };
}  // namespace

#define CNT(a) sizeof(a) / sizeof(a[0])
#define STREDA_DEF(var, models, mdl, exp, fz, tz, tzn)                                                     \
    extern const PreparedDefinition var{                                                                   \
        .zigbee_models = models, .zigbee_models_count = CNT(models),                                       \
        .manufacturer_name_prefix = nullptr, .manufacturer_names = nullptr, .manufacturer_names_count = 0, \
        .model = mdl, .vendor = "STREDA", .meta = nullptr, .exposes = exp, .exposes_count = CNT(exp),      \
        .white_labels = nullptr, .white_labels_count = 0, .from_zigbee = fz, .from_zigbee_count = CNT(fz), \
        .to_zigbee = tz, .to_zigbee_count = tzn, .configure = nullptr, .on_event = nullptr,
#define STREDA_END(ep) .endpoint_map = ep, .endpoint_map_count = CNT(ep), .endpoint_action_value_suffix = true, };

STREDA_DEF(kDef_BN0_S_03_PW, kMBN0S, "BN0-S-03/PW", kExpBN0S, kFzButtons, nullptr, 0)
    .bindings = kBindBattery, .bindings_count = CNT(kBindBattery), .reports = kRepBattery,
    .reports_count = CNT(kRepBattery),
    STREDA_END(kEpBN0S)
STREDA_DEF(kDef_BN0_T_03_PW, kMBN0T, "BN0-T-03/PW", kExpBN0T, kFzButtons, nullptr, 0)
    .bindings = kBindBattery, .bindings_count = CNT(kBindBattery), .reports = kRepBattery,
    .reports_count = CNT(kRepBattery),
    STREDA_END(kEpBN0T)
STREDA_DEF(kDef_BN1_1_03_PW, kMBN1_1, "BN1-1-03/PW", kExpLed, kFzLight, kTzLight, CNT(kTzLight))
    STREDA_END(kEpLed)
STREDA_DEF(kDef_BN3_110_03_PW, kMBN3, "BN3-110-03/PW", kExpLed, kFzLight, kTzLight, CNT(kTzLight))
    STREDA_END(kEpLed)
STREDA_DEF(kDef_DF3_11R_03_PW, kMDF3, "DF3-11R-03/PW", kExpLed2, kFzLight, kTzLight, CNT(kTzLight))
    STREDA_END(kEpLed2)
STREDA_DEF(kDef_BN1_C_03_PW, kMBN1C, "BN1-C-03/PW", kExpBN1C, kFzLight, kTzLight, CNT(kTzLight))
    .bindings = kBindOnOff, .bindings_count = CNT(kBindOnOff), .reports = kRepOnOff, .reports_count = CNT(kRepOnOff),
    STREDA_END(kEpBN1C)
STREDA_DEF(kDef_SN2_E_03_PW, kMSN2E, "SN2-E-03/PW", kExpSN2E, kFzDimmer, kTzDimmer, CNT(kTzDimmer))
    STREDA_END(kEpSN2E)
STREDA_DEF(kDef_SN3_1TB5_03_PW, kMSN3, "SN3-1TB5-03/PW", kExpSN3, kFzRelays, kTzRelays, CNT(kTzRelays))
    .bindings = kBindOnOff, .bindings_count = CNT(kBindOnOff), .reports = kRepOnOff, .reports_count = CNT(kRepOnOff),
    STREDA_END(kEpSN3)
STREDA_DEF(kDef_SN3_1TB5K_03_PW, kMSN3K, "SN3-1TB5K-03/PW", kExpSN3K, kFzRelays, kTzRelays, CNT(kTzRelays))
    .bindings = kBindOnOff, .bindings_count = CNT(kBindOnOff), .reports = kRepOnOff, .reports_count = CNT(kRepOnOff),
    STREDA_END(kEpSN3K)
#undef STREDA_DEF
#undef STREDA_END
#undef CNT

}  // namespace zhc::devices::streda
