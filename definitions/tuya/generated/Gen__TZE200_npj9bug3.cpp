// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #CS-201Z
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_npj9bug3).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_npj9bug3_temperature_unit_dp9[] = {
    { 0, "celsius" },
    { 1, "fahrenheit" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_npj9bug3[] = {
    { 106, "dry", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 109, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_npj9bug3_temperature_unit_dp9, sizeof(kEnum__TZE200_npj9bug3_temperature_unit_dp9)/sizeof(kEnum__TZE200_npj9bug3_temperature_unit_dp9[0]) },
    { 104, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 102, "soil_calibration", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 111, "temperature_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "soil_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 110, "soil_warning", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_npj9bug3{ kEntries__TZE200_npj9bug3, 12 };
constexpr FzConverter kFzDp__TZE200_npj9bug3{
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
    .user_config       = &kMap__TZE200_npj9bug3,
};
const FzConverter* const kFz__TZE200_npj9bug3[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_npj9bug3,
};
constexpr TzConverter kTzDp__TZE200_npj9bug3{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_npj9bug3,
};
const TzConverter* const kTz__TZE200_npj9bug3[] = { &kTzDp__TZE200_npj9bug3 };
constexpr const char* kM__TZE200_npj9bug3[] = { "TS0601" };
constexpr const char* kN__TZE200_npj9bug3[] = { "_TZE200_npj9bug3" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_npj9bug3_4[] = {"celsius", "fahrenheit"};
constexpr const char* kAutoOpts__TZE200_npj9bug3_12[] = {"identify"};
constexpr Expose kAutoExposes__TZE200_npj9bug3[] = {
    {"dry", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_npj9bug3_4, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -2, 2, 0},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"soil_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"temperature_sampling", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_sampling", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_warning", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"identify", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE200_npj9bug3_12, 1, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_npj9bug3{
    .zigbee_models=kM__TZE200_npj9bug3,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_npj9bug3,.manufacturer_names_count=1,
    .model="TS0601__TZE200_npj9bug3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_npj9bug3,.exposes_count=sizeof(kAutoExposes__TZE200_npj9bug3)/sizeof(kAutoExposes__TZE200_npj9bug3[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_npj9bug3,
    .from_zigbee_count=sizeof(kFz__TZE200_npj9bug3)/sizeof(kFz__TZE200_npj9bug3[0]),
    .to_zigbee=kTz__TZE200_npj9bug3,
    .to_zigbee_count=sizeof(kTz__TZE200_npj9bug3)/sizeof(kTz__TZE200_npj9bug3[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };

// z2m zigbeeModel ids match whatever the manufacturer: an ungated twin with the same behaviour.
constexpr const char* kModels_Gen__TZE200_npj9bug3_model[] = { "ZG-303Z", "AY-303Z", "AY-302Z" };
extern const PreparedDefinition kDefGen__TZE200_npj9bug3_model{
    .zigbee_models=kModels_Gen__TZE200_npj9bug3_model,.zigbee_models_count=sizeof(kModels_Gen__TZE200_npj9bug3_model)/sizeof(kModels_Gen__TZE200_npj9bug3_model[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0601__TZE200_npj9bug3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_npj9bug3,.exposes_count=sizeof(kAutoExposes__TZE200_npj9bug3)/sizeof(kAutoExposes__TZE200_npj9bug3[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_npj9bug3,
    .from_zigbee_count=sizeof(kFz__TZE200_npj9bug3)/sizeof(kFz__TZE200_npj9bug3[0]),
    .to_zigbee=kTz__TZE200_npj9bug3,
    .to_zigbee_count=sizeof(kTz__TZE200_npj9bug3)/sizeof(kTz__TZE200_npj9bug3[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
