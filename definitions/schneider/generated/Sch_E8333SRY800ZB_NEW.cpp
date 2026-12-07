// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider E8333SRY800ZB_NEW — auto-generated.
// Wiser AvatarOn 3G onoff switch
// z2m-source: schneider_electric.ts #E8333SRY800ZB_NEW
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11, l3: 12}}), m.onOff({endpointNames: ["l1", "l2", "l3"], powerOnBehavior: false}),
//   schneiderElectricExtend.addVisaConfigurationCluster(UINT8), 
//   visaIndicatorMode([0, 1, 2, 3])
//
// state_lN per gang; genOnOff bound and onOff {0, 65000, 1} reported on the gang endpoints (the port
// bound endpoint 1, which the switch does not have). The visaConfiguration indicator settings are
// device-wide and bare (uint8 on the wire, manufacturer 0x105E).
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
const FzConverter* const kFz_E8333SRY800ZB_NEW[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::schneider::kFzSchneiderVisaMode,     // visaIndicatorMode only, as z2m
};
const TzConverter* const kTz_E8333SRY800ZB_NEW[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
};
constexpr const char* kModels_E8333SRY800ZB_NEW[] = { "A3N33SR800ZB_xx_C1" };
constexpr ::zhc::EndpointLabel kEndpoints_E8333SRY800ZB_NEW[] = { {"l1", 10}, {"l2", 11}, {"l3", 12} };
constexpr const char* kSkip_E8333SRY800ZB_NEW[] = { "indicator_mode" };
constexpr Expose kExposes_E8333SRY800ZB_NEW[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator mode for switch",
     ::zhc::schneider::kVisaIndicatorModeValues,
     sizeof(::zhc::schneider::kVisaIndicatorModeValues) / sizeof(::zhc::schneider::kVisaIndicatorModeValues[0])},
};
constexpr BindingSpec kBindings_E8333SRY800ZB_NEW[] = { {10, 0x0006}, {11, 0x0006}, {12, 0x0006} };
constexpr ReportingSpec kReports_E8333SRY800ZB_NEW[] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {12, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_E8333SRY800ZB_NEW{
    .zigbee_models=kModels_E8333SRY800ZB_NEW, .zigbee_models_count=sizeof(kModels_E8333SRY800ZB_NEW)/sizeof(kModels_E8333SRY800ZB_NEW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8333SRY800ZB_NEW", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_E8333SRY800ZB_NEW, .exposes_count=sizeof(kExposes_E8333SRY800ZB_NEW)/sizeof(kExposes_E8333SRY800ZB_NEW[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E8333SRY800ZB_NEW, .from_zigbee_count=sizeof(kFz_E8333SRY800ZB_NEW)/sizeof(kFz_E8333SRY800ZB_NEW[0]),
    .to_zigbee=kTz_E8333SRY800ZB_NEW, .to_zigbee_count=sizeof(kTz_E8333SRY800ZB_NEW)/sizeof(kTz_E8333SRY800ZB_NEW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E8333SRY800ZB_NEW, .bindings_count=sizeof(kBindings_E8333SRY800ZB_NEW)/sizeof(kBindings_E8333SRY800ZB_NEW[0]),
    .reports=kReports_E8333SRY800ZB_NEW, .reports_count=sizeof(kReports_E8333SRY800ZB_NEW)/sizeof(kReports_E8333SRY800ZB_NEW[0]),
    .endpoint_map=kEndpoints_E8333SRY800ZB_NEW, .endpoint_map_count=sizeof(kEndpoints_E8333SRY800ZB_NEW)/sizeof(kEndpoints_E8333SRY800ZB_NEW[0]),
    .endpoint_skip_keys=kSkip_E8333SRY800ZB_NEW, .endpoint_skip_keys_count=sizeof(kSkip_E8333SRY800ZB_NEW)/sizeof(kSkip_E8333SRY800ZB_NEW[0]),
};

}  // namespace zhc::devices::schneider
