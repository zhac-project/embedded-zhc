// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Automaton AUT000069 — per-zone hand port (z2m v26.139.0 parity).
// Underfloor heating / Irrigation valves controller - 5 zones (TS011F).
// z2m-source: automaton.ts #AUT000069
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({powerOnBehavior2: true, childLock: true, onOffCountdown: true,
//                                endpoints: ["l1" .. "l5"]})
//   endpoint: {l1: 1 .. l5: 5}, meta.multiEndpoint
//   configure: tuya.configureMagicPacket, bind genOnOff on endpoints 1-5
//
// Five independent genOnOff zones. Per zone: `state_lN`, `countdown_lN` (genOnOff onTime /
// offWaitTime, set by onWithTimedOff) and `power_on_behavior_lN` (manuSpecificTuya3 0xD010,
// off / on / previous; its fz postfixes the endpoint). `child_lock` (genOnOff 0x8000,
// LOCK / UNLOCK) is the device's: z2m's fz returns it bare (endpoint_skip_keys).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"   // magic packet, manuSpecificTuya3 power-on behaviour
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::automaton {
namespace {
// tuyaFz.child_lock: genOnOff 0x8000 (bool), true = LOCK.
constexpr ::zhc::generic::ZclAttrRow kChildLockRows[] = {
    {0x8000, "child_lock", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
};
constexpr ::zhc::generic::ZclAttrMap kChildLockMap{kChildLockRows, 1};
constexpr FzConverter kFzChildLock = ::zhc::generic::zcl_attr_fz("genOnOff", &kChildLockMap);

const FzConverter* const kFz_AUT000069[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &kFzChildLock,
};
const TzConverter* const kTz_AUT000069[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaChildLock,
};

constexpr const char* kModels_AUT000069[] = { "TS011F" };
constexpr const char* kManus_AUT000069[] = { "_TZ3000_j0ktmul1" };

static constexpr const auto& kEndpoints_AUT000069 = ::zhc::shared_tables::kTbl_EndpointLabel_56ea6603e5af;
constexpr const char* kSkipKeys_AUT000069[] = { "child_lock" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
#define AUT_ZONE(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"countdown_l" #n, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1}, \
    {"power_on_behavior_l" #n, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExp_AUT000069[] = {
    AUT_ZONE(1), AUT_ZONE(2), AUT_ZONE(3), AUT_ZONE(4), AUT_ZONE(5),
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
#undef AUT_ZONE

static constexpr const auto& kBind_AUT000069 = ::zhc::shared_tables::kTbl_BindingSpec_a6e5571256c0;
}  // namespace

extern const PreparedDefinition kDef_AUT000069{
    .zigbee_models=kModels_AUT000069, .zigbee_models_count=sizeof(kModels_AUT000069)/sizeof(kModels_AUT000069[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_AUT000069, .manufacturer_names_count=sizeof(kManus_AUT000069)/sizeof(kManus_AUT000069[0]),
    .model="AUT000069", .vendor="Automaton",
    .meta=nullptr, .exposes=kExp_AUT000069, .exposes_count=sizeof(kExp_AUT000069)/sizeof(kExp_AUT000069[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AUT000069, .from_zigbee_count=sizeof(kFz_AUT000069)/sizeof(kFz_AUT000069[0]),
    .to_zigbee=kTz_AUT000069, .to_zigbee_count=sizeof(kTz_AUT000069)/sizeof(kTz_AUT000069[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_AUT000069, .bindings_count=sizeof(kBind_AUT000069)/sizeof(kBind_AUT000069[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_AUT000069, .endpoint_map_count=sizeof(kEndpoints_AUT000069)/sizeof(kEndpoints_AUT000069[0]),
    .endpoint_skip_keys=kSkipKeys_AUT000069,
    .endpoint_skip_keys_count=sizeof(kSkipKeys_AUT000069)/sizeof(kSkipKeys_AUT000069[0]),
};

}  // namespace zhc::devices::automaton
