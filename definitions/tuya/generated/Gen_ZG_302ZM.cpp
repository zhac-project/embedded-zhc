// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-302ZM
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-302ZM).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_302ZM_power_outage_memory_dp112 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b8cb041a84ba;
// z2m hobeian.ts #ZG-302ZM auto_on / auto_off: off 0, all 1, ch1 2, ch2 3, ch3 4, ch1_2 5, ch2_3 6, ch1_3 7. The shared table repeated the ZG-302ZL's numbers
// (ch1 = 1 = all, then one lower), so a write of ch1 .. ch1_3 sent the wrong value (access round 2026-12-14).
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_302ZM_auto[] = {
    { 0, "off" }, { 1, "all" }, { 2, "ch1" }, { 3, "ch2" }, { 4, "ch3" }, { 5, "ch1_2" }, { 6, "ch2_3" }, { 7, "ch1_3" },
};
static constexpr const auto& kEnum_Gen_ZG_302ZM_auto_on_dp113 = kEnum_Gen_ZG_302ZM_auto;
static constexpr const auto& kEnum_Gen_ZG_302ZM_auto_off_dp115 = kEnum_Gen_ZG_302ZM_auto;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_Gen_ZG_302ZM_trigger_switch_dp108[] = {
    { 0, "ch1" },
    { 1, "ch2" },
    { 2, "ch3" },
};
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_302ZM[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 4, "distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "switch1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "switch2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "switch3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 111, "backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 114, "trigger_hold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "power_outage_memory", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZM_power_outage_memory_dp112, sizeof(kEnum_Gen_ZG_302ZM_power_outage_memory_dp112)/sizeof(kEnum_Gen_ZG_302ZM_power_outage_memory_dp112[0]) },
    { 113, "auto_on", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZM_auto_on_dp113, sizeof(kEnum_Gen_ZG_302ZM_auto_on_dp113)/sizeof(kEnum_Gen_ZG_302ZM_auto_on_dp113[0]) },
    { 115, "auto_off", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZM_auto_off_dp115, sizeof(kEnum_Gen_ZG_302ZM_auto_off_dp115)/sizeof(kEnum_Gen_ZG_302ZM_auto_off_dp115[0]) },
    { 108, "trigger_switch", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZM_trigger_switch_dp108, sizeof(kEnum_Gen_ZG_302ZM_trigger_switch_dp108)/sizeof(kEnum_Gen_ZG_302ZM_trigger_switch_dp108[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_302ZM{ kEntries_Gen_ZG_302ZM, sizeof(kEntries_Gen_ZG_302ZM)/sizeof(kEntries_Gen_ZG_302ZM[0]) };
constexpr FzConverter kFzDp_Gen_ZG_302ZM{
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
    .user_config       = &kMap_Gen_ZG_302ZM,
};
constexpr TzConverter kTzDp_Gen_ZG_302ZM{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_302ZM,
};
const TzConverter* const kTz_Gen_ZG_302ZM[] = { &kTzDp_Gen_ZG_302ZM };
const FzConverter* const kFzGen_ZG_302ZM[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaOnOffAction,
    &kFzDp_Gen_ZG_302ZM,
};
constexpr const char* kModelsGen_ZG_302ZM[] = { "TS0601", "ZG-302ZM" };
constexpr const char* kManusGen_ZG_302ZM[] = { "_TZE200_ahpcyzth", "_TZE200_bfmfhxra", "_TZE200_kccdzaeo", "_TZE200_kijxnb8q", "_TZE200_s7rsrtbg", "_TZE200_tmszbtzq" };
}

// z2m hobeian.ts #ZG-302ZM exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_302ZM_power_outage_memory[] = { "on", "off", "restore" };
constexpr const char* kEnum_ZG_302ZM_auto_on[] = { "off", "all", "ch1", "ch2", "ch3", "ch1_2", "ch2_3", "ch1_3" };
constexpr const char* kEnum_ZG_302ZM_auto_off[] = { "off", "all", "ch1", "ch2", "ch3", "ch1_2", "ch2_3", "ch1_3" };
constexpr const char* kEnum_ZG_302ZM_trigger_switch[] = { "ch1", "ch2", "ch3" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"switch1", ExposeType::Binary, Access::StateSet, nullptr, "Switch1", nullptr, 0},
    {"switch2", ExposeType::Binary, Access::StateSet, nullptr, "Switch2", nullptr, 0},
    {"switch3", ExposeType::Binary, Access::StateSet, nullptr, "Switch3", nullptr, 0},
    {"distance", ExposeType::Numeric, Access::StateSet, "m", "detection distance", nullptr, 0, ExposeCategory::State, 0, 60, 1, 1},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 19, 1},
    {"backlight", ExposeType::Binary, Access::StateSet, nullptr, "backlight", nullptr, 0},
    {"trigger_hold", ExposeType::Numeric, Access::StateSet, "s", "Trigger hold(second)", nullptr, 0, ExposeCategory::State, 5, 28800, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum_ZG_302ZM_power_outage_memory, 3, ExposeCategory::Config},
    {"auto_on", ExposeType::Enum, Access::StateSet, nullptr, "Someone turn on the light", kEnum_ZG_302ZM_auto_on, 8},
    {"auto_off", ExposeType::Enum, Access::StateSet, nullptr, "No one turns off the lights", kEnum_ZG_302ZM_auto_off, 8},
    {"trigger_switch", ExposeType::Enum, Access::StateSet, nullptr, "Switch state reversal", kEnum_ZG_302ZM_trigger_switch, 3},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDefGen_ZG_302ZM[] = { {"ZG-302ZM", nullptr} };
extern const PreparedDefinition kDefGen_ZG_302ZM{
    .zigbee_models=kModelsGen_ZG_302ZM,.zigbee_models_count=sizeof(kModelsGen_ZG_302ZM)/sizeof(kModelsGen_ZG_302ZM[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_302ZM,
    .manufacturer_names_count=sizeof(kManusGen_ZG_302ZM)/sizeof(kManusGen_ZG_302ZM[0]),
    .model="ZG-302ZM",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_302ZM,.from_zigbee_count=sizeof(kFzGen_ZG_302ZM)/sizeof(kFzGen_ZG_302ZM[0]),
    .to_zigbee=kTz_Gen_ZG_302ZM,.to_zigbee_count=sizeof(kTz_Gen_ZG_302ZM)/sizeof(kTz_Gen_ZG_302ZM[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDefGen_ZG_302ZM, .fingerprints_count=sizeof(kAnyManu_kDefGen_ZG_302ZM)/sizeof(kAnyManu_kDefGen_ZG_302ZM[0]),
};

}
