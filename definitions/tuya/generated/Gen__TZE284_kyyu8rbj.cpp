// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_kyyu8rbj).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kPumpMode[] = { {1, "supply"}, {0, "drainage"} };
constexpr ::zhc::tuya::TuyaEnumEntry kPumpControl[] = { {1, "auto"}, {0, "manual"} };
static constexpr const auto& kEnum__TZE284_kyyu8rbj_liquid_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_50f6d5e329f4;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_kyyu8rbj[] = {
    { 1, "liquid_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_kyyu8rbj_liquid_state_dp1, sizeof(kEnum__TZE284_kyyu8rbj_liquid_state_dp1)/sizeof(kEnum__TZE284_kyyu8rbj_liquid_state_dp1[0]) },
    { 2, "liquid_depth", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 22, "liquid_level_percent", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "max_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "min_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 19, "installation_height", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 21, "liquid_depth_max", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    // Firmware ME201Z.x: depth on DP114, settings on DP115 / DP116 (z2m v26.133.0).
    // A write goes to DP115 / DP116 and DP19 / DP21 both, as z2m (me201wzSetting): the twin converters of the tz list.
    { 114, "liquid_depth", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 115, "installation_height", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 116, "liquid_depth_max", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 5, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    // z2m tuya.ts:24923-24936 (Task 54): DP5 voltage divideBy10, DP24 relay_switch onOff, DP101 pump_mode {supply: true, drainage: false}, DP102 pump_control
    // {auto: true, manual: false} (Bool datapoints), DP103 version raw (a text datapoint).
    { 24, "relay_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "pump_mode", ::zhc::TuyaDpType::Bool, 1, kPumpMode, sizeof(kPumpMode)/sizeof(kPumpMode[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 102, "pump_control", ::zhc::TuyaDpType::Bool, 1, kPumpControl, sizeof(kPumpControl)/sizeof(kPumpControl[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    ::zhc::tuya::dp::text(103, "version"),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_kyyu8rbj{ kEntries__TZE284_kyyu8rbj, sizeof(kEntries__TZE284_kyyu8rbj)/sizeof(kEntries__TZE284_kyyu8rbj[0]) };
constexpr FzConverter kFzDp__TZE284_kyyu8rbj{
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
    .user_config       = &kMap__TZE284_kyyu8rbj,
};
const FzConverter* const kFz__TZE284_kyyu8rbj[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_kyyu8rbj,
};
constexpr TzConverter kTzDp__TZE284_kyyu8rbj{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_kyyu8rbj,
};
// z2m me201wzSetting: a write of installation_height / liquid_depth_max sends DP115 / DP116 (firmware ME201Z.x) and then DP19 / DP21, value Math.round(v * 100) on both.
constexpr ::zhc::tuya::TuyaValueTwinCfg kTwinHeight__TZE284_kyyu8rbj{ "installation_height", 19, 115, 100 };
constexpr ::zhc::tuya::TuyaValueTwinCfg kTwinDepth__TZE284_kyyu8rbj{ "liquid_depth_max", 21, 116, 100 };
constexpr TzConverter kTzTwinHeight__TZE284_kyyu8rbj = ::zhc::tuya::dp::value_twin_tz(&kTwinHeight__TZE284_kyyu8rbj);
constexpr TzConverter kTzTwinDepth__TZE284_kyyu8rbj = ::zhc::tuya::dp::value_twin_tz(&kTwinDepth__TZE284_kyyu8rbj);
const TzConverter* const kTz__TZE284_kyyu8rbj[] = { &kTzTwinHeight__TZE284_kyyu8rbj, &kTzTwinDepth__TZE284_kyyu8rbj, &kTzDp__TZE284_kyyu8rbj };
constexpr const char* kM__TZE284_kyyu8rbj[] = { "TS0601" };
constexpr const char* kN__TZE284_kyyu8rbj[] = { "_TZE284_kyyu8rbj", "_TZE2841000000_7uqwvoua" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kEnum_ME201WZ__kyyu8rbj_liquid_state[] = { "low", "normal", "high" };
constexpr const char* kEnum_ME201WZ__kyyu8rbj_pump_mode[] = { "supply", "drainage" };
constexpr const char* kEnum_ME201WZ__kyyu8rbj_pump_control[] = { "auto", "manual" };
constexpr Expose kAutoExposes__TZE284_kyyu8rbj[] = {
    {"liquid_state", ExposeType::Enum, Access::State, nullptr, "Liquid level status", kEnum_ME201WZ__kyyu8rbj_liquid_state, 3},
    {"liquid_level_percent", ExposeType::Numeric, Access::State, "%", "Liquid level ratio", nullptr, 0},
    {"liquid_depth", ExposeType::Numeric, Access::State, "m", "Liquid depth", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Power supply voltage", nullptr, 0, ExposeCategory::Diagnostic},
    {"max_set", ExposeType::Numeric, Access::StateSet, "%", "Liquid maximum percentage", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"min_set", ExposeType::Numeric, Access::StateSet, "%", "Liquid minimum percentage", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"liquid_depth_max", ExposeType::Numeric, Access::StateSet, "m", "Maximum liquid depth, from the tank bottom up to the full level (the level percentage is relative to it)", nullptr, 0, ExposeCategory::Config, 10, 500, 1, 2},
    {"installation_height", ExposeType::Numeric, Access::StateSet, "m", "Distance from sensor to bottom of the tank", nullptr, 0, ExposeCategory::Config, 10, 500, 1, 2},
    {"relay_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"pump_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_ME201WZ__kyyu8rbj_pump_mode, 2, ExposeCategory::Config},
    {"pump_control", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_ME201WZ__kyyu8rbj_pump_control, 2, ExposeCategory::Config},
    {"version", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE284_kyyu8rbj = ::zhc::tuya::z2m_white_labels::kME201WZ;
extern const PreparedDefinition kDefGen__TZE284_kyyu8rbj{
    .zigbee_models=kM__TZE284_kyyu8rbj,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_kyyu8rbj,.manufacturer_names_count=sizeof(kN__TZE284_kyyu8rbj)/sizeof(kN__TZE284_kyyu8rbj[0]),
    .model="ME201WZ",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_kyyu8rbj,.exposes_count=sizeof(kAutoExposes__TZE284_kyyu8rbj)/sizeof(kAutoExposes__TZE284_kyyu8rbj[0]),
    .white_labels=kWL_kDefGen__TZE284_kyyu8rbj, .white_labels_count=sizeof(kWL_kDefGen__TZE284_kyyu8rbj)/sizeof(kWL_kDefGen__TZE284_kyyu8rbj[0]),
    .from_zigbee=kFz__TZE284_kyyu8rbj,
    .from_zigbee_count=sizeof(kFz__TZE284_kyyu8rbj)/sizeof(kFz__TZE284_kyyu8rbj[0]),
    .to_zigbee=kTz__TZE284_kyyu8rbj,
    .to_zigbee_count=sizeof(kTz__TZE284_kyyu8rbj)/sizeof(kTz__TZE284_kyyu8rbj[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .power_source_override=0x01,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
