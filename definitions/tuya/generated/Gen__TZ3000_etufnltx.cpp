// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: FORIA F00XN00-04-1 — dimmer, 4 scenes (TS1002 / _TZ3000_etufnltx), z2m tuya.ts:22429-22451. A battery scene remote.
// tuyaMagicPacket() + m.battery({voltage: true}) + combineActions[actionEnumLookup(commandTuyaAction), commandsOnOff(), commandsLevelCtrl()]:
//   action: on / off (commandOff and commandOffWithEffect) / toggle, brightness_move_up / _down (+ action_rate), brightness_stop, and the level and step
//           commands the same extend decodes (brightness_move_to_level, brightness_step_up / _down with action_level / action_step_size /
//           action_transition_time); each with `action_group` for a frame sent to a group, and the transaction filter of z2m's command converters.
//   battery / voltage: genPowerCfg, bound, batteryPercentageRemaining reporting {1 h, MAX, 10}, read back at configure; a device with no power source gets Battery.
//   combineActions keeps the exposes and the fromZigbee only: z2m binds nothing for the actions (no genOnOff / 0xEF00 bind).
// DEFERRED (Q3, PROGRESS.md "Synthesis": hardware capture first): the scene_1..scene_4 decode (commandTuyaAction, z2m reads `msg.data.data[1]`, the second byte
// after the u8 value) and its four action values; the device sends them as 0xFD frames and the hub publishes nothing for them (not single / double / hold:
// that is a click type, not a scene).
// Was a placeholder: McuSyncTime + ZCL `state` + battery, a `state` expose (a scene remote has none), no `action`, binds 0xEF00 + genPowerCfg.
// z2m-source: tuya.ts #F00XN00-04-1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kMGen__TZ3000_etufnltx[]  = { "TS1002" };
constexpr const char* kNGen__TZ3000_etufnltx[]  = { "_TZ3000_etufnltx" };
const FzConverter* const kFz[] = { &::zhc::generic::kFzBattery, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL };
// z2m's own order: m.battery (battery, voltage), then the combined action list; scene_1..scene_4 are the deferred part.
constexpr const char* kActions[] = { "on", "off", "toggle", "brightness_move_up", "brightness_move_down", "brightness_stop" };
constexpr Expose kExp[] = {
    { "battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic },
    { "action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions, sizeof(kActions) / sizeof(kActions[0]),
      ExposeCategory::Diagnostic },
};
}

// m.battery({voltage: true}): bind genPowerCfg, batteryPercentageRemaining {1_HOUR, MAX, 10}.
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x21, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
};

extern const PreparedDefinition kDefGen__TZ3000_etufnltx{
    .zigbee_models=kMGen__TZ3000_etufnltx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNGen__TZ3000_etufnltx,.manufacturer_names_count=1,
    .model="F00XN00-04-1",.vendor="FORIA",
    .meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=::zhc::tuya::extend::magic_packet(),.on_event=nullptr,
    .bindings=kBind,.bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
    .power_source_when_unknown=0x03,
    .configure_first = true,   // z2m's tuyaMagicPacket is the first configure: a refused bind cannot withhold it
};
}
