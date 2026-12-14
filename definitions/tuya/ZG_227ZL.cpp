// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-227ZL
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-227ZL).
// Tier 3: tuya ZG-227ZL — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen_ZG_227ZL.cpp: z2m v26.92.0 folded in the AOYAN AY201Z white-label. The
// manufacturerName _TZE200_y8wkaq6w was ALSO missing from the generated
// fingerprint list -- upstream has carried it; those units matched nothing.
// Otherwise a verbatim copy of the generated file.
//
// ALSO retires definitions/tuya/generated/Tuy_ZG_227ZL.cpp, a SECOND generated
// definition for the same device that carried an EMPTY datapoint map. Both were
// registered and both matched TS0601 + the same manufacturer names, so which one
// won a given device was arbitrary -- and half the time it was the one that
// decodes nothing. This file is the survivor: it has the real 6-datapoint map
// and the full manufacturer list. The stub's unique zigbeeModel "ZG-227Z" is
// carried over here so no coverage is lost.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_227ZL_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_227ZL[] = {
    { 1, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 2, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 9, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_227ZL_temperature_unit_dp9, sizeof(kEnum_Gen_ZG_227ZL_temperature_unit_dp9)/sizeof(kEnum_Gen_ZG_227ZL_temperature_unit_dp9[0]) },
    ::zhc::tuya::dp::lookup_twin(9, "temperature_unit", kEnum_Gen_ZG_227ZL_temperature_unit_dp9, sizeof(kEnum_Gen_ZG_227ZL_temperature_unit_dp9)/sizeof(kEnum_Gen_ZG_227ZL_temperature_unit_dp9[0]), ::zhc::TuyaDpType::Numeric),  // z2m temperatureUnit = lookup({celsius: 0, fahrenheit: 1}): a value datapoint too (Q4)
    { 23, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_227ZL{ kEntries_Gen_ZG_227ZL, sizeof(kEntries_Gen_ZG_227ZL)/sizeof(kEntries_Gen_ZG_227ZL[0]) };
constexpr FzConverter kFzDp_Gen_ZG_227ZL{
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
    .user_config       = &kMap_Gen_ZG_227ZL,
};
constexpr TzConverter kTzDp_Gen_ZG_227ZL{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_227ZL,
};
const TzConverter* const kTz_Gen_ZG_227ZL[] = { &kTzDp_Gen_ZG_227ZL };
const FzConverter* const kFzGen_ZG_227ZL[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionFlat,
    &kFzDp_Gen_ZG_227ZL,
};
constexpr const char* kModelsGen_ZG_227ZL[] = { "TS0601", "ZG-227ZL", "AY201Z", "ZG-227Z" };
constexpr const char* kManusGen_ZG_227ZL[] = { "_TZE200_3xfjp0ag", "_TZE200_a8sdabtg", "_TZE200_dikkika5", "_TZE200_ehhrv2e3", "_TZE200_lhqtjwax", "_TZE200_qoy0ekbd", "_TZE200_vs0skpuc", "_TZE200_znbl8dj5", "_TZE200_y8wkaq6w" };
}

// z2m hobeian.ts #ZG-227ZL exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_227ZL_temperature_unit[] = { "celsius", "fahrenheit" };
constexpr Expose kAutoExposes[] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kEnum_ZG_227ZL_temperature_unit, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---


constexpr WhiteLabel kWhiteLabelsGen_ZG_227ZL[] = {
    {"HOBEIAN","ZG-227Z"},
    {"KOJIMA","KOJIMA-THS-ZG-LCD"},
};
// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_ZG_227ZL[] = { {"ZG-227Z", nullptr}, {"ZG-227ZL", nullptr}, {"AY201Z", nullptr} };
extern const PreparedDefinition kDef_ZG_227ZL{
    .zigbee_models=kModelsGen_ZG_227ZL,.zigbee_models_count=sizeof(kModelsGen_ZG_227ZL)/sizeof(kModelsGen_ZG_227ZL[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_227ZL,
    .manufacturer_names_count=sizeof(kManusGen_ZG_227ZL)/sizeof(kManusGen_ZG_227ZL[0]),
    .model="ZG-227ZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabelsGen_ZG_227ZL,.white_labels_count=sizeof(kWhiteLabelsGen_ZG_227ZL)/sizeof(kWhiteLabelsGen_ZG_227ZL[0]),
    .from_zigbee=kFzGen_ZG_227ZL,.from_zigbee_count=sizeof(kFzGen_ZG_227ZL)/sizeof(kFzGen_ZG_227ZL[0]),
    .to_zigbee=kTz_Gen_ZG_227ZL,.to_zigbee_count=sizeof(kTz_Gen_ZG_227ZL)/sizeof(kTz_Gen_ZG_227ZL[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDef_ZG_227ZL, .fingerprints_count=sizeof(kAnyManu_kDef_ZG_227ZL)/sizeof(kAnyManu_kDef_ZG_227ZL[0]),
};

}
