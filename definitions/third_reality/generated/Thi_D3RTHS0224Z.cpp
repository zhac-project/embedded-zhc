// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: ThirdReality 3RTHS0224Z — Temperature and humidity sensor lite.
// T6b-3r: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: third_reality.ts #3RTHS0224Z.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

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

static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_1768e48a367b;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_75c0dc69a8c7;
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_f2bf3a08934a;
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr const char* kModels[] = { "3RTHS0224Z" };

}  // namespace

extern const PreparedDefinition kDef_D3RTHS0224Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RTHS0224Z", .vendor="ThirdReality",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::third_reality
