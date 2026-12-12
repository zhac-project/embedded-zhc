// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_nt4pquef).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_nt4pquef_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

// z2m SGS02Z tuya.ts:6692: DP2 illuminance_level lookup of plain numbers {"low-" 0, low 1, nor 2, high 3, "high+" 4} (a value row, its enum twin).
constexpr ::zhc::tuya::TuyaEnumEntry kIlluminanceLevel__TZE284_nt4pquef[] = { {0, "low-"}, {1, "low"}, {2, "nor"}, {3, "high"}, {4, "high+"} };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_nt4pquef[] = {
    ::zhc::tuya::dp::numeric_lookup(2, "illuminance_level", kIlluminanceLevel__TZE284_nt4pquef, 5),
    ::zhc::tuya::dp::lookup_twin(2, "illuminance_level", kIlluminanceLevel__TZE284_nt4pquef, 5, ::zhc::TuyaDpType::Enum),
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_nt4pquef_temperature_unit_dp9, sizeof(kEnum__TZE284_nt4pquef_temperature_unit_dp9)/sizeof(kEnum__TZE284_nt4pquef_temperature_unit_dp9[0]) },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_nt4pquef{ kEntries__TZE284_nt4pquef, sizeof(kEntries__TZE284_nt4pquef)/sizeof(kEntries__TZE284_nt4pquef[0]) };
constexpr FzConverter kFzDp__TZE284_nt4pquef{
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
    .user_config       = &kMap__TZE284_nt4pquef,
};
const FzConverter* const kFz__TZE284_nt4pquef[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_nt4pquef,
};
constexpr TzConverter kTzDp__TZE284_nt4pquef{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_nt4pquef,
};
const TzConverter* const kTz__TZE284_nt4pquef[] = { &kTzDp__TZE284_nt4pquef };
constexpr const char* kM__TZE284_nt4pquef[] = { "TS0601" };
constexpr const char* kN__TZE284_nt4pquef[] = { "_TZE284_nt4pquef" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_nt4pquef_2[] = {"celsius", "fahrenheit"};
constexpr const char* kAutoOpts__TZE284_nt4pquef_3[] = {"low-", "low", "nor", "high", "high+"};
constexpr Expose kAutoExposes__TZE284_nt4pquef[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_nt4pquef_2, 2},
    {"illuminance_level", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_nt4pquef_3, 5},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_nt4pquef{
    .zigbee_models=kM__TZE284_nt4pquef,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_nt4pquef,.manufacturer_names_count=1,
    .model="SGS02Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_nt4pquef,.exposes_count=sizeof(kAutoExposes__TZE284_nt4pquef)/sizeof(kAutoExposes__TZE284_nt4pquef[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_nt4pquef,
    .from_zigbee_count=sizeof(kFz__TZE284_nt4pquef)/sizeof(kFz__TZE284_nt4pquef[0]),
    .to_zigbee=kTz__TZE284_nt4pquef,
    .to_zigbee_count=sizeof(kTz__TZE284_nt4pquef)/sizeof(kTz__TZE284_nt4pquef[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
