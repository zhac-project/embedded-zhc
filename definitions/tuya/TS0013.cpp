// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0013 3-gang wall switch without neutral — the fallback for every TS0013 manufacturer
// no fingerprint-specific definition lists.
// z2m-source: tuya.ts #TS0013  (zigbeeModel ["TS0013", "ZG-302Z3"])
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({backlightModeOffNormalInverted, endpoints: ["left", "center", "right"]})
//   endpoint {left: 1, center: 2, right: 3}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff on 1-3 inside a try/catch (a refused bind does
//   not fail the configure: optional rows); powerSource = Mains (single phase).
//
// Per gang: state_left / _center / _right. Bare, as z2m exposes them: power_on_behavior (genOnOff
// moesStartUpOnOff 0x8002; z2m's fz postfixes the endpoint, a name it never exposes — ruling W2-T1) and
// backlight_mode (genOnOff 0x8001, off / normal / inverted).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
};
constexpr const char* kModels[] = { "TS0013", "ZG-302Z3" };  // z2m folded ZG-302Z3 alias
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"left", 1}, {"center", 2}, {"right", 3} };
constexpr const char* kSkip[] = { "power_on_behavior", "backlight_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kBacklightValues[] = { "off", "normal", "inverted" };
constexpr Expose kExposes[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the backlight", kBacklightValues,
     sizeof(kBacklightValues) / sizeof(kBacklightValues[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_TS0013[] = {
    {"TUYATEC","GDKES-03TZXD"},
};
extern const PreparedDefinition kDefTS0013{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0013",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0013, .white_labels_count=sizeof(kWhiteLabels_TS0013)/sizeof(kWhiteLabels_TS0013[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .power_source_override=0x01,
};
}  // namespace zhc::devices::tuya
