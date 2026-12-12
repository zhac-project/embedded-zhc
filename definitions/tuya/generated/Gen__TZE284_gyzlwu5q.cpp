// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_gyzlwu5q).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m tuya.ts:28622 `[9, "self_test", lookup({checking: 0, check_success: 1, check_failure: 2})]`: plain-number lookup (Task 54, twin rule of Task 16).
constexpr ::zhc::tuya::TuyaEnumEntry kSelfTest__TZE284_gyzlwu5q[] = { {0, "checking"}, {1, "check_success"}, {2, "check_failure"} };
static constexpr const auto& kEnum__TZE284_gyzlwu5q_battery_state_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_gyzlwu5q[] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_gyzlwu5q_battery_state_dp14, sizeof(kEnum__TZE284_gyzlwu5q_battery_state_dp14)/sizeof(kEnum__TZE284_gyzlwu5q_battery_state_dp14[0]) },
    // z2m valueConverter.batteryState is a plain-number lookup (tuya.ts:28623): a value datapoint reads too.
    ::zhc::tuya::dp::lookup_twin(14, "battery_state", kEnum__TZE284_gyzlwu5q_battery_state_dp14, sizeof(kEnum__TZE284_gyzlwu5q_battery_state_dp14)/sizeof(kEnum__TZE284_gyzlwu5q_battery_state_dp14[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::numeric_lookup(9, "self_test", kSelfTest__TZE284_gyzlwu5q, sizeof(kSelfTest__TZE284_gyzlwu5q)/sizeof(kSelfTest__TZE284_gyzlwu5q[0])),
    ::zhc::tuya::dp::lookup_twin(9, "self_test", kSelfTest__TZE284_gyzlwu5q, sizeof(kSelfTest__TZE284_gyzlwu5q)/sizeof(kSelfTest__TZE284_gyzlwu5q[0]), ::zhc::TuyaDpType::Enum),
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 23, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "version", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_gyzlwu5q{ kEntries__TZE284_gyzlwu5q, sizeof(kEntries__TZE284_gyzlwu5q)/sizeof(kEntries__TZE284_gyzlwu5q[0]) };
constexpr FzConverter kFzDp__TZE284_gyzlwu5q{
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
    .user_config       = &kMap__TZE284_gyzlwu5q,
};
const FzConverter* const kFz__TZE284_gyzlwu5q[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_gyzlwu5q,
};
constexpr TzConverter kTzDp__TZE284_gyzlwu5q{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_gyzlwu5q,
};
const TzConverter* const kTz__TZE284_gyzlwu5q[] = { &kTzDp__TZE284_gyzlwu5q };
constexpr const char* kM__TZE284_gyzlwu5q[] = { "TS0601" };
constexpr const char* kN__TZE284_gyzlwu5q[] = { "_TZE284_gyzlwu5q" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_gyzlwu5q_3[] = {"low", "medium", "high"};
// The words the converter publishes (z2m's own expose lists "Checking" / "Check success" / "Check failure", which its converter never sends).
constexpr const char* kAutoOpts__TZE284_gyzlwu5q_4[] = {"checking", "check_success", "check_failure"};
constexpr const char* kAutoOpts__TZE284_gyzlwu5q_5[] = {"ON"};
constexpr Expose kAutoExposes__TZE284_gyzlwu5q[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_gyzlwu5q_3, 3, ExposeCategory::Diagnostic},
    {"self_test", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_gyzlwu5q_4, 3},
    {"silence", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_gyzlwu5q_5, 1},
    {"version", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_gyzlwu5q{
    .zigbee_models=kM__TZE284_gyzlwu5q,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_gyzlwu5q,.manufacturer_names_count=1,
    .model="228WZH",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_gyzlwu5q,.exposes_count=sizeof(kAutoExposes__TZE284_gyzlwu5q)/sizeof(kAutoExposes__TZE284_gyzlwu5q[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_gyzlwu5q,
    .from_zigbee_count=sizeof(kFz__TZE284_gyzlwu5q)/sizeof(kFz__TZE284_gyzlwu5q[0]),
    .to_zigbee=kTz__TZE284_gyzlwu5q,
    .to_zigbee_count=sizeof(kTz__TZE284_gyzlwu5q)/sizeof(kTz__TZE284_gyzlwu5q[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
