// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_gkfbdvyx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_gkfbdvyx = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d0e5eb599306;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_gkfbdvyx{ kEntries__TZE200_gkfbdvyx, sizeof(kEntries__TZE200_gkfbdvyx)/sizeof(kEntries__TZE200_gkfbdvyx[0]) };
constexpr FzConverter kFzDp__TZE200_gkfbdvyx{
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
    .user_config       = &kMap__TZE200_gkfbdvyx,
};
const FzConverter* const kFz__TZE200_gkfbdvyx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_gkfbdvyx,
};
constexpr TzConverter kTzDp__TZE200_gkfbdvyx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_gkfbdvyx,
};
const TzConverter* const kTz__TZE200_gkfbdvyx[] = { &kTzDp__TZE200_gkfbdvyx };
constexpr const char* kM__TZE200_gkfbdvyx[] = { "TS0601" };
constexpr const char* kN__TZE200_gkfbdvyx[] = { "_TZE200_gkfbdvyx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_gkfbdvyx_0[] = {"none", "presence", "move"};
constexpr Expose kAutoExposes__TZE200_gkfbdvyx[] = {
    {"state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_gkfbdvyx_0, 3},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"find_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_timeout", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 15000, 1},
    {"detection_distance_min", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 60, 5, 1},
    {"detection_distance_max", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 5, 90, 5, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_gkfbdvyx{
    .zigbee_models=kM__TZE200_gkfbdvyx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_gkfbdvyx,.manufacturer_names_count=1,
    .model="ZY-M100-24GV3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_gkfbdvyx,.exposes_count=sizeof(kAutoExposes__TZE200_gkfbdvyx)/sizeof(kAutoExposes__TZE200_gkfbdvyx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_gkfbdvyx,
    .from_zigbee_count=sizeof(kFz__TZE200_gkfbdvyx)/sizeof(kFz__TZE200_gkfbdvyx[0]),
    .to_zigbee=kTz__TZE200_gkfbdvyx,
    .to_zigbee_count=sizeof(kTz__TZE200_gkfbdvyx)/sizeof(kTz__TZE200_gkfbdvyx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
