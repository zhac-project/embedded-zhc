// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Bacchus Mercury_3ph_Counter — Zigbee Mercury 3 Phase electricity meter.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: bacchus.ts #Mercury_3ph_Counter.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::bacchus {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclAttrRow kRows0[] = { {0x050B, "power"}, {0x0106, "power"}, {0x0505, "voltage"}, {0x0100, "voltage"}, {0x0508, "current"}, {0x0103, "current"}, {0x090B, "power_phase_b"}, {0x0A0B, "power_phase_c"}, {0x0905, "voltage_phase_b"}, {0x0A05, "voltage_phase_c"}, {0x0908, "current_phase_b"}, {0x0A08, "current_phase_c"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("haElectricalMeasurement", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0100, "energy_t1", 1000}, {0x0102, "energy_t2", 1000}, {0x0104, "energy_t3", 1000}, {0x0106, "energy_t4", 1000}, {0x0000, "energy_all", 1000}, {0xF002, "measurement_period"}, {0xF001, "device_address"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("seMetering", &kMap1);
constexpr ZclWriteSpec kSpec0{"measurement_period", 0xF002, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = zcl_write_tz("seMetering", 0x0702, &kSpec0);
constexpr ZclWriteSpec kSpec1{"device_address", 0xF001, 0x23, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = zcl_write_tz("seMetering", 0x0702, &kSpec1);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &kFzA0,
    &kFzA1,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
};
constexpr Expose kExp[] = {
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"power_phase_b", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power on phase B", nullptr, 0, ExposeCategory::State},
    {"power_phase_c", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power on phase C", nullptr, 0, ExposeCategory::State},
    {"voltage_phase_b", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value on phase B", nullptr, 0, ExposeCategory::State},
    {"voltage_phase_c", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value on phase C", nullptr, 0, ExposeCategory::State},
    {"current_phase_b", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current on phase B", nullptr, 0, ExposeCategory::State},
    {"current_phase_c", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current on phase C", nullptr, 0, ExposeCategory::State},
    {"energy_t1", ExposeType::Numeric, Access::State, "kWh", "Energy on tariff 1", nullptr, 0, ExposeCategory::State},
    {"energy_t2", ExposeType::Numeric, Access::State, "kWh", "Energy on tariff 2", nullptr, 0, ExposeCategory::State},
    {"energy_t3", ExposeType::Numeric, Access::State, "kWh", "Energy on tariff 3", nullptr, 0, ExposeCategory::State},
    {"energy_t4", ExposeType::Numeric, Access::State, "kWh", "Energy on tariff 4", nullptr, 0, ExposeCategory::State},
    {"energy_all", ExposeType::Numeric, Access::State, "kWh", "Energy on all tariffs", nullptr, 0, ExposeCategory::State},
    {"measurement_period", ExposeType::Numeric, Access::StateSet, "sec", "Measurement Period", nullptr, 0, ExposeCategory::State, 10, 600, 0},
    {"device_address", ExposeType::Numeric, Access::StateSet, nullptr, "Device Address", nullptr, 0, ExposeCategory::State, 0, 99999999, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {0, 0x0B04}, {0, 0x0702}, {0, 0x0402} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0B04, 0x050B, 0x29, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x090B, 0x29, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0A0B, 0x29, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0508, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0908, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0A08, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0505, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0905, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0B04, 0x0A05, 0x21, 0, 30, 1, 0x0000},
    {0, 0x0702, 0x0100, 0x25, 0, 30, 1, 0x0000},
    {0, 0x0702, 0x0102, 0x25, 0, 30, 1, 0x0000},
    {0, 0x0702, 0x0104, 0x25, 0, 30, 1, 0x0000},
    {0, 0x0702, 0x0106, 0x25, 0, 30, 1, 0x0000},
    {0, 0x0702, 0x0000, 0x25, 0, 30, 1, 0x0000},
    {0, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x01, 0xF0, 0x02, 0xF0 };
constexpr std::uint8_t kRead1[] = { 0x05, 0x06, 0x04, 0x06, 0x03, 0x06, 0x02, 0x06, 0x01, 0x06, 0x00, 0x06, 0x0B, 0x05, 0x0B, 0x09, 0x0B, 0x0A, 0x08, 0x05, 0x08, 0x09, 0x08, 0x0A, 0x05, 0x05, 0x05, 0x09, 0x05, 0x0A };
constexpr std::uint8_t kRead2[] = { 0x00, 0x01, 0x02, 0x01, 0x04, 0x01, 0x06, 0x01, 0x00, 0x00, 0x02, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 2, 0x0702, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0B04, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0702, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "Mercury_3ph_Counter" };

}  // namespace

extern const PreparedDefinition kDef_Mercury_3ph_Counter{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Mercury_3ph_Counter", .vendor="Bacchus",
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
