// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Lumi (Aqara / Xiaomi) vendor converters. Every device that
// pulls from this header should carry a `// Tier 2: uses shared lumi
// converters` comment and a `// z2m-source:` provenance line.

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::generic { struct ZclWriteLookup; }

namespace zhc::lumi {

// Decode the Xiaomi `0xFF01` / MI-struct envelope carried on `genBasic`
// attribute reports. Well-known tags emitted into the output payload:
//
//   tag 0x01 (u16 mV)  → "voltage"  + derived "battery" (0-100 via
//                         2850-3000 mV curve — z2m default for coin cells)
//   tag 0x03 (i8 °C)   → "device_temperature"
//   tag 0x05 (u16)     → "power_outage_count" (reported as value-1, per z2m)
//
// z2m-source: zigbee-herdsman-converters/src/lib/lumi.ts lumi_basic.
bool fz_lumi_basic(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition& def,
                    RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// Sentinel converter descriptor that picks up `genBasic` attribute
// reports. Reused by every Lumi device that pulls in `fz_lumi_basic`.
extern const FzConverter kFzLumiBasic;

// Opt-in extra MI-struct tags, passed as `LumiBasicOpts*` in
// `user_config` (kFzLumiBasic carries none, so its output is unchanged):
//   energy     — tag 0x95 (149) → "energy" (raw, as z2m; u32 or float)
//   tag100_key — tag 0x64 (100) → this key (raw). The meaning of tag 100
//                is per model in z2m (state / smoke_density / temp …).
//   meter      — tags 150 voltage x 0.1, 151 current x 0.001 (LLKZMK11LM as
//                is) and 152 power, as z2m numericAttributes2Payload.
//   min_mv / max_mv — tag 1's battery % on this linear curve (z2m
//                meta.battery.voltageToPercentage {min, max}); 0 = 2850-3000.
//   tag1_voltage_only — tag 1 is `voltage` only, no `battery` (z2m adds the % only
//                for a model with meta.battery: the curtain motors have none).
struct LumiBasicOpts {
    bool          energy;
    const char*   tag100_key;
    bool          meter = false;
    std::uint16_t min_mv = 0;
    std::uint16_t max_mv = 0;
    bool          tag1_voltage_only = false;
};
// Wall switches with an MI-struct energy counter (QBKG11LM).
extern const FzConverter kFzLumiBasicEnergy;
// The MI-struct electricity meter: energy + the meter tags (LLKZMK11LM lumi_basic).
extern const FzConverter kFzLumiBasicMeter;
// lumi_basic with tag 1 as voltage only (the curtain motors: no meta.battery).
extern const FzConverter kFzLumiBasicVoltage;

// Decode a `genMultistateInput` 0x0055 presentValue report into an
// `action` string. The raw→label map is supplied per device via the
// FzConverter's `user_config` as a `LumiActionMap*`. Raw values with
// no entry are silently dropped.
//
// Historical default map (kDefaultLumiActionMap) covers the five
// values z2m hardcoded for the simple-button family — used by
// devices that don't supply their own:
//   0  → "hold"
//   1  → "single"
//   2  → "double"
//   3  → "triple"
//   255 → "release"
//
// Increments the per-device `counter` in RuntimeStore so downstream
// tests can observe dispatch counts without extra instrumentation.
//
// z2m-source: zigbee-herdsman-converters/src/lib/lumi.ts
//             lumi_action_multistate.
struct LumiActionEntry {
    std::uint64_t value;
    const char*   action;
};
struct LumiActionMap {
    const LumiActionEntry* entries;
    std::uint8_t           count;
};

extern const LumiActionMap kDefaultLumiActionMap;

bool fz_lumi_action_multistate(const DecodedMessage& msg,
                                const FzConverter& self,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiActionMultistate;

// Xiaomi Mi Cube (MFKZQ01LM) action decoders.
//
// z2m-source: lumi.ts `lumi_action_multistate` + `lumi_action_analog`.
//
// kFzLumiCubeMultistate: cluster genMultistateInput, attr 0x0055 uint16.
// Decodes value ranges:
//   0           → shake
//   1           → throw
//   2           → wakeup
//   3           → fall
//   64..127     → flip90, from_side=(v-64)/8, to_side=v%8, side=v%8
//   128..255    → flip180, side=v-128
//   256..511    → slide, side=v-256
//   512+        → tap, side=v-512
//
// kFzLumiCubeAnalog: cluster genAnalogInput, attr 0x0055 float.
// Emits `action=rotate_left|rotate_right` + `angle` / `action_angle`.
bool fz_lumi_cube_multistate(const DecodedMessage& msg,
                              const FzConverter& self,
                              const PreparedDefinition& def,
                              RuntimeContext& ctx,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiCubeMultistate;

bool fz_lumi_cube_analog(const DecodedMessage& msg,
                          const FzConverter& self,
                          const PreparedDefinition& def,
                          RuntimeContext& ctx,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiCubeAnalog;

// z2m `lumi_power` — simple `presentValue` on genAnalogInput → watts.
// Exposed as `kFzLumiPowerAnalog` because this file's existing
// `kFzLumiPower` has a different meaning (Aqara haElectricalMeasurement
// voltage/current/power with per-device calibration divisors).
//
// z2m-source: lumi.ts `lumi_power` (cluster genAnalogInput).
bool fz_lumi_power_analog(const DecodedMessage& msg,
                           const FzConverter& self,
                           const PreparedDefinition& def,
                           RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiPowerAnalog;

// Decode manuSpecificLumi (0xFCC0) attribute reports. Each device
// supplies a `LumiSpecificMap*` in `user_config` mapping attr IDs to
// output keys + value types + optional enum lookup. Exposed as
// `kFzLumiManuSpecific` — `kFzLumiSpecific` already denotes this
// file's historical genBasic 0xFF01 MI-struct converter (legacy
// naming we don't want to break).
//
// z2m-source: lumi.ts `lumi_specific`
//             (numericAttributes2Payload switch — per-device subset).
enum class LumiSpecificType : std::uint8_t {
    Raw,       // passthrough as Int / Uint
    Bool,      // coerce to bool (non-zero = true)
    Enum,      // use enum_table
};
struct LumiSpecificEnumEntry {
    std::uint64_t value;
    const char*   label;
};
struct LumiSpecificEntry {
    std::uint16_t attr_id;
    const char*   out_key;
    LumiSpecificType type;
    const LumiSpecificEnumEntry* enum_table;
    std::uint8_t                 enum_count;
};
struct LumiSpecificMap {
    const LumiSpecificEntry* entries;
    std::uint8_t             count;
};

bool fz_lumi_manu_specific(const DecodedMessage& msg,
                            const FzConverter& self,
                            const PreparedDefinition& def,
                            RuntimeContext& ctx,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiManuSpecific;

// Shared per-sensor-family maps. Every map entry was cross-checked
// against z2m's numericAttributes2Payload branch; devices that
// publish additional attrs add a per-device map instead.
extern const LumiSpecificMap kLumiManuMapMotion;    // RTCGQ*LM T1/T2
extern const LumiSpecificMap kLumiManuMapContact;   // MCCGQ*LM T1/T2
extern const LumiSpecificMap kLumiManuMapTempHum;   // WSDCGQ*LM T1
extern const LumiSpecificMap kLumiManuMapWaterLeak; // SJCGQ*LM T1

// Canonical FzConverters each pointing at one of the shared maps.
// Device cpps just wire the right one into their `fz_list`.
extern const FzConverter kFzLumiManuMotion;
extern const FzConverter kFzLumiManuContact;
extern const FzConverter kFzLumiManuTempHum;
extern const FzConverter kFzLumiManuWaterLeak;

// Canonical manu-specific tz writes (cluster 0xFCC0, manu 0x115F).
// Every Aqara device in z2m's "modern" list for these features can
// wire these directly — no per-device `ZclWriteSpec` needed.
//
// z2m attr ids:
//   power_outage_memory → 0x0201 bool
//   led_disabled_night  → 0x0203 bool
//   button_lock         → 0x0200 u8, ON = 0 / OFF = 1 (lumi_socket_button_lock,
//                         lumiButtonLock). Plugs only: on a wall switch 0x0200 is
//                         the relay's operation mode, and 0 there is "decoupled".
//   flip_indicator_light→ 0x00F0 u8, ON = 1 / OFF = 0 (lumiFlipIndicatorLight)
extern const TzConverter kTzLumiPowerOutageMemory;
extern const TzConverter kTzLumiLedDisabledNight;
extern const TzConverter kTzLumiButtonLock;
extern const TzConverter kTzLumiFlipIndicatorLight;
extern const TzConverter kTzLumiFlipIndicatorLightBinary;   // m.binary: ON / OFF only (W6-H3)
extern const TzConverter kTzLumiButtonLockBinary;           // m.binary: ON / OFF only (W6-H3)
// z2m lumiPowerOnBehavior() (lumiOnOff / lumiLight powerOutageMemory: "enum"):
// 0x0517 u8 {on 0, previous 1, off 2, inverted 3}; the Light variant takes the
// lumiLight lookup without inverted. Read back through kFzLumiSettings.
extern const TzConverter kTzLumiPowerOnBehavior;
extern const TzConverter kTzLumiPowerOnBehaviorLight;
inline constexpr const char* kLumiPowerOnBehaviorValues[] = {"on", "previous", "off", "inverted"};
inline constexpr const char* kLumiPowerOnBehaviorLightValues[] = {"on", "previous", "off"};

// ── Aqara's own requests ───────────────────────────────────────────
//
// z2m lumiPreventReset: a genBasic attribute report of 0xFFF0 that starts
// aa 10 05 41 87 is the device asking to reset itself off the network (after
// a long press, among others). z2m answers each one with a genBasic write of
// 0xFFF0 = aa 10 05 41 47 01 01 10 01 (octet string, code 0x115F, endpoint 1).
// z2m lumiPreventLeave: a manuSpecificLumi report of 0x00FC = false is answered
// with 0x00FC = true. Both reply through ctx.configure_write, publish nothing
// and match attribute reports only.
extern const FzConverter kFzLumiPreventReset;
extern const FzConverter kFzLumiPreventLeave;

// ── Modern heartbeat: manuSpecificLumi 0x00F7 ──────────────────────
//
// z2m lumi_specific, case "247" (numericAttributes2Payload over
// buffer2DataObject), for what the heartbeat says about the device itself:
//   tag 1    voltage (mV); battery % on the model's curve (z2m
//            meta.battery.voltageToPercentage)
//   tag 2    power_outage_count = value - 1, JT-BZ-01AQ/A only
//   tag 3    device_temperature, except on the models z2m ignores it for
//   tag 5    power_outage_count = value - 1
//   tag 101  battery: ZNJLBL01LM / ZNCLDJ12LM as is, ZNCLBL01LM / 2
//   tag 102  battery: TH-S04D
//   tag 149  energy (as reported; z2m's LLKZMK12LM / 1000 below firmware 33 is unseen)
//   tag 150  voltage x 0.1 (KD-R01D, WS-K05E x 0.01; none on JTYJ-GD-01LM/BW)
//   tag 151  current x 0.001 (LLKZMK11LM as is)
//   tag 152  power (none on DJT11LM)
// and z2m lumiBattery, an extend some models add, which takes the battery
// voltage (or percentage) from its own tags and wins over lumi_specific. The
// per-model tag cases key on def.model, as z2m's do; the battery settings
// come from user_config.
struct LumiHeartbeatOpts {
    bool          specific;       // z2m lumi_specific: the tag cases above
    bool          tag1_battery;   // tag 1 → battery on the curve (meta.battery)
    std::uint8_t  lb_volt_tag;    // lumiBattery voltageAttribute; 0 = no lumiBattery
    std::uint8_t  lb_pct_tag;     // lumiBattery percentageAttribute (used without a curve)
    bool          lb_curve;       // lumiBattery voltageToPercentage
    std::uint16_t min_mv;         // the curve, z2m {min, max}
    std::uint16_t max_mv;
};
bool fz_lumi_heartbeat(const DecodedMessage& msg,
                        const FzConverter& self,
                        const PreparedDefinition& def,
                        RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// The heartbeat converter for a model's own settings.
constexpr FzConverter lumi_heartbeat_converter(const LumiHeartbeatOpts* opts) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) |
                             type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &fz_lumi_heartbeat },
        .user_config       = opts,
    };
}
extern const FzConverter kFzLumiHeartbeat;         // mains: voltage but no battery %
extern const FzConverter kFzLumiHeartbeatBattery;  // + battery % on 2850-3000 mV
// genPowerCfg batteryVoltage (x100 mV) -> voltage + battery %, linear on
// 2850-3000 mV (z2m m.battery voltageToPercentage {min: 2850, max: 3000}).
extern const FzConverter kFzLumiBatteryVoltage;
extern const FzConverter kFzLumiBattery;           // lumiBattery() alone: tag 1, 2850-3000 mV

// ── Wall-switch event mode and operation_mode ──────────────────────
//
// z2m lumiSetEventMode (also inside lumiCommandMode, and the per-model
// configure writes of the older definitions): at configure, manuSpecificLumi
// `mode` 0x0009 (u8) = 1, "event" — the keys send events — code 0x115F,
// endpoint 1.
inline constexpr std::uint8_t kLumiEventModeValue[] = {0x01};
inline constexpr ConfigStep kConfigStepsLumiEventMode[] = {
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kLumiEventModeValue, 1, 0,
     /*manu_code=*/0x115F, /*attr_id=*/0x0009, /*attr_type=*/0x20},
};

// operation_mode writers, each on the endpoint z2m writes it to:
//   manuSpecificLumi 0x0200 u8 {control_relay 1, decoupled 0}, on the
//     button's endpoint (lumi_switch_operation_mode_opple, lumiOnOff
//     ({operationMode: true}), lumiOperationMode);
//   genBasic 0xFF22 / 0xFF23 u8 on endpoint 1 (lumi_switch_operation_mode_basic):
//     one rocker {control_relay 0x12, decoupled 0xFE}; per rocker
//     {control_left_relay 0x12, control_right_relay 0x22, decoupled 0xFE},
//     where control_relay is the key's own relay;
//   manuSpecificLumi 0x0009 u8 {command 0, event 1} (lumiCommandMode).
extern const TzConverter kTzLumiOperationMode;            // operation_mode        @1
extern const TzConverter kTzLumiOperationModeLeft;        // operation_mode_left   @1
extern const TzConverter kTzLumiOperationModeCenter;      // operation_mode_center @2
extern const TzConverter kTzLumiOperationModeRight2;      // operation_mode_right  @2
extern const TzConverter kTzLumiOperationModeRight3;      // operation_mode_right  @3
extern const TzConverter kTzLumiOperationModeTop;         // operation_mode_top    @1
extern const TzConverter kTzLumiOperationModeBottom2;     // operation_mode_bottom @2
extern const TzConverter kTzLumiOperationModeBottom3;     // operation_mode_bottom @3
extern const TzConverter kTzLumiOperationModeUp;          // operation_mode_up     @1
extern const TzConverter kTzLumiOperationModeDown;        // operation_mode_down   @2
extern const TzConverter kTzLumiOperationModeL1;          // operation_mode_l1     @1
extern const TzConverter kTzLumiOperationModeL2;          // operation_mode_l2     @2
extern const TzConverter kTzLumiOperationModePower;       // operation_mode_power  @1
extern const TzConverter kTzLumiOperationModeBright;      // operation_mode_bright @2
extern const TzConverter kTzLumiOperationModeDim;         // operation_mode_dim    @3
extern const TzConverter kTzLumiOperationModeBasic;       // genBasic 0xFF22, one rocker
extern const TzConverter kTzLumiOperationModeBasicLeft;   // genBasic 0xFF22
extern const TzConverter kTzLumiOperationModeBasicRight;  // genBasic 0xFF23
extern const TzConverter kTzLumiCommandMode;              // 0x0009
extern const TzConverter kTzLumiEventMode;                // 0x0009 as `event_mode` (KD-R01D)

// Reads those attributes back under the key of the definition's own writer
// for them: 0x0200 per endpoint (a button's key only from its endpoint, the
// plain key from any), 0xFF22 / 0xFF23 / 0x0009 from any endpoint.
extern const FzConverter kFzLumiOperationMode;
// The same, plus z2m lumi_specific's other direct settings, again for the ones
// the definition writes: flip_indicator_light (0x00F0, 1 = ON),
// power_outage_memory (0x0201) and led_disabled_night (0x0203) (1 = true),
// mode_switch (0x0004), a plug's button_lock (0x0200, 1 = OFF) and
// power_on_behavior (0x0517, by lookup).
extern const FzConverter kFzLumiSettings;

inline constexpr const char* kLumiOperationModeValues[] = {"control_relay", "decoupled"};
inline constexpr const char* kLumiOperationModeRelayValues[] = {
    "control_left_relay", "control_right_relay", "decoupled"};
inline constexpr const char* kLumiCommandModeValues[] = {"event", "command"};

// z2m lumi_switch_mode_switch: manuSpecificLumi 0x0004, u16,
// anti_flicker_mode = 4, quick_mode = 1, code 0x115F.
extern const TzConverter kTzLumiModeSwitch;
inline constexpr const char* kLumiModeSwitchValues[] = {"anti_flicker_mode", "quick_mode"};

// z2m tz.on_off with a rocker's name: `state_<name>` goes to that rocker's
// endpoint, as z2m's endpoint map has it.
extern const TzConverter kTzLumiStateTop;      // state_top    @1
extern const TzConverter kTzLumiStateBottom;   // state_bottom @2
extern const TzConverter kTzLumiStateLeft;     // state_left   @1
extern const TzConverter kTzLumiStateRight;    // state_right  @2
extern const TzConverter kTzLumiStateLeft2;    // state_left   @2 (QBKG03LM / QBKG22LM)
extern const TzConverter kTzLumiStateCenter;   // state_center @2
extern const TzConverter kTzLumiStateRight3;   // state_right  @3
extern const TzConverter kTzLumiStateBottom3;  // state_bottom @3 (top / center / bottom)
extern const TzConverter kTzLumiStateUp;       // state_up     @1
extern const TzConverter kTzLumiStateDown;     // state_down   @2
extern const TzConverter kTzLumiStateL1;       // state_l1     @1
extern const TzConverter kTzLumiStateL2;       // state_l2     @2

// z2m lumi_action_multistate on a wall switch: genMultistateInput presentValue
// through actionLookup {0 hold, 1 single, 2 double, 3 triple, 255 release},
// then `${action}_${button}` with the button the model's buttonLookup names
// for the reporting endpoint, and nothing from an endpoint it does not name.
// A model without a buttonLookup (null user_config, or no buttons) gets the
// action alone. `actions` replaces the actionLookup (z2m lumiAction's own,
// e.g. the T1 switches' {single 1, double 2}); a value outside it is nothing.
struct LumiButton {
    std::uint8_t endpoint;
    const char*  name;
};
// `dedup`: z2m lumi_action_multistate's hasAlreadyProcessedMessage — a frame
// whose transaction number the same endpoint sent in the last 10 s is a re-send
// and publishes nothing (DeviceRuntimeState::scratch[2..15]). Off for lumiAction,
// which does no de-dup in z2m.
struct LumiButtons {
    const LumiButton*    buttons;
    std::uint8_t         count;
    const LumiActionMap* actions = nullptr;
    bool                 dedup = false;
};
bool fz_lumi_switch_action(const DecodedMessage& msg, const FzConverter& self,
                           const PreparedDefinition& def, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter lumi_switch_action_converter(const LumiButtons* buttons) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "genMultistateInput",
        .type_mask         = type_bit(MessageType::AttributeReport) |
                             type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &fz_lumi_switch_action },
        .user_config       = buttons,
    };
}
// The wall switches' buttonLookups (z2m lumi_action_multistate / lumiAction).
extern const FzConverter kFzLumiSwitchAction;       // no buttonLookup
extern const FzConverter kFzLumiSwitchActionLR5;    // {5 left, 6 right, 7 both}
extern const FzConverter kFzLumiSwitchActionLR;     // {41 left, 42 right, 51 both}
extern const FzConverter kFzLumiSwitchActionLCR;    // {41 left, 42 center, 43 right, 51 left_center,
                                                    //  52 left_right, 53 center_right, 61 all}
extern const FzConverter kFzLumiSwitchActionT1;     // T1 lumiAction {single 1, double 2}, no buttons
extern const FzConverter kFzLumiSwitchActionT1LR;   // the same with {41 left, 42 right, 51 both}
extern const FzConverter kFzLumiSwitchActionT1LCR;  // the same with the triple-rocker lookup

// z2m lumi_action, wall-switch branch (QBKG03LM / 04LM / 12LM / 21LM / 22LM): a
// genOnOff attribute report is a rocker press unless its 0xF000 (61440) is
// truthy, as on the relay's own reports. `onOff` is read as the device sent
// it, since a press can be 2 (double), which a ZCL boolean decode folds into
// true. QBKG03LM / 04LM / 21LM / 22LM: {0 hold, 1 release, 2 double}, and a
// release after a hold is hold_release, otherwise single (z2m publishes that
// first, then "release"; one action per frame here, so the first). QBKG12LM:
// {0 single, 1 single}. `_<button>` from the endpoint map; none from an
// endpoint it does not name. QBKG04LM / 21LM take endpoint 4 only.
struct LumiOnOffActionOpts {
    const LumiButtons* buttons;          // null: no button names
    std::uint8_t       only_endpoint;    // 0: any endpoint
    bool               hold_release;
};
bool fz_lumi_onoff_action(const DecodedMessage& msg, const FzConverter& self,
                          const PreparedDefinition& def, RuntimeContext& ctx,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiOnOffActionHold;     // QBKG04LM, QBKG21LM: endpoint 4
extern const FzConverter kFzLumiOnOffActionHoldLR;   // QBKG03LM, QBKG22LM: {4 left, 5 right, 6 both}
extern const FzConverter kFzLumiOnOffActionLR;       // QBKG12LM: {4 left, 5 right, 6 both}, single only

// Action option lists of the wall switches, as the converters above publish them.
inline constexpr const char* kLumiSwitchActionsSingleDouble[] = {"single", "double"};
inline constexpr const char* kLumiSwitchActionsLR[] = {
    "single_left", "double_left", "single_right", "double_right", "single_both", "double_both"};
inline constexpr const char* kLumiSwitchActionsLCR[] = {
    "single_left", "double_left", "single_center", "double_center", "single_right", "double_right",
    "single_left_center", "double_left_center", "single_left_right", "double_left_right",
    "single_center_right", "double_center_right", "single_all", "double_all"};
inline constexpr const char* kLumiSwitchActionsHold[] = {"single", "double", "hold", "hold_release"};
inline constexpr const char* kLumiSwitchActionsHoldLR[] = {
    "single_left", "double_left", "hold_left", "hold_release_left",
    "single_right", "double_right", "hold_right", "hold_release_right",
    "single_both", "double_both", "hold_both", "hold_release_both"};
// The wireless switches (WXKG14-17LM, WXKG21LM, WXKG22LM): lumi_action_multistate's
// default actionLookup, alone or with the buttonLookup {1 left, 2 right, 3 both}
// (kFzLumiSwitchActionLRB, re-sends dropped as on kFzLumiSwitchAction).
extern const FzConverter kFzLumiSwitchActionLRB;
// z2m fz.command_toggle in command mode: `action` toggle (WXKG14LM), toggle_<endpoint
// ID> with meta.multiEndpoint (kFzLumiCommandToggleEp: WXKG15LM, WXKG22LM); a re-sent
// frame is dropped per endpoint, sharing lumi_action_multistate's de-dup slot.
extern const FzConverter kFzLumiCommandToggle;
extern const FzConverter kFzLumiCommandToggleEp;
inline constexpr const char* kLumiSwitchActionsDefault[] = {"single", "double", "triple", "hold", "release"};
inline constexpr const char* kLumiSwitchActionsLRB[] = {
    "single_left", "single_right", "single_both", "double_left", "double_right", "double_both",
    "triple_left", "triple_right", "triple_both", "hold_left", "hold_right", "hold_both",
    "release_left", "release_right", "release_both"};

// z2m e.power_outage_memory() / e.led_disabled_night() / e.flip_indicator_light()
// and the wall switches' mode_switch enum.
inline constexpr Expose kLumiExposePowerOutageMemory{
    "power_outage_memory", ExposeType::Binary, Access::StateSet, nullptr,
    "Enable/disable the power outage memory, this recovers the on/off mode after power failure", nullptr, 0,
    ExposeCategory::Config};
inline constexpr Expose kLumiExposeLedDisabledNight{
    "led_disabled_night", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable the LED at night",
    nullptr, 0, ExposeCategory::Config};
inline constexpr Expose kLumiExposeFlipIndicatorLight{
    "flip_indicator_light", ExposeType::Binary, Access::StateSet, nullptr,
    "After turn on, the indicator light turns on while switch is off, and vice versa", nullptr, 0,
    ExposeCategory::Config};
inline constexpr Expose kLumiExposeModeSwitch{
    "mode_switch", ExposeType::Enum, Access::StateSet, nullptr,
    "Anti flicker mode can be used to solve blinking issues of some lights. Quick mode makes the device "
    "respond faster.",
    kLumiModeSwitchValues, sizeof(kLumiModeSwitchValues) / sizeof(kLumiModeSwitchValues[0]),
    ExposeCategory::Config};
// z2m e.power() / e.energy() / e.current().
inline constexpr Expose kLumiExposePower{
    "power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0};
inline constexpr Expose kLumiExposeEnergy{
    "energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0};
inline constexpr Expose kLumiExposeCurrent{
    "current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0};

// z2m lumiAction (modernExtend actionEnumLookup on genMultistateInput): the
// lookup {hold 0, single 1, double 2, release 255} most of them pass, and the
// default {single 1}. `${action}_${endpoint name}` where the extend names the
// endpoints; nothing from an endpoint it does not name, or outside the lookup.
extern const LumiActionMap kLumiActionsHSDR;
extern const LumiActionMap kLumiActionsSingle;
extern const FzConverter kFzLumiActionHSDR;              // no endpoint names
extern const FzConverter kFzLumiActionSingle;            // {single 1}, no endpoint names
extern const FzConverter kFzLumiActionHSDRTopBottom;     // {1 top, 2 bottom}
extern const FzConverter kFzLumiActionHSDRTopCenterBottom;           // {1 top, 2 center, 3 bottom}
extern const FzConverter kFzLumiActionHSDRTopCenterBottomWireless;   // + {4 wireless}
// lumi_action_multistate buttonLookup {41 top, 42 bottom, 51 both} (WS-USC02 / WS-USC04).
extern const FzConverter kFzLumiSwitchActionTB;

// z2m lumiSlider (Z1 Pro): manuSpecificLumi 652 (0x028C) → action {1 slider_single,
// 2 slider_double, 3 slider_hold, 4 slider_up, 5 slider_down}, with 561
// action_slide_time, 562 action_slide_speed, 563 action_slide_relative_displacement
// and 769 action_slide_time_delta as reported.
extern const FzConverter kFzLumiSlider;
inline constexpr const char* kLumiSliderActions[] = {
    "slider_single", "slider_double", "slider_hold", "slider_up", "slider_down"};

// ── manuSpecificLumi settings (modernExtend binary / enumLookup / numeric) ──
//
// One setting of z2m's lumi extends (lumiLockRelay, lumiClickMode, lumiMultiClick,
// lumiSwitchType, ...) or a model's own m.binary / m.enumLookup / m.numeric on
// manuSpecificLumi, code 0x115F. tz_lumi_setting writes it under the converter's
// key, to the converter's endpoint; kFzLumiSettingRead publishes a report of it
// under the key of every writer the definition has for it — a writer with an
// endpoint only from that endpoint (z2m `endpointName`), the others from any.
//   Binary:  raw `on` reads true, anything else false (z2m `value === valueOn[1]`);
//            true / "ON" / "LOCK" writes `on`, false / "OFF" / "UNLOCK" writes `off`.
//   Enum:    by `lookup`; a value it does not name reads as nothing.
//   Numeric: as reported / as given; with a `scale` (z2m modernExtend.numeric
//            scale) the device value is the published one times `scale`.
//   Command: writes `on` whatever the input (z2m's fixed-value writes, e.g.
//            restart_device); nothing reads back.
// `strict` (Binary): a value that is neither `on` nor `off` reads as nothing
// (z2m lumi_specific lookups with a null entry, e.g. FP1 presence 255).
enum class LumiSettingKind : std::uint8_t { Binary, Enum, Numeric, Command };
struct LumiSetting {
    std::uint16_t   attr_id;
    std::uint8_t    attr_type;
    LumiSettingKind kind;
    std::uint32_t   on  = 1;
    std::uint32_t   off = 0;
    const ::zhc::generic::ZclWriteLookup* lookup = nullptr;
    std::uint8_t    lookup_count = 0;
    std::uint16_t   scale = 1;
    bool            strict = false;
};
bool tz_lumi_setting(std::string_view key, const Value& input, const TzConverter& self,
                     const PreparedDefinition& def, RuntimeContext& ctx,
                     std::span<std::uint8_t> out_frame, std::size_t& out_size);
constexpr TzConverter lumi_setting_tz(const char* key, const LumiSetting* s, std::uint8_t endpoint = 0) {
    return TzConverter{
        .key         = key,
        .cluster     = "manuSpecificLumi",
        .cluster_id  = 0xFCC0,
        .command_id  = 0x02,
        .fn          = &tz_lumi_setting,
        .user_config = s,
        .endpoint    = endpoint,
    };
}
extern const FzConverter kFzLumiSettingRead;

// A configure read of one manuSpecificLumi attribute on endpoint 1, code 0x115F; `attr`
// points at its id, little-endian. z2m reads each setting on its own, so a reply with
// octet strings (effect colours, segments) never outgrows one frame.
constexpr ConfigStep lumi_read_step(const std::uint8_t* attr) {
    return ConfigStep{ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, attr, 2, 0, 0x115F};
}

// Read-only manuSpecificLumi values (z2m modernExtend binary / enumLookup /
// numeric with access STATE_GET, and lumi_specific's per-model state cases):
// each entry publishes `key` from its attribute, decoded as a LumiSetting is. A
// converter made with lumi_setting_read_converter also reads back the
// definition's LumiSetting writers, as kFzLumiSettingRead does.
struct LumiStateRead {
    const char*        key;
    const LumiSetting* setting;
};
struct LumiStateReads {
    const LumiStateRead* entries;
    std::uint8_t         count;
};
bool fz_lumi_setting_read(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter lumi_setting_read_converter(const LumiStateReads* reads) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) |
                             type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &fz_lumi_setting_read },
        .user_config       = reads,
    };
}

// lumiLockRelay: 0x0285 u8 {true 1, false 0}; per rocker with the rocker's endpoint.
extern const LumiSetting kLumiSettingLockRelay;
extern const TzConverter kTzLumiLockRelay;          // lock_relay        (any endpoint)
extern const TzConverter kTzLumiLockRelayTop;       // lock_relay_top    @1
extern const TzConverter kTzLumiLockRelayCenter;    // lock_relay_center @2
extern const TzConverter kTzLumiLockRelayBottom2;   // lock_relay_bottom @2
extern const TzConverter kTzLumiLockRelayBottom3;   // lock_relay_bottom @3
extern const TzConverter kTzLumiLockRelayUp;        // lock_relay_up     @1
extern const TzConverter kTzLumiLockRelayDown;      // lock_relay_down   @2
// lumiClickMode({attribute: {ID: 0x0286, type: 0x20}}) (Z1): {fast 1, multi 2}.
extern const LumiSetting kLumiSettingClickMode;
extern const TzConverter kTzLumiClickMode;
inline constexpr const char* kLumiClickModeValues[] = {"fast", "multi"};
// lumiMultiClick: 0x0286 u8 {true 2, false 1}, on the button's endpoint.
extern const LumiSetting kLumiSettingMultiClick;
extern const TzConverter kTzLumiMultiClickWireless; // multi_click_wireless @4
// lumiLedIndicator: 0x0203 bool {ON 1, OFF 0} (the H2 switches; a Bool here).
extern const LumiSetting kLumiSettingLedIndicator;
extern const TzConverter kTzLumiLedIndicator;
// lumi_switch_type (SSM-U01 / SSM-U02): 0x000A u8 {toggle 1, momentary 2}.
extern const LumiSetting kLumiSettingSwitchType;
extern const TzConverter kTzLumiSwitchType;
inline constexpr const char* kLumiSwitchTypeValues[] = {"toggle", "momentary"};
// lumiMultiClick() with no endpoint name (KD-R01D): multi_click, any endpoint.
extern const TzConverter kTzLumiMultiClick;

// The plugs' settings (lib/lumi.ts lumi_auto_off, lumi_overload_protection /
// lumiOverloadProtection, lumi_button_switch_mode, lumi_specific case 519):
//   auto_off            0x0202 bool (ZNCZ04LM / ZNCZ12LM / SP-EUC01)
//   charging_protection 0x0202 bool (WP-P01D's m.binary)
//   overload_protection 0x020B single float (W)
//   button_switch_mode  0x0226 u8 {relay 0, relay_and_usb 1}
//   consumer_connected  0x0207 (value === 1), read only
extern const TzConverter kTzLumiAutoOff;
extern const TzConverter kTzLumiChargingProtection;
extern const TzConverter kTzLumiOverloadProtection;
extern const TzConverter kTzLumiButtonSwitchMode;
inline constexpr const char* kLumiButtonSwitchModeValues[] = {"relay", "relay_and_usb"};
// consumer_connected, plus every LumiSetting writer of the definition read back.
extern const FzConverter kFzLumiConsumerConnected;
inline constexpr Expose kLumiExposeConsumerConnected{
    "consumer_connected", ExposeType::Binary, Access::State, nullptr,
    "Indicates whether a plug is physically attached. Device does not have to pull power or even be connected "
    "electrically (state of this binary switch can be ON even if main power switch is OFF)",
    nullptr, 0, ExposeCategory::Diagnostic};
// z2m e.overload_protection(min, max).
constexpr Expose lumi_expose_overload_protection(std::int32_t min, std::int32_t max) {
    return Expose{"overload_protection", ExposeType::Numeric, Access::StateSet, "W",
                  "Maximum allowed load, turns off if exceeded", nullptr, 0, ExposeCategory::Config, min, max};
}
// ZNCZ11LM / ZNCZ12LM lumi_switch_power_outage_memory and ZNCZ11LM lumi_led_disabled_night /
// lumi_auto_off: one genBasic 0xFFF0 octet-string write, code 0x115F:
// aa 80 05 d1 47, then 00 (true) / 01 (false), the setting (01 POM, 03 LDN, 02 auto_off),
// 10, and the value byte (LDN's is inverted).
extern const TzConverter kTzLumiPowerOutageMemoryBasic;
extern const TzConverter kTzLumiLedDisabledNightBasic;
extern const TzConverter kTzLumiAutoOffBasic;
// ZNCZ02LM / QBCZ11LM / LLKZMK11LM / QBKG11LM lumi_switch_power_outage_memory: TWO genBasic 0xFFF0 writes
// (the second an extra frame after the main one, RuntimeContext::tz_frame), code 0x115F.
extern const TzConverter kTzLumiPowerOutageMemoryBasic2;
// lumi_light_power_outage_memory (lumiLight powerOutageMemory "light"): genBasic 0xFF19 bool, code 0x115F.
extern const TzConverter kTzLumiLightPowerOutageMemory;
// The relay and USB of the USB outlets (QBCZ15LM, ZNQBCZ11LM): state_relay @1, state_usb @2.
extern const TzConverter kTzLumiStateRelay;
extern const TzConverter kTzLumiStateUsb;

// The T1 / T2 lights' settings (lumiDimmingRangeMin / Max, lumiOffOnDuration /
// lumiOnOffDuration, lumiTransitionCurveCurvature / InitialBrightness, lumiRGBEffectSpeed,
// lumiPowerOnBehavior({off 0, on 1, reverse 2, restore 3}) of the T2 bulbs):
//   dimming_range_minimum 0x0515 u8 %, dimming_range_maximum 0x0516 u8 %
//   transition_curve_curvature 0x0528 single float, transition_initial_brightness 0x052C u8 %
//   effect_speed 0x0520 u8 %, power_on_behavior 0x0517 u8
//   off_on_duration / on_off_duration: genLevelCtrl 0x0012 / 0x0013 u16 in 0.1 s (z2m scale 10), no code
extern const TzConverter kTzLumiDimmingRangeMin;
extern const TzConverter kTzLumiDimmingRangeMax;
extern const TzConverter kTzLumiTransitionCurveCurvature;
extern const TzConverter kTzLumiTransitionInitialBrightness;
extern const TzConverter kTzLumiEffectSpeed;
extern const TzConverter kTzLumiPowerOnBehaviorT2;
inline constexpr const char* kLumiPowerOnBehaviorT2Values[] = {"off", "on", "reverse", "restore"};
extern const FzConverter kFzLumiLightDurations;
extern const TzConverter kTzLumiOffOnDuration;
extern const TzConverter kTzLumiOnOffDuration;
inline constexpr Expose kLumiExposeDimmingRangeMin{
    "dimming_range_minimum", ExposeType::Numeric, Access::StateSet, "%", "Minimum allowed dimming value", nullptr, 0,
    ExposeCategory::Config, 1, 99, 1};
inline constexpr Expose kLumiExposeDimmingRangeMax{
    "dimming_range_maximum", ExposeType::Numeric, Access::StateSet, "%", "Maximum allowed dimming value", nullptr, 0,
    ExposeCategory::Config, 2, 100, 1};
inline constexpr Expose kLumiExposeOffOnDuration{
    "off_on_duration", ExposeType::Numeric, Access::StateSet, "s",
    "Duration for light to gradually brighten when turning on", nullptr, 0, ExposeCategory::Config, 0, 10};
inline constexpr Expose kLumiExposeOnOffDuration{
    "on_off_duration", ExposeType::Numeric, Access::StateSet, "s",
    "Duration for light to gradually dim when turning off", nullptr, 0, ExposeCategory::Config, 0, 10};
inline constexpr Expose kLumiExposeTransitionCurveCurvature{
    "transition_curve_curvature", ExposeType::Numeric, Access::StateSet, nullptr,
    "Transition curve shape: 0.2-1 (fast to slow), 1 (uniform), 1-6 (slow to fast)", nullptr, 0,
    ExposeCategory::Config};
inline constexpr Expose kLumiExposeTransitionInitialBrightness{
    "transition_initial_brightness", ExposeType::Numeric, Access::StateSet, "%",
    "Starting brightness level when light turns on before transition", nullptr, 0, ExposeCategory::Config, 0, 50, 1};
inline constexpr Expose kLumiExposeEffectSpeed{
    "effect_speed", ExposeType::Numeric, Access::StateSet, "%",
    "RGB dynamic effect speed (0-100%, 0 when no effect is active)", nullptr, 0, ExposeCategory::State, 0, 100, 1};
// lumiLight's lumi_bulb_interval: a genBasic 0xFF01 struct publishes state (tag 100 == 1,
// so OFF when the tag is missing, as z2m), brightness (101) and color_temp (102).
extern const FzConverter kFzLumiBulbInterval;

// The sensors' settings (lib/lumi.ts toZigbee):
//   lumi_detection_interval  0x0102 u8 (s)
//   lumi_detection_period    0x0000 u16 (s) (GZCGQ11LM)
//   lumi_motion_sensitivity  0x010C u8 {low 1, medium 2, high 3}; FP310's
//                            presence_sensitivity is the same attribute
//   lumi_trigger_indicator   0x0152 u8 {true 1, false 0}
//   lumi_switch_click_mode   0x0125 u8 {fast 1, multi 2} (the wireless switches)
extern const TzConverter kTzLumiDetectionInterval;
extern const TzConverter kTzLumiDetectionPeriod;
extern const LumiSetting kLumiSettingMotionSensitivity;
extern const TzConverter kTzLumiMotionSensitivity;
extern const TzConverter kTzLumiTriggerIndicator;
extern const TzConverter kTzLumiSwitchClickMode;
inline constexpr const char* kLumiMotionSensitivityValues[] = {"low", "medium", "high"};

// The dimmers' m.enumLookup / m.numeric settings (WS-K05E, KD-R01D) and the knobs'
// rotation sensitivity (ZNXNKG02LM, KD-R01D):
//   phase           0x030A u8 {forward 0, reverse 1}
//   min_brightness  0x0515 u8 (%), max_brightness 0x0516 u8 (%)
//   sensitivity     0x0234 u16 {low 720, medium 360, high 180}
extern const TzConverter kTzLumiPhase;
extern const TzConverter kTzLumiMinBrightness;
extern const TzConverter kTzLumiMaxBrightness;
extern const TzConverter kTzLumiRotationSensitivity;
inline constexpr const char* kLumiPhaseValues[] = {"forward", "reverse"};
inline constexpr const char* kLumiRotationSensitivityValues[] = {"low", "medium", "high"};

// The presence sensors' extends (fp1e*, fp300*), FP1E / FP300 / FP310:
//   presence         0x0142 u8, 1 = true, anything else false (read only)
//   target_distance  0x015F u32 / 100 m (read only)
//   ai_interference_source_selfidentification 0x015E u8, ai_sensitivity_adaptive
//                    0x015D u8 {ON 1, OFF 0}
//   spatial_learning 0x0157 = 1, restart_device 0x00E8 (bool) = 0, whatever the input
extern const LumiSetting kLumiSettingPresence;
extern const LumiSetting kLumiSettingTargetDistance;
extern const TzConverter kTzLumiAiInterference;
extern const TzConverter kTzLumiAiAdaptiveSensitivity;
extern const TzConverter kTzLumiSpatialLearning;
extern const TzConverter kTzLumiRestartDevice;
inline constexpr const char* kLumiSpatialLearningValues[] = {"Start Learning"};
inline constexpr const char* kLumiRestartDeviceValues[] = {"Restart Device"};

// FP300 (PS-S04D) and FP310: the m.numeric / m.enumLookup sampling and reporting
// settings both define, fp300TrackDistance (0x0198 = 1) and lumiLedDisabledNightTime:
// 0x023E u32 = start hour | start minute << 8 | end hour << 16 | end minute << 24
// → schedule_start_time / schedule_end_time "HH:MM" ("--:--" out of range); a
// write of one end takes the other from the state, 00:00 when unknown.
extern const TzConverter kTzLumiAbsenceDelayTimer;          // 0x0197 u32 (s)
extern const TzConverter kTzLumiTempHumSampling;            // 0x0170 {off 0, low 1, medium 2, high 3, custom 4}
extern const TzConverter kTzLumiTempHumSamplingPeriod;      // 0x0162 u32 ms → s
extern const TzConverter kTzLumiTempReportingInterval;      // 0x0163 u32 ms → s
extern const TzConverter kTzLumiTempReportingThreshold;     // 0x0164 u16 / 100 °C
extern const TzConverter kTzLumiTempReportingMode;          // 0x0165 {threshold 1, reporting interval 2, threshold and interval 3}
extern const TzConverter kTzLumiHumidityReportingInterval;  // 0x016A u32 ms → s
extern const TzConverter kTzLumiHumidityReportingThreshold; // 0x016B u16 / 100 %
extern const TzConverter kTzLumiHumidityReportMode;         // 0x016C
extern const TzConverter kTzLumiLightSampling;              // 0x0192
extern const TzConverter kTzLumiLightSamplingPeriod;        // 0x0193 u32 ms → s
extern const TzConverter kTzLumiLightReportingInterval;     // 0x0194 u32 ms → s
extern const TzConverter kTzLumiLightReportingThreshold;    // 0x0195 u16 / 100 %
extern const TzConverter kTzLumiLightReportMode;            // 0x0196
extern const TzConverter kTzLumiTrackTargetDistance;        // 0x0198 = 1
extern const FzConverter kFzLumiLedNightTime;
extern const TzConverter kTzLumiLedNightStart;
extern const TzConverter kTzLumiLedNightEnd;
inline constexpr const char* kLumiSamplingValues[] = {"off", "low", "medium", "high", "custom"};
inline constexpr const char* kLumiReportModeValues[] = {"threshold", "reporting interval", "threshold and interval"};
inline constexpr const char* kLumiTrackTargetDistanceValues[] = {"start_tracking_distance"};
#define ZHC_LUMI_FP300_TZ \
    &::zhc::lumi::kTzLumiAbsenceDelayTimer, &::zhc::lumi::kTzLumiTempHumSampling, \
    &::zhc::lumi::kTzLumiTempHumSamplingPeriod, &::zhc::lumi::kTzLumiTempReportingInterval, \
    &::zhc::lumi::kTzLumiTempReportingThreshold, &::zhc::lumi::kTzLumiTempReportingMode, \
    &::zhc::lumi::kTzLumiHumidityReportingInterval, &::zhc::lumi::kTzLumiHumidityReportingThreshold, \
    &::zhc::lumi::kTzLumiHumidityReportMode, &::zhc::lumi::kTzLumiLightSampling, \
    &::zhc::lumi::kTzLumiLightSamplingPeriod, &::zhc::lumi::kTzLumiLightReportingInterval, \
    &::zhc::lumi::kTzLumiLightReportingThreshold, &::zhc::lumi::kTzLumiLightReportMode, \
    &::zhc::lumi::kTzLumiTrackTargetDistance, &::zhc::lumi::kTzLumiSpatialLearning, \
    &::zhc::lumi::kTzLumiRestartDevice, &::zhc::lumi::kTzLumiAiInterference, \
    &::zhc::lumi::kTzLumiAiAdaptiveSensitivity, &::zhc::lumi::kTzLumiLedDisabledNight, \
    &::zhc::lumi::kTzLumiLedNightStart, &::zhc::lumi::kTzLumiLedNightEnd
// Their exposes (absence_delay_timer's bounds are per model; FP300 1-300 s, FP310 10-300 s).
#define ZHC_LUMI_FP1E_EXPOSES \
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", \
     nullptr, 0}, \
    {"target_distance", ExposeType::Numeric, Access::State, "m", "Distance to the detected target", nullptr, 0}, \
    {"spatial_learning", ExposeType::Enum, Access::Set, nullptr, "Initiate AI Spatial Learning.", \
     ::zhc::lumi::kLumiSpatialLearningValues, std::size(::zhc::lumi::kLumiSpatialLearningValues)}, \
    {"restart_device", ExposeType::Enum, Access::Set, nullptr, "Restarts the device.", \
     ::zhc::lumi::kLumiRestartDeviceValues, std::size(::zhc::lumi::kLumiRestartDeviceValues)}, \
    {"ai_interference_source_selfidentification", ExposeType::Binary, Access::StateSet, nullptr, \
     "AI interference source self-identification switch, when enabled can identify fans, air conditioners and " \
     "other interference sources", nullptr, 0}, \
    {"ai_sensitivity_adaptive", ExposeType::Binary, Access::StateSet, nullptr, "Adaptive sensitivity switch function.", \
     nullptr, 0}
#define ZHC_LUMI_FP300_EXPOSES \
    {"temp_and_humidity_sampling", ExposeType::Enum, Access::StateSet, nullptr, \
     "Sampling time frequency, increasing affects battery life. Setting to custom allows specifying period, " \
     "interval & threshold.", ::zhc::lumi::kLumiSamplingValues, std::size(::zhc::lumi::kLumiSamplingValues)}, \
    {"temp_and_humidity_sampling_period", ExposeType::Numeric, Access::StateSet, "sec", \
     "How often temp & humidity readings are taken on the device when in custom mode.", nullptr, 0, \
     ExposeCategory::State, 0, 3600}, \
    {"temp_reporting_interval", ExposeType::Numeric, Access::StateSet, "sec", \
     "Custom time interval for temperature data reporting.", nullptr, 0, ExposeCategory::State, 600, 3600, 600}, \
    {"temp_reporting_threshold", ExposeType::Numeric, Access::StateSet, "°C", \
     "Reporting will trigger as temperature change reaches this value when in custom mode.", nullptr, 0, \
     ExposeCategory::State, 0, 3}, \
    {"temp_reporting_mode", ExposeType::Enum, Access::StateSet, nullptr, \
     "Temperature reporting type when in custom mode.", ::zhc::lumi::kLumiReportModeValues, std::size(::zhc::lumi::kLumiReportModeValues)}, \
    {"humidity_reporting_interval", ExposeType::Numeric, Access::StateSet, "sec", \
     "Custom time interval for humidity data reporting.", nullptr, 0, ExposeCategory::State, 600, 3600, 600}, \
    {"humidity_reporting_threshold", ExposeType::Numeric, Access::StateSet, "%", \
     "Reporting will trigger as humidity change reaches this value when in custom mode.", nullptr, 0, \
     ExposeCategory::State, 2, 15}, \
    {"humidity_report_mode", ExposeType::Enum, Access::StateSet, nullptr, \
     "Humidity reporting type when in custom mode.", ::zhc::lumi::kLumiReportModeValues, std::size(::zhc::lumi::kLumiReportModeValues)}, \
    {"light_sampling", ExposeType::Enum, Access::StateSet, nullptr, \
     "Sampling time frequency, increasing affects battery life. Setting to custom allows specifying period, " \
     "interval & threshold.", ::zhc::lumi::kLumiSamplingValues, std::size(::zhc::lumi::kLumiSamplingValues)}, \
    {"light_sampling_period", ExposeType::Numeric, Access::StateSet, "sec", \
     "How often illumination readings are taken on the device when in custom mode.", nullptr, 0, \
     ExposeCategory::State, 0, 3600}, \
    {"light_reporting_interval", ExposeType::Numeric, Access::StateSet, "sec", \
     "Custom interval for illumination data reporting.", nullptr, 0, ExposeCategory::State, 20, 3600, 20}, \
    {"light_reporting_threshold", ExposeType::Numeric, Access::StateSet, "%", \
     "Reporting will trigger as illumination percentage change reaches this value when in custom mode.", nullptr, 0, \
     ExposeCategory::State, 3, 20}, \
    {"light_report_mode", ExposeType::Enum, Access::StateSet, nullptr, \
     "illumination reporting type when in custom mode.", ::zhc::lumi::kLumiReportModeValues, std::size(::zhc::lumi::kLumiReportModeValues)}, \
    {"track_target_distance", ExposeType::Enum, Access::Set, nullptr, "Initiate current target distance tracking.", \
     ::zhc::lumi::kLumiTrackTargetDistanceValues, std::size(::zhc::lumi::kLumiTrackTargetDistanceValues)}, \
    {"led_disabled_night", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables LED indicator at night", \
     nullptr, 0, ExposeCategory::Config}, \
    {"schedule_start_time", ExposeType::String, Access::StateSet, nullptr, \
     "LED disable schedule start time (HH:MM format)", nullptr, 0}, \
    {"schedule_end_time", ExposeType::String, Access::StateSet, nullptr, \
     "LED disable schedule end time (HH:MM format)", nullptr, 0}

// fp300DetectionRange / fp310DetectionRange: manuSpecificLumi 0x019A, an octet
// string [prefix u16 LE][24-bit range mask LE], code 0x115F.
//   FP300 (zones = false): detection_range is the mask itself, bit n the 0.25 m
//     band n (detection_range_<n>, z2m's detection_range_composite flattened);
//     the prefix is published as detection_range_prefix and written back from
//     the state (0x0300 when unknown). A detection_range_<n> write changes bit n
//     of the stored detection_range.
//   FP310 (zones = true): detection_range in metres = 0.25 × the mask's bit
//     length; a write sends the 0.25 m zones up to it, prefix 0x0300.
struct LumiDetectionRangeOpts { bool zones; };
extern const FzConverter kFzLumiFp300DetectionRange;
extern const TzConverter kTzLumiFp300DetectionRange;   // detection_range and detection_range_<n>
extern const FzConverter kFzLumiFp310DetectionRange;
extern const TzConverter kTzLumiFp310DetectionRange;

// z2m lumi_occupancy_illuminance (RTCGQ12LM / 14LM / 15LM): manuSpecificLumi
// 0x0112 (u32) = 65536 + lux → occupancy true and illuminance (0 above 130536).
// The hub clears occupancy after PreparedDefinition::occupancy_timeout.
extern const FzConverter kFzLumiOccupancyIlluminance;

// z2m lumi_sensitivity / lumi_selftest on the Honeywell detectors (JTYJ-GD-01LM/BW,
// JTQJ-BF-01LM/BW): ssIasZone 0xFFF1 u32, code 0x115F — sensitivity {low
// 0x04010000, medium 0x04020000, high 0x04030000}, selftest 0x03010000 whatever
// the input.
extern const TzConverter kTzLumiIasSensitivity;
extern const TzConverter kTzLumiIasSelftest;
inline constexpr const char* kLumiIasSensitivityValues[] = {"low", "medium", "high"};
inline constexpr const char* kLumiSelftestValues[] = {""};

// Exposes of the settings above, as z2m names and describes them.
inline constexpr Expose kLumiExposeClickMode{
    "click_mode", ExposeType::Enum, Access::StateSet, nullptr,
    "Click mode for wireless button. fast: only supports single click but allows faster response time."
    "multi: supports multiple types of clicks but is slower, because it awaits multiple clicks.",
    kLumiClickModeValues, sizeof(kLumiClickModeValues) / sizeof(kLumiClickModeValues[0]), ExposeCategory::Config};
inline constexpr Expose kLumiExposeLedIndicator{
    "led_indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator", nullptr, 0,
    ExposeCategory::Config};
inline constexpr Expose kLumiExposeSwitchType{
    "switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Wall switch type", kLumiSwitchTypeValues,
    sizeof(kLumiSwitchTypeValues) / sizeof(kLumiSwitchTypeValues[0])};
// The Z1 Pro slider figures (lumiSlider).
#define ZHC_LUMI_SLIDER_EXPOSES \
    {"action_slide_time", ExposeType::Numeric, Access::State, "ms", nullptr, nullptr, 0, ExposeCategory::Diagnostic}, \
    {"action_slide_speed", ExposeType::Numeric, Access::State, "mm/s", nullptr, nullptr, 0, ExposeCategory::Diagnostic}, \
    {"action_slide_relative_displacement", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_slide_time_delta", ExposeType::Numeric, Access::State, "ms", nullptr, nullptr, 0, ExposeCategory::Diagnostic}

// z2m lumiKnobRotation: manuSpecificLumi 570 (0x023A) → action start_rotating /
// rotation / stop_rotating (low 7 bits 1 / 2 / 3), the figures 558 angle,
// 560 angle speed, 561 time, 562 percent speed and 563 percent as reported,
// and action_rotation_button_state: pressed when bit 7 is set or the report
// comes from `pressed_endpoint` (KD-R01D: 72; 0 = none).
struct LumiKnobOpts {
    std::uint8_t pressed_endpoint;
};
bool fz_lumi_knob_rotation(const DecodedMessage& msg, const FzConverter& self,
                           const PreparedDefinition& def, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter lumi_knob_rotation_converter(const LumiKnobOpts* opts) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) |
                             type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &fz_lumi_knob_rotation },
        .user_config       = opts,
    };
}
extern const FzConverter kFzLumiKnobRotation;   // no pressed endpoint
inline constexpr const char* kLumiKnobButtonStates[] = {"released", "pressed"};
// The knob's exposes besides `action` (start_rotating / rotation / stop_rotating).
#define ZHC_LUMI_KNOB_ROTATION_EXPOSES \
    {"action_rotation_angle", ExposeType::Numeric, Access::State, "*", "Rotation angle", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_rotation_angle_speed", ExposeType::Numeric, Access::State, "*", "Rotation angle speed", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_rotation_percent", ExposeType::Numeric, Access::State, "%", "Rotation percent", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_rotation_percent_speed", ExposeType::Numeric, Access::State, "%", "Rotation percent speed", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_rotation_time", ExposeType::Numeric, Access::State, "ms", "Rotation time", nullptr, 0, \
     ExposeCategory::Diagnostic}, \
    {"action_rotation_button_state", ExposeType::Enum, Access::State, nullptr, "Button state during rotation", \
     ::zhc::lumi::kLumiKnobButtonStates, 2, ExposeCategory::Diagnostic}

// (kFzLumiCurtainPosition already declared earlier in this header.)

// IAS Zone status — bit 0 = alarm active. The same decoder emits one
// of {water_leak, smoke, gas} based on the device's declared key,
// stored in `user_config` as a `const char*`.
bool fz_lumi_ias_alarm(const DecodedMessage& msg,
                        const FzConverter& self,
                        const PreparedDefinition& def,
                        RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiWaterLeak;
extern const FzConverter kFzLumiSmoke;
extern const FzConverter kFzLumiGas;

// Encode a writeAttributes frame for a single Lumi-manu-specific
// attribute on the 0xFCC0 cluster. The encoder is data-driven —
// every device that writes a FCC0 attribute just instantiates a
// `TzConverter` with a `LumiManuWriteSpec*` in `user_config`.
//
// Wire format: fc=0x14 (profile-wide + manu-specific + c→s + DDR)
//              manu_code_LE (0x115F), tsn=0x00 placeholder,
//              cmd=0x02 writeAttributes, [attr_id_LE, type, value].
//
// Input coercion:
//   Bool    input → type 0x10 writes 0/1
//   Uint    input → type 0x20 / 0x21 / 0x23 depending on declared
//                    `attr_type`
//   String  input → looks up via `lookup[]` (if provided)
//
// z2m-source: lumi.ts `tz.lumi_*` family.
struct LumiManuWriteLookup {
    const char*   label;
    std::uint32_t value;
};
struct LumiManuWriteSpec {
    const char*   key;            // payload key to claim
    std::uint16_t attr_id;
    std::uint8_t  attr_type;      // ZCL data-type byte
    std::uint16_t manufacturer_code;  // usually 0x115F
    const LumiManuWriteLookup* lookup;   // optional string → value map
    std::uint8_t               lookup_count;
};

bool tz_lumi_manu_write(std::string_view key,
                         const Value& input,
                         const TzConverter& self,
                         const PreparedDefinition& def,
                         RuntimeContext& ctx,
                         std::span<std::uint8_t> out,
                         std::size_t& out_size);

// Aqara Cube T1 Pro (CTP-R01) multistate decoder. Same z2m source file
// as MFKZQ01LM but per-model branch — different value map and +1 side
// offsets. Ranges:
//   0  → shake
//   1  → throw
//   2  → 1_min_inactivity
//   4  → hold
//   64..127   → flip90,  side=(v%8)+1, action_from_side=((v-64)/8)+1
//   128..255  → flip180, side=v-127, action_from_side=7-v+127
//   256..511  → slide,   side=v-255
//   512..1023 → tap,     side=v-511
//   1024+     → flip_to_side, side=v-1023
//
// z2m-source: lumi.ts `lumi_action_multistate` CTP-R01 branch.
bool fz_lumi_ctpr01_multistate(const DecodedMessage& msg,
                                const FzConverter& self,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
extern const FzConverter kFzLumiCTPR01Multistate;

// Opple-family per-endpoint action converter. Emits
// `action = "button_<endpoint>_<label>"` from a user-config LumiActionMap
// on genMultistateInput presentValue. Used by Aqara Opple scene
// controllers (WXCJKG11/12/13LM, WXKG04LM).
//
// z2m-source: lumi.ts `lumi_action_multistate` WXKG04LM/WXCJKG* branch.
bool fz_lumi_action_opple(const DecodedMessage& msg,
                           const FzConverter& self,
                           const PreparedDefinition& def,
                           RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

// The Opple remotes in command mode (z2m lumi_action_on / _off / _step / _move /
// _stop / _step_color_temp / _move_color_temp): genOnOff on → button_2_single, off
// → button_1_single; genLevelCtrl step / move (mode 0 → button 4, else 3) → single /
// hold, stop → the held button's release (+ action_duration); lightingColorCtrl
// stepColorTemp (mode 1 → button 5, else 6, single; WXCJKG12LM: 3 / 4, double),
// moveColorTemp (mode 3 → button 6, 1 → 5, hold; 0 → release). The held button and
// its start: DeviceRuntimeState::scratch[1] / hold_start_ms.
extern const FzConverter kFzLumiOppleOnOff;
extern const FzConverter kFzLumiOppleLevel;
extern const FzConverter kFzLumiOppleColor;     // stepColorTemp → buttons 5 / 6, single
extern const FzConverter kFzLumiOppleColor12;   // WXCJKG12LM: stepColorTemp → buttons 3 / 4, double
// One Opple button's actions, as lumi_action_multistate publishes them for the
// Opple remotes (actionLookup + {5 quintuple, 6 many}).
#define ZHC_LUMI_OPPLE_ACTIONS(n) \
    "button_" #n "_hold", "button_" #n "_release", "button_" #n "_single", "button_" #n "_double", \
    "button_" #n "_triple", "button_" #n "_quintuple", "button_" #n "_many"

// WXKG01LM-specific press/release state machine on `genOnOff`. Ports
// z2m's `lumi_action_WXKG01LM` but with a retroactive hold-detection
// (hold is published on release, not after 1 s of silence) — timer-
// based emission is a v2 feature. Covers all 7 exposed actions for
// the device: single / double / triple / quadruple / hold / release /
// many.
//
// Semantics:
//   - attr 0x8000 present (click count u8): 1..4 → single/double/triple/
//     quadruple, anything else → many.
//   - attr 0x0000 state=0: press. Stores `press_at_ms` in RuntimeStore.
//   - attr 0x0000 state=1: release. Duration = now - press_at_ms. If
//     duration >= 1000 → action=hold, else action=single. Always emits
//     a numeric `duration` alongside.
//
// z2m-source: zigbee-herdsman-converters/src/lib/lumi.ts
//             lumi_action_WXKG01LM.
bool fz_lumi_action_WXKG01LM(const DecodedMessage& msg,
                               const FzConverter& self,
                               const PreparedDefinition& def,
                               RuntimeContext& ctx,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiActionWXKG01LM;

// Decode a `msOccupancySensing` 0x0000 attribute report into an
// `occupancy` bool. Trivial Tier-1-style mapping but lives here
// because most Aqara PIR sensors share the same shape.
//
// z2m-source: zigbee-herdsman-converters/src/converters/fromZigbee.ts
//             occupancy.
bool fz_occupancy(const DecodedMessage& msg,
                   const FzConverter& self,
                   const PreparedDefinition& def,
                   RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzOccupancy;

// z2m lumi.fromZigbee.lumi_illuminance (RTCGQ11LM): msIlluminanceMeasurement
// → `illuminance` (raw lux) plus `occupancy` true.
bool fz_lumi_illuminance(const DecodedMessage& msg,
                         const FzConverter& self,
                         const PreparedDefinition& def,
                         RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiIlluminance;

// ── fz_lumi_specific + TagMap ──────────────────────────────────────
//
// Extends `fz_lumi_basic` to decode the richer Xiaomi / Aqara TLV tag
// set (energy/power on plugs, calibrated temperature/humidity on
// sensors, etc.). Tag semantics are not universal — tag 0x95 means
// energy on one device and a battery residue on another — so this
// converter resolves each tag via a per-device `LumiTagMap` carried
// in `PreparedDefinition::meta`.
//
// A device pulls this converter like so:
//
//   constexpr LumiTagEntry kZNCZ02LMTags[] = {
//       { 0x95, "energy", 1000 },   // energy kWh = raw / 1000
//       { 0x98, "power",  10 },     // power  W   = raw / 10
//   };
//   constexpr LumiTagMap kZNCZ02LMTagMap{
//       .entries = kZNCZ02LMTags,
//       .count   = sizeof(kZNCZ02LMTags) / sizeof(kZNCZ02LMTags[0]),
//   };
//   // PreparedDefinition::meta = &kZNCZ02LMTagMap;
//
// `divisor == 0` is treated as 1 (raw pass-through). Integer tags with
// a non-unit divisor are emitted as Float. Uint / Int / Bool inputs
// are all handled.

struct LumiTagEntry {
    std::uint16_t tag;        // MI-struct tag id
    const char*   key;        // output key to emit
    std::uint32_t divisor;    // 0 or 1 → integer pass-through
};

struct LumiTagMap {
    const LumiTagEntry* entries;
    std::uint8_t        count;
};

// Well-known tag ids — use these when building a device's map so the
// tag-value magic numbers don't drift across files. The outage count (tag 5,
// published as value - 1) is fz_lumi_basic's; a raw map entry would undo that.
constexpr std::uint16_t kLumiTagVoltage       = 0x01;  // u16 mV
constexpr std::uint16_t kLumiTagDeviceTemp    = 0x03;  // i8 °C
constexpr std::uint16_t kLumiTagState         = 0x64;  // varies (temp/state)
constexpr std::uint16_t kLumiTagHumidity      = 0x65;  // u16 %rh * 100
constexpr std::uint16_t kLumiTagPressure      = 0x66;  // u32 kPa * 100
constexpr std::uint16_t kLumiTagEnergy        = 0x95;  // float kWh
constexpr std::uint16_t kLumiTagPower         = 0x98;  // float W

bool fz_lumi_specific(const DecodedMessage& msg,
                       const FzConverter& self,
                       const PreparedDefinition& def,
                       RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiSpecific;

// ── fz_lumi_power + fz_lumi_electricity_meter ──────────────────────
//
// `fz_lumi_power` decodes `haElectricalMeasurement`:
//   attr 0x0505 rmsVoltage  → "voltage"  (V)
//   attr 0x0508 rmsCurrent  → "current"  (A)
//   attr 0x050B activePower → "power"    (W)
//
// `fz_lumi_electricity_meter` decodes `seMetering`:
//   attr 0x0000 currentSummDelivered → "energy" (kWh)
//
// Each raw value is divided by a per-device divisor carried in
// `FzConverter::user_config`:
//
//   struct LumiPowerCalibration     { u32 voltage_div, current_div, power_div; };
//   struct LumiMeterCalibration     { u32 energy_div; };
//
// Rationale: real scaling comes from the device's own attrs 0x0301
// (multiplier) / 0x0302 (divisor) on `haElectricalMeasurement`, but
// those only arrive after an interview-time read. Until the interview
// flow lands, the per-device calibration is hard-coded in the device's
// .cpp (ZNCZ02LM → power /10, energy /1000 — matches z2m). When the
// calibration is null the converter emits raw integers so the adapter
// can still see activity, just without a unit.

struct LumiPowerCalibration {
    std::uint32_t voltage_div;   // 0 → raw pass-through
    std::uint32_t current_div;
    std::uint32_t power_div;
};

struct LumiMeterCalibration {
    std::uint32_t energy_div;
};

bool fz_lumi_power(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition& def,
                    RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiPower;

bool fz_lumi_electricity_meter(const DecodedMessage& msg,
                                 const FzConverter& self,
                                 const PreparedDefinition& def,
                                 RuntimeContext& ctx,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiElectricityMeter;

// ── Remaining shared converters ────────────────────────────────────
//
// Thin Lumi-specific wrappers that show up across many device
// families. Each reads a single well-known attribute and maps to one
// canonical key. Per-device tweaks (endpoint label, action map) are
// threaded via `FzConverter::user_config`.

// `genOnOff` attr 0x0000 → "contact" = (onOff == 0): Aqara contact sensors
// report 1 when open and 0 when closed, and z2m emits `contact: true` when
// closed (lumi_contact: `contact: msg.data.onOff === 0`).
//
// z2m-source: lumi.ts `fz.lumi_contact`.
bool fz_lumi_contact(const DecodedMessage& msg,
                      const FzConverter& self,
                      const PreparedDefinition& def,
                      RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiContact;

// Endpoint-aware `fz_lumi_on_off`. For single-endpoint devices it
// emits `state`; for multi-button wall switches the
// `DeviceEndpointLabels*` in user_config maps the frame's
// `src_endpoint` to a full output key.
//
// `label` must be the *complete* emitted key (e.g. "state_left") so
// the dispatch pipeline can stash it in FixedPayload as a pointer —
// there is no runtime string concatenation.
struct DeviceEndpointLabel {
    std::uint8_t endpoint;
    const char*  label;
};
struct DeviceEndpointLabels {
    const DeviceEndpointLabel* entries;
    std::uint8_t               count;
};

bool fz_lumi_on_off(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition& def,
                     RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiOnOff;

// `genOnOff` attr 0x8000 u8 click-count → "action". Per-device map in
// user_config (LumiActionMap*); falls back to kDefaultLumiActionMap
// when null.
bool fz_lumi_action(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition& def,
                     RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiAction;

// `genBasic` attr 0xFF22 u8 → "operation_mode". Raw 0/1/2 mapped via
// an attached LumiActionMap (keys reused — format is the same).
bool fz_lumi_operation_mode_basic(const DecodedMessage& msg,
                                    const FzConverter& self,
                                    const PreparedDefinition& def,
                                    RuntimeContext& ctx,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiOperationModeBasic;

// z2m lumi_curtain_position: `genAnalogOutput` attr 0x0055 → "position" (0-100,
// as reported) and "state" (CLOSE at 0, else OPEN). ZNCLDJ12LM: an attribute
// report of 0 or 2 is a wrong value and dropped, and every attribute report is
// read back (lumiReadPositionOnReport("genAnalogOutput")).
bool fz_lumi_curtain_position(const DecodedMessage& msg,
                                const FzConverter& self,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiCurtainPosition;

// z2m lumi_curtain_position_tilt (and fz.cover_position_tilt with
// meta.coverInverted): closuresWindowCovering currentPositionLiftPercentage as
// reported → "position", "state" CLOSE at 0, else OPEN.
extern const FzConverter kFzLumiCoverLift;
// z2m lumi_curtain_status: genMultistateOutput presentValue → "motor_state"
// {0 closing, 1 opening, 2 stopped; 3 blocked on ZNJLBL01LM}, "running" (< 2);
// ZNJLBL01LM reads the position back once the motor stops
// (lumiReadPositionOnReport("genMultistateOutput")).
extern const FzConverter kFzLumiCurtainStatus;
inline constexpr const char* kLumiCoverStates[] = {"OPEN", "CLOSE", "STOP"};
// z2m lumi_curtain_position_state, by cluster:
//   kTzLumiCurtainState / Position   genAnalogOutput presentValue (single float);
//                                    state OPEN / ON 100, CLOSE / OFF 0
//   kTzLumiCurtainStop               STOP as closuresWindowCovering stop, then
//                                    the position read back (genAnalogOutput)
//   kTzLumiCurtainStopNoRead         the same without the read (ZNCLDJ11LM, ZNCLBL01LM)
//   kTzLumiCurtainStopMultistate     STOP as genMultistateOutput presentValue 2 +
//                                    the read (ZNJLBL01LM, ZNCLDJ14LM)
//   kTzLumiCurtainLiftState / Position  goToLiftPercentage (ZNCLBL01LM)
// A definition lists its STOP converter before the state one.
extern const TzConverter kTzLumiCurtainState;
extern const TzConverter kTzLumiCurtainPosition;
extern const TzConverter kTzLumiCurtainStop;
extern const TzConverter kTzLumiCurtainStopNoRead;
extern const TzConverter kTzLumiCurtainStopMultistate;
extern const TzConverter kTzLumiCurtainLiftState;
extern const TzConverter kTzLumiCurtainLiftPosition;
// curtainHandOpen 0x0401 (bool, inverted: 0 = hand open on) and curtainReverse 0x0400.
extern const TzConverter kTzLumiCurtainHandOpen;
extern const TzConverter kTzLumiCurtainReverse;
// lumi_curtain_limits_calibration: 0x0407 u8 {start 1, end 2, reset 0}, write only.
extern const TzConverter kTzLumiCurtainLimitsCalibration;
inline constexpr const char* kLumiLimitsCalibrationValues[] = {"start", "end", "reset"};

// The lumiCurtain* extends (ZNCLDJ01LM, C200), settings: curtain_speed 0x043B (u8 %),
// manual_open_close 0x0401 (bool), adaptive_pulling_speed 0x0442 (u8 0 / 1),
// manual_stop 0x043A (bool), identify_beep 0x0404 {short 0, 1_sec 1, 2_sec 2}.
// kFzLumiCurtainStates reads them back and the read-only ones: status 0x0421
// {closing 0, opening 1, stopped 2, blocked 3}, last_manual_operation 0x0425 {open 1,
// close 2, stop 3}, curtain_position 0x041F, traverse_time 0x0403, calibration_status
// 0x0426 {not_calibrated 0, half_calibrated 1, fully_calibrated 2}, calibrated 0x0402.
// lumiCurtainReverse: closuresWindowCovering windowCoveringMode (0x0017) = 1 ↔
// reverse_direction.
extern const TzConverter kTzLumiCurtainSpeed;
extern const TzConverter kTzLumiCurtainManualOpenClose;
extern const TzConverter kTzLumiCurtainAdaptivePullingSpeed;
extern const TzConverter kTzLumiCurtainManualStop;
extern const TzConverter kTzLumiCurtainIdentifyBeep;
extern const FzConverter kFzLumiCurtainStates;
extern const FzConverter kFzLumiCurtainModeReverse;
extern const TzConverter kTzLumiCurtainModeReverse;
inline constexpr const char* kLumiCurtainStatusValues[] = {"closing", "opening", "stopped", "blocked"};
inline constexpr const char* kLumiCurtainLastManualValues[] = {"open", "close", "stop"};
inline constexpr const char* kLumiCurtainCalibrationValues[] = {"not_calibrated", "half_calibrated", "fully_calibrated"};
inline constexpr const char* kLumiCurtainIdentifyBeepValues[] = {"short", "1_sec", "2_sec"};
#define ZHC_LUMI_CURTAIN_EXTEND_EXPOSES                                                                          \
    {"curtain_speed", ExposeType::Numeric, Access::StateSet, "%", "Speed of curtain movement", nullptr, 0,        \
     ExposeCategory::Config, 1, 100},                                                                             \
    {"manual_open_close", ExposeType::Binary, Access::StateSet, nullptr,                                          \
     "Gently pull to open/close the curtain automatically", nullptr, 0, ExposeCategory::Config},                  \
    {"adaptive_pulling_speed", ExposeType::Binary, Access::StateSet, nullptr,                                     \
     "The faster/slower the curtain is pulled manually, the faster/slower the curtain will move", nullptr, 0,     \
     ExposeCategory::Config},                                                                                     \
    {"manual_stop", ExposeType::Binary, Access::StateSet, nullptr,                                                \
     "Manually pulling the curtain during operation stops the motor", nullptr, 0, ExposeCategory::Config},        \
    {"reverse_direction", ExposeType::Binary, Access::StateSet, nullptr, "Whether the curtain direction is inverted", \
     nullptr, 0, ExposeCategory::Config},                                                                         \
    {"status", ExposeType::Enum, Access::State, nullptr, "Current status of the curtain",                         \
     ::zhc::lumi::kLumiCurtainStatusValues, std::size(::zhc::lumi::kLumiCurtainStatusValues),                     \
     ExposeCategory::Diagnostic},                                                                                 \
    {"last_manual_operation", ExposeType::Enum, Access::State, nullptr, "Last triggered manual operation",        \
     ::zhc::lumi::kLumiCurtainLastManualValues, std::size(::zhc::lumi::kLumiCurtainLastManualValues),             \
     ExposeCategory::Diagnostic},                                                                                 \
    {"curtain_position", ExposeType::Numeric, Access::State, "%", "Current position of the curtain", nullptr, 0,  \
     ExposeCategory::Diagnostic, 1, 100},                                                                         \
    {"traverse_time", ExposeType::Numeric, Access::State, "sec", "Time in seconds to get from one end to another", \
     nullptr, 0, ExposeCategory::Diagnostic},                                                                     \
    {"calibration_status", ExposeType::Enum, Access::State, nullptr, "Calibration status of the curtain",         \
     ::zhc::lumi::kLumiCurtainCalibrationValues, std::size(::zhc::lumi::kLumiCurtainCalibrationValues),           \
     ExposeCategory::Diagnostic},                                                                                 \
    {"calibrated", ExposeType::Binary, Access::State, nullptr, "Indicates if this device is calibrated", nullptr, \
     0, ExposeCategory::Diagnostic},                                                                              \
    {"identify_beep", ExposeType::Enum, Access::StateSet, nullptr, "Device will beep for chosen time duration",   \
     ::zhc::lumi::kLumiCurtainIdentifyBeepValues, std::size(::zhc::lumi::kLumiCurtainIdentifyBeepValues),         \
     ExposeCategory::Config}

// z2m lumi_door_lock_report (closuresDoorLock), per model:
//   ZNMS11LM            0xFF10 / 0xFF11 as numbers (their unpadded hex digits),
//                       0xFF01 MI tag 1: action, action_user, action_repeat
//   ZNMS12LM, ZNMS13LM  0xFFF6 lock status string → action, state, reverse
//                       (LOCK / UNLOCK); 0xFF10 / 0xFF11 / 0xFF01 / 0xFFF2 strings
//                       → action (+ action_user / action_repeat)
bool fz_lumi_door_lock_report(const DecodedMessage& msg,
                                const FzConverter& self,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzLumiDoorLockReport;
inline constexpr const char* kLumiLockActions[] = {
    "finger_not_match", "password_not_match", "reverse_lock", "reverse_lock_cancel", "locked", "lock_opened",
    "finger_add", "finger_delete", "password_add", "password_delete", "lock_opened_inside", "lock_opened_outside",
    "ring_bell", "change_language_to", "finger_open", "password_open", "door_closed"};

// ── Shared attribute-reporting templates ───────────────────────────
//
// Aqara mains-powered switches / plugs need attribute reporting set up
// at join so genOnOff.onOff (and metering, where supported) push to the
// coordinator without polling. z2m does this in each SKU's
// `configure(device, coordinatorEndpoint)` via `reporting.bind(...)` +
// `reporting.onOff(endpoint)` etc. The ZHC equivalent is a
// `ReportingSpec[]` on `PreparedDefinition.reports`, walked by
// `run_configure` alongside `.bindings` (see ZNCZ15LM precedent).
//
// Field order: { endpoint, cluster_id, attr_id, attr_type, min_s,
//                max_s, reportable_change, manufacturer_code }
// attr_type byte: 0x10=bool, 0x29=s16, 0x25=u48.
//
// Values mirror z2m lib/reporting.ts defaults exactly:
//   reporting.onOff   → payload("onOff", 0, HOUR, 0)
//                       → genOnOff 0x0006 / onOff 0x0000, min 0, max 3600, rc 0
//   reporting.deviceTemperature
//                     → payload("currentTemperature", 300, HOUR, 1)
//                       → genDeviceTempCfg 0x0002 / 0x0000, min 300, max 3600, rc 1
//   reporting.currentSummDelivered
//                     → payload("currentSummDelivered", 5, HOUR, 257)
//                       → seMetering 0x0702 / 0x0000, min 5, max 3600, rc 257

// onOff-only reporting (Aqara relays/plugs that only push state):
// z2m `reporting.bind(genOnOff)` + `reporting.onOff(endpoint)`.
// Used by SSM-U02, ZNCZ02LM (single-relay variants that z2m configures
// with bare onOff reporting).
extern const ReportingSpec kReportsLumiOnOff[];
inline constexpr std::uint8_t kReportsLumiOnOffCount = 1;

// onOff + device-temperature reporting:
// z2m `reporting.bind(genOnOff, genDeviceTempCfg)` +
// `reporting.onOff(endpoint)` + `reporting.deviceTemperature(endpoint)`.
// Used by SSM-U01 (lumi.switch.n0acn2 — neutral 1-ch module that
// reports its internal temperature).
extern const ReportingSpec kReportsLumiOnOffDevTemp[];
inline constexpr std::uint8_t kReportsLumiOnOffDevTempCount = 2;

// onOff + cumulative-energy reporting:
// z2m `reporting.bind(genOnOff)` + `reporting.onOff(endpoint)`, plus a
// metering branch `reporting.bind(seMetering)` +
// `reporting.readMeteringMultiplierDivisor` +
// `reporting.currentSummDelivered(endpoint, {change: 0})`.
// NOTE z2m SP-EUC01 deliberately does NOT configureReporting V/I/P
// (rmsVoltage/rmsCurrent/activePower) — "Voltage and current are not
// supported" per the upstream comments — so this template carries only
// onOff + currentSummDelivered. The metering reportable_change mirrors
// reporting.currentSummDelivered's default of 257 (z2m's `{change: 0}`
// override is honoured by some firmwares but the safe portable value is
// the library default, matching the ZNCZ15LM precedent's rc=1 family).
// Used by SP-EUC01 (lumi.plug.maeu01/maeu03).
extern const ReportingSpec kReportsLumiOnOffEnergy[];
inline constexpr std::uint8_t kReportsLumiOnOffEnergyCount = 2;

}  // namespace zhc::lumi
