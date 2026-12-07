// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_utkemkbs).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_utkemkbs_battery_state_dp3[] = {
    { 0, "low" },
    { 1, "medium" },
    { 2, "high" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_utkemkbs_temperature_unit_dp9[] = {
    { 0, "celsius" },
    { 1, "fahrenheit" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_utkemkbs[] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_utkemkbs_battery_state_dp3, sizeof(kEnum__TZE200_utkemkbs_battery_state_dp3)/sizeof(kEnum__TZE200_utkemkbs_battery_state_dp3[0]) },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_utkemkbs_temperature_unit_dp9, sizeof(kEnum__TZE200_utkemkbs_temperature_unit_dp9)/sizeof(kEnum__TZE200_utkemkbs_temperature_unit_dp9[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_utkemkbs{ kEntries__TZE200_utkemkbs, 4 };
constexpr FzConverter kFzDp__TZE200_utkemkbs{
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
    .user_config       = &kMap__TZE200_utkemkbs,
};
const FzConverter* const kFz__TZE200_utkemkbs[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_utkemkbs,
};
constexpr TzConverter kTzDp__TZE200_utkemkbs{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_utkemkbs,
};
const TzConverter* const kTz__TZE200_utkemkbs[] = { &kTzDp__TZE200_utkemkbs };
constexpr const char* kM__TZE200_utkemkbs[] = { "TS0601" };
constexpr const char* kN__TZE200_utkemkbs[] = { "_TZE200_utkemkbs" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_utkemkbs_2[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE200_utkemkbs_3[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE200_utkemkbs[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_utkemkbs_2, 3, ExposeCategory::Diagnostic},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_utkemkbs_3, 2},
};
// --- end auto-generated exposes ---
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TZE200_utkemkbs[] = {
    {"Tuya","ZTH01"},
    {"Tuya","SZTH02"},
    {"Tuya","ZTH02"},
    {"Tuya","ZTH05"},
    {"Tuya","ZTH08-E"},
    {"Tuya","ZTH08"},
};
extern const PreparedDefinition kDefGen__TZE200_utkemkbs{
    .zigbee_models=kM__TZE200_utkemkbs,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_utkemkbs,.manufacturer_names_count=1,
    .model="TS0601__TZE200_utkemkbs",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_utkemkbs,.exposes_count=sizeof(kAutoExposes__TZE200_utkemkbs)/sizeof(kAutoExposes__TZE200_utkemkbs[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_utkemkbs, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_utkemkbs)/sizeof(kWhiteLabels_Gen_TZE200_utkemkbs[0]),
    .from_zigbee=kFz__TZE200_utkemkbs,
    .from_zigbee_count=sizeof(kFz__TZE200_utkemkbs)/sizeof(kFz__TZE200_utkemkbs[0]),
    .to_zigbee=kTz__TZE200_utkemkbs,
    .to_zigbee_count=sizeof(kTz__TZE200_utkemkbs)/sizeof(kTz__TZE200_utkemkbs[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
