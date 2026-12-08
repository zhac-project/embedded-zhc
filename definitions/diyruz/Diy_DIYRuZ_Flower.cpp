// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Diyruz DIYRuZ_Flower — Flower sensor.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: diyruz.ts #DIYRuZ_Flower.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::diyruz {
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
    &::zhc::generic::kFzSoilMoisture,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPressure,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIlluminance,
};
constexpr Expose kExp[] = {
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "hPa", "The measured atmospheric pressure", nullptr, 0, ExposeCategory::State},
    {"temperature_ds", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"temperature_bme", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {0, 0x0402}, {1, 0x0405}, {1, 0x0403}, {1, 0x0408}, {0, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0020, 0x20, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
    {0, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0403, 0x0010, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0408, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x20, 0x00, 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x14, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0403, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0400, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"bme", 1}, {"ds", 2} };
constexpr const char* kSkip[] = { "battery", "humidity", "illuminance", "pressure", "soil_moisture" };
constexpr const char* kModels[] = { "DIYRuZ_Flower" };

}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_Flower{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_Flower", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::diyruz
