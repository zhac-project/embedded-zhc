// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #ZS-300Z
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_k7p2q5d9).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_k7p2q5d9_battery_state_dp14[] = {
    { 0, "low" },
    { 1, "middle" },
    { 2, "high" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_k7p2q5d9_water_warning_dp111[] = {
    { 0, "none" },
    { 1, "alarm" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_k7p2q5d9[] = {
    { 3, "soil_moisture", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 5, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_k7p2q5d9_battery_state_dp14, sizeof(kEnum__TZE284_k7p2q5d9_battery_state_dp14)/sizeof(kEnum__TZE284_k7p2q5d9_battery_state_dp14[0]) },
    { 103, "soil_sampling", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "soil_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    { 105, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    { 106, "illuminance_calibration", ::zhc::TuyaDpType::Numeric, -10, nullptr, 0, 0 },
    { 107, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
    // DP110 is asymmetric (v26.125.0): the device reports the warning state, a
    // write sets the threshold. Decode-only row first, write-only row second.
    { 110, "soil_moisture_warning", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "soil_moisture_warning_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::tuya_dp_expand_ignore, nullptr },
    { 111, "water_warning", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_k7p2q5d9_water_warning_dp111, sizeof(kEnum__TZE284_k7p2q5d9_water_warning_dp111)/sizeof(kEnum__TZE284_k7p2q5d9_water_warning_dp111[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_k7p2q5d9{ kEntries__TZE284_k7p2q5d9, sizeof(kEntries__TZE284_k7p2q5d9)/sizeof(kEntries__TZE284_k7p2q5d9[0]) };
constexpr FzConverter kFzDp__TZE284_k7p2q5d9{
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
    .user_config       = &kMap__TZE284_k7p2q5d9,
};
const FzConverter* const kFz__TZE284_k7p2q5d9[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_k7p2q5d9,
};
constexpr TzConverter kTzDp__TZE284_k7p2q5d9{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_k7p2q5d9,
};
const TzConverter* const kTz__TZE284_k7p2q5d9[] = { &kTzDp__TZE284_k7p2q5d9 };
constexpr const char* kM__TZE284_k7p2q5d9[] = { "TS0601" };
constexpr const char* kN__TZE284_k7p2q5d9[] = { "_TZE284_k7p2q5d9" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_k7p2q5d9_0[] = {"none", "alarm"};
constexpr const char* kAutoOpts__TZE284_k7p2q5d9_1[] = {"low", "middle", "high"};
constexpr Expose kAutoExposes__TZE284_k7p2q5d9[] = {
    {"water_warning", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_k7p2q5d9_0, 2},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_k7p2q5d9_1, 3, ExposeCategory::Diagnostic},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"soil_sampling", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"illuminance_calibration", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -2, 2, 0},
    {"soil_moisture_warning", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"soil_moisture_warning_threshold", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config, 0, 100, 1},
};
// --- end auto-generated exposes ---
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TZE284_k7p2q5d9[] = {
    {"Arteco","ZS-302Z"},
};
extern const PreparedDefinition kDefGen__TZE284_k7p2q5d9{
    .zigbee_models=kM__TZE284_k7p2q5d9,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_k7p2q5d9,.manufacturer_names_count=1,
    .model="TS0601__TZE284_k7p2q5d9",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_k7p2q5d9,.exposes_count=sizeof(kAutoExposes__TZE284_k7p2q5d9)/sizeof(kAutoExposes__TZE284_k7p2q5d9[0]),
    .white_labels=kWhiteLabels_Gen_TZE284_k7p2q5d9, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE284_k7p2q5d9)/sizeof(kWhiteLabels_Gen_TZE284_k7p2q5d9[0]),
    .from_zigbee=kFz__TZE284_k7p2q5d9,
    .from_zigbee_count=sizeof(kFz__TZE284_k7p2q5d9)/sizeof(kFz__TZE284_k7p2q5d9[0]),
    .to_zigbee=kTz__TZE284_k7p2q5d9,
    .to_zigbee_count=sizeof(kTz__TZE284_k7p2q5d9)/sizeof(kTz__TZE284_k7p2q5d9[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };

// z2m zigbeeModel ids match whatever the manufacturer: an ungated twin with the same behaviour.
constexpr const char* kModels_Gen__TZE284_k7p2q5d9_model[] = { "ZS-304Z" };
extern const PreparedDefinition kDefGen__TZE284_k7p2q5d9_model{
    .zigbee_models=kModels_Gen__TZE284_k7p2q5d9_model,.zigbee_models_count=sizeof(kModels_Gen__TZE284_k7p2q5d9_model)/sizeof(kModels_Gen__TZE284_k7p2q5d9_model[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0601__TZE284_k7p2q5d9",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_k7p2q5d9,.exposes_count=sizeof(kAutoExposes__TZE284_k7p2q5d9)/sizeof(kAutoExposes__TZE284_k7p2q5d9[0]),
    .white_labels=kWhiteLabels_Gen_TZE284_k7p2q5d9, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE284_k7p2q5d9)/sizeof(kWhiteLabels_Gen_TZE284_k7p2q5d9[0]),
    .from_zigbee=kFz__TZE284_k7p2q5d9,
    .from_zigbee_count=sizeof(kFz__TZE284_k7p2q5d9)/sizeof(kFz__TZE284_k7p2q5d9[0]),
    .to_zigbee=kTz__TZE284_k7p2q5d9,
    .to_zigbee_count=sizeof(kTz__TZE284_k7p2q5d9)/sizeof(kTz__TZE284_k7p2q5d9[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
