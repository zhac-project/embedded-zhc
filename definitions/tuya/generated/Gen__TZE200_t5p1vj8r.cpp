// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_smoke_4
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_t5p1vj8r).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_t5p1vj8r_battery_state_dp14[] = {
    { 0, "low" },
    { 1, "medium" },
    { 2, "high" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_t5p1vj8r[] = {
    { 1, "smoke", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_t5p1vj8r_battery_state_dp14, sizeof(kEnum__TZE200_t5p1vj8r_battery_state_dp14)/sizeof(kEnum__TZE200_t5p1vj8r_battery_state_dp14[0]) },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_t5p1vj8r{ kEntries__TZE200_t5p1vj8r, 3 };
constexpr FzConverter kFzDp__TZE200_t5p1vj8r{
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
    .user_config       = &kMap__TZE200_t5p1vj8r,
};
const FzConverter* const kFz__TZE200_t5p1vj8r[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_t5p1vj8r,
};
constexpr TzConverter kTzDp__TZE200_t5p1vj8r{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_t5p1vj8r,
};
const TzConverter* const kTz__TZE200_t5p1vj8r[] = { &kTzDp__TZE200_t5p1vj8r };
constexpr const char* kM__TZE200_t5p1vj8r[] = { "TS0601" };
constexpr const char* kN__TZE200_t5p1vj8r[] = { "_TZE200_t5p1vj8r" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_t5p1vj8r_2[] = {"low", "medium", "high"};
constexpr Expose kAutoExposes__TZE200_t5p1vj8r[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_t5p1vj8r_2, 3, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_t5p1vj8r{
    .zigbee_models=kM__TZE200_t5p1vj8r,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_t5p1vj8r,.manufacturer_names_count=1,
    .model="TS0601__TZE200_t5p1vj8r",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_t5p1vj8r,.exposes_count=sizeof(kAutoExposes__TZE200_t5p1vj8r)/sizeof(kAutoExposes__TZE200_t5p1vj8r[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_t5p1vj8r,
    .from_zigbee_count=sizeof(kFz__TZE200_t5p1vj8r)/sizeof(kFz__TZE200_t5p1vj8r[0]),
    .to_zigbee=kTz__TZE200_t5p1vj8r,
    .to_zigbee_count=sizeof(kTz__TZE200_t5p1vj8r)/sizeof(kTz__TZE200_t5p1vj8r[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };

// z2m zigbeeModel ids match whatever the manufacturer: an ungated twin with the same behaviour.
constexpr const char* kModels_Gen__TZE200_t5p1vj8r_model[] = { "5p1vj8r" };
extern const PreparedDefinition kDefGen__TZE200_t5p1vj8r_model{
    .zigbee_models=kModels_Gen__TZE200_t5p1vj8r_model,.zigbee_models_count=sizeof(kModels_Gen__TZE200_t5p1vj8r_model)/sizeof(kModels_Gen__TZE200_t5p1vj8r_model[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0601__TZE200_t5p1vj8r",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_t5p1vj8r,.exposes_count=sizeof(kAutoExposes__TZE200_t5p1vj8r)/sizeof(kAutoExposes__TZE200_t5p1vj8r[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_t5p1vj8r,
    .from_zigbee_count=sizeof(kFz__TZE200_t5p1vj8r)/sizeof(kFz__TZE200_t5p1vj8r[0]),
    .to_zigbee=kTz__TZE200_t5p1vj8r,
    .to_zigbee_count=sizeof(kTz__TZE200_t5p1vj8r)/sizeof(kTz__TZE200_t5p1vj8r[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
