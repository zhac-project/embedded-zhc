// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-204ZM
// Tier 3: tuya ZG-204ZM — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen_ZG_204ZM.cpp — z2m parity v26.92.0.
// Upstream folded an AOYAN white-label into this definition; without the
// added fingerprint those units are not recognised at all. Otherwise a
// verbatim copy of the generated file.
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-204ZM).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_204ZM_motion_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a65bb361b28c;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_204ZM_motion_detection_mode_dp122[] = {
    { 0, "only_pir" },
    { 1, "pir_and_radar" },
    { 2, "only_radar" },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_204ZM[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "static_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "static_detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "motion_state", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZM_motion_state_dp101, sizeof(kEnum_Gen_ZG_204ZM_motion_state_dp101)/sizeof(kEnum_Gen_ZG_204ZM_motion_state_dp101[0]) },
    { 102, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 121, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 122, "motion_detection_mode", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_204ZM_motion_detection_mode_dp122, sizeof(kEnum_Gen_ZG_204ZM_motion_detection_mode_dp122)/sizeof(kEnum_Gen_ZG_204ZM_motion_detection_mode_dp122[0]) },
    { 123, "motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_204ZM{ kEntries_Gen_ZG_204ZM, sizeof(kEntries_Gen_ZG_204ZM)/sizeof(kEntries_Gen_ZG_204ZM[0]) };
constexpr FzConverter kFzDp_Gen_ZG_204ZM{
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
    .user_config       = &kMap_Gen_ZG_204ZM,
};
constexpr TzConverter kTzDp_Gen_ZG_204ZM{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_204ZM,
};
const TzConverter* const kTz_Gen_ZG_204ZM[] = { &kTzDp_Gen_ZG_204ZM };
const FzConverter* const kFzGen_ZG_204ZM[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionFlat,
    &kFzDp_Gen_ZG_204ZM,
};
constexpr const char* kModelsGen_ZG_204ZM[] = { "TS0601", "ZG-204ZM" , "AY205Z" };
constexpr const char* kManusGen_ZG_204ZM[] = { "_TZE200_2aaelwxk", "_TZE200_kb5noeto", "_TZE200_tyffvoij", "_TZE200_yflzeeqj" , "AOYAN" };
}

// z2m hobeian.ts #ZG-204ZM exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_204ZM_motion_state[] = { "none", "large", "small", "static" };
constexpr const char* kEnum_ZG_204ZM_motion_detection_mode[] = { "only_pir", "pir_and_radar", "only_radar" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"motion_state", ExposeType::Enum, Access::State, nullptr, "Motion state", kEnum_ZG_204ZM_motion_state, 4},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", "Presence keep time", nullptr, 0, ExposeCategory::State, 0, 28800, 1},
    {"static_detection_distance", ExposeType::Numeric, Access::StateSet, "m", "Static detection distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"static_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Static detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator mode", nullptr, 0},
    {"motion_detection_mode", ExposeType::Enum, Access::StateSet, nullptr, "Motion detection mode (Firmware version>=0122052017)", kEnum_ZG_204ZM_motion_detection_mode, 3},
    {"motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Motion detection sensitivity (Firmware version>=0122052017)", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_ZG_204ZM[] = { {"ZG-204ZM", nullptr}, {"AY205Z", nullptr} };
extern const PreparedDefinition kDef_ZG_204ZM{
    .zigbee_models=kModelsGen_ZG_204ZM,.zigbee_models_count=sizeof(kModelsGen_ZG_204ZM)/sizeof(kModelsGen_ZG_204ZM[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_204ZM,
    .manufacturer_names_count=sizeof(kManusGen_ZG_204ZM)/sizeof(kManusGen_ZG_204ZM[0]),
    .model="ZG-204ZM",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_204ZM,.from_zigbee_count=sizeof(kFzGen_ZG_204ZM)/sizeof(kFzGen_ZG_204ZM[0]),
    .to_zigbee=kTz_Gen_ZG_204ZM,.to_zigbee_count=sizeof(kTz_Gen_ZG_204ZM)/sizeof(kTz_Gen_ZG_204ZM[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDef_ZG_204ZM, .fingerprints_count=sizeof(kAnyManu_kDef_ZG_204ZM)/sizeof(kAnyManu_kDef_ZG_204ZM[0]),
};

}
