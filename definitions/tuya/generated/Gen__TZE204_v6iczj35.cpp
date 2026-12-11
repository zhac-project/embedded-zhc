// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_v6iczj35).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_v6iczj35_fault_dp11 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_fault6;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_v6iczj35[] = {
    { 1, "gas", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 10, "preheat", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m lookup({none: 0, ... power_fault: 5}) with plain numbers (tuya.ts:5263): a value datapoint.
    ::zhc::tuya::dp::numeric_lookup(11, "fault", kEnum__TZE204_v6iczj35_fault_dp11, sizeof(kEnum__TZE204_v6iczj35_fault_dp11)/sizeof(kEnum__TZE204_v6iczj35_fault_dp11[0])),
    ::zhc::tuya::dp::lookup_twin(11, "fault", kEnum__TZE204_v6iczj35_fault_dp11, sizeof(kEnum__TZE204_v6iczj35_fault_dp11)/sizeof(kEnum__TZE204_v6iczj35_fault_dp11[0]), ::zhc::TuyaDpType::Enum),
    { 12, "lifecycle", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_v6iczj35{ kEntries__TZE204_v6iczj35, sizeof(kEntries__TZE204_v6iczj35)/sizeof(kEntries__TZE204_v6iczj35[0]) };
constexpr FzConverter kFzDp__TZE204_v6iczj35{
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
    .user_config       = &kMap__TZE204_v6iczj35,
};
const FzConverter* const kFz__TZE204_v6iczj35[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_v6iczj35,
};
constexpr TzConverter kTzDp__TZE204_v6iczj35{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_v6iczj35,
};
const TzConverter* const kTz__TZE204_v6iczj35[] = { &kTzDp__TZE204_v6iczj35 };
constexpr const char* kM__TZE204_v6iczj35[] = { "TS0601" };
constexpr const char* kN__TZE204_v6iczj35[] = { "_TZE204_v6iczj35" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_v6iczj35_2[] = {"none", "fault", "serious_fault", "sensor_fault", "probe_fault", "power_fault"};
constexpr Expose kAutoExposes__TZE204_v6iczj35[] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"preheat", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"fault", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_v6iczj35_2, 6},
    {"lifecycle", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_v6iczj35{
    .zigbee_models=kM__TZE204_v6iczj35,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_v6iczj35,.manufacturer_names_count=1,
    .model="TS0601__TZE204_v6iczj35",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_v6iczj35,.exposes_count=sizeof(kAutoExposes__TZE204_v6iczj35)/sizeof(kAutoExposes__TZE204_v6iczj35[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_v6iczj35,
    .from_zigbee_count=sizeof(kFz__TZE204_v6iczj35)/sizeof(kFz__TZE204_v6iczj35[0]),
    .to_zigbee=kTz__TZE204_v6iczj35,
    .to_zigbee_count=sizeof(kTz__TZE204_v6iczj35)/sizeof(kTz__TZE204_v6iczj35[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
