// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_dvosyycn).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE204_dvosyycn = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_1449e09a4a9f;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_dvosyycn{ kEntries__TZE204_dvosyycn, 8 };
constexpr FzConverter kFzDp__TZE204_dvosyycn{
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
    .user_config       = &kMap__TZE204_dvosyycn,
};
const FzConverter* const kFz__TZE204_dvosyycn[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_dvosyycn,
};
constexpr TzConverter kTzDp__TZE204_dvosyycn{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_dvosyycn,
};
const TzConverter* const kTz__TZE204_dvosyycn[] = { &kTzDp__TZE204_dvosyycn };
constexpr const char* kM__TZE204_dvosyycn[] = { "TS0601" };
constexpr const char* kN__TZE204_dvosyycn[] = { "_TZE204_dvosyycn" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE204_dvosyycn = ::zhc::shared_tables::kTbl_Expose_73ff51300c34;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_dvosyycn = ::zhc::shared_tables::kTbl_WhiteLabel_f4c288b9455d;
extern const PreparedDefinition kDefGen__TZE204_dvosyycn{
    .zigbee_models=kM__TZE204_dvosyycn,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_dvosyycn,.manufacturer_names_count=1,
    .model="TS0601__TZE204_dvosyycn",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_dvosyycn,.exposes_count=sizeof(kAutoExposes__TZE204_dvosyycn)/sizeof(kAutoExposes__TZE204_dvosyycn[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_dvosyycn, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_dvosyycn)/sizeof(kWhiteLabels_Gen_TZE204_dvosyycn[0]),
    .from_zigbee=kFz__TZE204_dvosyycn,
    .from_zigbee_count=sizeof(kFz__TZE204_dvosyycn)/sizeof(kFz__TZE204_dvosyycn[0]),
    .to_zigbee=kTz__TZE204_dvosyycn,
    .to_zigbee_count=sizeof(kTz__TZE204_dvosyycn)/sizeof(kTz__TZE204_dvosyycn[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
