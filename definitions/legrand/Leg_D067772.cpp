// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Legrand 067772 — per-gang hand port (z2m v26.139.0 parity).
// Double wired switch with neutral. zigbeeModel " NLIS - Double light switch" + 4 NULs (they end the C string).
// z2m-source: legrand.ts #067772
//   fromZigbee [fz.identify, fzLegrand.binary_input_on_off, fzLegrand.cluster_fc01]
//   toZigbee [tzLegrand.identify, tzLegrand.led_mode], exposes led_in_dark / led_if_on
//   legrandExtend.addLegrandDevicesCluster(), m.deviceEndpoints({endpoints: {left: 2, right: 1}})
//   m.onOff({configureReporting: true, endpointNames: ["left", "right"]})
//
// Per gang: state_<label> (genOnOff, and genBinaryInput presentValue as
// fzLegrand.binary_input_on_off) and power_on_behavior_<label>. led_in_dark / led_if_on (and
// device_mode, published without an expose) come from cluster 0xFC01 read responses and stay bare.
// Configure: genOnOff bound and onOff reported {0, 65000, 1} on every gang. z2m binds no 0xFC01
// (the port did). identify is deferred (round-level class).
#include "definitions/_generic/_shared.hpp"
#include "definitions/legrand/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::legrand {
namespace {
const FzConverter* const kFz_D067772[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::legrand::kFzBinaryInputOnOff,
    &::zhc::legrand::kFzClusterFc01,
};
const TzConverter* const kTz_D067772[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::legrand::kTzLedInDark,
    &::zhc::legrand::kTzLedIfOn,
};
constexpr const char* kModels_D067772[] = { " NLIS - Double light switch" };

static constexpr const auto& kEndpoints_D067772 = ::zhc::shared_tables::kTbl_EndpointLabel_46872ff19c89;
constexpr const char* kSkip_D067772[] = { "led_in_dark", "led_if_on", "device_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr Expose kExposes_D067772[] = {
    {"led_in_dark", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"led_if_on",   ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_D067772 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_D067772 = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_D067772{
    .zigbee_models=kModels_D067772, .zigbee_models_count=sizeof(kModels_D067772)/sizeof(kModels_D067772[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="067772", .vendor="Legrand",
    .meta=nullptr, .exposes=kExposes_D067772, .exposes_count=sizeof(kExposes_D067772)/sizeof(kExposes_D067772[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D067772, .from_zigbee_count=sizeof(kFz_D067772)/sizeof(kFz_D067772[0]),
    .to_zigbee=kTz_D067772, .to_zigbee_count=sizeof(kTz_D067772)/sizeof(kTz_D067772[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D067772, .bindings_count=sizeof(kBindings_D067772)/sizeof(kBindings_D067772[0]),
    .reports=kReports_D067772, .reports_count=sizeof(kReports_D067772)/sizeof(kReports_D067772[0]),
    .endpoint_map=kEndpoints_D067772, .endpoint_map_count=sizeof(kEndpoints_D067772)/sizeof(kEndpoints_D067772[0]),
    .endpoint_skip_keys=kSkip_D067772, .endpoint_skip_keys_count=sizeof(kSkip_D067772)/sizeof(kSkip_D067772[0]),
};

}  // namespace zhc::devices::legrand
