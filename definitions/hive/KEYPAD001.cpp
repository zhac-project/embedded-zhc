// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Hive KEYPAD001 — hand-tuned (graduated for typed IAS decode).
// Alarm security keypad — z2m wiring is fz.command_arm_with_transaction +
// fz.command_panic + fz.battery + fz.ias_occupancy_alarm_1 + fz.identify
// + fz.ias_contact_alarm_1 + fz.ias_ace_occupancy_with_timeout, with
// tz.arm_mode and exposes for action codes / arm zones / panic.
//
// Parity fix (IAS-Zone status): the auto-port wired the generic
// `kFzIasZone`, which emits `alarm_1` / `alarm_2` — so the keypad's
// `occupancy` and `contact` exposes were both dead. z2m wires BOTH
// `fz.ias_occupancy_alarm_1` (→ `occupancy`) and `fz.ias_contact_alarm_1`
// (→ `contact`); both read zoneStatus bit 0 off the same status-change
// notification. This wires the typed `kFzIasMotionAlarm` + `kFzIasContactAlarm`
// pair — all-match dispatch fires both, so a single frame fills both keys
// (tamper + battery_low preserved, merged idempotently).
//
// Still PARTIAL: the ZHC generic library has the IAS-Zone + battery paths
// but NOT the IAS-ACE arm/panic command converters or fz.identify, so
// PIN-coded arm/disarm actions and the IAS-ACE panel-status reply path
// remain unwired (INFRA — no generic converter exists). Binds reflect the
// device's actual configure (genPowerCfg + ssIasZone + ssIasAce + genIdentify).
// W6-T7a: kFzIasAceArmWithTransaction + kFzIasAcePanic → action (z2m's words); the panel-status reply path is
// still not ported.
// z2m-source: hive.ts #KEYPAD001 + fromZigbee.ts fz.ias_{occupancy,contact}_alarm_1.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::hive {
namespace {
const FzConverter* const kFz_KEYPAD001[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzIasContactAlarm,
    &::zhc::generic::kFzIasAceArmWithTransaction,
    &::zhc::generic::kFzIasAcePanic,
};
constexpr const char* kModels_KEYPAD001[] = { "KEYPAD001" };

}  // namespace


constexpr const char* kActions[] = { "panic", "disarm", "arm_day_zones", "arm_all_zones", "exit_delay", "entry_delay" };
constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0500},  // ssIasZone
    {1, 0x0501},  // ssIasAce
    {1, 0x0003},  // genIdentify
};

extern const PreparedDefinition kDef_KEYPAD001{
    .zigbee_models=kModels_KEYPAD001, .zigbee_models_count=sizeof(kModels_KEYPAD001)/sizeof(kModels_KEYPAD001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="KEYPAD001", .vendor="Hive",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_KEYPAD001, .from_zigbee_count=sizeof(kFz_KEYPAD001)/sizeof(kFz_KEYPAD001[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m fz.ias_ace_occupancy_with_timeout: the hub clears occupancy 90 s after the last motion.
    .occupancy_timeout = 90,
};

}  // namespace zhc::devices::hive
