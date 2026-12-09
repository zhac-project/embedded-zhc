// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Schneider EKO07259 — Wiser smart thermostat, zigbeeModel "EKO07259".
// z2m-source: schneider.ts #EKO07259.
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
// regulator_level (z2m v26.125.0): heating output % in regulator mode (P9),
// cycle-time cluster 0xFF16 attr 0x0000 (mfg 0x105E), as on CCTFR6000.
// temperature_ambient (EP 2) / temperature_floor (EP 3) (z2m v26.133.0
// m.temperature({endpointNames: ["ambient", "floor"]})): generic
// msTemperatureMeasurement decode, suffixed by the endpoint map. z2m v26.138.0
// configures them (reporting 10 s .. 1 h, change 10; v26.133.0 had
// reporting: false), so both endpoints are bound and reported here too.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: schneider_electric.ts #EKO07259).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
constexpr std::uint16_t kSchneiderManu = 0x105E;
constexpr ::zhc::generic::ZclAttrRow kRegulatorRows[] = { { 0x0000, "regulator_level" } };
constexpr ::zhc::generic::ZclAttrMap kRegulatorMap{ kRegulatorRows, 1, kSchneiderManu };
constexpr FzConverter kFzRegulator = ::zhc::generic::zcl_attr_fz("schneiderCycleTime", &kRegulatorMap);
constexpr ::zhc::generic::ZclWriteSpec kRegulatorSpec{"regulator_level", 0x0000, 0x20, kSchneiderManu, nullptr, 0, 0, 1, INT32_MIN, 100};
constexpr TzConverter kTzRegulator = ::zhc::generic::zcl_write_tz("schneiderCycleTime", 0xFF16, &kRegulatorSpec);

constexpr ::zhc::generic::MeterPin kMeterPinRows_EKO07259[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_EKO07259{kMeterPinRows_EKO07259, sizeof(kMeterPinRows_EKO07259) / sizeof(kMeterPinRows_EKO07259[0])};
constexpr FzConverter kFzMeteringPinned_EKO07259 = ::zhc::generic::metering_fz(&kMeterPins_EKO07259);
// W6-T4b: z2m settings (child_lock) — attribute writes / reports as z2m's converters.
// z2m expose / converter words (W6-H2 fix 1): the converter writes 1 only for its on word.
constexpr ::zhc::generic::ZclWriteLookup kW6b_EKO07259_0_specWords[] = {{"LOCK", 1}, {"UNLOCK", 0}};
constexpr ::zhc::generic::ZclWriteSpec kW6b_EKO07259_0_spec{"child_lock", 0x0001, 0x30, 0x0000, kW6b_EKO07259_0_specWords, sizeof(kW6b_EKO07259_0_specWords) / sizeof(kW6b_EKO07259_0_specWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kW6b_EKO07259_0_tz = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kW6b_EKO07259_0_spec);
constexpr ::zhc::generic::ZclAttrRow kW6b_EKO07259_m0_rows[] = {{0x0001, "child_lock", 1, nullptr, static_cast<std::uint8_t>(0), ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kW6b_EKO07259_m0{kW6b_EKO07259_m0_rows, sizeof(kW6b_EKO07259_m0_rows) / sizeof(kW6b_EKO07259_m0_rows[0]), 0x0000};
constexpr FzConverter kW6b_EKO07259_m0_fz = ::zhc::generic::zcl_attr_fz("hvacUserInterfaceCfg", &kW6b_EKO07259_m0);
const FzConverter* const kFz_EKO07259[] = {
    &kFzMeteringPinned_EKO07259,
    &::zhc::generic::kFzThermostatZ2mUnmapped,
    &kFzRegulator,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHvacUserInterface,
    &kW6b_EKO07259_m0_fz,
};
// z2m-source: v26.139.0 (W6-H3): the device's lookup is {celsius: 0} only; "fahrenheit" is refused.
constexpr ::zhc::generic::ZclWriteLookup kH3TempDisplay[] = {{"celsius", 0}};
constexpr ::zhc::generic::ZclWriteSpec kSpecH3TempDisplay{"temperature_display_mode", 0x0000, 0x30, 0, kH3TempDisplay, sizeof(kH3TempDisplay) / sizeof(kH3TempDisplay[0]), 0, 1, INT32_MIN, 1};
constexpr TzConverter kTzH3TempDisplay = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecH3TempDisplay);
const TzConverter* const kTz_EKO07259[] = {
    &kW6b_EKO07259_0_tz,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzMaxHeatSetpointLimit,
    &::zhc::generic::kTzMinHeatSetpointLimit,
    &kTzH3TempDisplay,
    &::zhc::generic::kTzThermostat,
    &kTzRegulator,
};
constexpr const char* kModels_EKO07259[] = { "EKO07259" };

constexpr ::zhc::EndpointLabel kEndpoints_EKO07259[] = { {"ambient", 2}, {"floor", 3} };

static constexpr const auto& kMeterSteps_Def_EKO07259 = ::zhc::shared_tables::kTbl_ConfigStep_e40be0b87493;
}  // namespace


// exposes + bindings (originally emit_expose_bindings.py; hand-extended to
// match the wired thermostat converters above — mirrors WDE011680).
constexpr const char* kW6V_EKO07259_running_state[] = {"idle", "heat"};
constexpr const char* kW6V_EKO07259_control_sequence_of_operation[] = {"cooling_only", "heating_only"};
constexpr const char* kW6V_EKO07259_temperature_display_mode[] = {"celsius"};
constexpr const char* kW6V_EKO07259_sm_system_mode[] = {"off", "heat"};
constexpr Expose kAutoExposes[] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_EKO07259_sm_system_mode, sizeof(kW6V_EKO07259_sm_system_mode) / sizeof(kW6V_EKO07259_sm_system_mode[0])},
    {"regulator_level", ExposeType::Numeric, Access::StateSet, "%",
     "Heating output percentage when the thermostat is configured in regulator mode (P9 / NoControl)",
     nullptr, 0, ExposeCategory::State, 0, 100, 10},
    {"temperature_ambient", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0},
    {"temperature_floor", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_EKO07259_running_state, sizeof(kW6V_EKO07259_running_state) / sizeof(kW6V_EKO07259_running_state[0])},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100},
    {"control_sequence_of_operation", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_EKO07259_control_sequence_of_operation, sizeof(kW6V_EKO07259_control_sequence_of_operation) / sizeof(kW6V_EKO07259_control_sequence_of_operation[0])},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 4, 40},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 4, 40},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_EKO07259_temperature_display_mode, sizeof(kW6V_EKO07259_temperature_display_mode) / sizeof(kW6V_EKO07259_temperature_display_mode[0])},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0201},
    {2, 0x0402},
    {3, 0x0402},
    {0, 0x0702},
};

constexpr ReportingSpec kReports[] = {
    {2, 0x0402, 0x0000, 0x29, 10, 3600, 10, 0},
    {3, 0x0402, 0x0000, 0x29, 10, 3600, 10, 0},
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};

extern const PreparedDefinition kDef_EKO07259{
    .zigbee_models=kModels_EKO07259, .zigbee_models_count=sizeof(kModels_EKO07259)/sizeof(kModels_EKO07259[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EKO07259", .vendor="Schneider",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EKO07259, .from_zigbee_count=sizeof(kFz_EKO07259)/sizeof(kFz_EKO07259[0]),
    .to_zigbee=kTz_EKO07259, .to_zigbee_count=sizeof(kTz_EKO07259)/sizeof(kTz_EKO07259[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=1,
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kMeterSteps_Def_EKO07259,
    .config_steps_count=sizeof(kMeterSteps_Def_EKO07259)/sizeof(kMeterSteps_Def_EKO07259[0]),
    .endpoint_map       = kEndpoints_EKO07259,
    .endpoint_map_count = sizeof(kEndpoints_EKO07259)/sizeof(kEndpoints_EKO07259[0]),
};

}  // namespace zhc::devices::schneider
