// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-42 — auto-generated.
// Smart light switch - 2 gang v2.0
// z2m-source: nue_3a.ts #HGZB-42
//   m.deviceEndpoints({endpoints: {top: 11, bottom: 12}})
//   m.onOff({endpointNames: ["top", "bottom"], configureReporting: false})
//   configure: bind genOnOff on 11 and 12 (configureReporting for onOff fails, z2m #20867)
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// The port bound genOnOff on endpoint 1, which this switch has not got; the 11 / 12 binds are optional
// (NUE-AUWZO2 shares the fingerprint). A bare key goes to endpoint 11, z2m's first channel.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_HGZB_42 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_HGZB_42 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_HGZB_42[] = { "FNB56-ZSW02LX2.0" };

static constexpr const auto& kEndpoints_HGZB_42 = ::zhc::shared_tables::kTbl_EndpointLabel_de1800414a9b;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_HGZB_42[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_top", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_HGZB_42 = ::zhc::shared_tables::kTbl_BindingSpec_04349b8d0489;
constexpr FingerprintPair kFp_HGZB_42[] = { {"LXN-2S27LX1.0", "3A Smart Home DE"} };
}  // namespace

extern const PreparedDefinition kDef_HGZB_42{
    .zigbee_models=kModels_HGZB_42, .zigbee_models_count=sizeof(kModels_HGZB_42)/sizeof(kModels_HGZB_42[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-42", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_HGZB_42, .exposes_count=sizeof(kExposes_HGZB_42)/sizeof(kExposes_HGZB_42[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_42, .from_zigbee_count=sizeof(kFz_HGZB_42)/sizeof(kFz_HGZB_42[0]),
    .to_zigbee=kTz_HGZB_42, .to_zigbee_count=sizeof(kTz_HGZB_42)/sizeof(kTz_HGZB_42[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HGZB_42, .bindings_count=sizeof(kBindings_HGZB_42)/sizeof(kBindings_HGZB_42[0]),
    // Optional: NUE-AUWZO2 (endpoints 1 / 2) has the same fingerprint and resolves here until
    // fingerprints match endpoints (W5); a bind on an endpoint it lacks must not abort its configure.
    .bindings_optional_count=sizeof(kBindings_HGZB_42)/sizeof(kBindings_HGZB_42[0]),
    .endpoint_map=kEndpoints_HGZB_42, .endpoint_map_count=sizeof(kEndpoints_HGZB_42)/sizeof(kEndpoints_HGZB_42[0]),
    .default_endpoint=11,   // a bare key goes to z2m's first channel (no endpoint 1)
    .fingerprints=kFp_HGZB_42, .fingerprints_count=sizeof(kFp_HGZB_42)/sizeof(kFp_HGZB_42[0]),
};

}  // namespace zhc::devices::nue_3a
