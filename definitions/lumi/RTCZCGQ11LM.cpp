// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCZCGQ11LM presence sensor FP1.
// z2m-source: lumi.ts #RTCZCGQ11LM (lumi.motion.ac01)
// lumi_specific: 0x0142 presence {0 false, 1 true, 255 none}, 0x0143 presence_event,
// 0x0144 monitoring_mode, 0x0146 approach_distance, 0x010C motion_sensitivity, and
// the 0x00F7 heartbeat (device temperature, outage count, tags 101 presence, 103
// monitoring_mode, 105 approach_distance); lumi_presence_region_events: 0x0151
// [region, event] → action region_<n>_<enter|leave|occupied|unoccupied>. Writers:
// lumi_monitoring_mode, lumi_approach_distance, lumi_motion_sensitivity,
// lumi_reset_nopresence_status (0x0157 = 1). configure reads the four settings.
// Not ported: region_upsert / region_delete (a list of {x, y} zones; the hub's
// writes take one scalar value) and configured_regions (z2m's own cache of those
// writes); heartbeat tag 102, which z2m reads as presence_event or
// motion_sensitivity by the firmware's applicationVersion, unseen by converters.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cstdio>

namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::generic::ZclWriteLookup;
constexpr ZclWriteLookup kEventLut[] = {
    {"enter", 0}, {"leave", 1}, {"left_enter", 2}, {"right_leave", 3},
    {"right_enter", 4}, {"left_leave", 5}, {"approach", 6}, {"away", 7}};
constexpr ZclWriteLookup kMonitoringLut[] = {{"undirected", 0}, {"left_right", 1}};
constexpr ZclWriteLookup kApproachLut[] = {{"far", 0}, {"medium", 1}, {"near", 2}};
constexpr LumiSetting kPresence{0x0142, 0x20, LumiSettingKind::Binary, 1, 0, nullptr, 0, 1, /*strict=*/true};
constexpr LumiSetting kPresenceEvent{0x0143, 0x20, LumiSettingKind::Enum, 1, 0, kEventLut,
                                     sizeof(kEventLut) / sizeof(kEventLut[0])};
constexpr LumiSetting kMonitoring{0x0144, 0x20, LumiSettingKind::Enum, 1, 0, kMonitoringLut,
                                  sizeof(kMonitoringLut) / sizeof(kMonitoringLut[0])};
constexpr LumiSetting kApproach{0x0146, 0x20, LumiSettingKind::Enum, 1, 0, kApproachLut,
                                sizeof(kApproachLut) / sizeof(kApproachLut[0])};
constexpr LumiSetting kResetNoPresence{0x0157, 0x20, LumiSettingKind::Command, 1};
constexpr ::zhc::lumi::LumiStateRead kReadList[] = {{"presence", &kPresence}, {"presence_event", &kPresenceEvent}};
constexpr ::zhc::lumi::LumiStateReads kReads{kReadList, sizeof(kReadList) / sizeof(kReadList[0])};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kReads);
constexpr TzConverter kTzMonitoring = ::zhc::lumi::lumi_setting_tz("monitoring_mode", &kMonitoring);
constexpr TzConverter kTzApproach = ::zhc::lumi::lumi_setting_tz("approach_distance", &kApproach);
constexpr TzConverter kTzResetNoPresence = ::zhc::lumi::lumi_setting_tz("reset_nopresence_status", &kResetNoPresence);

// lumi_presence_region_events: 0x0151 = [region id, event type].
bool fz_region_event(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("337");   // 0x0151
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 2) return false;
    const char* event = v->bytes[1] == 1 ? "enter" : v->bytes[1] == 2 ? "leave"
                      : v->bytes[1] == 4 ? "occupied" : v->bytes[1] == 8 ? "unoccupied" : nullptr;
    if (!event) return false;
    char b[32];
    const int n = std::snprintf(b, sizeof(b), "region_%u_%s", static_cast<unsigned>(v->bytes[0]), event);
    Value a{}; a.type = ValueType::StringRef; a.str = ctx.alloc_str(b, static_cast<std::size_t>(n));
    return a.str && out.put("action", a);
}
constexpr FzConverter kFzRegionEvent{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_region_event },
    .user_config       = nullptr,
};

const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiHeartbeat,
    &kFzStates,
    &kFzRegionEvent,
};
const TzConverter* const kTz[] = {
    &kTzMonitoring,
    &kTzApproach,
    &::zhc::lumi::kTzLumiMotionSensitivity,
    &kTzResetNoPresence,
};
constexpr const char* kModels[] = { "lumi.motion.ac01", "lumi.motion.ac01fp1" };
#define ZHC_FP1_REGION(n) \
    "region_" #n "_enter", "region_" #n "_leave", "region_" #n "_occupied", "region_" #n "_unoccupied"
constexpr const char* kActions[] = {
    ZHC_FP1_REGION(1), ZHC_FP1_REGION(2), ZHC_FP1_REGION(3), ZHC_FP1_REGION(4), ZHC_FP1_REGION(5),
    ZHC_FP1_REGION(6), ZHC_FP1_REGION(7), ZHC_FP1_REGION(8), ZHC_FP1_REGION(9), ZHC_FP1_REGION(10)};
#undef ZHC_FP1_REGION
constexpr const char* kEvents[] = {"enter", "leave", "left_enter", "right_leave", "right_enter", "left_leave",
                                   "approach", "away"};
constexpr const char* kMonitoringModes[] = {"undirected", "left_right"};
constexpr const char* kApproachDistances[] = {"far", "medium", "near"};
constexpr const char* kResetValues[] = {""};
// configure: read motion_sensitivity, presence, monitoring_mode, approach_distance.
constexpr std::uint8_t kReadSettings[] = {0x0C, 0x01, 0x42, 0x01, 0x44, 0x01, 0x46, 0x01};
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadSettings, sizeof(kReadSettings), 0, 0x115F},
};
}
constexpr Expose kExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"presence_event", ExposeType::Enum, Access::State, nullptr,
     "Presence events: \"enter\", \"leave\", \"left_enter\", \"right_leave\", \"right_enter\", \"left_leave\", "
     "\"approach\", \"away\"", kEvents, std::size(kEvents)},
    {"monitoring_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Monitoring mode with or without considering right and left sides", kMonitoringModes, std::size(kMonitoringModes)},
    {"approach_distance", ExposeType::Enum, Access::StateSet, nullptr,
     "The distance at which the sensor detects approaching", kApproachDistances, std::size(kApproachDistances)},
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr,
     "Different sensitivities means different static human body recognition rate and response speed of occupied",
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"reset_nopresence_status", ExposeType::Enum, Access::Set, nullptr, "Reset the status of no presence",
     kResetValues, std::size(kResetValues)},
    {"action", ExposeType::Enum, Access::State, nullptr,
     "Most recent region event: region_<REGION_ID>_<enter|leave|occupied|unoccupied>", kActions, std::size(kActions)},
};
extern const PreparedDefinition kDefRTCZCGQ11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="RTCZCGQ11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}
