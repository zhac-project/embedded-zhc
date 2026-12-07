// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QADZ2 — auto-generated.
// Dimmer 2 channel
// z2m-source: qa.ts #QADZ2
//   fingerprint TS110E _TZ3210_tkkb1ym8, meta {multiEndpoint}
//   tuya.modernExtend.tuyaMagicPacket(), m.deviceEndpoints({l1: 1, l2: 2})
//   m.light({endpointNames: ["l1", "l2"], powerOnBehavior: false, configureReporting: true, effect: false})
//   fz: tuya.fz.power_on_behavior_1, TS110E_switch_type, TS110E, fz.on_off
//   tz: TS110E_light_onoff_brightness, power_on_behavior_1, TS110E_options
//   exposes: e.power_on_behavior(), tuya.exposes.switchType()
//
// Per channel: state_lN and brightness_lN (genLevelCtrl currentLevel, and the TS110E level
// attribute 0xF000, 0-1000). Device-wide and bare, as z2m exposes them: power_on_behavior
// (genOnOff 0x8002, off / on / previous) and switch_type (genLevelCtrl 0xFC02, momentary /
// toggle / state). m.light configureReporting: genOnOff / genLevelCtrl bound, onOff
// {0, 65000, 1} and currentLevel {5 s, 65000, 1} reported on both channels.
// DEFERRED: TS110E_light_onoff_brightness sends an `on` command before the move-to-level when a
// write turns the light on (the dimmer does not turn off with a physical press otherwise) — two
// frames for one key; the hub sends one.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QADZ2[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaBrightness,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaTs110eSwitchType,
};
const TzConverter* const kTz_QADZ2[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaTs110eSwitchType,
};
constexpr const char* kModels_QADZ2[] = { "TS110E" };
constexpr const char* kManus_QADZ2[] = { "_TZ3210_tkkb1ym8" };
constexpr ::zhc::EndpointLabel kEndpoints_ADZ2[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_QADZ2[] = { "power_on_behavior", "switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchType[] = { "toggle", "state", "momentary" };
}  // namespace

#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}
constexpr Expose kAutoExposes[] = {
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchType,
     sizeof(kSwitchType) / sizeof(kSwitchType[0]), ExposeCategory::Config},
    CHANNEL("l1"), CHANNEL("l2"),
};
#undef CHANNEL

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006}, {1, 0x0008},
    {2, 0x0006}, {2, 0x0008},
};
constexpr ReportingSpec kAutoReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};

extern const PreparedDefinition kDef_QADZ2{
    .zigbee_models=kModels_QADZ2, .zigbee_models_count=sizeof(kModels_QADZ2)/sizeof(kModels_QADZ2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QADZ2, .manufacturer_names_count=sizeof(kManus_QADZ2)/sizeof(kManus_QADZ2[0]),
    .model="QADZ2", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QADZ2, .from_zigbee_count=sizeof(kFz_QADZ2)/sizeof(kFz_QADZ2[0]),
    .to_zigbee=kTz_QADZ2, .to_zigbee_count=sizeof(kTz_QADZ2)/sizeof(kTz_QADZ2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kAutoReports, .reports_count=sizeof(kAutoReports)/sizeof(kAutoReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ADZ2,
    .endpoint_map_count = sizeof(kEndpoints_ADZ2)/sizeof(kEndpoints_ADZ2[0]),
    .endpoint_skip_keys=kSkip_QADZ2, .endpoint_skip_keys_count=sizeof(kSkip_QADZ2)/sizeof(kSkip_QADZ2[0]),
};

}  // namespace zhc::devices::qa
