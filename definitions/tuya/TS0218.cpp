// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0218 button (z2m v26.139.0 tuya.ts:3549-3556). z2m: fromZigbee [fz.command_emergency, fz.battery],
// exposes [battery, action(["click"])], no toZigbee, no configure (so no binds).
//   - ssIasAce commandEmergency (cluster 0x0501, command 0x02) -> action "emergency" (fromZigbee.ts:1734-1743).
//   - genPowerCfg batteryPercentageRemaining 0x0021 -> battery = raw / 2 (fz.battery, :426-476): a report of 200 is 100 %.
//   - z2m lists `click` in the action expose although the converter only ever publishes "emergency" (z2m's own
//     mismatch): both are listed here, so a rule can pick what the button really sends.
// The earlier generated stub decoded genOnOff on / off / toggle (a cluster this button does not use) as a Binary `action`,
// which a press never reached, and bound genOnOff.
// z2m-source: tuya.ts #TS0218.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = { &::zhc::generic::kFzIasAceEmergency, &::zhc::generic::kFzBattery };
constexpr const char* kModels[] = { "TS0218" };
constexpr const char* kActionOpts[] = { "click", "emergency" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported",
     nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionOpts,
     sizeof(kActionOpts) / sizeof(kActionOpts[0]), ExposeCategory::Diagnostic},
};
}

extern const PreparedDefinition kDefTS0218{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0218",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
};
}
