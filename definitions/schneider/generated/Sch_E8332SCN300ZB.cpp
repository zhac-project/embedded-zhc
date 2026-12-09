// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider E8332SCN300ZB — auto-generated.
// Wiser AvatarOn 2G curtain switch
// z2m-source: schneider_electric.ts #E8332SCN300ZB
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11}}),
//   addVisaConfigurationCluster(UINT8), visaConfigIndicatorLuminanceLevel(), visaConfigIndicatorColor(),
//   visaIndicatorMode([0, 1, 2, 3]), visaWiserCurtain(["l1", "l2"]),
//   visaConfigMotorType(1), visaConfigMotorType(2), visaConfigCurtainStatus(1), visaConfigCurtainStatus(2)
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
const FzConverter* const kFz_E8332SCN300ZB[] = {
    &::zhc::schneider::kFzSchneiderWiserCurtain,
    &::zhc::schneider::kFzSchneiderVisaCurtain2,
};
const TzConverter* const kTz_E8332SCN300ZB[] = {
    &::zhc::schneider::kTzSchneiderWiserCurtainState,
    &::zhc::schneider::kTzSchneiderWiserCurtainPosition,
    &::zhc::schneider::kTzSchneiderWiserCurtainTransition,
    &::zhc::schneider::kTzSchneiderIndicatorLuminance,
    &::zhc::schneider::kTzSchneiderIndicatorColor,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
    &::zhc::schneider::kTzSchneiderMotorTypeCh1,
    &::zhc::schneider::kTzSchneiderMotorTypeCh2,
};
constexpr const char* kModels_E8332SCN300ZB[] = { "E8332SCN300ZB" };
static constexpr const auto& kEndpoints_E8332SCN300ZB = ::zhc::shared_tables::kTbl_EndpointLabel_fcbce6742801;
constexpr const char* kSkip_E8332SCN300ZB[] = { "indicator_luminance_level", "indicator_color", "indicator_mode", "motor_type_1", "motor_type_2", "curtain_status_1", "curtain_status_2" };
constexpr Expose kExposes_E8332SCN300ZB[] = {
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
    {"state_l2", ExposeType::Enum, Access::StateSet, nullptr, "State of the curtain",
     ::zhc::schneider::kCoverStateValues,
     sizeof(::zhc::schneider::kCoverStateValues) / sizeof(::zhc::schneider::kCoverStateValues[0])},
    {"position_l2", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 1},
    {"transition_l2", ExposeType::Numeric, Access::StateSet, "s", "Transition time in seconds", nullptr, 0,
     ExposeCategory::State, 0, 300, 0},
    {"motor_type_1", ExposeType::Enum, Access::StateSet, nullptr,
     "Set motor type for channel 1",
     ::zhc::schneider::kMotorTypeValues,
     sizeof(::zhc::schneider::kMotorTypeValues) / sizeof(::zhc::schneider::kMotorTypeValues[0])},
    {"motor_type_2", ExposeType::Enum, Access::StateSet, nullptr,
     "Set motor type for channel 2",
     ::zhc::schneider::kMotorTypeValues,
     sizeof(::zhc::schneider::kMotorTypeValues) / sizeof(::zhc::schneider::kMotorTypeValues[0])},
    {"curtain_status_1", ExposeType::Enum, Access::State, nullptr,
     "Set curtain status for channel 1",
     ::zhc::schneider::kCurtainStatusValues,
     sizeof(::zhc::schneider::kCurtainStatusValues) / sizeof(::zhc::schneider::kCurtainStatusValues[0])},
    {"curtain_status_2", ExposeType::Enum, Access::State, nullptr,
     "Set curtain status for channel 2",
     ::zhc::schneider::kCurtainStatusValues,
     sizeof(::zhc::schneider::kCurtainStatusValues) / sizeof(::zhc::schneider::kCurtainStatusValues[0])},
};
constexpr BindingSpec kBindings_E8332SCN300ZB[] = { {10, 0x0102}, {11, 0x0102} };
}  // namespace

extern const PreparedDefinition kDef_E8332SCN300ZB{
    .zigbee_models=kModels_E8332SCN300ZB, .zigbee_models_count=sizeof(kModels_E8332SCN300ZB)/sizeof(kModels_E8332SCN300ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8332SCN300ZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_E8332SCN300ZB, .exposes_count=sizeof(kExposes_E8332SCN300ZB)/sizeof(kExposes_E8332SCN300ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E8332SCN300ZB, .from_zigbee_count=sizeof(kFz_E8332SCN300ZB)/sizeof(kFz_E8332SCN300ZB[0]),
    .to_zigbee=kTz_E8332SCN300ZB, .to_zigbee_count=sizeof(kTz_E8332SCN300ZB)/sizeof(kTz_E8332SCN300ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E8332SCN300ZB, .bindings_count=sizeof(kBindings_E8332SCN300ZB)/sizeof(kBindings_E8332SCN300ZB[0]),
    .endpoint_map=kEndpoints_E8332SCN300ZB, .endpoint_map_count=sizeof(kEndpoints_E8332SCN300ZB)/sizeof(kEndpoints_E8332SCN300ZB[0]),
    .endpoint_skip_keys=kSkip_E8332SCN300ZB, .endpoint_skip_keys_count=sizeof(kSkip_E8332SCN300ZB)/sizeof(kSkip_E8332SCN300ZB[0]),
};

}  // namespace zhc::devices::schneider
