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

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG9023A_EU[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_SR_ZG9023A_EU[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_SR_ZG9023A_EU[] = { "SR-ZG9023A-EU", "HK-LN-SOCKET-EU" };

constexpr ::zhc::EndpointLabel kEndpoints_SR_ZG9023A_EU[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_SR_ZG9023A_EU[] = {
    CHANNEL("l1"), CHANNEL("l2"), CHANNEL("l3"), CHANNEL("l4"), CHANNEL("l5"),
};
#undef CHANNEL
constexpr BindingSpec kBindings_SR_ZG9023A_EU[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006} };
constexpr ReportingSpec kReports_SR_ZG9023A_EU[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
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
