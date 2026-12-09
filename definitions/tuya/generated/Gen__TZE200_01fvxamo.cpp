// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0201 / _TZE200_01fvxamo).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_01fvxamo = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_bc478df42ee3;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_01fvxamo{ kEntries__TZE200_01fvxamo, 2 };
constexpr FzConverter kFzDp__TZE200_01fvxamo{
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
    .user_config       = &kMap__TZE200_01fvxamo,
};
const FzConverter* const kFz__TZE200_01fvxamo[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_01fvxamo,
};
constexpr TzConverter kTzDp__TZE200_01fvxamo{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_01fvxamo,
};
const TzConverter* const kTz__TZE200_01fvxamo[] = { &kTzDp__TZE200_01fvxamo };
constexpr const char* kM__TZE200_01fvxamo[] = { "TS0201" };
constexpr const char* kN__TZE200_01fvxamo[] = { "_TZE200_01fvxamo" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_01fvxamo = ::zhc::shared_tables::kTbl_Expose_aee73110bd35;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_01fvxamo = ::zhc::shared_tables::kTbl_WhiteLabel_4c30fc2ff26a;
extern const PreparedDefinition kDefGen__TZE200_01fvxamo{
    .zigbee_models=kM__TZE200_01fvxamo,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_01fvxamo,.manufacturer_names_count=1,
    .model="TS0201__TZE200_01fvxamo",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_01fvxamo,.exposes_count=sizeof(kAutoExposes__TZE200_01fvxamo)/sizeof(kAutoExposes__TZE200_01fvxamo[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_01fvxamo, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_01fvxamo)/sizeof(kWhiteLabels_Gen_TZE200_01fvxamo[0]),
    .from_zigbee=kFz__TZE200_01fvxamo,
    .from_zigbee_count=sizeof(kFz__TZE200_01fvxamo)/sizeof(kFz__TZE200_01fvxamo[0]),
    .to_zigbee=kTz__TZE200_01fvxamo,
    .to_zigbee_count=sizeof(kTz__TZE200_01fvxamo)/sizeof(kTz__TZE200_01fvxamo[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
