// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Easyiot ZB-LTH01 — Zigbee light and temperature sensor.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: easyiot.ts #ZB-LTH01.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::easyiot {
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

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzBattery,
};
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0402}, {1, 0x0405}, {1, 0x0400}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0400, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "ZB-LTH01" };

}  // namespace

extern const PreparedDefinition kDef_ZB_LTH01{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-LTH01", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::easyiot
