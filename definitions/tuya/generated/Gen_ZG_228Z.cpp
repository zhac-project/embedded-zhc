// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-228Z).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/word_keys.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_228Z_vibration_siren_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_228Z_alarm_dp105[] = {
    { 0, "beep" },
    { 1, "ring" },
    { 2, "stop" },
};
static constexpr const auto& kEnum_Gen_ZG_228Z_alarm_volume_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_235b44592576;
static constexpr const auto& kEnum_Gen_ZG_228Z_alarm_ring_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1e532e0e7379;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_228Z[] = {
    { 1, "vibration", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "vibration_siren", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_228Z_vibration_siren_dp101, sizeof(kEnum_Gen_ZG_228Z_vibration_siren_dp101)/sizeof(kEnum_Gen_ZG_228Z_vibration_siren_dp101[0]) },
    { 105, "alarm", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_228Z_alarm_dp105, sizeof(kEnum_Gen_ZG_228Z_alarm_dp105)/sizeof(kEnum_Gen_ZG_228Z_alarm_dp105[0]) },
    { 102, "muffling", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "alarm_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "alarm_volume", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_228Z_alarm_volume_dp103, sizeof(kEnum_Gen_ZG_228Z_alarm_volume_dp103)/sizeof(kEnum_Gen_ZG_228Z_alarm_volume_dp103[0]) },
    { 104, "alarm_ring", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_228Z_alarm_ring_dp104, sizeof(kEnum_Gen_ZG_228Z_alarm_ring_dp104)/sizeof(kEnum_Gen_ZG_228Z_alarm_ring_dp104[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_228Z{ kEntries_Gen_ZG_228Z, sizeof(kEntries_Gen_ZG_228Z)/sizeof(kEntries_Gen_ZG_228Z[0]) };
constexpr FzConverter kFzDp_Gen_ZG_228Z{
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
    .user_config       = &kMap_Gen_ZG_228Z,
};
// Final review I-2: z2m reads these keys by word (onOff / lookup throw for a number), so a number is refused here: an enum key takes its words only, a binary key a Bool, its words and exactly 0 / 1.
constexpr ::zhc::tuya::TuyaWordKey kWordKeys_Gen_ZG_228Z[] = { {"vibration_siren", false}, {"alarm", false} };
constexpr TzConverter kTzDp_Gen_ZG_228Z{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_word_keys<kWordKeys_Gen_ZG_228Z, 2>,
    .user_config = &kMap_Gen_ZG_228Z,
};
const TzConverter* const kTz_Gen_ZG_228Z[] = { &kTzDp_Gen_ZG_228Z };
const FzConverter* const kFzGen_ZG_228Z[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaOnOffAction,
    &kFzDp_Gen_ZG_228Z,
};
constexpr const char* kModelsGen_ZG_228Z[] = { "ZG-228Z" };
}

// z2m hobeian.ts #ZG-228Z exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_228Z_vibration_siren[] = { "OFF", "ON" };
constexpr const char* kEnum_ZG_228Z_alarm[] = { "beep", "ring", "stop" };
constexpr const char* kEnum_ZG_228Z_alarm_volume[] = { "low", "middle", "high", "mute" };
constexpr const char* kEnum_ZG_228Z_alarm_ring[] = { "mute", "beep", "music" };
constexpr Expose kAutoExposes[] = {
    {"vibration", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected vibration", nullptr, 0},
    {"vibration_siren", ExposeType::Enum, Access::StateSet, nullptr, "Vibration", kEnum_ZG_228Z_vibration_siren, 2},
    {"alarm", ExposeType::Enum, Access::StateSet, nullptr, "Initiatively trigger an alarm", kEnum_ZG_228Z_alarm, 3},
    {"muffling", ExposeType::Binary, Access::StateSet, nullptr, "Stop alarm", nullptr, 0},
    {"alarm_time", ExposeType::Numeric, Access::StateSet, "s", "Alarm sounding time", nullptr, 0, ExposeCategory::State, 0, 1800, 1},
    {"alarm_volume", ExposeType::Enum, Access::StateSet, nullptr, "Alarm volume", kEnum_ZG_228Z_alarm_volume, 4},
    {"alarm_ring", ExposeType::Enum, Access::StateSet, nullptr, "Alarm ring", kEnum_ZG_228Z_alarm_ring, 3},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "The larger the value, the more sensitive it is (refresh and update only while active)", nullptr, 0, ExposeCategory::State, 1, 50, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

extern const PreparedDefinition kDefGen_ZG_228Z{
    .zigbee_models=kModelsGen_ZG_228Z,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="ZG-228Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_228Z,.from_zigbee_count=sizeof(kFzGen_ZG_228Z)/sizeof(kFzGen_ZG_228Z[0]),
    .to_zigbee=kTz_Gen_ZG_228Z,.to_zigbee_count=sizeof(kTz_Gen_ZG_228Z)/sizeof(kTz_Gen_ZG_228Z[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}
