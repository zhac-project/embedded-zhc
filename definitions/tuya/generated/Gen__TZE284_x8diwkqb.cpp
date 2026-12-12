// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_x8diwkqb).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/energy_meter.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE284_x8diwkqb = ::zhc::tuya::kEnergySdm02v1GtRows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_x8diwkqb{ kEntries__TZE284_x8diwkqb, sizeof(kEntries__TZE284_x8diwkqb)/sizeof(kEntries__TZE284_x8diwkqb[0]) };
constexpr FzConverter kFzDp__TZE284_x8diwkqb{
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
    .user_config       = &kMap__TZE284_x8diwkqb,
};
const FzConverter* const kFz__TZE284_x8diwkqb[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_x8diwkqb,
};
constexpr TzConverter kTzDp__TZE284_x8diwkqb{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_x8diwkqb,
};
const TzConverter* const kTz__TZE284_x8diwkqb[] = { &kTzDp__TZE284_x8diwkqb };
constexpr const char* kM__TZE284_x8diwkqb[] = { "TS0601" };
constexpr const char* kN__TZE284_x8diwkqb[] = { "_TZE284_x8diwkqb" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE284_x8diwkqb = ::zhc::shared_tables::kTbl_Expose_6e9f75f51f11;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_x8diwkqb{
    .zigbee_models=kM__TZE284_x8diwkqb,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_x8diwkqb,.manufacturer_names_count=1,
    .model="SDM02V1-GT",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_x8diwkqb,.exposes_count=sizeof(kAutoExposes__TZE284_x8diwkqb)/sizeof(kAutoExposes__TZE284_x8diwkqb[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_x8diwkqb,
    .from_zigbee_count=sizeof(kFz__TZE284_x8diwkqb)/sizeof(kFz__TZE284_x8diwkqb[0]),
    .to_zigbee=kTz__TZE284_x8diwkqb,
    .to_zigbee_count=sizeof(kTz__TZE284_x8diwkqb)/sizeof(kTz__TZE284_x8diwkqb[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
