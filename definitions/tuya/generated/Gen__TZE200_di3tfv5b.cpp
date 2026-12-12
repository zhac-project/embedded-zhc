// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_di3tfv5b).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_di3tfv5b = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_8df127576bf9;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_di3tfv5b{ kEntries__TZE200_di3tfv5b, 4 };
constexpr FzConverter kFzDp__TZE200_di3tfv5b{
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
    .user_config       = &kMap__TZE200_di3tfv5b,
};
const FzConverter* const kFz__TZE200_di3tfv5b[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_di3tfv5b,
};
constexpr TzConverter kTzDp__TZE200_di3tfv5b{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_di3tfv5b,
};
const TzConverter* const kTz__TZE200_di3tfv5b[] = { &kTzDp__TZE200_di3tfv5b };
constexpr const char* kM__TZE200_di3tfv5b[] = { "TS0601" };
constexpr const char* kN__TZE200_di3tfv5b[] = { "_TZE200_di3tfv5b", "_TZE200_aqnazj70" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_di3tfv5b = ::zhc::shared_tables::kTbl_Expose_a6fde0811e74;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE200_di3tfv5b = ::zhc::tuya::z2m_white_labels::kTS0601_switch_4_gang_1;
extern const PreparedDefinition kDefGen__TZE200_di3tfv5b{
    .zigbee_models=kM__TZE200_di3tfv5b,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_di3tfv5b,.manufacturer_names_count=sizeof(kN__TZE200_di3tfv5b)/sizeof(kN__TZE200_di3tfv5b[0]),
    .model="TS0601_switch_4_gang_1",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_di3tfv5b,.exposes_count=sizeof(kAutoExposes__TZE200_di3tfv5b)/sizeof(kAutoExposes__TZE200_di3tfv5b[0]),
    .white_labels=kWL_kDefGen__TZE200_di3tfv5b, .white_labels_count=sizeof(kWL_kDefGen__TZE200_di3tfv5b)/sizeof(kWL_kDefGen__TZE200_di3tfv5b[0]),
    .from_zigbee=kFz__TZE200_di3tfv5b,
    .from_zigbee_count=sizeof(kFz__TZE200_di3tfv5b)/sizeof(kFz__TZE200_di3tfv5b[0]),
    .to_zigbee=kTz__TZE200_di3tfv5b,
    .to_zigbee_count=sizeof(kTz__TZE200_di3tfv5b)/sizeof(kTz__TZE200_di3tfv5b[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
