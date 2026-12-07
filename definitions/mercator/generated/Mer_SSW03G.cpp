// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Mercator SSW03G — hand-rewritten (multi-EP triple switch).
// Triple switch.
// z2m-source: mercator.ts #SSW03G
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({backlightModeLowMediumHigh: true, endpoints: ["left", "center", "right"]})
//   endpoint {left: 1, center: 2, right: 3}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff on 1-3; powerSource "Mains (single phase)".
//
// state_<side> per gang. tuyaOnOff's power_on_behavior (genOnOff 0x8002, off / on / previous) and
// backlight_mode (0x8001, low / medium / high) are device-wide and bare, as z2m exposes them
// (ruling W2-T1: z2m's power_on_behavior_1 fz postfixes the endpoint, a name it never exposes).
// The hub sends the magic packet after the binds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::mercator {
namespace {

const FzConverter* const kFz_SSW03G[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightModeLmh,
};
const TzConverter* const kTz_SSW03G[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
};
constexpr const char* kModels_SSW03G[] = { "TS0013" };
constexpr const char* kManus_SSW03G[] = { "_TZ3000_khtlvdfc" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kBacklight[] = { "low", "medium", "high" };
constexpr Expose kExposes_SSW03G[] = {
    { "state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
      sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config },
    { "backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Intensity of the backlight", kBacklight,
      sizeof(kBacklight) / sizeof(kBacklight[0]), ExposeCategory::Config },
};

constexpr BindingSpec kBindings_SSW03G[] = {
    { 1, 0x0006 }, { 2, 0x0006 }, { 3, 0x0006 },
};

constexpr ::zhc::EndpointLabel kEndpoints_SSW03G[] = {
    { "left",   1 },
    { "center", 2 },
    { "right",  3 },
};
constexpr const char* kSkip_SSW03G[] = { "power_on_behavior", "backlight_mode" };

}  // namespace

extern const PreparedDefinition kDef_SSW03G{
    .zigbee_models=kModels_SSW03G, .zigbee_models_count=sizeof(kModels_SSW03G)/sizeof(kModels_SSW03G[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SSW03G, .manufacturer_names_count=sizeof(kManus_SSW03G)/sizeof(kManus_SSW03G[0]),
    .model="SSW03G", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SSW03G, .exposes_count=sizeof(kExposes_SSW03G)/sizeof(kExposes_SSW03G[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SSW03G, .from_zigbee_count=sizeof(kFz_SSW03G)/sizeof(kFz_SSW03G[0]),
    .to_zigbee=kTz_SSW03G, .to_zigbee_count=sizeof(kTz_SSW03G)/sizeof(kTz_SSW03G[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SSW03G, .bindings_count=sizeof(kBindings_SSW03G)/sizeof(kBindings_SSW03G[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_SSW03G,
    .endpoint_map_count = sizeof(kEndpoints_SSW03G)/sizeof(kEndpoints_SSW03G[0]),
    .endpoint_skip_keys=kSkip_SSW03G, .endpoint_skip_keys_count=sizeof(kSkip_SSW03G)/sizeof(kSkip_SSW03G[0]),
    .power_source_override=0x01,  // configure sets "Mains (single phase)"
};

}  // namespace zhc::devices::mercator
