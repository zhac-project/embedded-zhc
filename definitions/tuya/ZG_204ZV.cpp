// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-204ZV
// Tier 3: HOBEIAN ZG-204ZV mmWave motion detector — z2m parity v26.95.0.
// GRADUATED from definitions/tuya/generated/Gen_ZG_204ZV.cpp: z2m v26.94.0 folded in the AOYAN AY204T white-label. NOTE the manufacturer
// name has TWO TRAILING SPACES -- the same padded-Basic-string quirk as AY-204Z;
// it must be matched verbatim.
// Otherwise a verbatim copy of the generated file, plus z2m's exposes and the DP104/DP105 scales (owner report 2026-12-14).
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-204ZV).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_204ZV_temperature_unit_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_204ZV[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 2, "motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZV_temperature_unit_dp109, sizeof(kEnum_Gen_ZG_204ZV_temperature_unit_dp109)/sizeof(kEnum_Gen_ZG_204ZV_temperature_unit_dp109[0]) },
    ::zhc::tuya::dp::lookup_twin(109, "temperature_unit", kEnum_Gen_ZG_204ZV_temperature_unit_dp109, sizeof(kEnum_Gen_ZG_204ZV_temperature_unit_dp109)/sizeof(kEnum_Gen_ZG_204ZV_temperature_unit_dp109[0]), ::zhc::TuyaDpType::Numeric),
    { 105, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "illuminance_interval", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_204ZV{ kEntries_Gen_ZG_204ZV, sizeof(kEntries_Gen_ZG_204ZV)/sizeof(kEntries_Gen_ZG_204ZV[0]) };
constexpr FzConverter kFzDp_Gen_ZG_204ZV{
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
    .user_config       = &kMap_Gen_ZG_204ZV,
};
constexpr TzConverter kTzDp_Gen_ZG_204ZV{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_204ZV,
};
const TzConverter* const kTz_Gen_ZG_204ZV[] = { &kTzDp_Gen_ZG_204ZV };
const FzConverter* const kFzGen_ZG_204ZV[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionFlat,
    &kFzDp_Gen_ZG_204ZV,
};
// TS0202 + _TZD200_vfh3tuo1: HYSYIOT HS204ZV (R10 R013); no other def lists that manu.
constexpr const char* kModelsGen_ZG_204ZV[] = { "TS0601", "ZG-204ZV", "AY204T", "TS0202" };
constexpr const char* kManusGen_ZG_204ZV[] = { "_TZE200_grgol3xp", "_TZE200_rhgsbacq", "_TZE200_uli8wasj", "AOYAN  ", "_TZD200_vfh3tuo1" };
constexpr WhiteLabel kWL_ZG_204ZV[] = { {"HYSYIOT", "HS204ZV"} };
}

// z2m hobeian.ts #ZG-204ZV exposes (the shared table here listed only `action`, so the hub showed every DP read-only).
constexpr const char* kTempUnits[] = { "celsius", "fahrenheit" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kTempUnits, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", "Motion keep time", nullptr, 0, ExposeCategory::State, 0, 28800, 1},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator mode", nullptr, 0},
    {"illuminance_interval", ExposeType::Numeric, Access::StateSet, "minutes", "Light sensing sampling(refresh and update only while active)", nullptr, 0, ExposeCategory::State, 1, 720, 1},
    {"motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "The larger the value, the more sensitive it is (refresh and update only while active)", nullptr, 0, ExposeCategory::State, 0, 19, 1},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_ZG_204ZV[] = { {"ZG-204ZV", nullptr}, {"HS204ZV", nullptr}, {"AY204T", nullptr} };
extern const PreparedDefinition kDef_ZG_204ZV{
    .zigbee_models=kModelsGen_ZG_204ZV,.zigbee_models_count=sizeof(kModelsGen_ZG_204ZV)/sizeof(kModelsGen_ZG_204ZV[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_204ZV,
    .manufacturer_names_count=sizeof(kManusGen_ZG_204ZV)/sizeof(kManusGen_ZG_204ZV[0]),
    .model="ZG-204ZV",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWL_ZG_204ZV,.white_labels_count=1,
    .from_zigbee=kFzGen_ZG_204ZV,.from_zigbee_count=sizeof(kFzGen_ZG_204ZV)/sizeof(kFzGen_ZG_204ZV[0]),
    .to_zigbee=kTz_Gen_ZG_204ZV,.to_zigbee_count=sizeof(kTz_Gen_ZG_204ZV)/sizeof(kTz_Gen_ZG_204ZV[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDef_ZG_204ZV, .fingerprints_count=sizeof(kAnyManu_kDef_ZG_204ZV)/sizeof(kAnyManu_kDef_ZG_204ZV[0]),
};

}
