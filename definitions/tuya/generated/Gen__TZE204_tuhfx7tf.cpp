// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_tuhfx7tf).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/energy_meter.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_tuhfx7tf_over_voltage_setting_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEnum__TZE204_tuhfx7tf_under_voltage_setting_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEnum__TZE204_tuhfx7tf_over_current_setting_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEnum__TZE204_tuhfx7tf_over_power_setting_dp105 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEnum__TZE204_tuhfx7tf_temperature_setting_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEnum__TZE204_tuhfx7tf_leakage_setting_dp108 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_674ad6782128;

static constexpr const auto& kEntries__TZE204_tuhfx7tf = ::zhc::tuya::kEnergyTowsmr1Rows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_tuhfx7tf{ kEntries__TZE204_tuhfx7tf, sizeof(kEntries__TZE204_tuhfx7tf)/sizeof(kEntries__TZE204_tuhfx7tf[0]) };
constexpr FzConverter kFzDp__TZE204_tuhfx7tf{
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
    .user_config       = &kMap__TZE204_tuhfx7tf,
};
const FzConverter* const kFz__TZE204_tuhfx7tf[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_tuhfx7tf,
};
constexpr TzConverter kTzDp__TZE204_tuhfx7tf{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_tuhfx7tf,
};
const TzConverter* const kTz__TZE204_tuhfx7tf[] = { &kTzDp__TZE204_tuhfx7tf };
constexpr const char* kM__TZE204_tuhfx7tf[] = { "TS0601" };
constexpr const char* kN__TZE204_tuhfx7tf[] = { "_TZE204_tuhfx7tf" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kEnum_TTZE204tuhfx7tf_event[] = { "normal", "over_current_trip", "over_power_trip", "high_temp_trip", "over_voltage_trip", "under_voltage_trip", "over_current_alarm", "over_power_alarm", "high_temp_alarm", "over_voltage_alarm", "under_voltage_alarm", "remote_on", "remote_off", "manual_on", "manual_off", "leakage_trip", "leakage_alarm", "restore_default", "automatic_closing", "electricity_shortage", "electricity_shortage_alarm", "timing_switch_On", "timing_switch_off" };
constexpr const char* kEnum_TTZE204tuhfx7tf_over_voltage_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr const char* kEnum_TTZE204tuhfx7tf_under_voltage_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr const char* kEnum_TTZE204tuhfx7tf_temperature_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr const char* kEnum_TTZE204tuhfx7tf_over_power_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr const char* kEnum_TTZE204tuhfx7tf_over_current_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr const char* kEnum_TTZE204tuhfx7tf_leakage_setting[] = { "Ignore", "Alarm", "Trip" };
constexpr Expose kAutoExposes__TZE204_tuhfx7tf[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"event", ExposeType::Enum, Access::State, nullptr, "Last event of the device", kEnum_TTZE204tuhfx7tf_event, 23},
    {"over_voltage_setting", ExposeType::Enum, Access::StateSet, nullptr, "Over voltage setting", kEnum_TTZE204tuhfx7tf_over_voltage_setting, 3},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Setup value on the device", nullptr, 0, ExposeCategory::State, 240, 295},
    {"under_voltage_setting", ExposeType::Enum, Access::StateSet, nullptr, "Under voltage setting", kEnum_TTZE204tuhfx7tf_under_voltage_setting, 3},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Setup value on the device", nullptr, 0, ExposeCategory::State, 145, 220},
    {"temperature_setting", ExposeType::Enum, Access::StateSet, nullptr, "Temperature setting", kEnum_TTZE204tuhfx7tf_temperature_setting, 3},
    {"temperature_threshold", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Setup value on the device", nullptr, 0, ExposeCategory::State, -25, 100},
    {"over_power_setting", ExposeType::Enum, Access::StateSet, nullptr, "Over power setting", kEnum_TTZE204tuhfx7tf_over_power_setting, 3},
    {"over_power_threshold", ExposeType::Numeric, Access::StateSet, "W", "Setup value on the device", nullptr, 0, ExposeCategory::State, 5, 25000, 10},
    {"auto_reclosing", ExposeType::Binary, Access::StateSet, nullptr, "When the circuit breaker trips due to voltage protection, it will automatically close when the circuit voltage returns to normal", nullptr, 0},
    {"restore_default", ExposeType::Binary, Access::StateSet, nullptr, "Turn ON to restore default settings", nullptr, 0},
    {"overcurrent_recloser", ExposeType::Binary, Access::StateSet, nullptr, "When the circuit breaker trips due to overcurrent protection, it will automatically close when the circuit voltage returns to normal", nullptr, 0},
    {"leakage_recloser", ExposeType::Binary, Access::StateSet, nullptr, "When the circuit breaker trips due to leakage protection, it will automatically close when the circuit voltage returns to normal", nullptr, 0},
    {"overpower_recloser", ExposeType::Binary, Access::StateSet, nullptr, "When the circuit breaker trips due to overpower protection, it will automatically close when the circuit voltage returns to normal", nullptr, 0},
    {"leakage_current", ExposeType::Numeric, Access::State, "mA", "Measured current difference between live and neutral wires", nullptr, 0, ExposeCategory::Diagnostic},
    {"over_current_setting", ExposeType::Enum, Access::StateSet, nullptr, "Over current setting", kEnum_TTZE204tuhfx7tf_over_current_setting, 3},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Setup the value on the device", nullptr, 0, ExposeCategory::State, 1, 20},
    {"leakage_setting", ExposeType::Enum, Access::StateSet, nullptr, "Leakage setting", kEnum_TTZE204tuhfx7tf_leakage_setting, 3},
    {"leakage_threshold", ExposeType::Numeric, Access::StateSet, "mA", "Setup value on the device", nullptr, 0, ExposeCategory::State, 30, 100, 5},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_tuhfx7tf = ::zhc::shared_tables::kTbl_WhiteLabel_4405ca5d2786;
extern const PreparedDefinition kDefGen__TZE204_tuhfx7tf{
    .zigbee_models=kM__TZE204_tuhfx7tf,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_tuhfx7tf,.manufacturer_names_count=1,
    .model="TOWSMR1",.vendor="Chayo",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_tuhfx7tf,.exposes_count=sizeof(kAutoExposes__TZE204_tuhfx7tf)/sizeof(kAutoExposes__TZE204_tuhfx7tf[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_tuhfx7tf, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_tuhfx7tf)/sizeof(kWhiteLabels_Gen_TZE204_tuhfx7tf[0]),
    .from_zigbee=kFz__TZE204_tuhfx7tf,
    .from_zigbee_count=sizeof(kFz__TZE204_tuhfx7tf)/sizeof(kFz__TZE204_tuhfx7tf[0]),
    .to_zigbee=kTz__TZE204_tuhfx7tf,
    .to_zigbee_count=sizeof(kTz__TZE204_tuhfx7tf)/sizeof(kTz__TZE204_tuhfx7tf[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaPoll10,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaPollCount,
    .config_callbacks=::zhc::tuya::kConfigCallbacksTuyaDataQuery,
    .config_callbacks_count=::zhc::tuya::kConfigCallbacksTuyaDataQueryCount,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
