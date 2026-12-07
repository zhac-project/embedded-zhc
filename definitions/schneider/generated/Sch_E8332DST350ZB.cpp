// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider E8332DST350ZB — auto-generated.
// Wiser AvatarOn 2G dimmer switch
// z2m-source: schneider_electric.ts #E8332DST350ZB
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11}}),
//   m.light({endpointNames: ["l1", "l2"], effect: false, color: false, powerOnBehavior: false,
//            configureReporting: true}),
//   schneiderElectricExtend.addVisaConfigurationCluster(ENUM8), visaConfigIndicatorLuminanceLevel(),
//   visaConfigIndicatorColor(), visaIndicatorMode([2, 0, 3, 1])
//
// state_lN / brightness_lN per gang; genOnOff + genLevelCtrl bound on 10 / 11, onOff {0, 65000, 1}
// and currentLevel {5 s, 65000, 1} reported (the port bound endpoint 1, which the switch does not
// have). The indicator settings are device-wide and bare, enum8 on the wire with this device's
// own indicator-mode numbers.
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
const FzConverter* const kFz_E8332DST350ZB[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::schneider::kFzSchneiderVisaSwitchEnum8,
};
const TzConverter* const kTz_E8332DST350ZB[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::schneider::kTzSchneiderIndicatorLuminanceEnum8,
    &::zhc::schneider::kTzSchneiderIndicatorColorEnum8,
    &::zhc::schneider::kTzSchneiderIndicatorModeEnum8,
};
constexpr const char* kModels_E8332DST350ZB[] = { "E8332DST350ZB" };
constexpr ::zhc::EndpointLabel kEndpoints_E8332DST350ZB[] = { {"l1", 10}, {"l2", 11} };
constexpr const char* kSkip_E8332DST350ZB[] = { "indicator_luminance_level", "indicator_color", "indicator_mode" };
constexpr Expose kExposes_E8332DST350ZB[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"indicator_luminance_level", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator luminance Level",
     ::zhc::schneider::kVisaLuminanceValues,
     sizeof(::zhc::schneider::kVisaLuminanceValues) / sizeof(::zhc::schneider::kVisaLuminanceValues[0])},
    {"indicator_color", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator color",
     ::zhc::schneider::kVisaColorValues,
     sizeof(::zhc::schneider::kVisaColorValues) / sizeof(::zhc::schneider::kVisaColorValues[0])},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator mode for switch",
     ::zhc::schneider::kVisaIndicatorModeValues,
     sizeof(::zhc::schneider::kVisaIndicatorModeValues) / sizeof(::zhc::schneider::kVisaIndicatorModeValues[0])},
};
constexpr BindingSpec kBindings_E8332DST350ZB[] = { {10, 0x0006}, {10, 0x0008}, {11, 0x0006}, {11, 0x0008} };
constexpr ReportingSpec kReports_E8332DST350ZB[] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {10, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {11, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_E8332DST350ZB{
    .zigbee_models=kModels_E8332DST350ZB, .zigbee_models_count=sizeof(kModels_E8332DST350ZB)/sizeof(kModels_E8332DST350ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8332DST350ZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_E8332DST350ZB, .exposes_count=sizeof(kExposes_E8332DST350ZB)/sizeof(kExposes_E8332DST350ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E8332DST350ZB, .from_zigbee_count=sizeof(kFz_E8332DST350ZB)/sizeof(kFz_E8332DST350ZB[0]),
    .to_zigbee=kTz_E8332DST350ZB, .to_zigbee_count=sizeof(kTz_E8332DST350ZB)/sizeof(kTz_E8332DST350ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E8332DST350ZB, .bindings_count=sizeof(kBindings_E8332DST350ZB)/sizeof(kBindings_E8332DST350ZB[0]),
    .reports=kReports_E8332DST350ZB, .reports_count=sizeof(kReports_E8332DST350ZB)/sizeof(kReports_E8332DST350ZB[0]),
    .endpoint_map=kEndpoints_E8332DST350ZB, .endpoint_map_count=sizeof(kEndpoints_E8332DST350ZB)/sizeof(kEndpoints_E8332DST350ZB[0]),
    .endpoint_skip_keys=kSkip_E8332DST350ZB, .endpoint_skip_keys_count=sizeof(kSkip_E8332DST350ZB)/sizeof(kSkip_E8332DST350ZB[0]),
};

}  // namespace zhc::devices::schneider
