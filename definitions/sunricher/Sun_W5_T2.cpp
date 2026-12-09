// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9002KR12-Z4 wall panel remote and SR-2421-Z2D8C Zigbee to DALI controller.
// z2m SR-ZG9002KR12-Z4 (zigbeeModel HK-ZRC-K12&RS-TL): every command arrives twice (unicast with group 0 and to the
//   active group 353..356); sunricherSrZG9002kr12z4GroupOnly keeps only the group copy, with action_group:
//   fz.command_move_to_level / move / step / stop, colour temperature step (stepmode 1 -> step_down) and hue step
//   (stepmode 1 -> step_up) with action_step_size / action_transition_time (/ 100), cover commands
//   (curtain_open / close / stop); m.commandsScenes (recall_<scene>, store_<scene>, add, remove, remove_all;
//   binds genScenes); m.battery; configure binds genOnOff / genLevelCtrl / lightingColorCtrl /
//   closuresWindowCovering on every endpoint (failures ignored: optional rows).
// z2m SR-2421-Z2D8C (fingerprint modelID "Light" / "Sunricher", priority 1): sunricherDaliController — light
//   channels l1..l8 on endpoints 1..8 (state, brightness, color_temp 150-500 mired), binds genOnOff /
//   genLevelCtrl / lightingColorCtrl and reads the initial state on each enabled endpoint.
// KR12-Z4 genOnOff on / off (fix round 2): the group copy only; the first frame of a burst (same command within
//   z2m's 300 ms debounce, timed by ctx.now(), remembered in scratch[0..4]) publishes <on|off>_<endpoint> with
//   action_group, later copies are dropped. Deferred: power_on / power_off — z2m decides after the debounce window
//   from how many endpoints the burst touched (>= 3), a publish fired by a timer the hub does not have.
// Deferred: SR-2421 channel layout from the endpoints'
//   device ids (dimmable channels expose no color_temp in z2m) — the static map is z2m's documented layout, all
//   eight colour-temperature channels; the DALI level_config converters z2m lists without an expose.
// z2m-source: sunricher.ts #SR-ZG9002KR12-Z4 #SR-2421-Z2D8C
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;

// ── SR-ZG9002KR12-Z4 ────────────────────────────────────────────────
bool fz_group_only(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// A command decoder (`inner`, on cluster `cl`) that only sees frames sent to a group.
#define GROUP_ONLY(inner, cl) FzConverter{ \
    .family = FrameFamily::Zcl, .cluster = cl, .type_mask = type_bit(MessageType::Command), \
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, \
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer, \
    .fn = { .zcl_fn = fz_group_only }, .user_config = &inner }
bool fz_group_only(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!msg.group_id) return false;
    const auto* inner = static_cast<const FzConverter*>(self.user_config);
    if (inner->command_id != WILDCARD_CMD_ID && inner->command_id != msg.command_id) return false;
    if (!inner->fn.zcl_fn(msg, *inner, def, ctx, out)) return false;
    Value grp{}; grp.type = ValueType::Uint; grp.u = msg.group_id;
    out.put("action_group", grp);
    return true;
}
constexpr std::uint32_t kBurstMs = 300;
bool fz_kr12_onoff(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!msg.group_id || msg.command_id > 1 || msg.src_endpoint < 1 || msg.src_endpoint > 4) return false;
    const std::uint32_t now = ctx.now();
    if (DeviceRuntimeState* st = ctx.device_state()) {
        auto& sc = st->scratch;
        const std::uint32_t last = std::uint32_t(sc[1]) | std::uint32_t(sc[2]) << 8 | std::uint32_t(sc[3]) << 16 |
                                   std::uint32_t(sc[4]) << 24;
        if (sc[0] == msg.command_id + 1 && now - last < kBurstMs) return false;
        sc[0] = static_cast<std::uint8_t>(msg.command_id + 1);
        for (int i = 0; i < 4; ++i) sc[1 + i] = static_cast<std::uint8_t>(now >> (8 * i));
    }
    static constexpr const char* kActs[2][4] = { {"off_1", "off_2", "off_3", "off_4"}, {"on_1", "on_2", "on_3", "on_4"} };
    Value a{}; a.type = ValueType::StringRef; a.str = kActs[msg.command_id][msg.src_endpoint - 1];
    Value grp{}; grp.type = ValueType::Uint; grp.u = msg.group_id;
    out.put("action", a);
    return out.put("action_group", grp);
}
constexpr FzConverter kFzKr12OnOff{
    .family = FrameFamily::Zcl, .cluster = "genOnOff", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer,
    .fn = { .zcl_fn = fz_kr12_onoff }, .user_config = nullptr };
// lightingColorCtrl stepColorTemp (0x4C) / stepHue (0x02) and the cover commands, as the device's local converters.
bool fz_kr12_color(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    Value act{}; act.type = ValueType::StringRef;
    Value size{}; size.type = ValueType::Uint;
    Value tt{}; tt.type = ValueType::Float;
    if (msg.command_id == 0x4C && b.size() >= 5) {          // stepmode u8, stepsize u16, transtime u16
        act.str = b[0] == 1 ? "color_temperature_step_down" : "color_temperature_step_up";
        size.u = static_cast<std::uint16_t>(b[1] | (b[2] << 8));
        tt.f = static_cast<float>(b[3] | (b[4] << 8)) / 100.0f;
    } else if (msg.command_id == 0x02 && b.size() >= 3) {   // stepmode u8, stepsize u8, transtime u8
        act.str = b[0] == 1 ? "hue_step_up" : "hue_step_down";
        size.u = b[1];
        tt.f = static_cast<float>(b[2]) / 100.0f;
    } else {
        return false;
    }
    out.put("action", act);
    out.put("action_step_size", size);
    out.put("action_transition_time", tt);
    return true;
}
bool fz_kr12_cover(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kCover[] = { "curtain_open", "curtain_close", "curtain_stop" };
    if (msg.command_id > 2) return false;
    Value act{}; act.type = ValueType::StringRef; act.str = kCover[msg.command_id];
    return out.put("action", act);
}
#define CMD_FZ(name, cl, f) constexpr FzConverter name{ \
    .family = FrameFamily::Zcl, .cluster = cl, .type_mask = type_bit(MessageType::Command), \
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, \
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer, \
    .fn = { .zcl_fn = f }, .user_config = nullptr };
CMD_FZ(kFzColorStep, "lightingColorCtrl", fz_kr12_color)
CMD_FZ(kFzCover, "closuresWindowCovering", fz_kr12_cover)
#undef CMD_FZ
constexpr FzConverter kGroupFz[] = {
    GROUP_ONLY(kFzColorStep, "lightingColorCtrl"), GROUP_ONLY(kFzCover, "closuresWindowCovering"),
    GROUP_ONLY(g::kFzCommandMoveToLevel, "genLevelCtrl"), GROUP_ONLY(g::kFzCommandMove, "genLevelCtrl"),
    GROUP_ONLY(g::kFzCommandStep, "genLevelCtrl"), GROUP_ONLY(g::kFzCommandStop, "genLevelCtrl"),
    GROUP_ONLY(g::kFzCommandMoveToLevelWithOnOff, "genLevelCtrl"), GROUP_ONLY(g::kFzCommandMoveWithOnOff, "genLevelCtrl"),
    GROUP_ONLY(g::kFzCommandStepWithOnOff, "genLevelCtrl"), GROUP_ONLY(g::kFzCommandStopWithOnOff, "genLevelCtrl"),
};
#undef GROUP_ONLY
const FzConverter* const kFzKr12[] = {
    &g::kFzBattery, &g::kFzCommandRecall, &g::kFzCommandStore, &kGroupFz[0], &kGroupFz[1], &kGroupFz[2],
    &kGroupFz[3], &kGroupFz[4], &kGroupFz[5], &kGroupFz[6], &kGroupFz[7], &kGroupFz[8], &kGroupFz[9],
    &kFzKr12OnOff };
constexpr const char* kKr12Actions[] = {
    "power_on", "power_off", "on_1", "off_1", "on_2", "off_2", "on_3", "off_3", "on_4", "off_4",
    "brightness_move_to_level", "brightness_move_up", "brightness_move_down", "brightness_step_up",
    "brightness_step_down", "brightness_stop", "color_temperature_step_up", "color_temperature_step_down",
    "hue_step_up", "hue_step_down", "curtain_open", "curtain_close", "curtain_stop",
    "recall", "store", "add", "remove", "remove_all" };
constexpr Expose kExpKr12[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kKr12Actions,
     sizeof(kKr12Actions) / sizeof(kKr12Actions[0])},
};
// m.battery + m.commandsScenes first; the configure's own try / catch binds last (optional).
constexpr BindingSpec kBindKr12[] = {
    {0, 0x0001}, {0, 0x0005}, {0, 0x0006}, {0, 0x0008}, {0, 0x0300}, {0, 0x0102} };
static constexpr const auto& kRepKr12 = ::zhc::shared_tables::kTbl_ReportingSpec_2b8e22fbb6ec;
constexpr const char* kModelsKr12[] = { "HK-ZRC-K12&RS-TL" };

// ── SR-2421-Z2D8C ───────────────────────────────────────────────────
const FzConverter* const kFzDali[] = { &g::kFzOnOff, &g::kFzBrightness, &g::kFzLevelConfig, &g::kFzColor };
const TzConverter* const kTzDali[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzLevelConfig, &g::kTzBrightnessMove, &g::kTzBrightnessStep,
    &g::kTzColorTemp, &g::kTzColorTempMove, &g::kTzColorTempStep };
#define CH(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, \
     0, 254, 0}, \
    {"color_temp_l" #n, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, \
     150, 500, 0}
constexpr Expose kExpDali[] = { CH(1), CH(2), CH(3), CH(4), CH(5), CH(6), CH(7), CH(8) };
#undef CH
static constexpr const auto& kEpDali = ::zhc::shared_tables::kTbl_EndpointLabel_501635032d3e;
constexpr BindingSpec kBindDali[] = { {0, 0x0006}, {0, 0x0008}, {0, 0x0300} };
constexpr std::uint8_t kReadOnOff[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadLevel[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadColor[] = { 0x08, 0x00, 0x07, 0x00 };   // colorMode, colorTemperature
constexpr ConfigStep kStepsDali[] = {
    {ConfigStepOp::Read, 0, 0x0006, 0, kStepFlagEveryEndpoint, kReadOnOff, sizeof(kReadOnOff), 0, 0},
    {ConfigStepOp::Read, 0, 0x0008, 0, kStepFlagEveryEndpoint, kReadLevel, sizeof(kReadLevel), 0, 0},
    {ConfigStepOp::Read, 0, 0x0300, 0, kStepFlagEveryEndpoint, kReadColor, sizeof(kReadColor), 0, 0},
};
constexpr FingerprintPair kFpDali[] = { {"Light", "Sunricher"} };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9002KR12_Z4{
    .zigbee_models=kModelsKr12, .zigbee_models_count=sizeof(kModelsKr12)/sizeof(kModelsKr12[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9002KR12-Z4", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExpKr12, .exposes_count=sizeof(kExpKr12)/sizeof(kExpKr12[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzKr12, .from_zigbee_count=sizeof(kFzKr12)/sizeof(kFzKr12[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindKr12, .bindings_count=sizeof(kBindKr12)/sizeof(kBindKr12[0]), .bindings_optional_count=4,
    .reports=kRepKr12, .reports_count=sizeof(kRepKr12)/sizeof(kRepKr12[0]),
};

extern const PreparedDefinition kDef_SR_2421_Z2D8C{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-2421-Z2D8C", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExpDali, .exposes_count=sizeof(kExpDali)/sizeof(kExpDali[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzDali, .from_zigbee_count=sizeof(kFzDali)/sizeof(kFzDali[0]),
    .to_zigbee=kTzDali, .to_zigbee_count=sizeof(kTzDali)/sizeof(kTzDali[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindDali, .bindings_count=sizeof(kBindDali)/sizeof(kBindDali[0]), .bindings_optional_count=3,
    .config_steps=kStepsDali, .config_steps_count=sizeof(kStepsDali)/sizeof(kStepsDali[0]),
    .endpoint_map=kEpDali, .endpoint_map_count=sizeof(kEpDali)/sizeof(kEpDali[0]),
    .fingerprints=kFpDali, .fingerprints_count=sizeof(kFpDali)/sizeof(kFpDali[0]),
};

}  // namespace zhc::devices::sunricher
