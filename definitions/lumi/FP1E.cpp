// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara FP1E presence sensor.
// z2m-source: lumi.ts #FP1E (lumi.sensor_occupy.agl1)
// lumi_specific (0x00F7 heartbeat: device temperature, outage count),
// lumi_motion_sensitivity (0x010C), and the fp1e extends on manuSpecificLumi:
// presence 0x0142 (1 = true), movement 0x0160, target_distance 0x015F (/100 m),
// detection_range 0x015B (u32 /100 m), spatial_learning (0x0157 = 1),
// restart_device (0x00E8 = 0), ai_interference_source_selfidentification 0x015E and
// ai_sensitivity_adaptive 0x015D. z2m reads 0x010C at configure; its lumi_specific
// does not read it back on this model, the hub does.
// Not ported: identify (no genIdentify writer in the hub yet).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
constexpr ::zhc::generic::ZclWriteLookup kMovementLut[] = {
    {"unknown_0", 0}, {"unknown_1", 1}, {"no_presence", 2}, {"movement", 3}, {"no_movement", 4}};
constexpr LumiSetting kMovement{0x0160, 0x20, LumiSettingKind::Enum, 1, 0, kMovementLut,
                                sizeof(kMovementLut) / sizeof(kMovementLut[0])};
constexpr LumiSetting kDetectionRange{0x015B, 0x23, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 100};
constexpr ::zhc::lumi::LumiStateRead kReadList[] = {
    {"presence", &::zhc::lumi::kLumiSettingPresence},
    {"movement", &kMovement},
    {"target_distance", &::zhc::lumi::kLumiSettingTargetDistance},
};
constexpr ::zhc::lumi::LumiStateReads kReads{kReadList, sizeof(kReadList) / sizeof(kReadList[0])};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kReads);
constexpr TzConverter kTzDetectionRange = ::zhc::lumi::lumi_setting_tz("detection_range", &kDetectionRange);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiHeartbeat,
    &kFzStates,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiMotionSensitivity,
    &kTzDetectionRange,
    &::zhc::lumi::kTzLumiSpatialLearning,
    &::zhc::lumi::kTzLumiRestartDevice,
    &::zhc::lumi::kTzLumiAiInterference,
    &::zhc::lumi::kTzLumiAiAdaptiveSensitivity,
};
constexpr const char* kModels[] = { "lumi.sensor_occupy.agl1" };
constexpr const char* kMovements[] = {"unknown_0", "unknown_1", "no_presence", "movement", "no_movement"};
// configure: read motion_sensitivity (0x010C).
constexpr std::uint8_t kReadSensitivity[] = {0x0C, 0x01};
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadSensitivity, sizeof(kReadSensitivity), 0, 0x115F},
};
}
constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Select motion sensitivity to use.",
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"movement", ExposeType::Enum, Access::State, nullptr, "Is movement detected?", kMovements, std::size(kMovements)},
    {"detection_range", ExposeType::Numeric, Access::StateSet, "m",
     "The device will monitor presence within the detection range", nullptr, 0, ExposeCategory::State, 0, 6},
    ZHC_LUMI_FP1E_EXPOSES,
};
extern const PreparedDefinition kDefFP1E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="FP1E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}
