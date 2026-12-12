// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya YXZBRB58 smart human presence sensor (TS0601 / _TZE204_oqtpvx51 and _TZE204_sooucan5), z2m tuya.ts:20831-20891 (tuyaBase({dp: true})).
// `_TZE204_sooucan5` (SYNTHESIS S4 #34) sat on a stub (TS0601_radar_v4: DP112 presence, DP9 radar_sensitivity, DP19 target_distance, DP104 illuminance,
// one `state` expose, a genOnOff bind, no writer); z2m lists it with `_TZE204_oqtpvx51` on this table.
// z2m-source: tuya.ts #YXZBRB58.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_oqtpvx51_radar_scene_dp104[] = {
    { 0, "default" },
    { 1, "bathroom" },
    { 2, "bedroom" },
    { 3, "sleeping" },
    { 4, "unknown" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_oqtpvx51[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagDecodeOnly },   // z2m trueFalse1 has no `to`: a write finds no datapoint
    { 2, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "minimum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 4, "maximum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "detection_delay", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "fading_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "radar_scene", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_oqtpvx51_radar_scene_dp104, sizeof(kEnum__TZE204_oqtpvx51_radar_scene_dp104)/sizeof(kEnum__TZE204_oqtpvx51_radar_scene_dp104[0]) },
    { 105, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_oqtpvx51{ kEntries__TZE204_oqtpvx51, 9 };
constexpr FzConverter kFzDp__TZE204_oqtpvx51{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE204_oqtpvx51,
};
const FzConverter* const kFz__TZE204_oqtpvx51[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_oqtpvx51,
};
constexpr TzConverter kTzDp__TZE204_oqtpvx51{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_oqtpvx51,
};
const TzConverter* const kTz__TZE204_oqtpvx51[] = { &kTzDp__TZE204_oqtpvx51 };
constexpr const char* kM__TZE204_oqtpvx51[] = { "TS0601" };
constexpr const char* kN__TZE204_oqtpvx51[] = { "_TZE204_sooucan5", "_TZE204_oqtpvx51" };
// z2m's own list and wording (tuya.ts:20837-20868).
constexpr const char* kAutoOpts__TZE204_oqtpvx51_8[] = {"default", "bathroom", "bedroom", "sleeping", "unknown"};
constexpr Expose kAutoExposes__TZE204_oqtpvx51[] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"target_distance", ExposeType::Numeric, Access::State, "m", "Distance to target", nullptr, 0},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Sensitivity of the radar", nullptr, 0, ExposeCategory::State, 0, 9, 1},
    {"minimum_range", ExposeType::Numeric, Access::StateSet, "m", "Minimum range", nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"maximum_range", ExposeType::Numeric, Access::StateSet, "m", "Maximum range", nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"detection_delay", ExposeType::Numeric, Access::StateSet, "s", "Detection delay", nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", "Fading time", nullptr, 0, ExposeCategory::State, 0, 1500, 1},
    {"radar_scene", ExposeType::Enum, Access::StateSet, nullptr, "Presets for sensitivity for presence and movement", kAutoOpts__TZE204_oqtpvx51_8, 5},
};
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_oqtpvx51{
    .zigbee_models=kM__TZE204_oqtpvx51,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_oqtpvx51,.manufacturer_names_count=sizeof(kN__TZE204_oqtpvx51)/sizeof(kN__TZE204_oqtpvx51[0]),
    .model="YXZBRB58",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_oqtpvx51,.exposes_count=sizeof(kAutoExposes__TZE204_oqtpvx51)/sizeof(kAutoExposes__TZE204_oqtpvx51[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_oqtpvx51,
    .from_zigbee_count=sizeof(kFz__TZE204_oqtpvx51)/sizeof(kFz__TZE204_oqtpvx51[0]),
    .to_zigbee=kTz__TZE204_oqtpvx51,
    .to_zigbee_count=sizeof(kTz__TZE204_oqtpvx51)/sizeof(kTz__TZE204_oqtpvx51[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
