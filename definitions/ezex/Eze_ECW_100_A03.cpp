// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ezex ECW-100-A03 — per-channel hand port (z2m v26.139.0 parity).
// Zigbee switch 3 gang
// z2m-source: ezex.ts #ECW-100-A03
//   m.deviceEndpoints({endpoints: {top: 1, center: 2, bottom: 3}})
//   m.onOff({endpointNames: ["top", "center", "bottom"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ezex {
namespace {
static constexpr const auto& kFz_ECW_100_A03 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_ECW_100_A03 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_ECW_100_A03[] = { "E220-KR3N0Z0-HA" };

static constexpr const auto& kEndpoints_ECW_100_A03 = ::zhc::shared_tables::kTbl_EndpointLabel_518fa8b323cb;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ECW_100_A03[] = {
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
static constexpr const auto& kBindings_ECW_100_A03 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_ECW_100_A03 = ::zhc::shared_tables::kTbl_ReportingSpec_924463528152;
}  // namespace

extern const PreparedDefinition kDef_ECW_100_A03{
    .zigbee_models=kModels_ECW_100_A03, .zigbee_models_count=sizeof(kModels_ECW_100_A03)/sizeof(kModels_ECW_100_A03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ECW-100-A03", .vendor="Ezex",
    .meta=nullptr, .exposes=kExposes_ECW_100_A03, .exposes_count=sizeof(kExposes_ECW_100_A03)/sizeof(kExposes_ECW_100_A03[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ECW_100_A03, .from_zigbee_count=sizeof(kFz_ECW_100_A03)/sizeof(kFz_ECW_100_A03[0]),
    .to_zigbee=kTz_ECW_100_A03, .to_zigbee_count=sizeof(kTz_ECW_100_A03)/sizeof(kTz_ECW_100_A03[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ECW_100_A03, .bindings_count=sizeof(kBindings_ECW_100_A03)/sizeof(kBindings_ECW_100_A03[0]),
    .reports=kReports_ECW_100_A03, .reports_count=sizeof(kReports_ECW_100_A03)/sizeof(kReports_ECW_100_A03[0]),
    .endpoint_map=kEndpoints_ECW_100_A03, .endpoint_map_count=sizeof(kEndpoints_ECW_100_A03)/sizeof(kEndpoints_ECW_100_A03[0]),
};

}  // namespace zhc::devices::ezex
