// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_ac0fhfiq).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/energy_meter.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE284_ac0fhfiq = ::zhc::tuya::kEnergyBidirectionalRows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_ac0fhfiq{ kEntries__TZE284_ac0fhfiq, sizeof(kEntries__TZE284_ac0fhfiq)/sizeof(kEntries__TZE284_ac0fhfiq[0]) };
constexpr FzConverter kFzDp__TZE284_ac0fhfiq{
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
    .user_config       = &kMap__TZE284_ac0fhfiq,
};
const FzConverter* const kFz__TZE284_ac0fhfiq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_ac0fhfiq,
};
constexpr TzConverter kTzDp__TZE284_ac0fhfiq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_ac0fhfiq,
};
const TzConverter* const kTz__TZE284_ac0fhfiq[] = { &kTzDp__TZE284_ac0fhfiq };
constexpr const char* kM__TZE284_ac0fhfiq[] = { "TS0601" };
constexpr const char* kN__TZE284_ac0fhfiq[] = { "_TZE284_ac0fhfiq" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_ac0fhfiq_5[] = {"consuming", "producing"};
constexpr Expose kAutoExposes__TZE284_ac0fhfiq[] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_flow", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_ac0fhfiq_5, 2},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_ac0fhfiq{
    .zigbee_models=kM__TZE284_ac0fhfiq,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_ac0fhfiq,.manufacturer_names_count=1,
    .model="TS0601_bidirectional_energy meter",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_ac0fhfiq,.exposes_count=sizeof(kAutoExposes__TZE284_ac0fhfiq)/sizeof(kAutoExposes__TZE284_ac0fhfiq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_ac0fhfiq,
    .from_zigbee_count=sizeof(kFz__TZE284_ac0fhfiq)/sizeof(kFz__TZE284_ac0fhfiq[0]),
    .to_zigbee=kTz__TZE284_ac0fhfiq,
    .to_zigbee_count=sizeof(kTz__TZE284_ac0fhfiq)/sizeof(kTz__TZE284_ac0fhfiq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
