// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9032A-MW — per-endpoint hand port (z2m v26.139.0 parity).
// Zigbee compatible fixture with integrated occupancy sensor
// z2m-source: sunricher.ts #SR-ZG9032A-MW
//   m.identify(), m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.light({configureReporting: true, endpointNames: ["1"]}), m.occupancy({endpointNames: ["2"]}),
//   m.illuminance({endpointNames: ["3"]}), m.commandsScenes({endpointNames: ["1"]}), m.commandsOnOff(),
//   m.commandsLevelCtrl(), genBasic fixture settings (no manufacturer code) and start_up_on_off
//   (genOnOff 0x4003 enum8: off / on / last_state)
//
// The light on endpoint 1 (state_1, brightness_1, effect_1, power_on_behavior_1), occupancy_2,
// illuminance_3, the fixture settings bare (sunricher/_shared.hpp plus the five MW-only rows and
// start_up_on_off, decoded next to power_on_behavior_1 from the same attribute). Actions as z2m
// publishes them on a multi-endpoint device (on_1, …, brightness_stop_1; z2m's list has them bare),
// plus z2m's recall_1 / store_1. Configure: genOnOff / genLevelCtrl bound with onOff
// {0, 65000, 1} and currentLevel {5 s, 65000, 1} on 1, genScenes bound on 1, occupancy {0, 3600, 0}
// on 2, illuminance {10, 3600, 5} on 3. Not ported: identify, scene add / remove actions, configure reads.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;
namespace sr = ::zhc::sunricher;
SUNRICHER_MOTION_WRITERS(0)

constexpr g::ZclWriteLookup kStartUp[] = { {"off", 0x00}, {"on", 0x01}, {"last_state", 0xFF} };
constexpr const char* kStartUpValues[] = { "off", "on", "last_state" };
constexpr g::ZclAttrRow kMwRows[] = {
    { 0x9000, "network_join_search_count" },
    { 0x9001, "light_pwm_frequency" },
    { 0x8904, "motion_sensor_operation_mode", 1, ZHC_SR_LOOKUP(sr::kAutoManual) },
    { 0x8906, "motion_sensor_microwave_detection", 1, ZHC_SR_LOOKUP(sr::kDisabledEnabled) },
    { 0x8907, "touchlink_onoff_broadcast", 1, ZHC_SR_LOOKUP(sr::kTouchlinkBroadcast) },
};
constexpr g::ZclAttrMap kMwMap{ kMwRows, sizeof(kMwRows) / sizeof(kMwRows[0]) };
constexpr FzConverter kFzMwSettings = g::zcl_attr_fz("genBasic", &kMwMap);
constexpr g::ZclAttrRow kStartUpRows[] = { { 0x4003, "start_up_on_off", 1, ZHC_SR_LOOKUP(kStartUp) } };
constexpr g::ZclAttrMap kStartUpMap{ kStartUpRows, sizeof(kStartUpRows) / sizeof(kStartUpRows[0]) };
constexpr FzConverter kFzStartUp = g::zcl_attr_fz("genOnOff", &kStartUpMap);
SUNRICHER_WRITER_NUM(kTzJoinCount, "network_join_search_count", 0x9000, 0x20, 0)
SUNRICHER_WRITER_NUM(kTzPwmFrequency, "light_pwm_frequency", 0x9001, 0x21, 0)
SUNRICHER_WRITER_ENUM(kTzOperationMode, "motion_sensor_operation_mode", 0x8904, 0, sr::kAutoManual)
SUNRICHER_WRITER_ENUM(kTzMicrowave, "motion_sensor_microwave_detection", 0x8906, 0, sr::kDisabledEnabled)
SUNRICHER_WRITER_ENUM(kTzTouchlink, "touchlink_onoff_broadcast", 0x8907, 0, sr::kTouchlinkBroadcast)
constexpr g::ZclWriteSpec kStartUpSpec{ "start_up_on_off", 0x4003, 0x30, 0, ZHC_SR_LOOKUP(kStartUp) };
constexpr TzConverter kTzStartUp = g::zcl_write_tz("genOnOff", 0x0006, &kStartUpSpec);

const FzConverter* const kFz_SR_ZG9032A_MW[] = {
    &g::kFzOnOff,
    &g::kFzBrightness,
    &g::kFzPowerOnBehavior1,
    &kFzStartUp,
    &g::kFzOccupancy,
    &g::kFzIlluminance,
    &sr::kFzMotionSettings,
    &kFzMwSettings,
    &g::kFzCommandOn,
    &g::kFzCommandOff,
    &g::kFzCommandOffWithEffect,
    &g::kFzCommandToggle,
    &g::kFzCommandMoveToLevel,
    &g::kFzCommandMoveToLevelWithOnOff,
    &g::kFzCommandMove,
    &g::kFzCommandMoveWithOnOff,
    &g::kFzCommandStep,
    &g::kFzCommandStepWithOnOff,
    &g::kFzCommandStop,
    &g::kFzCommandStopWithOnOff,
    &g::kFzCommandRecall,
    &g::kFzCommandStore,
};
const TzConverter* const kTz_SR_ZG9032A_MW[] = {
    &g::kTzOnOff,
    &g::kTzBrightness,
    &g::kTzEffect,
    &g::kTzPowerOnBehavior1,
    SUNRICHER_MOTION_TZ,
    &kTzJoinCount, &kTzPwmFrequency, &kTzOperationMode, &kTzMicrowave, &kTzTouchlink, &kTzStartUp,
};
constexpr const char* kModels_SR_ZG9032A_MW[] = { "HK-DIM-MW2" };

static constexpr const auto& kEndpoints_SR_ZG9032A_MW = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
constexpr const char* kSkip_SR_ZG9032A_MW[] = {
    SUNRICHER_MOTION_SKIP, "network_join_search_count", "light_pwm_frequency", "motion_sensor_operation_mode",
    "motion_sensor_microwave_detection", "touchlink_onoff_broadcast", "start_up_on_off",
};
constexpr auto& kPob = g::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = g::kIdentifyEffectValues;
// As published (endpoint_action_value_suffix): z2m lists on, off, … but publishes on_1, … on this
// multi-endpoint device; HA triggers and rules take this list. recall_1 / store_1: z2m's scene values.
constexpr const char* kActions[] = {
    "recall_1", "store_1", "on_1", "off_1", "toggle_1", "brightness_move_to_level_1", "brightness_move_up_1",
    "brightness_move_down_1", "brightness_step_up_1", "brightness_step_down_1", "brightness_stop_1",
};
constexpr Expose kExposes_SR_ZG9032A_MW[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"occupancy_2", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance_3", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    ZHC_SR_NUM("network_join_search_count", nullptr,
               "How many times will the device search and join a Zigbee network (255 means always searching).",
               1, 255),
    ZHC_SR_NUM("light_pwm_frequency", nullptr, "Light PWM Frequency. Works after reset power of the device.", 0, 65535),
    ZHC_SR_ENUM("start_up_on_off", "Start-up OnOff state.", kStartUpValues),
    ZHC_SR_ENUM("motion_sensor_operation_mode", "Motion sensor operation mode.", sr::kAutoManualValues),
    ZHC_SR_ENUM("motion_sensor_microwave_detection", "Motion sensor microwave detection.", sr::kDisabledEnabledValues),
    ZHC_SR_ENUM("touchlink_onoff_broadcast", "Touchlink on/off broadcast.", sr::kTouchlinkBroadcastValues),
    SUNRICHER_MOTION_EXPOSES,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_SR_ZG9032A_MW[] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0005}, {2, 0x0406}, {3, 0x0400},
};
constexpr ReportingSpec kReports_SR_ZG9032A_MW[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},    // m.occupancy {MIN, 1_HOUR, 0}
    {3, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},   // m.illuminance {10_SECONDS, 1_HOUR, 5}
};
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9032A_MW{
    .zigbee_models=kModels_SR_ZG9032A_MW, .zigbee_models_count=sizeof(kModels_SR_ZG9032A_MW)/sizeof(kModels_SR_ZG9032A_MW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9032A-MW", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9032A_MW, .exposes_count=sizeof(kExposes_SR_ZG9032A_MW)/sizeof(kExposes_SR_ZG9032A_MW[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9032A_MW, .from_zigbee_count=sizeof(kFz_SR_ZG9032A_MW)/sizeof(kFz_SR_ZG9032A_MW[0]),
    .to_zigbee=kTz_SR_ZG9032A_MW, .to_zigbee_count=sizeof(kTz_SR_ZG9032A_MW)/sizeof(kTz_SR_ZG9032A_MW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9032A_MW, .bindings_count=sizeof(kBindings_SR_ZG9032A_MW)/sizeof(kBindings_SR_ZG9032A_MW[0]),
    .reports=kReports_SR_ZG9032A_MW, .reports_count=sizeof(kReports_SR_ZG9032A_MW)/sizeof(kReports_SR_ZG9032A_MW[0]),
    .endpoint_map=kEndpoints_SR_ZG9032A_MW, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9032A_MW)/sizeof(kEndpoints_SR_ZG9032A_MW[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9032A_MW, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9032A_MW)/sizeof(kSkip_SR_ZG9032A_MW[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
