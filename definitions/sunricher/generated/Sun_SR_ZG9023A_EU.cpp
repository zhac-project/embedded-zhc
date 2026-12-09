// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9023A-EU — per-channel hand port (z2m v26.139.0 parity).
// 4 ports switch with 2 usb ports (no metering)
// z2m-source: sunricher.ts #SR-ZG9023A-EU
//   m.deviceEndpoints({l1: 1, l2: 2, l3: 3, l4: 4, l5: 5}), m.onOff({endpointNames: ["l1" … "l5"]})
//
// state_l1..l5 and power_on_behavior_l1..l5. Configure: m.onOff binds genOnOff and reports onOff
// {0, 65000, 1} on every channel.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
static constexpr const auto& kFz_SR_ZG9023A_EU = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_SR_ZG9023A_EU = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SR_ZG9023A_EU[] = { "SR-ZG9023A-EU", "HK-LN-SOCKET-EU" };

static constexpr const auto& kEndpoints_SR_ZG9023A_EU = ::zhc::shared_tables::kTbl_EndpointLabel_56ea6603e5af;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_SR_ZG9023A_EU[] = {
    CHANNEL("l1"), CHANNEL("l2"), CHANNEL("l3"), CHANNEL("l4"), CHANNEL("l5"),
};
#undef CHANNEL
static constexpr const auto& kBindings_SR_ZG9023A_EU = ::zhc::shared_tables::kTbl_BindingSpec_a6e5571256c0;
static constexpr const auto& kReports_SR_ZG9023A_EU = ::zhc::shared_tables::kTbl_ReportingSpec_101c846ff06a;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9023A_EU{
    .zigbee_models=kModels_SR_ZG9023A_EU, .zigbee_models_count=sizeof(kModels_SR_ZG9023A_EU)/sizeof(kModels_SR_ZG9023A_EU[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9023A-EU", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9023A_EU, .exposes_count=sizeof(kExposes_SR_ZG9023A_EU)/sizeof(kExposes_SR_ZG9023A_EU[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9023A_EU, .from_zigbee_count=sizeof(kFz_SR_ZG9023A_EU)/sizeof(kFz_SR_ZG9023A_EU[0]),
    .to_zigbee=kTz_SR_ZG9023A_EU, .to_zigbee_count=sizeof(kTz_SR_ZG9023A_EU)/sizeof(kTz_SR_ZG9023A_EU[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9023A_EU, .bindings_count=sizeof(kBindings_SR_ZG9023A_EU)/sizeof(kBindings_SR_ZG9023A_EU[0]),
    .reports=kReports_SR_ZG9023A_EU, .reports_count=sizeof(kReports_SR_ZG9023A_EU)/sizeof(kReports_SR_ZG9023A_EU[0]),
    .endpoint_map=kEndpoints_SR_ZG9023A_EU, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9023A_EU)/sizeof(kEndpoints_SR_ZG9023A_EU[0]),
};

}  // namespace zhc::devices::sunricher
