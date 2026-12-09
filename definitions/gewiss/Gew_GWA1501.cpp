// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Gewiss GWA1501 — Contact interface - 2 channels.
// T6b-gewiss: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: gewiss.ts #GWA1501.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gewiss {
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

constexpr ZclAttrRow kRows0[] = { {0x0055, "input", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genBinaryInput", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0x0055, "input", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genBinaryInput", &kMap1), 2);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"input_1", ExposeType::Binary, Access::State, nullptr, "State of input I1", nullptr, 0, ExposeCategory::State},
    {"input_2", ExposeType::Binary, Access::State, nullptr, "State of input I2", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {0, 0x000F} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
    {0, 0x000F, 0x0055, 0x10, 0, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x000F, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000},
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip[] = { "battery" };
constexpr const char* kModels[] = { "GWA1501_BinaryInput_FC" };

}  // namespace

extern const PreparedDefinition kDef_GWA1501{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GWA1501", .vendor="Gewiss",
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

}  // namespace zhc::devices::gewiss
