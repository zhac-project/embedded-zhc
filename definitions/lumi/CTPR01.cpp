// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara CTP-R01 cube T1 Pro.
// z2m-source: lumi.ts #CTP-R01 (lumi.remote.cagl02)
// lumi_action_multistate CTP-R01 branch (1-based sides, hold / 1_min_inactivity /
// flip_to_side), lumi_action_analog (rotate_left / rotate_right + action_angle),
// lumi_specific: 0x0149 → action side_up with side = value + 1, 0x0148 and the
// 0x00F7 heartbeat's tag 155 → operation_mode {0 action_mode, 1 scene_mode};
// lumi_cube_operation_mode writes 0x0148. configure sets mode (0x0009) = 1.
// z2m holds the operation_mode write until the cube's next heartbeat (its
// configuration window); the hub sends it at once, so wake the cube (throw it, or
// open the lid and press LINK) right before.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
// lumi_specific case 329: side_up.
bool fz_side_up(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("329");   // 0x0149
    if (!v || v->type != ValueType::Uint) return false;
    Value a{}; a.type = ValueType::StringRef; a.str = "side_up";
    Value s{}; s.type = ValueType::Int; s.i = static_cast<std::int64_t>(v->u) + 1;
    out.put("action", a);
    return out.put("side", s);
}
constexpr FzConverter kFzSideUp{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_side_up },
    .user_config       = nullptr,
};
constexpr ::zhc::generic::ZclWriteLookup kModeLut[] = {{"action_mode", 0}, {"scene_mode", 1}};
constexpr ::zhc::lumi::LumiSetting kMode{0x0148, 0x20, ::zhc::lumi::LumiSettingKind::Enum, 1, 0, kModeLut,
                                         sizeof(kModeLut) / sizeof(kModeLut[0])};
constexpr TzConverter kTzMode = ::zhc::lumi::lumi_setting_tz("operation_mode", &kMode);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiCTPR01Multistate,
    &::zhc::lumi::kFzLumiCubeAnalog,
    &::zhc::lumi::kFzLumiHeartbeatBattery,   // + tag 155 operation_mode
    &::zhc::lumi::kFzLumiSettingRead,        // 0x0148 operation_mode
    &kFzSideUp,
};
const TzConverter* const kTz[] = { &kTzMode };
constexpr const char* kModels[] = { "lumi.remote.cagl02" };
constexpr const char* kActions[] = {
    "shake", "throw", "tap", "slide", "flip180", "flip90", "hold", "side_up", "rotate_left", "rotate_right",
    "1_min_inactivity", "flip_to_side"};
constexpr const char* kModes[] = {"action_mode", "scene_mode"};
}
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::Set, nullptr,
     "[Soft Switch]: There is a configuration window, opens once an hour on itself, only during which the cube will "
     "respond to mode switch. You can also give it a throw action (no backward motion) to force a respond! Otherwise, "
     "you may open lid and click LINK once to make the cube respond immediately. [Hard Switch]: Open lid and click "
     "LINK button 5 times.", kModes, std::size(kModes)},
    {"side", ExposeType::Numeric, Access::State, nullptr, "Side of the cube", nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action", kActions, std::size(kActions)},
    {"action_from_side", ExposeType::Numeric, Access::State, nullptr, "Side of the cube", nullptr, 0},
    {"action_angle", ExposeType::Numeric, Access::State, "°", nullptr, nullptr, 0},
};
constexpr WhiteLabel kWhiteLabels_CTPR01[] = {
    {"Aqara","MFCZQ12LM"},
};
extern const PreparedDefinition kDefCTPR01{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="CTP-R01",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=kWhiteLabels_CTPR01, .white_labels_count=sizeof(kWhiteLabels_CTPR01)/sizeof(kWhiteLabels_CTPR01[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    // z2m: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
