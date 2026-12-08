// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nodon IRB-4-1-00 — hand-rewrite (climate enum keys + humidity).
// IR Blaster (climate-style controller; uses fz.thermostat + fz.fan).
//
// z2m wires the standard ZCL thermostat + fan + an extra `m.humidity()`.
// The auto-generated port had `system_mode` and `fan_mode` typed as
// `Binary` — they are enum-of-strings (off/heat/cool/auto/dry/fan_only
// and off/low/medium/high/auto). Cooling setpoint, min/max heat/cool
// setpoint limits and control_sequence_of_operation are not yet wired;
// ac_louver_position uses the shared kFz/kTzAcLouverPosition (z2m v26.125.0).
//
// z2m-source: nodon.ts #IRB-4-1-00.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: nodon.ts #IRB-4-1-00).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

namespace zhc::devices::nodon {
namespace {
const FzConverter* const kFz_IRB_4_1_00[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzFanMode,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzAcLouverPosition,
};
const TzConverter* const kTz_IRB_4_1_00[] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatOccupiedCoolingSetpoint,
    &::zhc::generic::kTzThermostat,
    &::zhc::generic::kTzAcLouverPosition,
};
constexpr const char* kModels_IRB_4_1_00[] = { "IRB-4-1-00" };

}  // namespace


// Hand-aligned to z2m exposes (cooling/min/max setpoints still TODO).
constexpr const char* kW6V_IRB_4_1_00_sm_system_mode[] = {"off", "heat", "cool", "auto", "dry", "fan_only"};
constexpr Expose kAutoExposes[] = {
    {"local_temperature",        ExposeType::Numeric, Access::State,    "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode",              ExposeType::Enum,    Access::StateSet, nullptr,
        "off / heat / cool / auto / dry / fan_only", kW6V_IRB_4_1_00_sm_system_mode, sizeof(kW6V_IRB_4_1_00_sm_system_mode) / sizeof(kW6V_IRB_4_1_00_sm_system_mode[0])},
    {"fan_mode",                 ExposeType::Enum,    Access::StateSet, nullptr,
        "off / low / medium / high / auto", nullptr, 0},
    {"humidity",                 ExposeType::Numeric, Access::State,    "%", nullptr, nullptr, 0},
    {"ac_louver_position",       ExposeType::Enum,    Access::StateSet, nullptr, nullptr,
        ::zhc::generic::kAcLouverPositions, 5},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -2, 2},
    {"occupied_cooling_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 18, 30},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0201},
    {1, 0x0202},
    {1, 0x0405},
};
// --- end auto-generated block ---

// z2m m.humidity(): measuredValue {10_SECONDS, 1_HOUR, 100}.
constexpr ReportingSpec kZ2mReports[] = {
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
};

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x00, 0x00};
constexpr std::uint8_t kZ2mRead1[] = {0x00, 0x00};
constexpr std::uint8_t kZ2mRead2[] = {0x10, 0x00};
constexpr std::uint8_t kZ2mRead3[] = {0x12, 0x00};
constexpr std::uint8_t kZ2mRead4[] = {0x11, 0x00};
constexpr std::uint8_t kZ2mRead5[] = {0x1C, 0x00};
constexpr std::uint8_t kZ2mRead6[] = {0x45, 0x00};
constexpr std::uint8_t kZ2mRead7[] = {0x00, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0405, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead1, sizeof(kZ2mRead1), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead2, sizeof(kZ2mRead2), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead3, sizeof(kZ2mRead3), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead4, sizeof(kZ2mRead4), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead5, sizeof(kZ2mRead5), 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kZ2mRead6, sizeof(kZ2mRead6), 0},
    {ConfigStepOp::Read, 1, 0x0202, 0, 0, kZ2mRead7, sizeof(kZ2mRead7), 0},
};

extern const PreparedDefinition kDef_IRB_4_1_00{
    .zigbee_models=kModels_IRB_4_1_00, .zigbee_models_count=sizeof(kModels_IRB_4_1_00)/sizeof(kModels_IRB_4_1_00[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IRB-4-1-00", .vendor="Nodon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IRB_4_1_00, .from_zigbee_count=sizeof(kFz_IRB_4_1_00)/sizeof(kFz_IRB_4_1_00[0]),
    .to_zigbee=kTz_IRB_4_1_00, .to_zigbee_count=sizeof(kTz_IRB_4_1_00)/sizeof(kTz_IRB_4_1_00[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
};

}  // namespace zhc::devices::nodon
