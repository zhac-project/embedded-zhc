// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_dqolcpcp).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE204_dqolcpcp = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_63b66e7e831c;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_dqolcpcp{ kEntries__TZE204_dqolcpcp, 12 };
constexpr FzConverter kFzDp__TZE204_dqolcpcp{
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
    .user_config       = &kMap__TZE204_dqolcpcp,
};
const FzConverter* const kFz__TZE204_dqolcpcp[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_dqolcpcp,
};
constexpr TzConverter kTzDp__TZE204_dqolcpcp{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_dqolcpcp,
};
const TzConverter* const kTz__TZE204_dqolcpcp[] = { &kTzDp__TZE204_dqolcpcp };
constexpr const char* kM__TZE204_dqolcpcp[] = { "TS0601" };
constexpr const char* kN__TZE204_dqolcpcp[] = { "_TZE204_dqolcpcp" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE204_dqolcpcp = ::zhc::shared_tables::kTbl_Expose_031f254db867;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_dqolcpcp{
    .zigbee_models=kM__TZE204_dqolcpcp,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_dqolcpcp,.manufacturer_names_count=1,
    .model="TS0601__TZE204_dqolcpcp",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_dqolcpcp,.exposes_count=sizeof(kAutoExposes__TZE204_dqolcpcp)/sizeof(kAutoExposes__TZE204_dqolcpcp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_dqolcpcp,
    .from_zigbee_count=sizeof(kFz__TZE204_dqolcpcp)/sizeof(kFz__TZE204_dqolcpcp[0]),
    .to_zigbee=kTz__TZE204_dqolcpcp,
    .to_zigbee_count=sizeof(kTz__TZE204_dqolcpcp)/sizeof(kTz__TZE204_dqolcpcp[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
