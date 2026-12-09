// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: SlackyDiy Smoke Sensor TLSR8258 — auto-generated.
// Smoke Sensor on Rubezh IP 212-50M2 base
// W6-T7b: rewritten to z2m v26.139.0: m.iasZoneAlarm({zoneType: "smoke"}) -> smoke + battery_low + tamper (the
// library's kFzIasSmokeAlarm), m.battery with voltage (reporting {3600, 21600, 0}), m.commandsOnOff -> action
// on / off / toggle, switch_type (switchType 0x0000, state only, {toggle: 0}) and switch_actions (0x0010, on_off / off_on / toggle). Configure = z2m's (genPowerCfg + genOnOff binds, the battery
// reports, the switchActions read). The generator's `state` / `alarm` keys z2m does not have are gone.
// z2m-source: slacky_diy.ts #Smoke Sensor TLSR8258
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::slacky_diy {
namespace {
namespace g = ::zhc::generic;
// W6-T7b2: m.iasZoneAlarm as z2m (zoneStatus command + attribute report / read; only the listed zoneAttributes).
constexpr g::IasZoneAlarmCfg kIas{ "smoke", nullptr, g::kIasAlarm1 | g::kIasTamper | g::kIasBatteryLow, false };
constexpr FzConverter kFzIas = g::ias_zone_alarm_fz(&kIas);
constexpr g::ZclWriteLookup kSwitchTypes[] = { {"toggle", 0} };
constexpr g::ZclWriteLookup kSwitchActions[] = { {"on_off", 0}, {"off_on", 1}, {"toggle", 2} };
constexpr g::ZclAttrRow kSwitchCfgRows[] = {
    {0x0000, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])},
    {0x0010, "switch_actions", 1, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0])}, };
constexpr g::ZclAttrMap kSwitchCfgMap{ kSwitchCfgRows, sizeof(kSwitchCfgRows) / sizeof(kSwitchCfgRows[0]) };
constexpr FzConverter kFzSwitchCfg = g::zcl_attr_fz("genOnOffSwitchCfg", &kSwitchCfgMap);
constexpr g::ZclWriteSpec kSwitchActionsSpec{"switch_actions", 0x0010, 0x30, 0, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0])};
constexpr TzConverter kTzSwitchActions = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchActionsSpec);
const FzConverter* const kFz[] = { &g::kFzBattery, &kFzIas, ZHC_FZ_COMMANDS_ON_OFF, &kFzSwitchCfg };
const TzConverter* const kTz[] = { &kTzSwitchActions };
constexpr const char* kVSwitchType[] = { "toggle" };
constexpr const char* kVSwitchActions[] = { "on_off", "off_on", "toggle" };
constexpr const char* kVAction[] = { "on", "off", "toggle" };
constexpr Expose kExp[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected smoke", nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is tampered", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates whether the battery of the device is almost empty", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"switch_type", ExposeType::Enum, Access::State, nullptr, "Type switch", kVSwitchType, sizeof(kVSwitchType) / sizeof(kVSwitchType[0])},
    {"switch_actions", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kVSwitchActions, sizeof(kVSwitchActions) / sizeof(kVSwitchActions[0])},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kVAction, sizeof(kVAction) / sizeof(kVAction[0])},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_f1335402d9f8;
constexpr std::uint8_t kRead0[] = { 0x10, 0x00 };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, 0x0007, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000} };
constexpr const char* kModels[] = { "Smoke_Sensor_TLSR8258" };

}  // namespace

extern const PreparedDefinition kDef_Smoke_Sensor_TLSR8258{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Smoke Sensor TLSR8258", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::slacky_diy
