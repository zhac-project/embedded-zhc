// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF ZBMINIL2, hand-kept (was auto-generated); SONOFF + MiBoxer parity round (2026-12-10, task 7).
// Zigbee smart switch (no neutral)
// z2m: m.onOff() (state, power_on_behavior) + addCustomClusterEwelink + externalSwitchTriggerMode({values: [edge, pulse]}) (behind
// the firmware gate zbminil2_external_switch_trigger_mode, >= 1.0.19). The definition's configure unbinds genPollCtrl (not ported:
// the hub never binds it and has no Unbind step), binds 0xFC11 and reads externalTriggerMode with a default response when the
// firmware has the feature, and sets the power source Mains (power_source_override). m.onOff then binds genOnOff, reports onOff
// {0, 65000, 1}, reads onOff and startUpOnOff.
// The firmware gate cannot be tested here (no softwareBuildID): the expose is unconditional, the 0xFC11 bind is optional (a firmware
// without the cluster must not fail the whole configure) and an older firmware never reports 0x0016.
// z2m-source: sonoff.ts #ZBMINIL2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr const char* kModels_ZBMINIL2[] = { "ZBMINIL2" };
constexpr s::EwelinkCfg kCfg{ s::kEwExternalTrigger };
constexpr FzConverter kFzEw = s::ewelink_fz(&kCfg);
const FzConverter* const kFz_ZBMINIL2[] = { &g::kFzOnOff, &g::kFzPowerOnBehavior1, &kFzEw };
const TzConverter* const kTz_ZBMINIL2[] = { &g::kTzOnOff, &g::kTzPowerOnBehavior1, &s::kTzEwTriggerMode };
// externalSwitchTriggerMode({values: ["edge", "pulse"]}): only these two are offered (the decoder and the write accept all four).
constexpr const char* kTriggerValues[] = { "edge", "pulse" };
constexpr Expose kExposes_ZBMINIL2[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    g::kExposePowerOnBehavior,
    {"external_trigger_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "External trigger mode, which can be one of edge, pulse. The appropriate triggering mode can be selected according to the "
     "type of external switch to achieve a better use experience.",
     kTriggerValues, sizeof(kTriggerValues) / sizeof(kTriggerValues[0]), ExposeCategory::Config},
};
// The last binding is the optional one (bindings_optional_count).
constexpr BindingSpec kBindings_ZBMINIL2[] = { {1, 0x0006}, {1, 0xFC11} };
constexpr ConfigStep kSteps_ZBMINIL2[] = {
    s::ew_read<0x0016>(),                // the definition's read of externalTriggerMode
    s::ew_read<0x0000, 0x4003>(0x0006),  // m.onOff: onOff, startUpOnOff
};
}  // namespace

extern const PreparedDefinition kDef_ZBMINIL2{
    .zigbee_models=kModels_ZBMINIL2, .zigbee_models_count=sizeof(kModels_ZBMINIL2)/sizeof(kModels_ZBMINIL2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBMINIL2", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_ZBMINIL2, .exposes_count=sizeof(kExposes_ZBMINIL2)/sizeof(kExposes_ZBMINIL2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZBMINIL2, .from_zigbee_count=sizeof(kFz_ZBMINIL2)/sizeof(kFz_ZBMINIL2[0]),
    .to_zigbee=kTz_ZBMINIL2, .to_zigbee_count=sizeof(kTz_ZBMINIL2)/sizeof(kTz_ZBMINIL2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZBMINIL2, .bindings_count=sizeof(kBindings_ZBMINIL2)/sizeof(kBindings_ZBMINIL2[0]),
    .bindings_optional_count=1,
    .reports=s::kEwOnOffReport, .reports_count=sizeof(s::kEwOnOffReport)/sizeof(s::kEwOnOffReport[0]),
    .config_steps=kSteps_ZBMINIL2, .config_steps_count=sizeof(kSteps_ZBMINIL2)/sizeof(kSteps_ZBMINIL2[0]),
    .power_source_override=1,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::sonoff
