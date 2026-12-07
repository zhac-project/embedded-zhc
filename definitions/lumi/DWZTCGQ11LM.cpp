// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara DWZTCGQ11LM — Multi-state sensor P100.
// z2m-source: lumi.ts #DWZTCGQ11LM
//
// z2m: lumiPreventReset, lumiBattery({voltageAttribute: 0x17, percentageAttribute:
// 0x18}) (heartbeat), no lumi_basic, and on manuSpecificLumi (0xFCC0, code 0x115F):
//   0x0116 device_mode {door_window 3, object 5}      0x01EB door_window_type
//   0x010C sensitivity 1-10                           0x01EC report_interval (u32 s)
//   0x01F0 / 0x01ED / 0x01D8 / 0x0107 / 0x01EF orientation / movement / fall /
//          vibration / triple_tap detection (bool)
//   0x01F1 orientation, 0x01EE device_posture (read only)
//   0x01F3 = 1 → action static (lumiStaticStateAction)
// action from closuresDoorLock 0x0055 {triple_tap 0, movement 1, vibration 2,
// orientation 3, fall 4}; contact from genOnOff (onOff 0 = closed).
// Deferred: identify (no genIdentify writer).
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::lumi {

namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

const char* const kZigbeeModels[] = { "lumi.vibration.agl002" };

constexpr ZclWriteLookup kDeviceModeLut[] = {{"door_window", 3}, {"object", 5}};
constexpr ZclWriteLookup kDoorWindowTypeLut[] = {
    {"casement_window", 1}, {"hopper_window", 2}, {"composite_window", 3}, {"hinged_door", 4}};
constexpr ZclWriteLookup kOrientationLut[] = {{"face_up", 1}, {"face_down", 2}, {"vertical", 3}, {"tilt", 4}};
constexpr ZclWriteLookup kPostureLut[] = {{"normal", 1}, {"abnormal", 2}};
constexpr ZclWriteLookup kStaticLut[] = {{"static", 1}};

constexpr LumiSetting kDeviceMode{0x0116, 0x20, LumiSettingKind::Enum, 1, 0, kDeviceModeLut, std::size(kDeviceModeLut)};
constexpr LumiSetting kDoorWindowType{0x01EB, 0x20, LumiSettingKind::Enum, 1, 0, kDoorWindowTypeLut,
                                      std::size(kDoorWindowTypeLut)};
constexpr LumiSetting kSensitivity{0x010C, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kReportInterval{0x01EC, 0x23, LumiSettingKind::Numeric};
constexpr LumiSetting kOrientationDetection{0x01F0, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kMovementDetection{0x01ED, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kFallDetection{0x01D8, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kVibrationDetection{0x0107, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kTripleTapDetection{0x01EF, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kOrientation{0x01F1, 0x20, LumiSettingKind::Enum, 1, 0, kOrientationLut, std::size(kOrientationLut)};
constexpr LumiSetting kPosture{0x01EE, 0x20, LumiSettingKind::Enum, 1, 0, kPostureLut, std::size(kPostureLut)};
constexpr LumiSetting kStatic{0x01F3, 0x20, LumiSettingKind::Enum, 1, 0, kStaticLut, std::size(kStaticLut)};

constexpr TzConverter kTzDeviceMode = lumi_setting_tz("device_mode", &kDeviceMode);
constexpr TzConverter kTzDoorWindowType = lumi_setting_tz("door_window_type", &kDoorWindowType);
constexpr TzConverter kTzSensitivity = lumi_setting_tz("sensitivity", &kSensitivity);
constexpr TzConverter kTzReportInterval = lumi_setting_tz("report_interval", &kReportInterval);
constexpr TzConverter kTzOrientationDetection = lumi_setting_tz("orientation_detection", &kOrientationDetection);
constexpr TzConverter kTzMovementDetection = lumi_setting_tz("movement_detection", &kMovementDetection);
constexpr TzConverter kTzFallDetection = lumi_setting_tz("fall_detection", &kFallDetection);
constexpr TzConverter kTzVibrationDetection = lumi_setting_tz("vibration_detection", &kVibrationDetection);
constexpr TzConverter kTzTripleTapDetection = lumi_setting_tz("triple_tap_detection", &kTripleTapDetection);

constexpr ::zhc::lumi::LumiStateRead kStateRows[] = {
    {"orientation", &kOrientation}, {"device_posture", &kPosture}, {"action", &kStatic}};
constexpr ::zhc::lumi::LumiStateReads kStates{kStateRows, std::size(kStateRows)};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kStates);

// m.actionEnumLookup on closuresDoorLock 0x0055.
constexpr ZclWriteLookup kActionLut[] = {
    {"triple_tap", 0}, {"movement", 1}, {"vibration", 2}, {"orientation", 3}, {"fall", 4}};
constexpr ::zhc::generic::ZclAttrRow kActionRows[] = {{0x0055, "action", 1, kActionLut, std::size(kActionLut)}};
constexpr ::zhc::generic::ZclAttrMap kActionMap{kActionRows, std::size(kActionRows)};
constexpr FzConverter kFzAction = ::zhc::generic::zcl_attr_fz("closuresDoorLock", &kActionMap);

// z2m lumiBattery({voltageAttribute: 0x17, percentageAttribute: 0x18}), no lumi_specific.
constexpr ::zhc::lumi::LumiHeartbeatOpts kHeartbeatOpts{
    .specific = false, .tag1_battery = false, .lb_volt_tag = 0x17, .lb_pct_tag = 0x18,
    .lb_curve = false, .min_mv = 0, .max_mv = 0,
};
constexpr FzConverter kFzHeartbeat = ::zhc::lumi::lumi_heartbeat_converter(&kHeartbeatOpts);

const FzConverter* const kFromZigbee[] = {
    &kFzHeartbeat,
    &::zhc::lumi::kFzLumiPreventReset,
    &kFzStates,
    &kFzAction,
    &::zhc::lumi::kFzLumiContact,
};
const TzConverter* const kToZigbee[] = {
    &kTzDeviceMode, &kTzDoorWindowType, &kTzSensitivity, &kTzReportInterval, &kTzOrientationDetection,
    &kTzMovementDetection, &kTzFallDetection, &kTzVibrationDetection, &kTzTripleTapDetection,
};

constexpr const char* kDeviceModes[] = {"door_window", "object"};
constexpr const char* kDoorWindowTypes[] = {"casement_window", "hopper_window", "composite_window", "hinged_door"};
constexpr const char* kOrientations[] = {"face_up", "face_down", "vertical", "tilt"};
constexpr const char* kPostures[] = {"normal", "abnormal"};
constexpr const char* kActions[] = {"triple_tap", "movement", "vibration", "orientation", "fall", "static"};

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_mode", ExposeType::Enum, Access::StateSet, nullptr, "Device operating mode", kDeviceModes,
     std::size(kDeviceModes), ExposeCategory::Config},
    {"door_window_type", ExposeType::Enum, Access::StateSet, nullptr,
     "Door/window type (applies when device_mode = door_window)", kDoorWindowTypes, std::size(kDoorWindowTypes),
     ExposeCategory::Config},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Detection sensitivity (1 = low, 10 = high)",
     nullptr, 0, ExposeCategory::Config, 1, 10},
    {"report_interval", ExposeType::Numeric, Access::StateSet, "s", "Reporting interval in seconds", nullptr, 0,
     ExposeCategory::Config, 5, 300},
    {"orientation_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable orientation event detection (object mode, requires device button press)", nullptr, 0},
    {"movement_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable movement event detection (object mode, requires device button press)", nullptr, 0},
    {"fall_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable fall event detection (object mode, requires device button press)", nullptr, 0},
    {"vibration_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable vibration event detection (object mode, requires device button press)", nullptr, 0},
    {"triple_tap_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable triple-tap event detection (object mode, requires device button press)", nullptr, 0},
    {"orientation", ExposeType::Enum, Access::State, nullptr,
     "Last reported orientation (relevant when action = orientation)", kOrientations, std::size(kOrientations)},
    {"contact", ExposeType::Binary, Access::State, nullptr, "Door/window state (door/window mode only)", nullptr, 0},
    {"device_posture", ExposeType::Enum, Access::State, nullptr,
     "Door/window mounting orientation check", kPostures, std::size(kPostures), ExposeCategory::Diagnostic},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

}  // namespace

extern const PreparedDefinition kDefDWZTCGQ11LM{
    .zigbee_models       = kZigbeeModels,
    .zigbee_models_count = sizeof(kZigbeeModels) / sizeof(kZigbeeModels[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model  = "DWZTCGQ11LM",
    .vendor = "Aqara",
    .meta = nullptr,
    .exposes = kExposes,
    .exposes_count = sizeof(kExposes) / sizeof(kExposes[0]),
    .white_labels = nullptr,
    .white_labels_count = 0,
    .from_zigbee = kFromZigbee,
    .from_zigbee_count = sizeof(kFromZigbee) / sizeof(kFromZigbee[0]),
    .to_zigbee = kToZigbee,
    .to_zigbee_count = sizeof(kToZigbee) / sizeof(kToZigbee[0]),
    .configure = nullptr,
    .on_event = nullptr,
};

}  // namespace zhc::devices::lumi
