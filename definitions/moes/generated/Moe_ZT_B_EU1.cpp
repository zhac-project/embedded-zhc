// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes ZT-B-EU1 — auto-generated; hand-edited 2026-04-27 for parity.
// Scene remote with 1 key. z2m: tuya.fz.datapoints with DP1 -> action enum.
// z2m-source: moes.ts #ZT-B-EU1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {
static constexpr const auto& kEntries_ZT_B_EU1 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_196005c97452;
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZT_B_EU1{ kEntries_ZT_B_EU1, 1 };
constexpr FzConverter kFzDp_ZT_B_EU1{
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
    .user_config       = &kMap_ZT_B_EU1,
};
constexpr TzConverter kTzDp_ZT_B_EU1{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZT_B_EU1,
};
const FzConverter* const kFz_ZT_B_EU1[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionFlat,
    &::zhc::generic::kFzBattery,
    &kFzDp_ZT_B_EU1,
};
const TzConverter* const kTz_ZT_B_EU1[] = {
    &kTzDp_ZT_B_EU1,
};
constexpr const char* kModels_ZT_B_EU1[] = { "TS0041" };
constexpr const char* kManus_ZT_B_EU1[] = { "_TZ3000_axpdxqgu" };
}  // namespace


// z2m: action list, battery, no voltage; configure = the magic packet only, no binds.
constexpr const char* kActions[] = { "single", "double", "hold" };
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action",  ExposeType::Enum,    Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};

extern const PreparedDefinition kDef_ZT_B_EU1{
    .zigbee_models=kModels_ZT_B_EU1, .zigbee_models_count=sizeof(kModels_ZT_B_EU1)/sizeof(kModels_ZT_B_EU1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZT_B_EU1, .manufacturer_names_count=sizeof(kManus_ZT_B_EU1)/sizeof(kManus_ZT_B_EU1[0]),
    .model="ZT-B-EU1", .vendor="Moes",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZT_B_EU1, .from_zigbee_count=sizeof(kFz_ZT_B_EU1)/sizeof(kFz_ZT_B_EU1[0]),
    .to_zigbee=kTz_ZT_B_EU1, .to_zigbee_count=sizeof(kTz_ZT_B_EU1)/sizeof(kTz_ZT_B_EU1[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::moes
