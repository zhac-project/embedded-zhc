// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = TS0049).
// W6-T7c2 fix round 1: z2m's exposes (error_status, state, battery_state, countdown 0..255 min) on the datapoints
// (sendData writes); the z2m-less `action` (genOnOff command decoder) is gone. Fix round 2: genOnOff bind dropped.
// z2m-source: tuya.ts #TS0049
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_TS0049_battery_state_dp115 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_TS0049[] = {
    { 26, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 111, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_TS0049_battery_state_dp115, sizeof(kEnum_Gen_TS0049_battery_state_dp115)/sizeof(kEnum_Gen_TS0049_battery_state_dp115[0]) },
    ::zhc::tuya::dp::lookup_twin(115, "battery_state", kEnum_Gen_TS0049_battery_state_dp115, sizeof(kEnum_Gen_TS0049_battery_state_dp115)/sizeof(kEnum_Gen_TS0049_battery_state_dp115[0]), ::zhc::TuyaDpType::Numeric),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_TS0049{ kEntries_Gen_TS0049, sizeof(kEntries_Gen_TS0049)/sizeof(kEntries_Gen_TS0049[0]) };
constexpr FzConverter kFzDp_Gen_TS0049{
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
    .user_config       = &kMap_Gen_TS0049,
};
constexpr TzConverter kTzDp_Gen_TS0049{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x04,   // z2m meta tuyaSendCommand "sendData" (W6-T7c2, T7c review I-3)
    .fn          = &::zhc::tuya::tz_tuya_send_data,
    .user_config = &kMap_Gen_TS0049,
};
const TzConverter* const kTz_Gen_TS0049[] = { &kTzDp_Gen_TS0049 };
const FzConverter* const kFzGen_TS0049[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_Gen_TS0049,
};
constexpr const char* kModelsGen_TS0049[] = { "TS0049" };
}

constexpr const char* kBatteryStates[] = { "low", "medium", "high" };
constexpr Expose kAutoExposes[] = {
    {"error_status", ExposeType::Numeric, Access::State, nullptr, "Error status", nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, "State of the battery", kBatteryStates,
     sizeof(kBatteryStates) / sizeof(kBatteryStates[0]),
     ExposeCategory::Diagnostic},
    {"countdown", ExposeType::Numeric, Access::StateSet, "minutes", "Max on time in minutes", nullptr, 0,
     ExposeCategory::State, 0, 255, 0},
};

// W6-T7c2 fix round 2: no genOnOff bind (z2m binds nothing; the genOnOff decoder it served is gone).
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;

extern const PreparedDefinition kDefGen_TS0049{
    .zigbee_models=kModelsGen_TS0049,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0049",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_TS0049,.from_zigbee_count=sizeof(kFzGen_TS0049)/sizeof(kFzGen_TS0049[0]),
    .to_zigbee=kTz_Gen_TS0049,.to_zigbee_count=sizeof(kTz_Gen_TS0049)/sizeof(kTz_Gen_TS0049[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}
