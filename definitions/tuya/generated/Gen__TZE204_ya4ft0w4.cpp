// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya ZY-M100-24GV3 24 GHz radar (TS0601 / _TZE204_ya4ft0w4 and _TZE200_ya4ft0w4), z2m tuya.ts:21180-21297 (tuyaBase({dp: true})); the two ids share
// the ranges 0..8.25 / 0.75..9 step 0.75 (tuya.ts:21228-21245). `_TZE200_ya4ft0w4` (SYNTHESIS S4 #35) sat on a stub (TS0601_radar_v2: DP1 presence, DP2 radar_sensitivity,
// DP101 distance, DP104 illuminance, one `state` expose, a genOnOff bind, no writer). DP1 (state / presence) is in the table (dp::none_presence_move). Not here yet (Task 55): the zero-dropping sensitivities (DP2 / DP102).
// z2m-source: tuya.ts #ZY-M100-24GV3.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE204_ya4ft0w4 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d0e5eb599306;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ya4ft0w4{ kEntries__TZE204_ya4ft0w4, sizeof(kEntries__TZE204_ya4ft0w4)/sizeof(kEntries__TZE204_ya4ft0w4[0]) };
constexpr FzConverter kFzDp__TZE204_ya4ft0w4{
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
    .user_config       = &kMap__TZE204_ya4ft0w4,
};
const FzConverter* const kFz__TZE204_ya4ft0w4[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ya4ft0w4,
};
constexpr TzConverter kTzDp__TZE204_ya4ft0w4{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ya4ft0w4,
};
const TzConverter* const kTz__TZE204_ya4ft0w4[] = { &kTzDp__TZE204_ya4ft0w4 };
constexpr const char* kM__TZE204_ya4ft0w4[] = { "TS0601" };
constexpr const char* kN__TZE204_ya4ft0w4[] = { "_TZE204_ya4ft0w4", "_TZE200_ya4ft0w4" };
// z2m's own list and wording (tuya.ts:21184-21247); the two ids share the ranges of the last two rows.
constexpr const char* kAutoOpts__TZE204_ya4ft0w4_0[] = {"none", "presence", "move"};
constexpr Expose kAutoExposes__TZE204_ya4ft0w4[] = {
    {"state", ExposeType::Enum, Access::State, nullptr, "Presence state sensor", kAutoOpts__TZE204_ya4ft0w4_0, 3},
    {"presence", ExposeType::Binary, Access::State, nullptr, "Occupancy", nullptr, 0},
    {"distance", ExposeType::Numeric, Access::State, "m", "Target distance", nullptr, 0},
    {"find_switch", ExposeType::Binary, Access::StateSet, nullptr, "distance switch", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Illuminance sensor", nullptr, 0},
    {"move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Motion Sensitivity", nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Presence Sensitivity", nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_timeout", ExposeType::Numeric, Access::StateSet, "s", "Fade time", nullptr, 0, ExposeCategory::State, 1, 15000, 1},
    {"detection_distance_min", ExposeType::Numeric, Access::StateSet, "m", "Minimum range", nullptr, 0, ExposeCategory::State, 0, 825, 75, 2},
    {"detection_distance_max", ExposeType::Numeric, Access::StateSet, "m", "Maximum range", nullptr, 0, ExposeCategory::State, 75, 900, 75, 2},
};
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_ya4ft0w4{
    .zigbee_models=kM__TZE204_ya4ft0w4,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ya4ft0w4,.manufacturer_names_count=sizeof(kN__TZE204_ya4ft0w4)/sizeof(kN__TZE204_ya4ft0w4[0]),
    .model="ZY-M100-24GV3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_ya4ft0w4,.exposes_count=sizeof(kAutoExposes__TZE204_ya4ft0w4)/sizeof(kAutoExposes__TZE204_ya4ft0w4[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_ya4ft0w4,
    .from_zigbee_count=sizeof(kFz__TZE204_ya4ft0w4)/sizeof(kFz__TZE204_ya4ft0w4[0]),
    .to_zigbee=kTz__TZE204_ya4ft0w4,
    .to_zigbee_count=sizeof(kTz__TZE204_ya4ft0w4)/sizeof(kTz__TZE204_ya4ft0w4[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
