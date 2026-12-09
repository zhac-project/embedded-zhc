// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Heiman HS2SW1A/HS2SW1A-N — Smart switch - 1 gang with neutral wire.
// T6b-heiman: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: heiman.ts #HS2SW1A/HS2SW1A-N.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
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

constexpr ZclAttrRow kRows0[] = { {0x0000, "device_temperature"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genDeviceTempCfg", &kMap0);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzA0,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature of the device", nullptr, 0, ExposeCategory::Diagnostic},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_fce98c0684e4;
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0002, 0x0000, 0x29, 300, 3600, 1, 0x0000},
};
constexpr const char* kModels[] = { "HS2SW1L-EF-3.0", "HS2SW1L-EFR-3.0", "HS2SW1A-N", "HS6SW1A-W-EF-3.0", "HS5SW1A-W-EF-3.0" };

// z2m fingerprint (modelID + manufacturerName), kept from the previous definition.
constexpr FingerprintPair kFp[] = { {"HS2SW1A-EF-3.0", "HEIMAN"}, {"HS2SW1A-EFR-3.0", "HEIMAN"} };

}  // namespace

extern const PreparedDefinition kDef_HS2SW1A_HS2SW1A_N{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS2SW1A/HS2SW1A-N", .vendor="Heiman",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::heiman
