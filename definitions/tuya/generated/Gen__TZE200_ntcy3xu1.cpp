// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_ntcy3xu1).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_ntcy3xu1_battery_state_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_ntcy3xu1[] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 4, "tamper", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ntcy3xu1_battery_state_dp14, sizeof(kEnum__TZE200_ntcy3xu1_battery_state_dp14)/sizeof(kEnum__TZE200_ntcy3xu1_battery_state_dp14[0]) },
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", kEnum__TZE200_ntcy3xu1_battery_state_dp14, sizeof(kEnum__TZE200_ntcy3xu1_battery_state_dp14)/sizeof(kEnum__TZE200_ntcy3xu1_battery_state_dp14[0]), ::zhc::TuyaDpType::Numeric),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ntcy3xu1{ kEntries__TZE200_ntcy3xu1, 4 };
constexpr FzConverter kFzDp__TZE200_ntcy3xu1{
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
    .user_config       = &kMap__TZE200_ntcy3xu1,
};
const FzConverter* const kFz__TZE200_ntcy3xu1[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ntcy3xu1,
};
constexpr TzConverter kTzDp__TZE200_ntcy3xu1{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ntcy3xu1,
};
const TzConverter* const kTz__TZE200_ntcy3xu1[] = { &kTzDp__TZE200_ntcy3xu1 };
constexpr const char* kM__TZE200_ntcy3xu1[] = { "TS0601" };
constexpr const char* kN__TZE200_ntcy3xu1[] = { "_TZE200_ntcy3xu1" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_ntcy3xu1_2[] = {"low", "medium", "high"};
constexpr Expose kAutoExposes__TZE200_ntcy3xu1[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_ntcy3xu1_2, 3, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ntcy3xu1{
    .zigbee_models=kM__TZE200_ntcy3xu1,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ntcy3xu1,.manufacturer_names_count=1,
    .model="TS0601_smoke_6",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ntcy3xu1,.exposes_count=sizeof(kAutoExposes__TZE200_ntcy3xu1)/sizeof(kAutoExposes__TZE200_ntcy3xu1[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ntcy3xu1,
    .from_zigbee_count=sizeof(kFz__TZE200_ntcy3xu1)/sizeof(kFz__TZE200_ntcy3xu1[0]),
    .to_zigbee=kTz__TZE200_ntcy3xu1,
    .to_zigbee_count=sizeof(kTz__TZE200_ntcy3xu1)/sizeof(kTz__TZE200_ntcy3xu1[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
