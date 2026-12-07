// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider E8333SRY800ZB — auto-generated.
// Wiser AvatarOn 3G onoff switch
// z2m-source: schneider_electric.ts #E8333SRY800ZB
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11, l3: 12}}), m.onOff({endpointNames: ["l1", "l2", "l3"], powerOnBehavior: false}),
//   schneiderElectricExtend.addVisaConfigurationCluster(UINT8), visaConfigIndicatorLuminanceLevel(), visaConfigIndicatorColor(),
//   visaIndicatorMode([0, 1, 2, 3])
//
// state_lN per gang; genOnOff bound and onOff {0, 65000, 1} reported on the gang endpoints (the port
// bound endpoint 1, which the switch does not have). The visaConfiguration indicator settings are
// device-wide and bare (uint8 on the wire, manufacturer 0x105E).
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
const FzConverter* const kFz_E8333SRY800ZB[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::schneider::kFzSchneiderVisaSwitch,
};
const TzConverter* const kTz_E8333SRY800ZB[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::schneider::kTzSchneiderIndicatorLuminance,
    &::zhc::schneider::kTzSchneiderIndicatorColor,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
};
constexpr const char* kModels_E8333SRY800ZB[] = { "E8333SRY800ZB" };
constexpr ::zhc::EndpointLabel kEndpoints_E8333SRY800ZB[] = { {"l1", 10}, {"l2", 11}, {"l3", 12} };
constexpr const char* kSkip_E8333SRY800ZB[] = { "indicator_luminance_level", "indicator_color", "indicator_mode" };
constexpr Expose kExposes_E8333SRY800ZB[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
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
constexpr BindingSpec kBindings_E8333SRY800ZB[] = { {10, 0x0006}, {11, 0x0006}, {12, 0x0006} };
constexpr ReportingSpec kReports_E8333SRY800ZB[] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {12, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_E8333SRY800ZB{
    .zigbee_models=kModels_E8333SRY800ZB, .zigbee_models_count=sizeof(kModels_E8333SRY800ZB)/sizeof(kModels_E8333SRY800ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8333SRY800ZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_E8333SRY800ZB, .exposes_count=sizeof(kExposes_E8333SRY800ZB)/sizeof(kExposes_E8333SRY800ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E8333SRY800ZB, .from_zigbee_count=sizeof(kFz_E8333SRY800ZB)/sizeof(kFz_E8333SRY800ZB[0]),
    .to_zigbee=kTz_E8333SRY800ZB, .to_zigbee_count=sizeof(kTz_E8333SRY800ZB)/sizeof(kTz_E8333SRY800ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E8333SRY800ZB, .bindings_count=sizeof(kBindings_E8333SRY800ZB)/sizeof(kBindings_E8333SRY800ZB[0]),
    .reports=kReports_E8333SRY800ZB, .reports_count=sizeof(kReports_E8333SRY800ZB)/sizeof(kReports_E8333SRY800ZB[0]),
    .endpoint_map=kEndpoints_E8333SRY800ZB, .endpoint_map_count=sizeof(kEndpoints_E8333SRY800ZB)/sizeof(kEndpoints_E8333SRY800ZB[0]),
    .endpoint_skip_keys=kSkip_E8333SRY800ZB, .endpoint_skip_keys_count=sizeof(kSkip_E8333SRY800ZB)/sizeof(kSkip_E8333SRY800ZB[0]),
};

}  // namespace zhc::devices::schneider
