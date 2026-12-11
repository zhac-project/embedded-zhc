// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tuya ZA03 siren alarm (z2m v26.139.0 tuya.ts:24278-24380), hand-edited from the generated stub: DP21 `ringtone`
// ("ringtone 1".."ringtone 32" = enum 0..31) had no row, so the expose was dead.
// z2m-source: tuya.ts #ZA03.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_hcxvyxa5_volume_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_17efe3069714;

constexpr ::zhc::tuya::TuyaEnumEntry kRingtone21[] = { {0,"ringtone 1"}, {1,"ringtone 2"}, {2,"ringtone 3"}, {3,"ringtone 4"}, {4,"ringtone 5"}, {5,"ringtone 6"}, {6,"ringtone 7"}, {7,"ringtone 8"}, {8,"ringtone 9"}, {9,"ringtone 10"}, {10,"ringtone 11"}, {11,"ringtone 12"}, {12,"ringtone 13"}, {13,"ringtone 14"}, {14,"ringtone 15"}, {15,"ringtone 16"}, {16,"ringtone 17"}, {17,"ringtone 18"}, {18,"ringtone 19"}, {19,"ringtone 20"}, {20,"ringtone 21"}, {21,"ringtone 22"}, {22,"ringtone 23"}, {23,"ringtone 24"}, {24,"ringtone 25"}, {25,"ringtone 26"}, {26,"ringtone 27"}, {27,"ringtone 28"}, {28,"ringtone 29"}, {29,"ringtone 30"}, {30,"ringtone 31"}, {31,"ringtone 32"} };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_hcxvyxa5[] = {
    { 5, "volume", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_hcxvyxa5_volume_dp5, sizeof(kEnum__TZE204_hcxvyxa5_volume_dp5)/sizeof(kEnum__TZE204_hcxvyxa5_volume_dp5[0]) },
    { 7, "duration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "alarm", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 21, "ringtone", ::zhc::TuyaDpType::Enum, 1, kRingtone21, sizeof(kRingtone21)/sizeof(kRingtone21[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_hcxvyxa5{ kEntries__TZE204_hcxvyxa5, sizeof(kEntries__TZE204_hcxvyxa5)/sizeof(kEntries__TZE204_hcxvyxa5[0]) };
constexpr FzConverter kFzDp__TZE204_hcxvyxa5{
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
    .user_config       = &kMap__TZE204_hcxvyxa5,
};
const FzConverter* const kFz__TZE204_hcxvyxa5[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_hcxvyxa5,
};
constexpr TzConverter kTzDp__TZE204_hcxvyxa5{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_hcxvyxa5,
};
const TzConverter* const kTz__TZE204_hcxvyxa5[] = { &kTzDp__TZE204_hcxvyxa5 };
constexpr const char* kM__TZE204_hcxvyxa5[] = { "TS0601" };
constexpr const char* kN__TZE204_hcxvyxa5[] = { "_TZE204_hcxvyxa5" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_hcxvyxa5_1[] = {"low", "medium", "high", "mute"};
constexpr const char* kAutoOpts__TZE204_hcxvyxa5_2[] = {"ringtone 1", "ringtone 2", "ringtone 3", "ringtone 4", "ringtone 5", "ringtone 6", "ringtone 7", "ringtone 8", "ringtone 9", "ringtone 10", "ringtone 11", "ringtone 12", "ringtone 13", "ringtone 14", "ringtone 15", "ringtone 16", "ringtone 17", "ringtone 18", "ringtone 19", "ringtone 20", "ringtone 21", "ringtone 22", "ringtone 23", "ringtone 24", "ringtone 25", "ringtone 26", "ringtone 27", "ringtone 28", "ringtone 29", "ringtone 30", "ringtone 31", "ringtone 32"};
constexpr Expose kAutoExposes__TZE204_hcxvyxa5[] = {
    {"alarm", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"volume", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_hcxvyxa5_1, 4},
    {"ringtone", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_hcxvyxa5_2, 32},
    {"duration", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 380, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_hcxvyxa5{
    .zigbee_models=kM__TZE204_hcxvyxa5,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_hcxvyxa5,.manufacturer_names_count=1,
    .model="TS0601__TZE204_hcxvyxa5",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_hcxvyxa5,.exposes_count=sizeof(kAutoExposes__TZE204_hcxvyxa5)/sizeof(kAutoExposes__TZE204_hcxvyxa5[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_hcxvyxa5,
    .from_zigbee_count=sizeof(kFz__TZE204_hcxvyxa5)/sizeof(kFz__TZE204_hcxvyxa5[0]),
    .to_zigbee=kTz__TZE204_hcxvyxa5,
    .to_zigbee_count=sizeof(kTz__TZE204_hcxvyxa5)/sizeof(kTz__TZE204_hcxvyxa5[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
