// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: AOYAN AY301Z-2CH 2-gang wall switch module (z2m v26.139.0 parity).
// z2m-source: tuya.ts #AY301Z-2CH
//   tuya.modernExtend.tuyaBase()
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   tuya.modernExtend.tuyaOnOff({switchType: true, onOffCountdown: true, endpoints: ["l1", "l2"]})
//   configure: tuya.configureMagicPacket, then bind genOnOff + reporting.onOff on endpoints 1 / 2
//
// Not a Tuya-DP device: on/off rides standard genOnOff, one endpoint per gang.
// Per gang `countdown_l1` / `countdown_l2` (genOnOff onTime / offWaitTime, set by
// onWithTimedOff). For the device `power_on_behavior` (tuyaOnOff's default
// powerOnBehavior: genOnOff 0x8002, off / on / previous) and `switch_type`
// (manuSpecificTuya3 0xD030, toggle / state / momentary), both exposed without an endpoint.
// z2m's switch_type fz publishes bare; its power_on_behavior_1 fz postfixes the endpoint
// (`power_on_behavior_l1`), a name it never exposes. Ruling (W2-T1): decode under the name
// z2m exposes, so both stay bare here (endpoint_skip_keys).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"   // kReportsOnOff_2ep, magic packet, Tuya attrs
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz_AY301Z_2CH[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz_AY301Z_2CH[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels_AY301Z_2CH[] = { "AY301Z-2CH" };
constexpr const char* kManus_AY301Z_2CH[]  = { "AOYAN" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchTypes[] = { "toggle", "state", "momentary" };
constexpr Expose kExposes_AY301Z_2CH[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "Switch state", nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "Switch state", nullptr, 0},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, sizeof(kPob) / sizeof(kPob[0]),
     ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
};
constexpr ::zhc::EndpointLabel kEndpoints_AY301Z_2CH[] = {
    {"l1", 1}, {"l2", 2},
};
constexpr const char* kSkipKeys_AY301Z_2CH[] = { "power_on_behavior", "switch_type" };
constexpr BindingSpec kBindings_AY301Z_2CH[] = { {1, 0x0006}, {2, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_AY301Z_2CH{
    .zigbee_models=kModels_AY301Z_2CH, .zigbee_models_count=sizeof(kModels_AY301Z_2CH)/sizeof(kModels_AY301Z_2CH[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_AY301Z_2CH, .manufacturer_names_count=sizeof(kManus_AY301Z_2CH)/sizeof(kManus_AY301Z_2CH[0]),
    .model="AY301Z-2CH", .vendor="AOYAN",
    .meta=nullptr, .exposes=kExposes_AY301Z_2CH, .exposes_count=sizeof(kExposes_AY301Z_2CH)/sizeof(kExposes_AY301Z_2CH[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AY301Z_2CH, .from_zigbee_count=sizeof(kFz_AY301Z_2CH)/sizeof(kFz_AY301Z_2CH[0]),
    .to_zigbee=kTz_AY301Z_2CH, .to_zigbee_count=sizeof(kTz_AY301Z_2CH)/sizeof(kTz_AY301Z_2CH[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_AY301Z_2CH, .bindings_count=sizeof(kBindings_AY301Z_2CH)/sizeof(kBindings_AY301Z_2CH[0]),
    .reports=::zhc::tuya::kReportsOnOff_2ep, .reports_count=::zhc::tuya::kReportsOnOff_2ep_count,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_AY301Z_2CH,
    .endpoint_map_count = sizeof(kEndpoints_AY301Z_2CH)/sizeof(kEndpoints_AY301Z_2CH[0]),
    .endpoint_skip_keys = kSkipKeys_AY301Z_2CH,
    .endpoint_skip_keys_count = sizeof(kSkipKeys_AY301Z_2CH)/sizeof(kSkipKeys_AY301Z_2CH[0]),
};

}  // namespace zhc::devices::tuya
