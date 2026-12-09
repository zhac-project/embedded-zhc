// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: SlackyDiy TS0001_power-SlD — auto-generated.
// Switch with power monitoring
// W6-T7b: + z2m's action (m.commandsOnOff + localActionExtend, slacky_diy/_actions.hpp), switch_actions /
// switch_type / operation_mode (genOnOffSwitchCfg 0x0010 / 0xF000 / 0xF001) and the haElectricalMeasurement
// protection settings (protect_control 0xF005 / automatic_restart 0xF006 bool; voltage_min / voltage_max
// rmsExtremeUnderVoltage 0x0808 / rmsExtremeOverVoltage 0x0807 and current_max 0xF002 scale 100; power_max 0xF003,
// time_reload 0xF004), rows and writes as z2m's run gives them. The W6-T3b meter pins and reports are kept.
// W6-T7b2: energy_reset (energyResetExtend: "reset" -> the custom seMetering command resetEnergyMeters 0x80, no
// payload, no manufacturer code).
// z2m-source: slacky_diy.ts #TS0001_power-SlD.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/slacky_diy/_actions.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::slacky_diy {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_TS0001_power_SlD[] = { {0x0605, 1, 1, 0}, {0x0603, 1, 100, 0}, {0x0401, 1, 100, 0}, {0x0601, 1, 100, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_TS0001_power_SlD{kMeterPinRows_TS0001_power_SlD, sizeof(kMeterPinRows_TS0001_power_SlD) / sizeof(kMeterPinRows_TS0001_power_SlD[0])};
constexpr FzConverter kFzMeteringPinned_TS0001_power_SlD = ::zhc::generic::metering_fz(&kMeterPins_TS0001_power_SlD);
constexpr FzConverter kFzElectricalPinned_TS0001_power_SlD = ::zhc::generic::electrical_measurement_fz(&kMeterPins_TS0001_power_SlD);
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kSwitchActions[] = { {"off", 0}, {"on", 1} };
constexpr g::ZclWriteLookup kSwitchTypes[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2} };
constexpr g::ZclWriteLookup kOperationModes[] = { {"control_relay", 0}, {"decoupled", 1} };
constexpr g::ZclWriteLookup kOnOffWords[] = { {"ON", 1}, {"OFF", 0} };
constexpr g::ZclAttrRow kSwitchCfgRows[] = {
    {0x0010, "switch_actions", 1, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0])},
    {0xF000, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])},
    {0xF001, "operation_mode", 1, kOperationModes, sizeof(kOperationModes) / sizeof(kOperationModes[0])} };
constexpr g::ZclAttrMap kSwitchCfgMap{ kSwitchCfgRows, sizeof(kSwitchCfgRows) / sizeof(kSwitchCfgRows[0]) };
constexpr FzConverter kFzSwitchCfg = g::zcl_attr_fz("genOnOffSwitchCfg", &kSwitchCfgMap);
constexpr g::ZclAttrRow kProtectRows[] = {
    {0xF005, "protect_control", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0xF006, "automatic_restart", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x0808, "voltage_min", 100}, {0x0807, "voltage_max", 100}, {0xF002, "current_max", 100},
    {0xF003, "power_max"}, {0xF004, "time_reload"} };
constexpr g::ZclAttrMap kProtectMap{ kProtectRows, sizeof(kProtectRows) / sizeof(kProtectRows[0]) };
constexpr FzConverter kFzProtect = g::zcl_attr_fz("haElectricalMeasurement", &kProtectMap);
constexpr g::ZclWriteSpec kSwitchActionsSpec{"switch_actions", 0x0010, 0x30, 0, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0])};
constexpr g::ZclWriteSpec kSwitchTypeSpec{"switch_type", 0xF000, 0x30, 0, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])};
constexpr g::ZclWriteSpec kOperationModeSpec{"operation_mode", 0xF001, 0x30, 0, kOperationModes, sizeof(kOperationModes) / sizeof(kOperationModes[0])};
constexpr g::ZclWriteSpec kProtectSpec{"protect_control", 0xF005, 0x10, 0, kOnOffWords, sizeof(kOnOffWords) / sizeof(kOnOffWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kRestartSpec{"automatic_restart", 0xF006, 0x10, 0, kOnOffWords, sizeof(kOnOffWords) / sizeof(kOnOffWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kVoltageMinSpec{"voltage_min", 0x0808, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767};
constexpr g::ZclWriteSpec kVoltageMaxSpec{"voltage_max", 0x0807, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767};
constexpr g::ZclWriteSpec kCurrentMaxSpec{"current_max", 0xF002, 0x21, 0, nullptr, 0, 0, 100, 0, 65535};
constexpr g::ZclWriteSpec kPowerMaxSpec{"power_max", 0xF003, 0x29, 0, nullptr, 0};
constexpr g::ZclWriteSpec kTimeReloadSpec{"time_reload", 0xF004, 0x21, 0, nullptr, 0};
constexpr TzConverter kTzSwitchActions = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchActionsSpec);
constexpr TzConverter kTzSwitchType = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchTypeSpec);
constexpr TzConverter kTzOperationMode = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kOperationModeSpec);
constexpr TzConverter kTzProtect = g::zcl_write_tz("haElectricalMeasurement", 0x0B04, &kProtectSpec);
constexpr TzConverter kTzRestart = g::zcl_write_tz("haElectricalMeasurement", 0x0B04, &kRestartSpec);
constexpr TzConverter kTzVoltageMin = g::zcl_write_tz("haElectricalMeasurement", 0x0B04, &kVoltageMinSpec);
constexpr TzConverter kTzVoltageMax = g::zcl_write_tz("haElectricalMeasurement", 0x0B04, &kVoltageMaxSpec);
constexpr TzConverter kTzCurrentMax = g::zcl_write_tz("haElectricalMeasurement", 0x0B04, &kCurrentMaxSpec);
constexpr TzConverter kTzPowerMax = g::type_range_write_tz("haElectricalMeasurement", 0x0B04, &kPowerMaxSpec);
constexpr TzConverter kTzTimeReload = g::type_range_write_tz("haElectricalMeasurement", 0x0B04, &kTimeReloadSpec);
const FzConverter* const kFz_TS0001_power_SlD[] = {
    &::zhc::generic::kFzOnOff,
    &kFzSlackyLocalAction, ZHC_FZ_COMMANDS_ON_OFF, &kFzSwitchCfg, &kFzProtect,
    &kFzMeteringPinned_TS0001_power_SlD,
    &kFzElectricalPinned_TS0001_power_SlD,
    &::zhc::generic::kFzPowerOnBehavior1,
};
bool tz_energy_reset(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                     std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "energy_reset" || in.type != ValueType::StringRef || !in.str || std::string_view(in.str) != "reset" ||
        out.size() < 3)
        return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x80;   // cluster-specific, client -> server, TSN patched by the adapter
    out_size = 3;
    return true;
}
constexpr TzConverter kTzEnergyReset{ .key = "energy_reset", .cluster = "seMetering", .cluster_id = 0x0702,
                                      .command_id = 0x80, .fn = tz_energy_reset, .user_config = nullptr };
constexpr const char* kEnergyReset[] = { "reset" };
const TzConverter* const kTz_TS0001_power_SlD[] = {
    &kTzEnergyReset,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzSwitchActions, &kTzSwitchType, &kTzOperationMode, &kTzProtect, &kTzRestart, &kTzVoltageMin, &kTzVoltageMax,
    &kTzCurrentMax, &kTzPowerMax, &kTzTimeReload,
};
constexpr const char* kModels_TS0001_power_SlD[] = { "TS0001_power-SlD" };

constexpr ReportingSpec kMeterReports_Def_TS0001_power_SlD[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},   // z2m configure: onOff, presentValue, customRelayControl
    {1, 0x0012, 0x0055, 0x21, 10, 0, 1, 0x0000},
    {1, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0x0000},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0300, 0x21, 10, 65000, 100),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 10),
};
}  // namespace


// z2m wires m.onOff({powerOnBehavior}) + m.electricityMeter() + custom 0xFXXX seMetering attrs
// (matching the TS011F-SlD plug). Standard kFzMetering+kFzElectricalMeasurement cover the
// energy/power/voltage/current pipeline.
constexpr const char* kVSwitchActions[] = { "off", "on" };
constexpr const char* kVSwitchType[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kVOperationMode[] = { "control_relay", "decoupled" };
constexpr const char* kVAction[] = {
    "on", "off", "toggle", "hold", "single", "double", "triple", "quadruple", "quintuple", "release" };
constexpr Expose kAutoExposes[] = {
    {"energy_reset", ExposeType::Enum, Access::Set, nullptr, "Reset of accumulated energy", kEnergyReset, 1},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"switch_actions", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kVSwitchActions, sizeof(kVSwitchActions) / sizeof(kVSwitchActions[0])},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Switch 1 type", kVSwitchType, sizeof(kVSwitchType) / sizeof(kVSwitchType[0])},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay decoupled", kVOperationMode, sizeof(kVOperationMode) / sizeof(kVOperationMode[0])},
    {"protect_control", ExposeType::Binary, Access::StateSet, nullptr, "Protection control enable/disable", nullptr, 0},
    {"automatic_restart", ExposeType::Binary, Access::StateSet, nullptr, "Automatic restart enable/disable for voltage only", nullptr, 0},
    {"voltage_min", ExposeType::Numeric, Access::StateSet, "V", "Minimum voltage value", nullptr, 0, ExposeCategory::State, 0, 300, 0},
    {"voltage_max", ExposeType::Numeric, Access::StateSet, "V", "Maximum voltage value", nullptr, 0, ExposeCategory::State, 0, 300, 0},
    {"current_max", ExposeType::Numeric, Access::StateSet, "A", "Maximum current value", nullptr, 0, ExposeCategory::State, 0, 16, 0},
    {"power_max", ExposeType::Numeric, Access::StateSet, "W", "Maximum power value", nullptr, 0, ExposeCategory::State, 0, 3600, 0},
    {"time_reload", ExposeType::Numeric, Access::StateSet, "sec", "Reload time", nullptr, 0, ExposeCategory::State, 5, 60, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kVAction, sizeof(kVAction) / sizeof(kVAction[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0012}, {1, 0x0007},
    ZHC_METER_BIND,
};
// --- end auto-generated block ---
// z2m configure reads (the run's dump).
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x10, 0x00, 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x0B, 0x05, 0x08, 0x05, 0x00, 0x03, 0x05, 0x05, 0x05, 0xF0, 0x06, 0xF0, 0x08, 0x08, 0x07, 0x08, 0x02, 0xF0, 0x03, 0xF0, 0x04, 0xF0 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0012, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0007, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0B04, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0702, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
};

extern const PreparedDefinition kDef_TS0001_power_SlD{
    .zigbee_models=kModels_TS0001_power_SlD, .zigbee_models_count=sizeof(kModels_TS0001_power_SlD)/sizeof(kModels_TS0001_power_SlD[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TS0001_power-SlD", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TS0001_power_SlD, .from_zigbee_count=sizeof(kFz_TS0001_power_SlD)/sizeof(kFz_TS0001_power_SlD[0]),
    .to_zigbee=kTz_TS0001_power_SlD, .to_zigbee_count=sizeof(kTz_TS0001_power_SlD)/sizeof(kTz_TS0001_power_SlD[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_TS0001_power_SlD,
.reports_count=sizeof(kMeterReports_Def_TS0001_power_SlD)/sizeof(kMeterReports_Def_TS0001_power_SlD[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::slacky_diy
