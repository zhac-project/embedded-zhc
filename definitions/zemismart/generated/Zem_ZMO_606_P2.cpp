// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart ZMO-606-P2 smart 2-pole outlet (20 A + 10 A) — hand port of the generated copy.
// z2m-source: zemismart.ts #ZMO-606-P2  (fingerprint TS011F / _TZ3000_xeumnff9)
//   m.deviceEndpoints({l1: 1, l2: 2}), m.identify(), tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({indicatorMode, onOffCountdown, childLock, endpoints: ["l1", "l2"]})
//   configure: tuyaBase's magic packet only (z2m binds nothing)
//
// Per outlet: state_lN, countdown_lN (genOnOff onTime / offWaitTime, set by onWithTimedOff). Bare, as z2m
// exposes them: power_on_behavior (genOnOff moesStartUpOnOff 0x8002, ruling W2-T1), indicator_mode
// (0x8001), child_lock (0x8000, LOCK / UNLOCK). identify deferred (round-level class). The generated
// genOnOff bind on 1 is kept (W6 cleanup pass).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::zemismart {
namespace {
const FzConverter* const kFz_ZMO_606_P2[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaChildLock,
};
const TzConverter* const kTz_ZMO_606_P2[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const char* kModels_ZMO_606_P2[] = { "TS011F" };
constexpr const char* kManus_ZMO_606_P2[] = { "_TZ3000_xeumnff9" };
constexpr ::zhc::EndpointLabel kEndpoints_ZMO_606_P2[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_ZMO_606_P2[] = { "power_on_behavior", "indicator_mode", "child_lock" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kIndicatorModes[] = { "off", "off/on", "on/off", "on" };
// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define OUTLET(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"countdown_" l, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, \
     0, 43200, 1}
constexpr Expose kExposes_ZMO_606_P2[] = {
    OUTLET("l1"), OUTLET("l2"),
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kIndicatorModes,
     sizeof(kIndicatorModes) / sizeof(kIndicatorModes[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
};
#undef OUTLET
constexpr BindingSpec kBindings_ZMO_606_P2[] = {
    {1, 0x0006},
};
}  // namespace

extern const PreparedDefinition kDef_ZMO_606_P2{
    .zigbee_models=kModels_ZMO_606_P2, .zigbee_models_count=sizeof(kModels_ZMO_606_P2)/sizeof(kModels_ZMO_606_P2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZMO_606_P2, .manufacturer_names_count=sizeof(kManus_ZMO_606_P2)/sizeof(kManus_ZMO_606_P2[0]),
    .model="ZMO-606-P2", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExposes_ZMO_606_P2, .exposes_count=sizeof(kExposes_ZMO_606_P2)/sizeof(kExposes_ZMO_606_P2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZMO_606_P2, .from_zigbee_count=sizeof(kFz_ZMO_606_P2)/sizeof(kFz_ZMO_606_P2[0]),
    .to_zigbee=kTz_ZMO_606_P2, .to_zigbee_count=sizeof(kTz_ZMO_606_P2)/sizeof(kTz_ZMO_606_P2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZMO_606_P2, .bindings_count=sizeof(kBindings_ZMO_606_P2)/sizeof(kBindings_ZMO_606_P2[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ZMO_606_P2,
    .endpoint_map_count = sizeof(kEndpoints_ZMO_606_P2)/sizeof(kEndpoints_ZMO_606_P2[0]),
    .endpoint_skip_keys=kSkip_ZMO_606_P2, .endpoint_skip_keys_count=sizeof(kSkip_ZMO_606_P2)/sizeof(kSkip_ZMO_606_P2[0]),
};

}  // namespace zhc::devices::zemismart
