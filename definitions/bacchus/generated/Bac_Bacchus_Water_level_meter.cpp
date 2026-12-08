// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA Bacchus Water level meter (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: bacchus/_attrs.hpp.
// z2m-source: bacchus.ts #Bacchus Water level meter.
#include "definitions/bacchus/_attrs.hpp"

namespace zhc::devices::bacchus {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_AnalogInput_376331,
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_OnOff_66605d,
};
const TzConverter* const kTz[] = {
    &kTz_tank_height_57b60f,
    &kTz_alarm_min_threshold_1fae91,
    &kTz_alarm_max_threshold_85d33e,
    &kTz_invert_threshold_9ff8c6,
    &kTz_measurment_period_65437c,
};
constexpr Expose kExp[] = {
    {"water_level", ExposeType::Numeric, Access::State, "cm", "Current water level in cm", nullptr, 0, ExposeCategory::State},
    {"out_of_service", ExposeType::Binary, Access::State, nullptr, "Level is out if service", nullptr, 0, ExposeCategory::State},
    {"filling", ExposeType::Numeric, Access::State, "%", "Tank filling", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"tank_height", ExposeType::Numeric, Access::StateSet, "cm", "Water tank height in cm", nullptr, 0, ExposeCategory::Config, 0, 450, 0},
    {"alarm_min_threshold", ExposeType::Numeric, Access::StateSet, "%", "Min threshold for alarm binding", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"alarm_max_threshold", ExposeType::Numeric, Access::StateSet, "%", "Max threshold for alarm binding", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"invert_threshold", ExposeType::Binary, Access::StateSet, nullptr, "Invert thresholds for on and off commands", nullptr, 0, ExposeCategory::Config},
    {"measurment_period", ExposeType::Numeric, Access::StateSet, "min", "Max threshold for alarm binding", nullptr, 0, ExposeCategory::Config, 0, 3600, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x000C}, {1, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x000C, 0x0055, 0x39, 0, 3600, 0x00000000u /* 0 */, 0x0000},
    {1, 0x000C, 0x0051, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x05, 0xF0, 0x07, 0xF0, 0x45, 0x00, 0x41, 0x00, 0x51, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x08, 0xF0 };
constexpr std::uint8_t kRead2[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x000C, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
};
constexpr const char* kModels[] = { "Bacchus Water level meter" };

}  // namespace

extern const PreparedDefinition kDef_Bacchus_Water_level_meter{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Bacchus Water level meter", .vendor="Bacchus",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::bacchus
