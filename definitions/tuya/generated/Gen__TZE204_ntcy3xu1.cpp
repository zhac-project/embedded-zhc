// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_ntcy3xu1).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE204_ntcy3xu1 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_23a79d127b69;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ntcy3xu1{ kEntries__TZE204_ntcy3xu1, 3 };
constexpr FzConverter kFzDp__TZE204_ntcy3xu1{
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
    .user_config       = &kMap__TZE204_ntcy3xu1,
};
const FzConverter* const kFz__TZE204_ntcy3xu1[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ntcy3xu1,
};
constexpr TzConverter kTzDp__TZE204_ntcy3xu1{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ntcy3xu1,
};
const TzConverter* const kTz__TZE204_ntcy3xu1[] = { &kTzDp__TZE204_ntcy3xu1 };
constexpr const char* kM__TZE204_ntcy3xu1[] = { "TS0601" };
constexpr const char* kN__TZE204_ntcy3xu1[] = { "_TZE204_ntcy3xu1" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE204_ntcy3xu1 = ::zhc::shared_tables::kTbl_Expose_c89964829e4e;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_ntcy3xu1 = ::zhc::shared_tables::kTbl_WhiteLabel_7ffd8a1ba687;
extern const PreparedDefinition kDefGen__TZE204_ntcy3xu1{
    .zigbee_models=kM__TZE204_ntcy3xu1,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ntcy3xu1,.manufacturer_names_count=1,
    .model="TS0601__TZE204_ntcy3xu1",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_ntcy3xu1,.exposes_count=sizeof(kAutoExposes__TZE204_ntcy3xu1)/sizeof(kAutoExposes__TZE204_ntcy3xu1[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_ntcy3xu1, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_ntcy3xu1)/sizeof(kWhiteLabels_Gen_TZE204_ntcy3xu1[0]),
    .from_zigbee=kFz__TZE204_ntcy3xu1,
    .from_zigbee_count=sizeof(kFz__TZE204_ntcy3xu1)/sizeof(kFz__TZE204_ntcy3xu1[0]),
    .to_zigbee=kTz__TZE204_ntcy3xu1,
    .to_zigbee_count=sizeof(kTz__TZE204_ntcy3xu1)/sizeof(kTz__TZE204_ntcy3xu1[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
