// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider E8331SCN200ZB — auto-generated.
// Wiser AvatarOn 1G curtain switch
// z2m-source: schneider_electric.ts #E8331SCN200ZB
//   m.deviceEndpoints({endpoints: {l1: 10}}),
//   addVisaConfigurationCluster(UINT8), visaConfigIndicatorLuminanceLevel(), visaConfigIndicatorColor(),
//   visaIndicatorMode([0, 1, 2, 3]), visaWiserCurtain(["l1"]),
//   visaConfigMotorType(1), visaConfigCurtainStatus(1)
//
// Per curtain: state_lN (OPEN / CLOSE / STOP: genOnOff on / off, genLevelCtrl stop), position_lN
// (genLevelCtrl currentLevel 0-255 as 0-100, written as moveToLevelWithOnOff) and transition_lN
// (onOffTransitionTime / 10 s). The visaConfiguration settings (indicator_*, motor_type_N,
// curtain_status_N) are device-wide and bare. z2m binds nothing; the port's windowCovering binds stay
// (they keep the hub's supplement off until C5).
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
const FzConverter* const kFz_E8331SCN200ZB[] = {
    &::zhc::schneider::kFzSchneiderWiserCurtain,
    &::zhc::schneider::kFzSchneiderVisaCurtain1,
};
const TzConverter* const kTz_E8331SCN200ZB[] = {
    &::zhc::schneider::kTzSchneiderWiserCurtainState,
    &::zhc::schneider::kTzSchneiderWiserCurtainPosition,
    &::zhc::schneider::kTzSchneiderWiserCurtainTransition,
    &::zhc::schneider::kTzSchneiderIndicatorLuminance,
    &::zhc::schneider::kTzSchneiderIndicatorColor,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
    &::zhc::schneider::kTzSchneiderMotorTypeCh1,
};
constexpr const char* kModels_E8331SCN200ZB[] = { "E8331SCN200ZB" };
static constexpr const auto& kEndpoints_E8331SCN200ZB = ::zhc::shared_tables::kTbl_EndpointLabel_cee1aa1b838f;
constexpr const char* kSkip_E8331SCN200ZB[] = { "indicator_luminance_level", "indicator_color", "indicator_mode", "motor_type_1", "curtain_status_1" };
constexpr Expose kExposes_E8331SCN200ZB[] = {
    {"indicator_luminance_level", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator luminance Level",
     ::zhc::schneider::kVisaLuminanceValues,
     sizeof(::zhc::schneider::kVisaLuminanceValues) / sizeof(::zhc::schneider::kVisaLuminanceValues[0])},
    {"indicator_color", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator color",
     ::zhc::schneider::kVisaColorValues,
     sizeof(::zhc::schneider::kVisaColorValues) / sizeof(::zhc::schneider::kVisaColorValues[0])},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set indicator mode for switch",
     ::zhc::schneider::kVisaIndicatorModeValues,
     sizeof(::zhc::schneider::kVisaIndicatorModeValues) / sizeof(::zhc::schneider::kVisaIndicatorModeValues[0])},
    {"state_l1", ExposeType::Enum, Access::StateSet, nullptr, "State of the curtain",
     ::zhc::schneider::kCoverStateValues,
     sizeof(::zhc::schneider::kCoverStateValues) / sizeof(::zhc::schneider::kCoverStateValues[0])},
    {"position_l1", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 1},
    {"transition_l1", ExposeType::Numeric, Access::StateSet, "s", "Transition time in seconds", nullptr, 0,
     ExposeCategory::State, 0, 300, 0},
    {"motor_type_1", ExposeType::Enum, Access::StateSet, nullptr,
     "Set motor type for channel 1",
     ::zhc::schneider::kMotorTypeValues,
     sizeof(::zhc::schneider::kMotorTypeValues) / sizeof(::zhc::schneider::kMotorTypeValues[0])},
    {"curtain_status_1", ExposeType::Enum, Access::State, nullptr,
     "Set curtain status for channel 1",
     ::zhc::schneider::kCurtainStatusValues,
     sizeof(::zhc::schneider::kCurtainStatusValues) / sizeof(::zhc::schneider::kCurtainStatusValues[0])},
};
constexpr BindingSpec kBindings_E8331SCN200ZB[] = { {10, 0x0102} };
}  // namespace

extern const PreparedDefinition kDef_E8331SCN200ZB{
    .zigbee_models=kModels_E8331SCN200ZB, .zigbee_models_count=sizeof(kModels_E8331SCN200ZB)/sizeof(kModels_E8331SCN200ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8331SCN200ZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_E8331SCN200ZB, .exposes_count=sizeof(kExposes_E8331SCN200ZB)/sizeof(kExposes_E8331SCN200ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E8331SCN200ZB, .from_zigbee_count=sizeof(kFz_E8331SCN200ZB)/sizeof(kFz_E8331SCN200ZB[0]),
    .to_zigbee=kTz_E8331SCN200ZB, .to_zigbee_count=sizeof(kTz_E8331SCN200ZB)/sizeof(kTz_E8331SCN200ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E8331SCN200ZB, .bindings_count=sizeof(kBindings_E8331SCN200ZB)/sizeof(kBindings_E8331SCN200ZB[0]),
    .endpoint_map=kEndpoints_E8331SCN200ZB, .endpoint_map_count=sizeof(kEndpoints_E8331SCN200ZB)/sizeof(kEndpoints_E8331SCN200ZB[0]),
    .endpoint_skip_keys=kSkip_E8331SCN200ZB, .endpoint_skip_keys_count=sizeof(kSkip_E8331SCN200ZB)/sizeof(kSkip_E8331SCN200ZB[0]),
};

}  // namespace zhc::devices::schneider
