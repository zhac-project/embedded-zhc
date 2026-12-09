// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: IKEA E2435-NA — per-channel hand port (z2m v26.139.0 parity).
// TOFSMYGGA 2-gang outdoor plug (Matter); Ike_E2435 is the unrelated GRILLPLATS plug
// z2m-source: ikea.ts #E2435-NA
//   m.deviceEndpoints({endpoints: {"1": 1, "2": 2}})
//   m.onOff({endpointNames: ["1", "2"]})
//   m.identify()
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// identify is deferred (round-level class).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ikea {
namespace {
static constexpr const auto& kFz_E2435_NA = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_E2435_NA = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_E2435_NA[] = { "TOFSMYGGA plug outdoor" };

static constexpr const auto& kEndpoints_E2435_NA = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_E2435_NA[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_E2435_NA = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_E2435_NA = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_E2435_NA{
    .zigbee_models=kModels_E2435_NA, .zigbee_models_count=sizeof(kModels_E2435_NA)/sizeof(kModels_E2435_NA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2435-NA", .vendor="IKEA",
    .meta=nullptr, .exposes=kExposes_E2435_NA, .exposes_count=sizeof(kExposes_E2435_NA)/sizeof(kExposes_E2435_NA[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E2435_NA, .from_zigbee_count=sizeof(kFz_E2435_NA)/sizeof(kFz_E2435_NA[0]),
    .to_zigbee=kTz_E2435_NA, .to_zigbee_count=sizeof(kTz_E2435_NA)/sizeof(kTz_E2435_NA[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E2435_NA, .bindings_count=sizeof(kBindings_E2435_NA)/sizeof(kBindings_E2435_NA[0]),
    .reports=kReports_E2435_NA, .reports_count=sizeof(kReports_E2435_NA)/sizeof(kReports_E2435_NA[0]),
    .endpoint_map=kEndpoints_E2435_NA, .endpoint_map_count=sizeof(kEndpoints_E2435_NA)/sizeof(kEndpoints_E2435_NA[0]),
};

}  // namespace zhc::devices::ikea
