// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Schneider WDE002497 — Wiser smart thermostat, zigbeeModel "WDE002497".
// z2m-source: schneider.ts #WDE002497.
//
// GRADUATED from generated/ (hand-edited — do NOT let the generator clobber).
// z2m v26.35→v26.76 migrated this device to modernExtend `m.thermostat(...)`
// (delta: +m:thermostat). The auto-emit stub had dropped the entire climate,
// leaving a "Smart thermostat" exposing only energy/power (fz.metering). Wired
// the generic thermostat converters so local_temperature / current_heating_setpoint
// / system_mode surface (standard hvacThermostat 0x0201), mirroring sibling
// WDE011680 / CCTFR6700. Climate ships FLAT (project rule — no ExposeType::Climate).
// Deferred: Schneider custom-cluster config attrs (child_lock/keypadLockout,
// temperature_display_mode, display brightness, control type/status, heating
// emitter/output mode, local-temperature source select, floor sensor
// correction/type) + running_state (runningStateFromPower) — all ride Schneider
// manuSpecific / custom clusters with no generic converter in tree.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: schneider_electric.ts #WDE002497).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_WDE002497[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_WDE002497{kMeterPinRows_WDE002497, sizeof(kMeterPinRows_WDE002497) / sizeof(kMeterPinRows_WDE002497[0])};
constexpr FzConverter kFzMeteringPinned_WDE002497 = ::zhc::generic::metering_fz(&kMeterPins_WDE002497);
// W6-T4b: z2m settings (child_lock) — attribute writes / reports as z2m's converters.
// z2m expose / converter words (W6-H2 fix 1): the converter writes 1 only for its on word.
constexpr ::zhc::generic::ZclWriteLookup kW6b_WDE002497_0_specWords[] = {{"LOCK", 1}, {"UNLOCK", 0}};
constexpr ::zhc::generic::ZclWriteSpec kW6b_WDE002497_0_spec{"child_lock", 0x0001, 0x30, 0x0000, kW6b_WDE002497_0_specWords, sizeof(kW6b_WDE002497_0_specWords) / sizeof(kW6b_WDE002497_0_specWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kW6b_WDE002497_0_tz = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kW6b_WDE002497_0_spec);
constexpr ::zhc::generic::ZclAttrRow kW6b_WDE002497_m0_rows[] = {{0x0001, "child_lock", 1, nullptr, static_cast<std::uint8_t>(0), ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kW6b_WDE002497_m0{kW6b_WDE002497_m0_rows, sizeof(kW6b_WDE002497_m0_rows) / sizeof(kW6b_WDE002497_m0_rows[0]), 0x0000};
constexpr FzConverter kW6b_WDE002497_m0_fz = ::zhc::generic::zcl_attr_fz("hvacUserInterfaceCfg", &kW6b_WDE002497_m0);
const FzConverter* const kFz_WDE002497[] = {
    &kFzMeteringPinned_WDE002497,
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzHvacUserInterface,
    &kW6b_WDE002497_m0_fz,
};
// z2m-source: v26.139.0 (W6-H3): the device's lookup is {celsius: 0} only; "fahrenheit" is refused.
constexpr ::zhc::generic::ZclWriteLookup kH3TempDisplay[] = {{"celsius", 0}};
constexpr ::zhc::generic::ZclWriteSpec kSpecH3TempDisplay{"temperature_display_mode", 0x0000, 0x30, 0, kH3TempDisplay, sizeof(kH3TempDisplay) / sizeof(kH3TempDisplay[0]), 0, 1, INT32_MIN, 1};
constexpr TzConverter kTzH3TempDisplay = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecH3TempDisplay);
const TzConverter* const kTz_WDE002497[] = {
    &kW6b_WDE002497_0_tz,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzMaxHeatSetpointLimit,
    &::zhc::generic::kTzMinHeatSetpointLimit,
    &kTzH3TempDisplay,
    &::zhc::generic::kTzThermostat,
};
constexpr const char* kModels_WDE002497[] = { "WDE002497" };

constexpr ::zhc::EndpointLabel kEndpoints_WDE002497[] = { {"floor", 3} };

constexpr ReportingSpec kMeterReports_Def_WDE002497[] = {
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
static constexpr const auto& kMeterSteps_Def_WDE002497 = ::zhc::shared_tables::kTbl_ConfigStep_e40be0b87493;
}  // namespace


// exposes + bindings (originally emit_expose_bindings.py; hand-extended to
// match the wired thermostat converters above — mirrors WDE011680).
constexpr const char* kW6V_WDE002497_running_state[] = {"idle", "heat"};
constexpr const char* kW6V_WDE002497_control_sequence_of_operation[] = {"cooling_only", "heating_only"};
constexpr const char* kW6V_WDE002497_temperature_display_mode[] = {"celsius"};
constexpr const char* kW6V_WDE002497_sm_system_mode[] = {"off", "heat"};
constexpr Expose kAutoExposes[] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_WDE002497_sm_system_mode, sizeof(kW6V_WDE002497_sm_system_mode) / sizeof(kW6V_WDE002497_sm_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_WDE002497_running_state, sizeof(kW6V_WDE002497_running_state) / sizeof(kW6V_WDE002497_running_state[0])},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100},
    {"control_sequence_of_operation", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_WDE002497_control_sequence_of_operation, sizeof(kW6V_WDE002497_control_sequence_of_operation) / sizeof(kW6V_WDE002497_control_sequence_of_operation[0])},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 4, 40},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 4, 40},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_WDE002497_temperature_display_mode, sizeof(kW6V_WDE002497_temperature_display_mode) / sizeof(kW6V_WDE002497_temperature_display_mode[0])},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_9099fc4dc965;

extern const PreparedDefinition kDef_WDE002497{
    .zigbee_models=kModels_WDE002497, .zigbee_models_count=sizeof(kModels_WDE002497)/sizeof(kModels_WDE002497[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WDE002497", .vendor="Schneider",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WDE002497, .from_zigbee_count=sizeof(kFz_WDE002497)/sizeof(kFz_WDE002497[0]),
    .to_zigbee=kTz_WDE002497, .to_zigbee_count=sizeof(kTz_WDE002497)/sizeof(kTz_WDE002497[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=1,
.reports=kMeterReports_Def_WDE002497,
.reports_count=sizeof(kMeterReports_Def_WDE002497)/sizeof(kMeterReports_Def_WDE002497[0]),
.config_steps=kMeterSteps_Def_WDE002497,
.config_steps_count=sizeof(kMeterSteps_Def_WDE002497)/sizeof(kMeterSteps_Def_WDE002497[0]),
    .endpoint_map       = kEndpoints_WDE002497,
    .endpoint_map_count = sizeof(kEndpoints_WDE002497)/sizeof(kEndpoints_WDE002497[0]),
};

}  // namespace zhc::devices::schneider
