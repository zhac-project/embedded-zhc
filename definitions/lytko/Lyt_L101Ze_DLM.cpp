// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Lytko L101Ze-DLM — Dual channel thermostat without display.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js): exposes with their endpoints, converters
// lytkoExtend (custom hvacThermostat / hvacUserInterfaceCfg attributes, code 0x7777 from the custom cluster) +
// m.thermostat on the named endpoints + m.electricityMeter / power_apparent on endpoints 3 / 4,
// configure = z2m's configure (binds, reporting, reads; endpoint 0 = every endpoint with the cluster).
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: lytko.ts #L101Ze-DLM.
#include "definitions/lytko/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lytko {
namespace {

constexpr const char* kV_system_mode[] = { "off", "heat" };
constexpr const char* kV_running_mode[] = { "off", "heat" };
constexpr const char* kV_remote_sensing[] = { "internally", "remotely" };
constexpr const char* kV_sensor_type[] = { "3.3K", "5.0K", "6.8K", "10.0K", "12.0K", "14.8K", "15.0K", "20.0K", "33.0K", "47.0K" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &kFzLytkoSetbackRemoteEp3,
    &kFzLytkoSensorEp3,
    &kFzLytkoSetbackRemoteEp4,
    &kFzLytkoSensorEp4,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &kTzLytkoOccupiedSetback,
    &kTzLytkoRemoteSensing,
    &kTzLytkoSensorK,
};
constexpr Expose kExp[] = {
    {"local_temperature_3", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration_3", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 40, 0},
    {"system_mode_3", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_mode_3", ExposeType::Enum, Access::State, nullptr, "The current running mode", kV_running_mode, sizeof(kV_running_mode) / sizeof(kV_running_mode[0]), ExposeCategory::State},
    {"local_temperature_4", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration_4", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 40, 0},
    {"system_mode_4", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_mode_4", ExposeType::Enum, Access::State, nullptr, "The current running mode", kV_running_mode, sizeof(kV_running_mode) / sizeof(kV_running_mode[0]), ExposeCategory::State},
    {"occupied_setback_3", ExposeType::Numeric, Access::StateSet, "°C", "Hysteresis", nullptr, 0, ExposeCategory::Config},
    {"occupied_setback_4", ExposeType::Numeric, Access::StateSet, "°C", "Hysteresis", nullptr, 0, ExposeCategory::Config},
    {"remote_sensing_3", ExposeType::Enum, Access::StateSet, nullptr, "", kV_remote_sensing, sizeof(kV_remote_sensing) / sizeof(kV_remote_sensing[0]), ExposeCategory::Config},
    {"remote_sensing_4", ExposeType::Enum, Access::StateSet, nullptr, "", kV_remote_sensing, sizeof(kV_remote_sensing) / sizeof(kV_remote_sensing[0]), ExposeCategory::Config},
    {"sensor_type_3", ExposeType::Enum, Access::StateSet, nullptr, "Sensor type", kV_sensor_type, sizeof(kV_sensor_type) / sizeof(kV_sensor_type[0]), ExposeCategory::Config},
    {"sensor_type_4", ExposeType::Enum, Access::StateSet, nullptr, "Sensor type", kV_sensor_type, sizeof(kV_sensor_type) / sizeof(kV_sensor_type[0]), ExposeCategory::Config},
    {"power_apparent_3", ExposeType::Numeric, Access::State, "VA", "Power apparent", nullptr, 0, ExposeCategory::State},
    {"power_apparent_4", ExposeType::Numeric, Access::State, "VA", "Power apparent", nullptr, 0, ExposeCategory::State},
    {"current_3", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"current_4", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"energy_4", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {3, 0x0201}, {4, 0x0201}, ZHC_METER_BIND };
constexpr ReportingSpec kRep[] = {
    {3, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {3, 0x0201, 0x0010, 0x28, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {4, 0x0201, 0x0010, 0x28, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x001C, 0x30, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x001E, 0x30, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x0034, 0x20, 1, 3600, 1, 0x0000},
    {4, 0x0201, 0x0034, 0x20, 1, 3600, 1, 0x0000},
    {3, 0x0201, 0x001A, 0x18, 1, 3600, 1, 0x0000},
    {4, 0x0201, 0x001A, 0x18, 1, 3600, 1, 0x0000},
    {3, 0x0201, 0xFF00, 0x30, 1, 3600, 1, 0x7777},
    {4, 0x0201, 0xFF00, 0x30, 1, 3600, 1, 0x7777},
    {3, 0x0B04, 0x050F, 0x21, 60, 3600, 1, 0x0000},
    {4, 0x0B04, 0x050F, 0x21, 60, 3600, 1, 0x0000},
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x10, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x1E, 0x00, 0x34, 0x00, 0x1A, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x10, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x1E, 0x00, 0x34, 0x00, 0x1A, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0xFF };
constexpr std::uint8_t kRead3[] = { 0x00, 0xFF };
constexpr std::uint8_t kRead4[] = { 0x0F, 0x05 };
constexpr std::uint8_t kRead5[] = { 0x0F, 0x05 };
constexpr std::uint8_t kReadRms[] = { 0x08, 0x05 };
constexpr std::uint8_t kReadSumm[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 3, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 4, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0201, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x7777},
    {ConfigStepOp::Read, 4, 0x0201, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x7777},
    {ConfigStepOp::Read, 3, 0x0B04, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 4, 0x0B04, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0B04, 0x00, ::zhc::kStepFlagEveryEndpoint, kReadRms, sizeof(kReadRms), 0, 0},
    {ConfigStepOp::Read, 0, 0x0702, 0x00, ::zhc::kStepFlagEveryEndpoint, kReadSumm, sizeof(kReadSumm), 0, 0},
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9095e2a36a33;
constexpr const char* kModels[] = { "L101Ze-DLM" };

}  // namespace

extern const PreparedDefinition kDef_L101Ze_DLM{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="L101Ze-DLM", .vendor="Lytko",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::lytko
