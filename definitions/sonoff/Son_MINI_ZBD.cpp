// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF ZBMINIR2 (white label MINI-ZBD) relay, graduated from the generated on/off copy.
// z2m v26.133.0 (externalSwitchActions, gate zbminir2 fw >= 1.1.0): the external switch's `toggle` command plus
// double_click / long_press / switch_on / switch_off through eWeLink 0xFC11 attribute 0x0028 (detachRelayActionEvent
// 2/3/4/5; 4 and 5 are new since v26.125.0). The firmware gate needs no port: older firmware never sends the attribute.
// SONOFF + MiBoxer parity round (2026-12-10, task 6): z2m's model name ZBMINIR2 with the white label MINI-ZBD. z2m shows the white
// label's own model "MINI-ZBD" for a unit that reports modelID MINI-ZBD (its fingerprint, index.ts:508-518), which a library
// WhiteLabel cannot do, so there are two definitions on one set of tables, as for ZBM5-nC-120 / -80/86: kDefSonoff_ZBMINIR2 (model
// id ZBMINIR2, model name ZBMINIR2) and kDefSonoff_MINI_ZBD (model id MINI-ZBD, model name MINI-ZBD, as before). m.onOff({configureReporting: false}) (state, power_on_behavior), network_indicator (0x0001),
// turbo_mode (0x0012, no manufacturer code), delayed_power_on_state / _time (0x0014 / 0x0015, plain keys), detach_relay_mode
// (a binary on 0x0017, not the 0x0019 composite), external_trigger_mode (0x0016) and inching_control_set (max 3599.5).
// Configure as z2m: bind genOnOff + 0xFC11, onOff {1, 1800, 0} (m.onOff adds no reporting here, so it is the final entry),
// read externalTriggerMode (definition) and every ALL attribute the extends read.
// z2m-source: sonoff.ts #ZBMINIR2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kExposePowerOnBehavior
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr g::ZclWriteLookup kRelayActions[] = {
    {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5},
};
constexpr g::ZclAttrRow kRows[] = {
    s::kEwRowDelayedState, s::kEwRowDelayedTime, s::kEwRowDetachBinary,
    { 0x0028, "action", 1, kRelayActions, sizeof(kRelayActions)/sizeof(kRelayActions[0]) } };
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows)/sizeof(kRows[0]) };
constexpr FzConverter kFzRows = g::zcl_attr_fz("manuSpecificWoolley", &kMap);   // 0xFC11
constexpr s::EwelinkCfg kCfg{ s::kEwNetworkIndicator | s::kEwTurboMode | s::kEwExternalTrigger };
constexpr FzConverter kFzEw = s::ewelink_fz(&kCfg);
const FzConverter* const kFz[] = {
    &g::kFzOnOff,
    &g::kFzCommandToggle,
    &g::kFzPowerOnBehavior1,
    &kFzEw,
    &kFzRows,
};
const TzConverter* const kTz[] = {
    &g::kTzOnOff,
    &g::kTzPowerOnBehavior1,
    &s::kTzEwNetworkIndicator,
    &s::kTzEwTurboMode,
    &s::kTzEwDelayedState,
    &s::kTzEwDelayedTime,
    &s::kTzEwDetachBinary,
    &s::kTzEwTriggerMode,
    &s::kTzEwInching,
};
constexpr const char* kOpts1[] = { "toggle", "double_click", "long_press", "switch_on", "switch_off" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    g::kExposePowerOnBehavior,
    {"network_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "Network indicator Settings, turn off/turn on the online network indicator.", nullptr, 0, ExposeCategory::Config},
    {"turbo_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable Radio power turbo mode", nullptr, 0,
     ExposeCategory::Config},
    s::kEwExposeDelayedState,
    s::kEwExposeDelayedTime,
    {"detach_relay_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/Disable detach relay mode", nullptr, 0,
     ExposeCategory::Config},
    s::kEwExposeExternalTrigger,
    ZHC_EW_INCHING_EXPOSE("3599.5"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kOpts1,
     sizeof(kOpts1)/sizeof(kOpts1[0])},
};
constexpr const char* kMR2[] = { "ZBMINIR2" };
constexpr const char* kMZbd[] = { "MINI-ZBD" };
constexpr WhiteLabel kWhiteLabels[] = { {"SONOFF", "MINI-ZBD"} };
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0xFC11} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
};
constexpr ConfigStep kSteps[] = {
    s::ew_read<0x0016>(),
    s::ew_read<0x0001, 0x0012, 0x0014, 0x0015>(),
    s::ew_read<0x0017>(),
};
}  // namespace

extern const PreparedDefinition kDefSonoff_ZBMINIR2{
    .zigbee_models=kMR2, .zigbee_models_count=sizeof(kMR2)/sizeof(kMR2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBMINIR2", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

extern const PreparedDefinition kDefSonoff_MINI_ZBD{
    .zigbee_models=kMZbd, .zigbee_models_count=sizeof(kMZbd)/sizeof(kMZbd[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZBD", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sonoff
