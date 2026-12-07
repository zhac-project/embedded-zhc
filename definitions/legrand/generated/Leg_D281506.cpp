// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Legrand 281506 — per-gang hand port (z2m v26.139.0 parity).
// Triple light switch
// z2m-source: legrand.ts #281506
//   fromZigbee [fz.identify, fzLegrand.binary_input_on_off, fzLegrand.cluster_fc01]
//   toZigbee [tzLegrand.identify, tzLegrand.led_mode], exposes led_in_dark / led_if_on
//   legrandExtend.addLegrandDevicesCluster(), m.deviceEndpoints({endpoints: {right: 1, center: 2, left: 3}})
//   m.onOff({configureReporting: true, endpointNames: ["right", "center", "left"]})
//
// Per gang: state_<label> (genOnOff, and genBinaryInput presentValue as
// fzLegrand.binary_input_on_off) and power_on_behavior_<label>. led_in_dark / led_if_on (and
// device_mode, published without an expose) come from cluster 0xFC01 read responses and stay bare.
// Configure: genOnOff bound and onOff reported {0, 65000, 1} on every gang. z2m binds no 0xFC01
// (the port did). identify is deferred (round-level class).
#include "definitions/_generic/_shared.hpp"
#include "definitions/legrand/_shared.hpp"

namespace zhc::devices::legrand {
namespace {
const FzConverter* const kFz_D281506[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::legrand::kFzBinaryInputOnOff,
    &::zhc::legrand::kFzClusterFc01,
};
const TzConverter* const kTz_D281506[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::legrand::kTzLedInDark,
    &::zhc::legrand::kTzLedIfOn,
};
constexpr const char* kModels_D281506[] = { "NLIS - Triple light switch" };

constexpr ::zhc::EndpointLabel kEndpoints_D281506[] = { {"right", 1}, {"center", 2}, {"left", 3} };
constexpr const char* kSkip_D281506[] = { "led_in_dark", "led_if_on", "device_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr Expose kExposes_D281506[] = {
    {"led_in_dark", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"led_if_on",   ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_D281506[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_D281506[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_D281506{
    .zigbee_models=kModels_D281506, .zigbee_models_count=sizeof(kModels_D281506)/sizeof(kModels_D281506[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="281506", .vendor="Legrand",
    .meta=nullptr, .exposes=kExposes_D281506, .exposes_count=sizeof(kExposes_D281506)/sizeof(kExposes_D281506[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D281506, .from_zigbee_count=sizeof(kFz_D281506)/sizeof(kFz_D281506[0]),
    .to_zigbee=kTz_D281506, .to_zigbee_count=sizeof(kTz_D281506)/sizeof(kTz_D281506[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D281506, .bindings_count=sizeof(kBindings_D281506)/sizeof(kBindings_D281506[0]),
    .reports=kReports_D281506, .reports_count=sizeof(kReports_D281506)/sizeof(kReports_D281506[0]),
    .endpoint_map=kEndpoints_D281506, .endpoint_map_count=sizeof(kEndpoints_D281506)/sizeof(kEndpoints_D281506[0]),
    .endpoint_skip_keys=kSkip_D281506, .endpoint_skip_keys_count=sizeof(kSkip_D281506)/sizeof(kSkip_D281506[0]),
};

}  // namespace zhc::devices::legrand
