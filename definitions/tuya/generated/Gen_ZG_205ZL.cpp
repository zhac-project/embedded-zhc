// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-205ZL).
// Hand-fixed (z2m v26.139.0, hobeian.ts #ZG-205ZL): HYSYIOT HS205ZL (#13953).
// Hand-fixed (z2m v26.139.0, hobeian.ts #ZG-205ZL): the TS0225 x {_TZE200_hl0ss9oa,
// _TZE200_y4mdop0b} and CK-BL702-MWS-01(7016) x ZGAF-205L fingerprints, as two
// manufacturer-gated twins sharing this def's converters (wave 5 #5).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_205ZL_motion_state_dp11[] = {
    { 0, "none" },
    { 1, "large" },
    { 2, "small" },
    { 3, "static" },
    { 4, "far" },
    { 5, "near" },
};
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_205ZL_mode_dp105[] = {
    { 0, "arm" },
    { 1, "off" },
    { 2, "alarm" },
    { 3, "doorbell" },
};
static constexpr const auto& kEnum_Gen_ZG_205ZL_alarm_volume_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_17efe3069714;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_205ZL[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 20, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "motion_state", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_205ZL_motion_state_dp11, sizeof(kEnum_Gen_ZG_205ZL_motion_state_dp11)/sizeof(kEnum_Gen_ZG_205ZL_motion_state_dp11[0]) },
    { 12, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 13, "large_motion_detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 15, "large_motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "small_motion_detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "small_motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "static_detection_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 104, "static_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "mode", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_205ZL_mode_dp105, sizeof(kEnum_Gen_ZG_205ZL_mode_dp105)/sizeof(kEnum_Gen_ZG_205ZL_mode_dp105[0]) },
    { 102, "alarm_volume", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_205ZL_alarm_volume_dp102, sizeof(kEnum_Gen_ZG_205ZL_alarm_volume_dp102)/sizeof(kEnum_Gen_ZG_205ZL_alarm_volume_dp102[0]) },
    { 101, "alarm_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 24, "light_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_205ZL{ kEntries_Gen_ZG_205ZL, sizeof(kEntries_Gen_ZG_205ZL)/sizeof(kEntries_Gen_ZG_205ZL[0]) };
constexpr FzConverter kFzDp_Gen_ZG_205ZL{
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
    .user_config       = &kMap_Gen_ZG_205ZL,
};
constexpr TzConverter kTzDp_Gen_ZG_205ZL{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_205ZL,
};
const TzConverter* const kTz_Gen_ZG_205ZL[] = { &kTzDp_Gen_ZG_205ZL };
const FzConverter* const kFzGen_ZG_205ZL[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaOnOffAction,
    &kFzDp_Gen_ZG_205ZL,
};
constexpr const char* kModelsGen_ZG_205ZL[] = { "ZG-205ZL", "HS205ZL" };
constexpr WhiteLabel kWLGen_ZG_205ZL[] = { {"HYSYIOT","HS205ZL"} };
}

// z2m hobeian.ts #ZG-205ZL exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_205ZL_motion_state[] = { "none", "large", "small", "static" };
constexpr const char* kEnum_ZG_205ZL_mode[] = { "off", "arm", "alarm", "doorbell" };
constexpr const char* kEnum_ZG_205ZL_alarm_volume[] = { "mute", "low", "medium", "high" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"motion_state", ExposeType::Enum, Access::State, nullptr, "Motion state", kEnum_ZG_205ZL_motion_state, 4},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", "Presence keep time", nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"large_motion_detection_distance", ExposeType::Numeric, Access::StateSet, "m", "Large motion detection distance", nullptr, 0, ExposeCategory::State, 0, 1000, 1, 2},
    {"large_motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Large motion detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"small_motion_detection_distance", ExposeType::Numeric, Access::StateSet, "m", "Small motion detection distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"small_motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Small motion detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"static_detection_distance", ExposeType::Numeric, Access::StateSet, "m", "Static detection distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"static_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Static detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Working mode", kEnum_ZG_205ZL_mode, 4},
    {"alarm_volume", ExposeType::Enum, Access::StateSet, nullptr, "Alarm volume", kEnum_ZG_205ZL_alarm_volume, 4},
    {"alarm_time", ExposeType::Numeric, Access::StateSet, "m", "Alarm time", nullptr, 0, ExposeCategory::State, 1, 60, 1},
    {"light_mode", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator mode", nullptr, 0},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

constexpr FingerprintPair kFp_Gen_ZG_205ZL[] = {
    {"CK-BL702-MWS-01(7016)", "ZGAF-205L"},
    {"HS205ZL", "HYSYIOT"},
};

extern const PreparedDefinition kDefGen_ZG_205ZL{
    .zigbee_models=kModelsGen_ZG_205ZL,.zigbee_models_count=sizeof(kModelsGen_ZG_205ZL)/sizeof(kModelsGen_ZG_205ZL[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="ZG-205ZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWLGen_ZG_205ZL,.white_labels_count=sizeof(kWLGen_ZG_205ZL)/sizeof(kWLGen_ZG_205ZL[0]),
    .from_zigbee=kFzGen_ZG_205ZL,.from_zigbee_count=sizeof(kFzGen_ZG_205ZL)/sizeof(kFzGen_ZG_205ZL[0]),
    .to_zigbee=kTz_Gen_ZG_205ZL,.to_zigbee_count=sizeof(kTz_Gen_ZG_205ZL)/sizeof(kTz_Gen_ZG_205ZL[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_Gen_ZG_205ZL, .fingerprints_count=sizeof(kFp_Gen_ZG_205ZL)/sizeof(kFp_Gen_ZG_205ZL[0]),
};

namespace {
constexpr const char* kModelsGen_ZG_205ZL_TS0225[] = { "TS0225" };
constexpr const char* kManusGen_ZG_205ZL_TS0225[] = { "_TZE200_hl0ss9oa", "_TZE200_y4mdop0b" };
constexpr const char* kModelsGen_ZG_205ZL_CK[] = { "CK-BL702-MWS-01(7016)" };
constexpr const char* kManusGen_ZG_205ZL_CK[] = { "ZGAF-205L" };
}

extern const PreparedDefinition kDefGen_ZG_205ZL_TS0225{
    .zigbee_models=kModelsGen_ZG_205ZL_TS0225,.zigbee_models_count=sizeof(kModelsGen_ZG_205ZL_TS0225)/sizeof(kModelsGen_ZG_205ZL_TS0225[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_205ZL_TS0225,
    .manufacturer_names_count=sizeof(kManusGen_ZG_205ZL_TS0225)/sizeof(kManusGen_ZG_205ZL_TS0225[0]),
    .model="ZG-205ZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWLGen_ZG_205ZL,.white_labels_count=sizeof(kWLGen_ZG_205ZL)/sizeof(kWLGen_ZG_205ZL[0]),
    .from_zigbee=kFzGen_ZG_205ZL,.from_zigbee_count=sizeof(kFzGen_ZG_205ZL)/sizeof(kFzGen_ZG_205ZL[0]),
    .to_zigbee=kTz_Gen_ZG_205ZL,.to_zigbee_count=sizeof(kTz_Gen_ZG_205ZL)/sizeof(kTz_Gen_ZG_205ZL[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_Gen_ZG_205ZL, .fingerprints_count=sizeof(kFp_Gen_ZG_205ZL)/sizeof(kFp_Gen_ZG_205ZL[0]),
};

constexpr FingerprintPair kFp_Gen_ZG_205ZL_CK[] = { {"HS205ZL", "HYSYIOT"} };

extern const PreparedDefinition kDefGen_ZG_205ZL_CK{
    .zigbee_models=kModelsGen_ZG_205ZL_CK,.zigbee_models_count=sizeof(kModelsGen_ZG_205ZL_CK)/sizeof(kModelsGen_ZG_205ZL_CK[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_205ZL_CK,
    .manufacturer_names_count=sizeof(kManusGen_ZG_205ZL_CK)/sizeof(kManusGen_ZG_205ZL_CK[0]),
    .model="ZG-205ZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWLGen_ZG_205ZL,.white_labels_count=sizeof(kWLGen_ZG_205ZL)/sizeof(kWLGen_ZG_205ZL[0]),
    .from_zigbee=kFzGen_ZG_205ZL,.from_zigbee_count=sizeof(kFzGen_ZG_205ZL)/sizeof(kFzGen_ZG_205ZL[0]),
    .to_zigbee=kTz_Gen_ZG_205ZL,.to_zigbee_count=sizeof(kTz_Gen_ZG_205ZL)/sizeof(kTz_Gen_ZG_205ZL[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_Gen_ZG_205ZL_CK, .fingerprints_count=sizeof(kFp_Gen_ZG_205ZL_CK)/sizeof(kFp_Gen_ZG_205ZL_CK[0]),
};
}
