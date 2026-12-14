// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: hobeian.ts #ZG-302ZL
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = ZG-302ZL).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum_Gen_ZG_302ZL_power_outage_memory_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b8cb041a84ba;
static constexpr const auto& kEnum_Gen_ZG_302ZL_auto_on_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c264d4d1ccf2;
static constexpr const auto& kEnum_Gen_ZG_302ZL_auto_off_dp105 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c264d4d1ccf2;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_Gen_ZG_302ZL[] = {
    { 101, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 1, "switch_1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "switch_2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "switch_3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "trigger_hold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_outage_memory", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZL_power_outage_memory_dp14, sizeof(kEnum_Gen_ZG_302ZL_power_outage_memory_dp14)/sizeof(kEnum_Gen_ZG_302ZL_power_outage_memory_dp14[0]) },
    { 104, "auto_on", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZL_auto_on_dp104, sizeof(kEnum_Gen_ZG_302ZL_auto_on_dp104)/sizeof(kEnum_Gen_ZG_302ZL_auto_on_dp104[0]) },
    { 105, "auto_off", ::zhc::TuyaDpType::Enum, 1, kEnum_Gen_ZG_302ZL_auto_off_dp105, sizeof(kEnum_Gen_ZG_302ZL_auto_off_dp105)/sizeof(kEnum_Gen_ZG_302ZL_auto_off_dp105[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_ZG_302ZL{ kEntries_Gen_ZG_302ZL, sizeof(kEntries_Gen_ZG_302ZL)/sizeof(kEntries_Gen_ZG_302ZL[0]) };
constexpr FzConverter kFzDp_Gen_ZG_302ZL{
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
    .user_config       = &kMap_Gen_ZG_302ZL,
};
constexpr TzConverter kTzDp_Gen_ZG_302ZL{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_ZG_302ZL,
};
const TzConverter* const kTz_Gen_ZG_302ZL[] = { &kTzDp_Gen_ZG_302ZL };
const FzConverter* const kFzGen_ZG_302ZL[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaOnOffAction,
    &kFzDp_Gen_ZG_302ZL,
};
constexpr const char* kModelsGen_ZG_302ZL[] = { "TS0601", "ZG-302ZL" };
constexpr const char* kManusGen_ZG_302ZL[] = { "_TZE200_cqtamhh5", "_TZE200_df04ghrb", "_TZE200_khzbklyh", "_TZE200_llvwkkde", "_TZE200_toeldckg", "_TZE200_xlnzk169" };
}

// z2m hobeian.ts #ZG-302ZL exposes.
// The shared table listed only `action`, so the hub showed every datapoint read-only (access round 2026-12-14): z2m's exposes.
constexpr const char* kEnum_ZG_302ZL_power_outage_memory[] = { "on", "off", "restore" };
constexpr const char* kEnum_ZG_302ZL_auto_on[] = { "off", "all", "ch1", "ch2", "ch3", "ch1_and_ch2", "ch2_and_ch3", "ch1_and_ch3" };
constexpr const char* kEnum_ZG_302ZL_auto_off[] = { "off", "all", "ch1", "ch2", "ch3", "ch1_and_ch2", "ch2_and_ch3", "ch1_and_ch3" };
constexpr Expose kAutoExposes[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"switch_1", ExposeType::Binary, Access::StateSet, nullptr, "Switch2", nullptr, 0},
    {"switch_2", ExposeType::Binary, Access::StateSet, nullptr, "Switch2", nullptr, 0},
    {"switch_3", ExposeType::Binary, Access::StateSet, nullptr, "Switch3", nullptr, 0},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "detection sensitivity", nullptr, 0, ExposeCategory::State, 0, 19, 1},
    {"backlight", ExposeType::Binary, Access::StateSet, nullptr, "backlight", nullptr, 0},
    {"trigger_hold", ExposeType::Numeric, Access::StateSet, "s", "Trigger hold(second)", nullptr, 0, ExposeCategory::State, 5, 28800, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum_ZG_302ZL_power_outage_memory, 3, ExposeCategory::Config},
    {"auto_on", ExposeType::Enum, Access::StateSet, nullptr, "When somebody passes in front of their sensors, the lights turn", kEnum_ZG_302ZL_auto_on, 8},
    {"auto_off", ExposeType::Enum, Access::StateSet, nullptr, "No one turns off the lights", kEnum_ZG_302ZL_auto_off, 8},
};

// --- auto-generated by emit_expose_bindings.py ---

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDefGen_ZG_302ZL[] = { {"ZG-302ZL", nullptr} };
extern const PreparedDefinition kDefGen_ZG_302ZL{
    .zigbee_models=kModelsGen_ZG_302ZL,.zigbee_models_count=sizeof(kModelsGen_ZG_302ZL)/sizeof(kModelsGen_ZG_302ZL[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusGen_ZG_302ZL,
    .manufacturer_names_count=sizeof(kManusGen_ZG_302ZL)/sizeof(kManusGen_ZG_302ZL[0]),
    .model="ZG-302ZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_302ZL,.from_zigbee_count=sizeof(kFzGen_ZG_302ZL)/sizeof(kFzGen_ZG_302ZL[0]),
    .to_zigbee=kTz_Gen_ZG_302ZL,.to_zigbee_count=sizeof(kTz_Gen_ZG_302ZL)/sizeof(kTz_Gen_ZG_302ZL[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kAnyManu_kDefGen_ZG_302ZL, .fingerprints_count=sizeof(kAnyManu_kDefGen_ZG_302ZL)/sizeof(kAnyManu_kDefGen_ZG_302ZL[0]),
};

}
