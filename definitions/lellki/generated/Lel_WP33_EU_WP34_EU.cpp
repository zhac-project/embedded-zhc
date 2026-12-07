// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lellki WP33-EU/WP34-EU — per-outlet hand port (z2m v26.139.0 parity).
// Multiprise with 4 AC outlets and 2 USB super charging ports (16A)
// z2m-source: lellki.ts #WP33-EU/WP34-EU
//   zigbeeModel ["JZ-ZB-005", "E220-KR5N0Z0-HA"], fingerprint TS011F + 3 manufacturers
//   toZigbee / fromZigbee tuya power_on_behavior_2, exposes [e.power_on_behavior()]
//   configure: tuya.configureMagicPacket
//   m.deviceEndpoints({endpoints: {l1: 1 … l5: 5}}), m.onOff({endpointNames: [l1 … l5], powerOnBehavior: false})
//
// state_l1 … state_l5 per outlet; power_on_behavior (manuSpecificTuya3 0xD010, off / on / previous)
// is exposed bare and decoded under that name (ruling W2-T1: z2m's fz postfixes the endpoint).
// Configure: m.onOff binds genOnOff and reports onOff {0, 65000, 1} on every endpoint it finds;
// one definition covers several products, so endpoints 2-5 are optional rows. The hub sends the
// magic packet after the binds and reports.
// The two zigbeeModels match on their own (z2m); the port had gated them by the TS011F
// manufacturer names, so they resolved to nothing.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::lellki {
namespace {
const FzConverter* const kFz_WP33_EU_WP34_EU[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
};
const TzConverter* const kTz_WP33_EU_WP34_EU[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
};
constexpr const char* kModels_WP33_EU_WP34_EU[] = { "JZ-ZB-005", "E220-KR5N0Z0-HA" };

constexpr ::zhc::EndpointLabel kEndpoints_WP33_EU_WP34_EU[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5} };
constexpr const char* kSkip_WP33_EU_WP34_EU[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes_WP33_EU_WP34_EU[] = {
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// The last 4 binds (endpoints 2-5) are optional (bindings_optional_count).
constexpr BindingSpec kBindings_WP33_EU_WP34_EU[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006} };
constexpr ReportingSpec kReports_WP33_EU_WP34_EU[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
};
constexpr FingerprintPair kFp_WP33_EU_WP34_EU[] = {
    {"TS011F", "_TZ3000_air9m6af"}, {"TS011F", "_TZ3000_9djocypn"}, {"TS011F", "_TZ3000_bppxj3sf"},
};
}  // namespace

extern const PreparedDefinition kDef_WP33_EU_WP34_EU{
    .zigbee_models=kModels_WP33_EU_WP34_EU, .zigbee_models_count=sizeof(kModels_WP33_EU_WP34_EU)/sizeof(kModels_WP33_EU_WP34_EU[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WP33-EU/WP34-EU", .vendor="Lellki",
    .meta=nullptr, .exposes=kExposes_WP33_EU_WP34_EU, .exposes_count=sizeof(kExposes_WP33_EU_WP34_EU)/sizeof(kExposes_WP33_EU_WP34_EU[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WP33_EU_WP34_EU, .from_zigbee_count=sizeof(kFz_WP33_EU_WP34_EU)/sizeof(kFz_WP33_EU_WP34_EU[0]),
    .to_zigbee=kTz_WP33_EU_WP34_EU, .to_zigbee_count=sizeof(kTz_WP33_EU_WP34_EU)/sizeof(kTz_WP33_EU_WP34_EU[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WP33_EU_WP34_EU, .bindings_count=sizeof(kBindings_WP33_EU_WP34_EU)/sizeof(kBindings_WP33_EU_WP34_EU[0]),
    .bindings_optional_count=4,
    .reports=kReports_WP33_EU_WP34_EU, .reports_count=sizeof(kReports_WP33_EU_WP34_EU)/sizeof(kReports_WP33_EU_WP34_EU[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_WP33_EU_WP34_EU, .endpoint_map_count=sizeof(kEndpoints_WP33_EU_WP34_EU)/sizeof(kEndpoints_WP33_EU_WP34_EU[0]),
    .endpoint_skip_keys=kSkip_WP33_EU_WP34_EU,
    .endpoint_skip_keys_count=sizeof(kSkip_WP33_EU_WP34_EU)/sizeof(kSkip_WP33_EU_WP34_EU[0]),
    .fingerprints=kFp_WP33_EU_WP34_EU, .fingerprints_count=sizeof(kFp_WP33_EU_WP34_EU)/sizeof(kFp_WP33_EU_WP34_EU[0]),
};

}  // namespace zhc::devices::lellki
