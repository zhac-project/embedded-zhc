// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-204ZH
// Tier 3: tuya ZG-204ZH — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen_ZG_204ZH.cpp — z2m parity v26.92.0.
// Upstream folded an AOYAN white-label into this definition; without the
// added fingerprint those units are not recognised at all. Otherwise a
// verbatim copy of the generated file.
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-204ZH).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_204ZH_temperature_unit_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
static constexpr const auto& kEnum_Gen_ZG_204ZH_motion_detection_mode_dp112 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b35b1292fc0d;
static constexpr const auto& kEnum_Gen_ZG_204ZH_motion_state_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a65bb361b28c;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_204ZH[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "static_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "static_detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 108, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZH_temperature_unit_dp109, sizeof(kEnum_Gen_ZG_204ZH_temperature_unit_dp109)/sizeof(kEnum_Gen_ZG_204ZH_temperature_unit_dp109[0]) },
    ::zhc::tuya::dp::lookup_twin(109, "temperature_unit", kEnum_Gen_ZG_204ZH_temperature_unit_dp109, sizeof(kEnum_Gen_ZG_204ZH_temperature_unit_dp109)/sizeof(kEnum_Gen_ZG_204ZH_temperature_unit_dp109[0]), ::zhc::TuyaDpType::Numeric),  // z2m temperatureUnit = lookup({celsius: 0, fahrenheit: 1}): a value datapoint too (Q4)
    { 105, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "illuminance_interval", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "motion_detection_mode", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZH_motion_detection_mode_dp112, sizeof(kEnum_Gen_ZG_204ZH_motion_detection_mode_dp112)/sizeof(kEnum_Gen_ZG_204ZH_motion_detection_mode_dp112[0]) },
    { 103, "motion_state", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZH_motion_state_dp103, sizeof(kEnum_Gen_ZG_204ZH_motion_state_dp103)/sizeof(kEnum_Gen_ZG_204ZH_motion_state_dp103[0]) },
    { 123, "motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_204ZH{ kEntries_Gen_ZG_204ZH, sizeof(kEntries_Gen_ZG_204ZH)/sizeof(kEntries_Gen_ZG_204ZH[0]) };
constexpr FzConverter kFzDp_Gen_ZG_204ZH{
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
    .user_config       = &kMap_Gen_ZG_204ZH,
};
constexpr TzConverter kTzDp_Gen_ZG_204ZH{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_204ZH,
};
const TzConverter* const kTz_Gen_ZG_204ZH[] = { &kTzDp_Gen_ZG_204ZH };
const FzConverter* const kFzGen_ZG_204ZH[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionFlat,
    &kFzDp_Gen_ZG_204ZH,
};
constexpr const char* kModelsGen_ZG_204ZH[] = { "TS0601", "ZG-204ZH" , "AY208Z" };
constexpr const char* kManusGen_ZG_204ZH[] = { "_TZE200_hdih4foa", "_TZE200_vuqzj1ej" , "AOYAN" };
}

// z2m hobeian.ts #ZG-204ZH exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_204ZH_motion_state[] = { "none", "large", "small", "static" };
constexpr const char* kEnum_ZG_204ZH_temperature_unit[] = { "celsius", "fahrenheit" };
constexpr const char* kEnum_ZG_204ZH_motion_detection_mode[] = { "pir_and_radar", "pir_or_radar", "only_radar" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"motion_state", ExposeType::Enum, Access::State, nullptr, "Motion state", kEnum_ZG_204ZH_motion_state, 4},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kEnum_ZG_204ZH_temperature_unit, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", "Motion keep time", nullptr, 0, ExposeCategory::State, 0, 28800, 1},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator mode", nullptr, 0},
    {"illuminance_interval", ExposeType::Numeric, Access::StateSet, "minutes", "Light sensing sampling(refresh and update only while active)", nullptr, 0, ExposeCategory::State, 1, 720, 1},
    {"static_detection_distance", ExposeType::Numeric, Access::StateSet, "m", "Static detection distance", nullptr, 0, ExposeCategory::State, 0, 500, 1, 2},
    {"static_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Static detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"motion_detection_mode", ExposeType::Enum, Access::StateSet, nullptr, "Motion detection mode", kEnum_ZG_204ZH_motion_detection_mode, 3},
    {"motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Radar Motion detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_ZG_204ZH[] = { {"ZG-204ZH", nullptr}, {"AY208Z", nullptr} };
extern const PreparedDefinition kDef_ZG_204ZH{
    .zigbee_models=kModelsGen_ZG_204ZH,.zigbee_models_count=sizeof(kModelsGen_ZG_204ZH)/sizeof(kModelsGen_ZG_204ZH[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_204ZH,
    .manufacturer_names_count=sizeof(kManusGen_ZG_204ZH)/sizeof(kManusGen_ZG_204ZH[0]),
    .model="ZG-204ZH",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_204ZH,.from_zigbee_count=sizeof(kFzGen_ZG_204ZH)/sizeof(kFzGen_ZG_204ZH[0]),
    .to_zigbee=kTz_Gen_ZG_204ZH,.to_zigbee_count=sizeof(kTz_Gen_ZG_204ZH)/sizeof(kTz_Gen_ZG_204ZH[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDef_ZG_204ZH, .fingerprints_count=sizeof(kAnyManu_kDef_ZG_204ZH)/sizeof(kAnyManu_kDef_ZG_204ZH[0]),
};

}
