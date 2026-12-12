// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_roujjevx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_roujjevx_work_mode_dp8[] = {
    { 0, "heating" },
    { 2, "cooling" },
};

static constexpr const auto& kEnum__TZE284_roujjevx_temperature_unit_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_roujjevx[] = {
    { 2, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 8, "work_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_roujjevx_work_mode_dp8, sizeof(kEnum__TZE284_roujjevx_work_mode_dp8)/sizeof(kEnum__TZE284_roujjevx_work_mode_dp8[0]) },
    { 9, "autowork", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 20, "temperature_unit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_roujjevx_temperature_unit_dp20, sizeof(kEnum__TZE284_roujjevx_temperature_unit_dp20)/sizeof(kEnum__TZE284_roujjevx_temperature_unit_dp20[0]) },
    { 21, "temperature_f_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 22, "temperature_c_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "temperature_c", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 28, "temperature_f", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 29, "temperature_range", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 30, "temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 55, "cooling_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 56, "cooling_delay_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedules_list(7, "schedules"),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_roujjevx{ kEntries__TZE284_roujjevx, sizeof(kEntries__TZE284_roujjevx)/sizeof(kEntries__TZE284_roujjevx[0]) };
constexpr FzConverter kFzDp__TZE284_roujjevx{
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
    .user_config       = &kMap__TZE284_roujjevx,
};
const FzConverter* const kFz__TZE284_roujjevx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_roujjevx,
};
constexpr TzConverter kTzDp__TZE284_roujjevx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_roujjevx,
};
const TzConverter* const kTz__TZE284_roujjevx[] = { &kTzDp__TZE284_roujjevx };
constexpr const char* kM__TZE284_roujjevx[] = { "TS0601" };
constexpr const char* kN__TZE284_roujjevx[] = { "_TZE284_roujjevx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_roujjevx_4[] = {"heating", "cooling"};
constexpr const char* kAutoOpts__TZE284_roujjevx_5[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE284_roujjevx[] = {
    {"temperature_c", ExposeType::Numeric, Access::State, "℃", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature_f", ExposeType::Numeric, Access::State, "℉", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"autowork", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"work_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_roujjevx_4, 2, ExposeCategory::Config},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_roujjevx_5, 2, ExposeCategory::Config},
    {"temperature_c_setpoint", ExposeType::Numeric, Access::StateSet, "℃", nullptr, nullptr, 0, ExposeCategory::Config, -200, 1020, 5, 1},
    {"temperature_f_setpoint", ExposeType::Numeric, Access::StateSet, "℉", nullptr, nullptr, 0, ExposeCategory::Config, -40, 2210, 5, 1},
    {"temperature_range", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 10, 90, 5, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "℉", nullptr, nullptr, 0, ExposeCategory::Config, -9, 9, 1},
    {"cooling_delay_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"cooling_delay", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 0, 10, 1},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::Config, 0, 86400, 1},
    {"schedules", ExposeType::String, Access::Set, nullptr, "Schedules for automatic mode work at certain week day and time", nullptr, 0, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_roujjevx{
    .zigbee_models=kM__TZE284_roujjevx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_roujjevx,.manufacturer_names_count=1,
    .model="TS0601_smart_temperature_switch",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_roujjevx,.exposes_count=sizeof(kAutoExposes__TZE284_roujjevx)/sizeof(kAutoExposes__TZE284_roujjevx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_roujjevx,
    .from_zigbee_count=sizeof(kFz__TZE284_roujjevx)/sizeof(kFz__TZE284_roujjevx[0]),
    .to_zigbee=kTz__TZE284_roujjevx,
    .to_zigbee_count=sizeof(kTz__TZE284_roujjevx)/sizeof(kTz__TZE284_roujjevx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
