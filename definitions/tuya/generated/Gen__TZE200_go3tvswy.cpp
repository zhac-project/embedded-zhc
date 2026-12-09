// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_go3tvswy).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_go3tvswy = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_98eb9cd313d8;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_go3tvswy{ kEntries__TZE200_go3tvswy, 3 };
constexpr FzConverter kFzDp__TZE200_go3tvswy{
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
    .user_config       = &kMap__TZE200_go3tvswy,
};
const FzConverter* const kFz__TZE200_go3tvswy[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_go3tvswy,
};
constexpr TzConverter kTzDp__TZE200_go3tvswy{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_go3tvswy,
};
const TzConverter* const kTz__TZE200_go3tvswy[] = { &kTzDp__TZE200_go3tvswy };
constexpr const char* kM__TZE200_go3tvswy[] = { "TS0601" };
constexpr const char* kN__TZE200_go3tvswy[] = { "_TZE200_go3tvswy" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_go3tvswy = ::zhc::shared_tables::kTbl_Expose_64e8f189f41e;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_go3tvswy{
    .zigbee_models=kM__TZE200_go3tvswy,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_go3tvswy,.manufacturer_names_count=1,
    .model="TS0601__TZE200_go3tvswy",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_go3tvswy,.exposes_count=sizeof(kAutoExposes__TZE200_go3tvswy)/sizeof(kAutoExposes__TZE200_go3tvswy[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_go3tvswy,
    .from_zigbee_count=sizeof(kFz__TZE200_go3tvswy)/sizeof(kFz__TZE200_go3tvswy[0]),
    .to_zigbee=kTz__TZE200_go3tvswy,
    .to_zigbee_count=sizeof(kTz__TZE200_go3tvswy)/sizeof(kTz__TZE200_go3tvswy[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
