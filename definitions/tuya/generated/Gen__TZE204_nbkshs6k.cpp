// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_nbkshs6k).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_nbkshs6k_sensitivity_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_nbkshs6k_keep_time_dp10[] = {
    { 0, "30" },
    { 1, "60" },
    { 2, "120" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_nbkshs6k[] = {
    { 9, "sensitivity", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_nbkshs6k_sensitivity_dp9, sizeof(kEnum__TZE204_nbkshs6k_sensitivity_dp9)/sizeof(kEnum__TZE204_nbkshs6k_sensitivity_dp9[0]) },
    { 10, "keep_time", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_nbkshs6k_keep_time_dp10, sizeof(kEnum__TZE204_nbkshs6k_keep_time_dp10)/sizeof(kEnum__TZE204_nbkshs6k_keep_time_dp10[0]) },
    { 12, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::binary_inv(1, "presence"),   // z2m tuya.ts:23921 lookup({True: 0, False: 1}): wire 0 = present (Task 55)
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_nbkshs6k{ kEntries__TZE204_nbkshs6k, sizeof(kEntries__TZE204_nbkshs6k)/sizeof(kEntries__TZE204_nbkshs6k[0]) };
constexpr FzConverter kFzDp__TZE204_nbkshs6k{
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
    .user_config       = &kMap__TZE204_nbkshs6k,
};
const FzConverter* const kFz__TZE204_nbkshs6k[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_nbkshs6k,
};
constexpr TzConverter kTzDp__TZE204_nbkshs6k{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_nbkshs6k,
};
const TzConverter* const kTz__TZE204_nbkshs6k[] = { &kTzDp__TZE204_nbkshs6k };
constexpr const char* kM__TZE204_nbkshs6k[] = { "TS0601" };
constexpr const char* kN__TZE204_nbkshs6k[] = { "_TZE204_nbkshs6k" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_nbkshs6k_2[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE204_nbkshs6k_3[] = {"30", "60", "120"};
constexpr Expose kAutoExposes__TZE204_nbkshs6k[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_nbkshs6k_2, 3},
    {"keep_time", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_nbkshs6k_3, 3},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_nbkshs6k{
    .zigbee_models=kM__TZE204_nbkshs6k,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_nbkshs6k,.manufacturer_names_count=1,
    .model="ZY-M100-S_3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_nbkshs6k,.exposes_count=sizeof(kAutoExposes__TZE204_nbkshs6k)/sizeof(kAutoExposes__TZE204_nbkshs6k[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_nbkshs6k,
    .from_zigbee_count=sizeof(kFz__TZE204_nbkshs6k)/sizeof(kFz__TZE204_nbkshs6k[0]),
    .to_zigbee=kTz__TZE204_nbkshs6k,
    .to_zigbee_count=sizeof(kTz__TZE204_nbkshs6k)/sizeof(kTz__TZE204_nbkshs6k[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
