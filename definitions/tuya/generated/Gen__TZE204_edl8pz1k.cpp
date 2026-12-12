// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_edl8pz1k).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_edl8pz1k_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_194998109966;

static constexpr const auto& kEnum__TZE204_edl8pz1k_running_state_dp36 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

static constexpr const auto& kEntries__TZE204_edl8pz1k = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_c216aa6a4131;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_edl8pz1k{ kEntries__TZE204_edl8pz1k, sizeof(kEntries__TZE204_edl8pz1k)/sizeof(kEntries__TZE204_edl8pz1k[0]) };
constexpr FzConverter kFzDp__TZE204_edl8pz1k{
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
    .user_config       = &kMap__TZE204_edl8pz1k,
};
const FzConverter* const kFz__TZE204_edl8pz1k[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_edl8pz1k,
};
constexpr TzConverter kTzDp__TZE204_edl8pz1k{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_edl8pz1k,
};
const TzConverter* const kTz__TZE204_edl8pz1k[] = { &kTzDp__TZE204_edl8pz1k };
constexpr const char* kM__TZE204_edl8pz1k[] = { "TS0601" };
constexpr const char* kN__TZE204_edl8pz1k[] = { "_TZE204_edl8pz1k" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_edl8pz1k_0[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE204_edl8pz1k_1[] = {"manual", "auto"};
constexpr const char* kAutoOpts__TZE204_edl8pz1k_2[] = {"idle", "heat"};
constexpr Expose kAutoExposes__TZE204_edl8pz1k[] = {
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_edl8pz1k_0, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_edl8pz1k_1, 2},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_edl8pz1k_2, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -90, 90, 1, 1},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 5, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_edl8pz1k = ::zhc::shared_tables::kTbl_WhiteLabel_ae4a892519fd;
extern const PreparedDefinition kDefGen__TZE204_edl8pz1k{
    .zigbee_models=kM__TZE204_edl8pz1k,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_edl8pz1k,.manufacturer_names_count=1,
    .model="TS0601_floor_thermostat",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_edl8pz1k,.exposes_count=sizeof(kAutoExposes__TZE204_edl8pz1k)/sizeof(kAutoExposes__TZE204_edl8pz1k[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_edl8pz1k, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_edl8pz1k)/sizeof(kWhiteLabels_Gen_TZE204_edl8pz1k[0]),
    .from_zigbee=kFz__TZE204_edl8pz1k,
    .from_zigbee_count=sizeof(kFz__TZE204_edl8pz1k)/sizeof(kFz__TZE204_edl8pz1k[0]),
    .to_zigbee=kTz__TZE204_edl8pz1k,
    .to_zigbee_count=sizeof(kTz__TZE204_edl8pz1k)/sizeof(kTz__TZE204_edl8pz1k[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
