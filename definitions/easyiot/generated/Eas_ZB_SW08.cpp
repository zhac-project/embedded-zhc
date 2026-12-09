// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Easyiot ZB-SW08 — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 8-channel relay (endpoints l1..l8 → ep1..ep8)
// z2m-source: easyiot.ts #ZB-SW08
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, l5: 5, l6: 6, l7: 7, l8: 8}})
//   m.onOff({powerOnBehavior: false, configureReporting: false, endpointNames: ["l1", "l2", "l3", "l4", "l5", "l6", "l7", "l8"]})
//
// Each channel is its own key, as z2m names it: state_<label>.
// configureReporting: false — z2m configures nothing; the genOnOff binds are kept from the port.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::easyiot {
namespace {
static constexpr const auto& kFz_ZB_SW08 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_ZB_SW08 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;

static constexpr const auto& kEndpoints_ZB_SW08 = ::zhc::shared_tables::kTbl_EndpointLabel_501635032d3e;
static constexpr const auto& kExposes_ZB_SW08 = ::zhc::shared_tables::kTbl_Expose_73ff51300c34;
static constexpr const auto& kBindings_ZB_SW08 = ::zhc::shared_tables::kTbl_BindingSpec_2bafd4f6a6c2;
}  // namespace

constexpr FingerprintPair kFp_ZB_SW08[] = { {"ZB-SW08", "easyiot"} };

extern const PreparedDefinition kDef_ZB_SW08{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-SW08", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExposes_ZB_SW08, .exposes_count=sizeof(kExposes_ZB_SW08)/sizeof(kExposes_ZB_SW08[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_SW08, .from_zigbee_count=sizeof(kFz_ZB_SW08)/sizeof(kFz_ZB_SW08[0]),
    .to_zigbee=kTz_ZB_SW08, .to_zigbee_count=sizeof(kTz_ZB_SW08)/sizeof(kTz_ZB_SW08[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_SW08, .bindings_count=sizeof(kBindings_ZB_SW08)/sizeof(kBindings_ZB_SW08[0]),
    .endpoint_map=kEndpoints_ZB_SW08, .endpoint_map_count=sizeof(kEndpoints_ZB_SW08)/sizeof(kEndpoints_ZB_SW08[0]),
    .fingerprints=kFp_ZB_SW08, .fingerprints_count=sizeof(kFp_ZB_SW08)/sizeof(kFp_ZB_SW08[0]),
};

}  // namespace zhc::devices::easyiot
