// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_7yyuo8sr).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_7yyuo8sr_liquid_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_50f6d5e329f4;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_7yyuo8sr[] = {
    { 1, "liquid_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_7yyuo8sr_liquid_state_dp1, sizeof(kEnum__TZE204_7yyuo8sr_liquid_state_dp1)/sizeof(kEnum__TZE204_7yyuo8sr_liquid_state_dp1[0]) },
    { 2, "liquid_depth", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 22, "liquid_level_percent", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "max_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "min_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "installation_height", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 21, "liquid_depth_max", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    // z2m tuya.ts:25004-25008 (Task 54): DP9 silent_mode onOff (a Bool datapoint), DP27 `alarm_time` raw. z2m EXPOSES `alarm_duration` (1..60 min) but maps the
    // datapoint to `alarm_time`, so there the expose is dead and a write of it throws; a second row on DP27 keeps the expose working here.
    { 9, "silent_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "alarm_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 27, "alarm_duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_7yyuo8sr{ kEntries__TZE204_7yyuo8sr, sizeof(kEntries__TZE204_7yyuo8sr)/sizeof(kEntries__TZE204_7yyuo8sr[0]) };
constexpr FzConverter kFzDp__TZE204_7yyuo8sr{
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
    .user_config       = &kMap__TZE204_7yyuo8sr,
};
const FzConverter* const kFz__TZE204_7yyuo8sr[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_7yyuo8sr,
};
constexpr TzConverter kTzDp__TZE204_7yyuo8sr{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_7yyuo8sr,
};
const TzConverter* const kTz__TZE204_7yyuo8sr[] = { &kTzDp__TZE204_7yyuo8sr };
constexpr const char* kM__TZE204_7yyuo8sr[] = { "TS0601" };
constexpr const char* kN__TZE204_7yyuo8sr[] = { "_TZE204_7yyuo8sr" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_7yyuo8sr_0[] = {"low", "normal", "high"};
constexpr Expose kAutoExposes__TZE204_7yyuo8sr[] = {
    {"liquid_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_7yyuo8sr_0, 3},
    {"liquid_level_percent", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"liquid_depth", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"max_set", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"min_set", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"liquid_depth_max", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 0, 500, 1, 2},
    {"installation_height", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 0, 500, 1, 2},
    {"silent_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"alarm_duration", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::Config, 1, 60, 1},
};
// --- end auto-generated exposes ---
}  // namespace

extern const PreparedDefinition kDefGen__TZE204_7yyuo8sr{
    .zigbee_models=kM__TZE204_7yyuo8sr,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_7yyuo8sr,.manufacturer_names_count=1,
    .model="872WZ",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_7yyuo8sr,.exposes_count=sizeof(kAutoExposes__TZE204_7yyuo8sr)/sizeof(kAutoExposes__TZE204_7yyuo8sr[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz__TZE204_7yyuo8sr,
    .from_zigbee_count=sizeof(kFz__TZE204_7yyuo8sr)/sizeof(kFz__TZE204_7yyuo8sr[0]),
    .to_zigbee=kTz__TZE204_7yyuo8sr,
    .to_zigbee_count=sizeof(kTz__TZE204_7yyuo8sr)/sizeof(kTz__TZE204_7yyuo8sr[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .power_source_override=0x01,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
