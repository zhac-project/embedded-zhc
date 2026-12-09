// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes ZT-B-EU3 — auto-generated; hand-edited 2026-04-27 for parity.
// Scene remote with 3 keys. z2m: tuya.fz.datapoints with DP1..3 -> action enum.
// z2m-source: moes.ts #ZT-B-EU3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::moes {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_action_dp1_ZT_B_EU3[] = {
    { 0, "1_single" },
    { 1, "1_double" },
    { 2, "1_hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_action_dp2_ZT_B_EU3[] = {
    { 0, "2_single" },
    { 1, "2_double" },
    { 2, "2_hold" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_action_dp3_ZT_B_EU3[] = {
    { 0, "3_single" },
    { 1, "3_double" },
    { 2, "3_hold" },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_ZT_B_EU3[] = {
    { 1, "action", ::zhc::TuyaDpType::Enum, 1, kEnum_action_dp1_ZT_B_EU3, sizeof(kEnum_action_dp1_ZT_B_EU3)/sizeof(kEnum_action_dp1_ZT_B_EU3[0]) },
    { 2, "action", ::zhc::TuyaDpType::Enum, 1, kEnum_action_dp2_ZT_B_EU3, sizeof(kEnum_action_dp2_ZT_B_EU3)/sizeof(kEnum_action_dp2_ZT_B_EU3[0]) },
    { 3, "action", ::zhc::TuyaDpType::Enum, 1, kEnum_action_dp3_ZT_B_EU3, sizeof(kEnum_action_dp3_ZT_B_EU3)/sizeof(kEnum_action_dp3_ZT_B_EU3[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZT_B_EU3{ kEntries_ZT_B_EU3, 3 };
constexpr FzConverter kFzDp_ZT_B_EU3{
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
    .user_config       = &kMap_ZT_B_EU3,
};
constexpr TzConverter kTzDp_ZT_B_EU3{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZT_B_EU3,
};
const FzConverter* const kFz_ZT_B_EU3[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaOnOffAction,
    &::zhc::generic::kFzBattery,
    &kFzDp_ZT_B_EU3,
};
const TzConverter* const kTz_ZT_B_EU3[] = {
    &kTzDp_ZT_B_EU3,
};
constexpr const char* kModels_ZT_B_EU3[] = { "TS0043" };
constexpr const char* kManus_ZT_B_EU3[] = { "_TZ3000_gbm10jnj", "_TZ3000_sj7jbgks" };
}  // namespace


// Hand-made (no longer emitted; W6-T7c2 fix round 1 m-6) — z2m: action list, battery; no voltage expose; configure = magic packet only, no binds (W6-T7c2, W5-T5 review
// M2 / M3).
constexpr const char* kActions[] = {
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold", "3_single", "3_double", "3_hold" };
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action",  ExposeType::Enum,    Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};

extern const PreparedDefinition kDef_ZT_B_EU3{
    .zigbee_models=kModels_ZT_B_EU3, .zigbee_models_count=sizeof(kModels_ZT_B_EU3)/sizeof(kModels_ZT_B_EU3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZT_B_EU3, .manufacturer_names_count=sizeof(kManus_ZT_B_EU3)/sizeof(kManus_ZT_B_EU3[0]),
    .model="ZT-B-EU3", .vendor="Moes",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZT_B_EU3, .from_zigbee_count=sizeof(kFz_ZT_B_EU3)/sizeof(kFz_ZT_B_EU3[0]),
    .to_zigbee=kTz_ZT_B_EU3, .to_zigbee_count=sizeof(kTz_ZT_B_EU3)/sizeof(kTz_ZT_B_EU3[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::moes
