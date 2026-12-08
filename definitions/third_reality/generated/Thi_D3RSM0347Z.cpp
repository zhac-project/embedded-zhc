// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: ThirdReality 3RSM0347Z — Smart Soil Moisture Sensor Gen2.
// T6b-3r: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: third_reality.ts #3RSM0347Z.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::third_reality {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclAttrRow kRows0[] = { {0x0031, "celsius_degree_calibration", 100}, {0x0032, "humidity_calibration", 100}, {0x0033, "fahrenheit_degree_calibration", 100} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x1407};
constexpr FzConverter kFzA0 = zcl_attr_fz("3rSoilGen2SpecialCluster", &kMap0);
constexpr ZclWriteSpec kSpec0{"celsius_degree_calibration", 0x0031, 0x29, 0x1407, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA0 = zcl_write_tz("3rSoilGen2SpecialCluster", 0xFF01, &kSpec0);
constexpr ZclWriteSpec kSpec1{"humidity_calibration", 0x0032, 0x29, 0x1407, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA1 = zcl_write_tz("3rSoilGen2SpecialCluster", 0xFF01, &kSpec1);
constexpr ZclWriteSpec kSpec2{"fahrenheit_degree_calibration", 0x0033, 0x29, 0x1407, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA2 = zcl_write_tz("3rSoilGen2SpecialCluster", 0xFF01, &kSpec2);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzSoilMoisture,
    &kFzA0,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0, ExposeCategory::State},
    {"celsius_degree_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Celsius degree calibration", nullptr, 0, ExposeCategory::State, -200, 200, 0},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -100, 100, 0},
    {"fahrenheit_degree_calibration", ExposeType::Numeric, Access::StateSet, "°F", "Fahrenheit degree calibration", nullptr, 0, ExposeCategory::State, -200, 200, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0408} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0408, 0x0000, 0x21, 10, 3600, 100, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0408, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr const char* kModels[] = { "3RSM0347Z" };

}  // namespace

extern const PreparedDefinition kDef_D3RSM0347Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RSM0347Z", .vendor="ThirdReality",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::third_reality
