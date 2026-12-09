// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Shelly Gen4 — S4SW-0A1X1EUL (1L Gen4, model "1L"), S4SN-0A24X (I4 Gen4, model "I4"),
// S4DM-0010WW (Dimmer 0/1-10V Gen4, fingerprint "Dimmer 0-1/10" / Shelly), S4EM-002CXCEU (EM Gen4,
// fingerprint "EM" / Shelly).
// Switch inputs (S4SW, S4SN; shellyDeviceEndpoints {sw1: 2, sw2: 3} / {sw1 … sw4: 1 … 4}):
//   fzLocal.switch_inputs_events: genOnOff on / off / toggle from input N -> action input_N_on|off|toggle;
//   fzLocal.switch_inputs_scene_events: genScenes recall, scene 1 single / 2 double / 3 triple / 4 hold /
//   5 toggle / 11 hold -> input_N_<event>; fzLocal.switch_input_type: genOnOffSwitchCfg switchType
//   (toggle 0 / momentary 1) -> switch_type_swN; fzLocal.momentary_toggle_binding: switchActions 2 -> ON else
//   OFF -> momentary_toggle_binding_swN, written as switchActions 2 / 0 on the input's endpoint.
//   Configure as z2m: genOnOff + genScenes bound on the input endpoints (skipped when absent), switchActions
//   (S4SW) / switchType + switchActions (S4SN) read; S4SW adds m.onOff (state on endpoint 1, bind + onOff
//   {0, MAX, 1} on every endpoint with genOnOff).
// S4DM-0010WW: m.light (state, brightness, effect, power_on_behavior on endpoint 1, published under the names
//   z2m exposes), m.electricityMeter (power / voltage / current / energy, bare: multiEndpointSkip), and the
//   command actions of endpoints 2–4 (on/off/toggle_2…4, open/close/stop_4, brightness_*_4) with their output
//   binds.
// S4EM-002CXCEU: state_1 (relay on endpoint 1) and two meter channels on endpoints 2 / 3 (power, voltage,
//   current, ac_frequency, energy, produced_energy, suffixed _2 / _3).
// switch_type writes go through the Shelly RPC Input.SetConfig (chunked JSON on endpoint 239, APS profile 0xC001:
//   TzConverter::profile_id, W6-H; the firmware refuses a ZCL write). Deferred, with the reason: the Wi-Fi setup
//   cluster; the switchType pre-read z2m does before a momentary_toggle_binding write (the hub writes without reading;
//   the device keeps its own rule); identify.
// z2m-source: shelly.ts #S4SW-0A1X1EUL #S4SN-0A24X #S4DM-0010WW #S4EM-002CXCEU
#include <algorithm>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/shelly/_gen4_inputs.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::shelly {
namespace {
namespace g = ::zhc::generic;

// shellyInputNumber: N of the endpoint's "swN" label, 0 when the endpoint has none.
unsigned input_number(const PreparedDefinition& def, std::uint8_t ep) {
    for (std::uint8_t i = 0; def.endpoint_map && i < def.endpoint_map_count; ++i) {
        const EndpointLabel& l = def.endpoint_map[i];
        if (l.endpoint == ep && l.label && l.label[0] == 's' && l.label[1] == 'w' && l.label[2] >= '1' &&
            l.label[2] <= '9')
            return static_cast<unsigned>(l.label[2] - '0');
    }
    return 0;
}
bool put_input_action(RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, unsigned n, const char* ev) {
    char buf[24];
    const int w = std::snprintf(buf, sizeof(buf), "input_%u_%s", n, ev);
    const char* s = w > 0 ? ctx.alloc_str(buf, static_cast<std::size_t>(w)) : nullptr;
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put("action", v);
}
bool fz_switch_inputs_events(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def,
                             RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const unsigned n = input_number(def, msg.src_endpoint);
    if (!n) return false;
    const char* ev = msg.command_id == 0x00 ? "off" : msg.command_id == 0x01 ? "on" : msg.command_id == 0x02 ? "toggle"
                                                                                                          : nullptr;
    return ev && put_input_action(ctx, out, n, ev);
}
bool fz_switch_inputs_scene_events(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def,
                                   RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const unsigned n = input_number(def, msg.src_endpoint);
    if (!n || msg.raw_body.size() < 3) return false;   // group u16, scene u8
    const char* ev = nullptr;
    switch (msg.raw_body[2]) {
        case 1: ev = "single"; break;
        case 2: ev = "double"; break;
        case 3: ev = "triple"; break;
        case 4: case 11: ev = "hold"; break;
        case 5: ev = "toggle"; break;
        default: return false;
    }
    return put_input_action(ctx, out, n, ev);
}
constexpr FzConverter command_fz(const char* cluster, std::uint8_t cmd, FromZigbeeFn fn) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster, .type_mask = type_bit(MessageType::Command),
        .command_id = cmd, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer,
        .fn = { .zcl_fn = fn }, .user_config = nullptr };
}
constexpr FzConverter kFzInputOff = command_fz("genOnOff", 0x00, fz_switch_inputs_events);
constexpr FzConverter kFzInputOn = command_fz("genOnOff", 0x01, fz_switch_inputs_events);
constexpr FzConverter kFzInputToggle = command_fz("genOnOff", 0x02, fz_switch_inputs_events);
constexpr FzConverter kFzInputScene = command_fz("genScenes", 0x05, fz_switch_inputs_scene_events);

// genOnOffSwitchCfg: switchType -> switch_type, switchActions -> momentary_toggle_binding (Bool, 2 = ON).
bool fz_momentary_toggle_binding(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                 RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("16");   // switchActions 0x0010
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Bool; o.b = v->u == 2;
    return out.put("momentary_toggle_binding", o);
}
constexpr FzConverter kFzMomentaryToggleBinding{
    .family = FrameFamily::Zcl, .cluster = "genOnOffSwitchCfg",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_momentary_toggle_binding }, .user_config = nullptr };
constexpr g::ZclWriteLookup kSwitchTypes[] = { {"toggle", 0}, {"momentary", 1} };
constexpr g::ZclAttrRow kSwitchTypeRows[] = {
    {0x0000, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])} };
constexpr g::ZclAttrMap kSwitchTypeMap{ kSwitchTypeRows, sizeof(kSwitchTypeRows) / sizeof(kSwitchTypeRows[0]) };
constexpr FzConverter kFzSwitchType = g::zcl_attr_fz("genOnOffSwitchCfg", &kSwitchTypeMap);
constexpr g::ZclWriteLookup kBindingValues[] = { {"ON", 2}, {"OFF", 0}, {"true", 2}, {"false", 0} };
constexpr g::ZclWriteSpec kBindingSpec{ "momentary_toggle_binding", 0x0010, 0x30, 0, kBindingValues,
                                        sizeof(kBindingValues) / sizeof(kBindingValues[0]) };
constexpr TzConverter kTzMomentaryToggleBinding = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kBindingSpec);

constexpr std::uint8_t kReadSwitchActions[] = { 0x10, 0x00 };
constexpr std::uint8_t kReadSwitchTypeActions[] = { 0x00, 0x00, 0x10, 0x00 };
constexpr const char* kSwitchTypeValues[] = { "toggle", "momentary" };

#define SHELLY_INPUT_EXPOSES(sw)                                                                            \
    {"switch_type_" sw, ExposeType::Enum, Access::StateSet, nullptr, "Switch input type", kSwitchTypeValues,     \
     sizeof(kSwitchTypeValues) / sizeof(kSwitchTypeValues[0]), ExposeCategory::Config},                      \
    {"momentary_toggle_binding_" sw, ExposeType::Binary, Access::StateSet, nullptr,                            \
     "Enable or disable toggle commands for a direct group binding with a momentary input", nullptr, 0,       \
     ExposeCategory::Config}
#define SHELLY_INPUT_ACTIONS(n)                                                                              \
    "input_" #n "_on", "input_" #n "_off", "input_" #n "_toggle", "input_" #n "_single", "input_" #n "_double", \
    "input_" #n "_triple", "input_" #n "_hold"

}  // namespace

namespace {
// ── Shelly RPC over Zigbee (z2m shellyRpcSend, W6-H) ─────────────────
// One RPC = JSON {"id":1,"method":M,"params":{"id":N,"config":{F:W}}} written to shellyRPCCluster 0xFC01 (Shelly
// manufacturer code 0x1490, disable default response) on endpoint 239 with APS profile 0xC001: first txCtl (UINT32
// 0x0001 = the JSON's length), then the JSON in 40-character CHAR_STR chunks on data 0x0000. The main frame is
// txCtl, the chunks are the extra frames after it (at most three: a JSON up to 120 characters). N is the input /
// socket number of the endpoint the key names ("swN" / "N" label) minus one.
struct RpcWord { const char* in; const char* out; };
struct ShellyRpc {
    const char*    method;
    const char*    field;
    const RpcWord* words;
    std::uint8_t   word_count;
    bool           any_case;        // getFromLookup: the word, its lower or upper case
    bool           needs_endpoint;  // z2m assertString(meta.endpoint_name): no socket, no write
};
constexpr std::uint16_t kShellyMfr = 0x1490;
constexpr std::size_t   kRpcChunk = 40;
// tzLocal.switch_input_type: Input.SetConfig {id: swN - 1 (0 without a name), config: {type}}.
constexpr RpcWord kInputTypes[] = { {"toggle", "switch"}, {"momentary", "button"} };
constexpr ShellyRpc kRpcInputType{ "Input.SetConfig", "type", kInputTypes, 2, true, false };
// PowerstripPowerOnBehavior: Switch.SetConfig {id: N - 1, config: {initial_state}}, previous -> restore_last. z2m
// passes any other text through; here only the expose's four words go into the JSON.
constexpr RpcWord kInitialStates[] = { {"off", "off"}, {"on", "on"}, {"previous", "restore_last"},
                                       {"match_input", "match_input"} };
constexpr ShellyRpc kRpcInitialState{ "Switch.SetConfig", "initial_state", kInitialStates, 4, false, true };

int rpc_switch_id(const PreparedDefinition& def, std::uint8_t ep) {
    for (std::uint8_t i = 0; ep && def.endpoint_map && i < def.endpoint_map_count; ++i) {
        const EndpointLabel& l = def.endpoint_map[i];
        if (l.endpoint != ep || !l.label) continue;
        const char* p = (l.label[0] == 's' && l.label[1] == 'w') ? l.label + 2 : l.label;
        if (*p < '1' || *p > '9' || p[1]) return -1;
        return *p - '1';
    }
    return -1;
}
bool rpc_word_is(const char* in, const char* want, bool any_case) {
    if (!any_case) return std::strcmp(in, want) == 0;
    std::size_t i = 0;
    for (; in[i] && want[i]; ++i) {
        const char c = (in[i] >= 'A' && in[i] <= 'Z') ? static_cast<char>(in[i] + 32) : in[i];
        if (c != want[i]) return false;
    }
    return !in[i] && !want[i];
}
bool tz_shelly_rpc(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* rpc = static_cast<const ShellyRpc*>(self.user_config);
    if (!rpc || v.type != ValueType::StringRef || !v.str) return false;
    const char* word = nullptr;
    for (std::uint8_t i = 0; i < rpc->word_count && !word; ++i)
        if (rpc_word_is(v.str, rpc->words[i].in, rpc->any_case)) word = rpc->words[i].out;
    if (!word) return false;
    int id = rpc_switch_id(def, ctx.tz_endpoint);
    if (id < 0) {
        if (rpc->needs_endpoint) return false;
        id = 0;   // z2m: meta.endpoint_name ?? "1"
    }
    char json[128];
    const int len = std::snprintf(json, sizeof json, "{\"id\":1,\"method\":\"%s\",\"params\":{\"id\":%d,\"config\":{\"%s\":\"%s\"}}}",
                                  rpc->method, id, rpc->field, word);
    if (len <= 0 || static_cast<std::size_t>(len) >= sizeof json) return false;
    const std::size_t chunks = (static_cast<std::size_t>(len) + kRpcChunk - 1) / kRpcChunk;
    if (chunks >= kTzMaxFrames) return false;
    const std::uint8_t hdr[] = { 0x14, std::uint8_t(kShellyMfr & 0xFF), std::uint8_t(kShellyMfr >> 8), 0x00, 0x02 };
    if (ctx.tz_frame == 0) {   // txCtl
        if (out.size() < sizeof hdr + 7) return false;
        std::memcpy(out.data(), hdr, sizeof hdr);
        const std::uint8_t body[] = { 0x01, 0x00, 0x23, std::uint8_t(len), std::uint8_t(len >> 8), 0x00, 0x00 };
        std::memcpy(out.data() + sizeof hdr, body, sizeof body);
        n = sizeof hdr + sizeof body;
        ctx.tz_frames_after = static_cast<std::uint8_t>(chunks);
        return true;
    }
    if (ctx.tz_frame > chunks) return false;
    const std::size_t off = (ctx.tz_frame - 1u) * kRpcChunk;
    const std::size_t clen = std::min(kRpcChunk, static_cast<std::size_t>(len) - off);
    if (out.size() < sizeof hdr + 4 + clen) return false;
    std::memcpy(out.data(), hdr, sizeof hdr);
    out[5] = 0x00; out[6] = 0x00; out[7] = 0x42; out[8] = static_cast<std::uint8_t>(clen);
    std::memcpy(out.data() + 9, json + off, clen);
    n = 9 + clen;
    return true;
}
constexpr TzConverter shelly_rpc_tz(const char* key, const ShellyRpc* rpc) {
    return TzConverter{ .key = key, .cluster = "shellyRPCCluster", .cluster_id = 0xFC01, .command_id = 0x02,
                        .fn = tz_shelly_rpc, .user_config = rpc, .endpoint = 239, .profile_id = 0xC001 };
}
constexpr TzConverter kTzSwitchType = shelly_rpc_tz("switch_type", &kRpcInputType);
}  // namespace

// Shared with the Mini Gen4 definitions (_gen4_inputs.hpp).
constinit const FzConverter kFzShellyInputOn = kFzInputOn;
constinit const FzConverter kFzShellyInputOff = kFzInputOff;
constinit const FzConverter kFzShellyInputToggle = kFzInputToggle;
constinit const FzConverter kFzShellyInputScene = kFzInputScene;
constinit const FzConverter kFzShellySwitchType = kFzSwitchType;
constinit const TzConverter kTzShellySwitchType = kTzSwitchType;
constinit const TzConverter kTzShellyPowerOnBehavior = shelly_rpc_tz("power_on_behavior", &kRpcInitialState);

namespace {

// ── S4SW-0A1X1EUL ("1L") ────────────────────────────────────────────
constexpr const char* kModels_1L[] = { "1L" };
constexpr const char* kActions_1L[] = { SHELLY_INPUT_ACTIONS(1), SHELLY_INPUT_ACTIONS(2) };
constexpr Expose kExp_1L[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_1L,
     sizeof(kActions_1L) / sizeof(kActions_1L[0])},
    SHELLY_INPUT_EXPOSES("sw1"), SHELLY_INPUT_EXPOSES("sw2"),
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
};
const FzConverter* const kFz_1L[] = {
    &g::kFzOnOff, &kFzInputOn, &kFzInputOff, &kFzInputToggle, &kFzInputScene, &kFzMomentaryToggleBinding,
    &kFzSwitchType };
const TzConverter* const kTz_1L[] = { &g::kTzOnOff, &kTzMomentaryToggleBinding, &kTzSwitchType };
constexpr ::zhc::EndpointLabel kEp_1L[] = { {"sw1", 2}, {"sw2", 3} };
constexpr BindingSpec kBind_1L[] = { {0, 0x0006}, {2, 0x0006}, {2, 0x0005}, {3, 0x0006}, {3, 0x0005} };
static constexpr const auto& kRep_1L = ::zhc::shared_tables::kTbl_ReportingSpec_82a67028f1c3;
constexpr ConfigStep kSteps_1L[] = {
    {ConfigStepOp::Read, 0, 0x0007, 0, kStepFlagEveryEndpoint, kReadSwitchActions, sizeof(kReadSwitchActions), 0, 0} };

// ── S4SN-0A24X ("I4") ───────────────────────────────────────────────
constexpr const char* kModels_I4[] = { "I4" };
constexpr const char* kActions_I4[] = {
    SHELLY_INPUT_ACTIONS(1), SHELLY_INPUT_ACTIONS(2), SHELLY_INPUT_ACTIONS(3), SHELLY_INPUT_ACTIONS(4) };
constexpr Expose kExp_I4[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_I4,
     sizeof(kActions_I4) / sizeof(kActions_I4[0])},
    SHELLY_INPUT_EXPOSES("sw1"), SHELLY_INPUT_EXPOSES("sw2"), SHELLY_INPUT_EXPOSES("sw3"), SHELLY_INPUT_EXPOSES("sw4"),
};
const FzConverter* const kFz_I4[] = {
    &kFzInputOn, &kFzInputOff, &kFzInputToggle, &kFzInputScene, &kFzMomentaryToggleBinding, &kFzSwitchType };
const TzConverter* const kTz_I4[] = { &kTzMomentaryToggleBinding, &kTzSwitchType };
constexpr ::zhc::EndpointLabel kEp_I4[] = { {"sw1", 1}, {"sw2", 2}, {"sw3", 3}, {"sw4", 4} };
constexpr BindingSpec kBind_I4[] = {
    {1, 0x0006}, {1, 0x0005}, {2, 0x0006}, {2, 0x0005}, {3, 0x0006}, {3, 0x0005}, {4, 0x0006}, {4, 0x0005} };
constexpr ConfigStep kSteps_I4[] = {
    {ConfigStepOp::Read, 0, 0x0007, 0, kStepFlagEveryEndpoint, kReadSwitchTypeActions, sizeof(kReadSwitchTypeActions),
     0, 0} };
#undef SHELLY_INPUT_EXPOSES
#undef SHELLY_INPUT_ACTIONS

// ── S4DM-0010WW ─────────────────────────────────────────────────────
constexpr const char* kActions_S4DM[] = {
    ZHC_ACTIONS_ON_OFF("2"), ZHC_ACTIONS_ON_OFF("3"), ZHC_ACTIONS_ON_OFF("4"), ZHC_ACTIONS_WINDOW_COVERING("4"),
    ZHC_ACTIONS_LEVEL_CTRL("4") };
constexpr Expose kExp_S4DM[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0,
     ExposeCategory::State, 0, 254, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     g::kIdentifyEffectValues, sizeof(g::kIdentifyEffectValues) / sizeof(g::kIdentifyEffectValues[0])},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss",
     g::kPowerOnBehaviorValues, sizeof(g::kPowerOnBehaviorValues) / sizeof(g::kPowerOnBehaviorValues[0]),
     ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_S4DM,
     sizeof(kActions_S4DM) / sizeof(kActions_S4DM[0])},
};
const FzConverter* const kFz_S4DM[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzPowerOnBehavior1, &g::kFzElectricalMeasurement, &g::kFzMetering,
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_WINDOW_COVERING, ZHC_FZ_COMMANDS_LEVEL_CTRL };
const TzConverter* const kTz_S4DM[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzEffect, &g::kTzPowerOnBehavior1, &g::kTzBrightnessMove,
    &g::kTzBrightnessStep };
constexpr ::zhc::EndpointLabel kEp_S4DM[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"239", 239} };
// Published under the names z2m exposes (the light on endpoint 1; multiEndpointSkip for the meter).
constexpr const char* kSkip_S4DM[] = { "state", "brightness", "power_on_behavior", "power", "current", "voltage", "energy" };
constexpr BindingSpec kBind_S4DM[] = {
    {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {4, 0x0102}, {4, 0x0008}, ZHC_METER_BIND };
static constexpr const auto& kRep_S4DM = ::zhc::shared_tables::kTbl_ReportingSpec_759ab596c7a2;
static constexpr const auto& kSteps_S4DM = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
constexpr FingerprintPair kFp_S4DM[] = { {"Dimmer 0-1/10", "Shelly"} };

// ── S4EM-002CXCEU ───────────────────────────────────────────────────
#define S4EM_CHANNEL(n)                                                                                    \
    {"power_" n, ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},       \
    {"voltage_" n, ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0}, \
    {"ac_frequency_" n, ExposeType::Numeric, Access::State, "Hz", "Measured electrical AC frequency", nullptr, 0}, \
    {"current_" n, ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0}, \
    {"energy_" n, ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},          \
    {"produced_energy_" n, ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy", nullptr, 0}
constexpr Expose kExp_S4EM[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    S4EM_CHANNEL("2"), S4EM_CHANNEL("3"),
};
#undef S4EM_CHANNEL
const FzConverter* const kFz_S4EM[] = { &g::kFzOnOff, &g::kFzElectricalMeasurement, &g::kFzMetering };
const TzConverter* const kTz_S4EM[] = { &g::kTzOnOff };
static constexpr const auto& kEp_S4EM = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
static constexpr const auto& kBind_S4EM = ::zhc::shared_tables::kTbl_BindingSpec_b312bc6b9a0b;
constexpr ReportingSpec kRep_S4EM[] = {
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),   // activePower 5 W
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),     // rmsCurrent 0.05 A
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0300, 0x21, 10, 65000, 1000),   // acFrequency 1 Hz
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),   // rmsVoltage 5 V
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),    // currentSummDelivered 0.1 kWh
    ZHC_METER_REPORT_SCALED(0x0702, 0x0001, 0x25, 10, 65000, 100),    // currentSummReceived 0.1 kWh
};
constexpr ConfigStep kSteps_S4EM[] = {
    ZHC_METER_READ(0x0B04, g::kReadAcPowerScale), ZHC_METER_READ(0x0B04, g::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, g::kReadAcFrequencyScale), ZHC_METER_READ(0x0B04, g::kReadAcVoltageScale),
    ZHC_METER_READ(0x0702, g::kReadMeteringScale) };
constexpr FingerprintPair kFp_S4EM[] = { {"EM", "Shelly"} };

}  // namespace

extern const PreparedDefinition kDef_S4SW_0A1X1EUL{
    .zigbee_models=kModels_1L, .zigbee_models_count=sizeof(kModels_1L)/sizeof(kModels_1L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S4SW-0A1X1EUL", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_1L, .exposes_count=sizeof(kExp_1L)/sizeof(kExp_1L[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_1L, .from_zigbee_count=sizeof(kFz_1L)/sizeof(kFz_1L[0]),
    .to_zigbee=kTz_1L, .to_zigbee_count=sizeof(kTz_1L)/sizeof(kTz_1L[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_1L, .bindings_count=sizeof(kBind_1L)/sizeof(kBind_1L[0]),
    .bindings_optional_count=4,   // the input endpoints: z2m skips an absent one
    .reports=kRep_1L, .reports_count=sizeof(kRep_1L)/sizeof(kRep_1L[0]),
    .config_steps=kSteps_1L, .config_steps_count=sizeof(kSteps_1L)/sizeof(kSteps_1L[0]),
    .endpoint_map=kEp_1L, .endpoint_map_count=sizeof(kEp_1L)/sizeof(kEp_1L[0]),
};

extern const PreparedDefinition kDef_S4SN_0A24X{
    .zigbee_models=kModels_I4, .zigbee_models_count=sizeof(kModels_I4)/sizeof(kModels_I4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S4SN-0A24X", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_I4, .exposes_count=sizeof(kExp_I4)/sizeof(kExp_I4[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_I4, .from_zigbee_count=sizeof(kFz_I4)/sizeof(kFz_I4[0]),
    .to_zigbee=kTz_I4, .to_zigbee_count=sizeof(kTz_I4)/sizeof(kTz_I4[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_I4, .bindings_count=sizeof(kBind_I4)/sizeof(kBind_I4[0]),
    .bindings_optional_count=sizeof(kBind_I4)/sizeof(kBind_I4[0]),   // every input endpoint: skipped when absent
    .config_steps=kSteps_I4, .config_steps_count=sizeof(kSteps_I4)/sizeof(kSteps_I4[0]),
    .endpoint_map=kEp_I4, .endpoint_map_count=sizeof(kEp_I4)/sizeof(kEp_I4[0]),
};

extern const PreparedDefinition kDef_S4DM_0010WW{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S4DM-0010WW", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_S4DM, .exposes_count=sizeof(kExp_S4DM)/sizeof(kExp_S4DM[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_S4DM, .from_zigbee_count=sizeof(kFz_S4DM)/sizeof(kFz_S4DM[0]),
    .to_zigbee=kTz_S4DM, .to_zigbee_count=sizeof(kTz_S4DM)/sizeof(kTz_S4DM[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_S4DM, .bindings_count=sizeof(kBind_S4DM)/sizeof(kBind_S4DM[0]),
    .bindings_optional_count=sizeof(kBind_S4DM)/sizeof(kBind_S4DM[0]),   // output binds per named endpoint + meter
    .reports=kRep_S4DM, .reports_count=sizeof(kRep_S4DM)/sizeof(kRep_S4DM[0]),
    .config_steps=kSteps_S4DM, .config_steps_count=sizeof(kSteps_S4DM)/sizeof(kSteps_S4DM[0]),
    .endpoint_map=kEp_S4DM, .endpoint_map_count=sizeof(kEp_S4DM)/sizeof(kEp_S4DM[0]),
    .endpoint_skip_keys=kSkip_S4DM, .endpoint_skip_keys_count=sizeof(kSkip_S4DM)/sizeof(kSkip_S4DM[0]),
    .endpoint_action_value_suffix=true,
    .default_endpoint=1,
    .fingerprints=kFp_S4DM, .fingerprints_count=sizeof(kFp_S4DM)/sizeof(kFp_S4DM[0]),
};

extern const PreparedDefinition kDef_S4EM_002CXCEU{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S4EM-002CXCEU", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_S4EM, .exposes_count=sizeof(kExp_S4EM)/sizeof(kExp_S4EM[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_S4EM, .from_zigbee_count=sizeof(kFz_S4EM)/sizeof(kFz_S4EM[0]),
    .to_zigbee=kTz_S4EM, .to_zigbee_count=sizeof(kTz_S4EM)/sizeof(kTz_S4EM[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_S4EM, .bindings_count=sizeof(kBind_S4EM)/sizeof(kBind_S4EM[0]),
    .bindings_optional_count=2,   // the meter rows
    .reports=kRep_S4EM, .reports_count=sizeof(kRep_S4EM)/sizeof(kRep_S4EM[0]),
    .config_steps=kSteps_S4EM, .config_steps_count=sizeof(kSteps_S4EM)/sizeof(kSteps_S4EM[0]),
    .endpoint_map=kEp_S4EM, .endpoint_map_count=sizeof(kEp_S4EM)/sizeof(kEp_S4EM[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
    .fingerprints=kFp_S4EM, .fingerprints_count=sizeof(kFp_S4EM)/sizeof(kFp_S4EM[0]),
};

}  // namespace zhc::devices::shelly
