// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-43 — auto-generated.
// Smart light switch - 3 gang v2.0
// z2m-source: nue_3a.ts #HGZB-43
//   m.deviceEndpoints({endpoints: {top: 1, center: 2, bottom: 3}})
//   m.onOff({endpointNames: ["top", "center", "bottom"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_HGZB_43 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_HGZB_43 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_HGZB_43[] = { "FNB56-ZSW03LX2.0", "LXN-3S27LX1.0" };

static constexpr const auto& kEndpoints_HGZB_43 = ::zhc::shared_tables::kTbl_EndpointLabel_518fa8b323cb;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_HGZB_43[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_top", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_HGZB_43 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_HGZB_43 = ::zhc::shared_tables::kTbl_ReportingSpec_924463528152;
}  // namespace

extern const PreparedDefinition kDef_HGZB_43{
    .zigbee_models=kModels_HGZB_43, .zigbee_models_count=sizeof(kModels_HGZB_43)/sizeof(kModels_HGZB_43[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-43", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_HGZB_43, .exposes_count=sizeof(kExposes_HGZB_43)/sizeof(kExposes_HGZB_43[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_43, .from_zigbee_count=sizeof(kFz_HGZB_43)/sizeof(kFz_HGZB_43[0]),
    .to_zigbee=kTz_HGZB_43, .to_zigbee_count=sizeof(kTz_HGZB_43)/sizeof(kTz_HGZB_43[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HGZB_43, .bindings_count=sizeof(kBindings_HGZB_43)/sizeof(kBindings_HGZB_43[0]),
    .reports=kReports_HGZB_43, .reports_count=sizeof(kReports_HGZB_43)/sizeof(kReports_HGZB_43[0]),
    .endpoint_map=kEndpoints_HGZB_43, .endpoint_map_count=sizeof(kEndpoints_HGZB_43)/sizeof(kEndpoints_HGZB_43[0]),
};

}  // namespace zhc::devices::nue_3a
