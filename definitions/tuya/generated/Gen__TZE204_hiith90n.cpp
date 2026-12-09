// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_hiith90n).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_hiith90n[] = {
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_hiith90n{ kEntries__TZE204_hiith90n, 1 };
constexpr FzConverter kFzDp__TZE204_hiith90n{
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
    .user_config       = &kMap__TZE204_hiith90n,
};
const FzConverter* const kFz__TZE204_hiith90n[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_hiith90n,
};
constexpr TzConverter kTzDp__TZE204_hiith90n{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_hiith90n,
};
const TzConverter* const kTz__TZE204_hiith90n[] = { &kTzDp__TZE204_hiith90n };
constexpr const char* kM__TZE204_hiith90n[] = { "TS0601" };
constexpr const char* kN__TZE204_hiith90n[] = { "_TZE204_hiith90n" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE204_hiith90n = ::zhc::shared_tables::kTbl_Expose_f987070a55c7;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_hiith90n{
    .zigbee_models=kM__TZE204_hiith90n,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_hiith90n,.manufacturer_names_count=1,
    .model="TS0601__TZE204_hiith90n",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_hiith90n,.exposes_count=sizeof(kAutoExposes__TZE204_hiith90n)/sizeof(kAutoExposes__TZE204_hiith90n[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_hiith90n,
    .from_zigbee_count=sizeof(kFz__TZE204_hiith90n)/sizeof(kFz__TZE204_hiith90n[0]),
    .to_zigbee=kTz__TZE204_hiith90n,
    .to_zigbee_count=sizeof(kTz__TZE204_hiith90n)/sizeof(kTz__TZE204_hiith90n[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
