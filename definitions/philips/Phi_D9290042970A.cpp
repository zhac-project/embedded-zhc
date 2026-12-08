// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Philips 9290042970A Hue wired wall switch module (modelID ROM002).
// z2m: philips.fz.hue_wall_switch (manuSpecificPhilips hueNotification: button 1 left / 2 right, type
//   press / hold / press_release / hold_release -> `<button>_<type>`), fz.command_toggle / command_move /
//   command_stop (toggle, brightness_move_up / _down, brightness_stop), device_mode = genBasic 0x0034 (enum8,
//   Signify 0x100B) single_rocker / single_push_button / dual_rocker / dual_push_button, read back by
//   philips.fz.hue_wall_switch_device_mode. configure: bind genOnOff + manuSpecificPhilips on endpoint 1,
//   then write device_mode 0 (single_rocker) with the Signify code.
// Deferred: OTA.
// z2m-source: philips.ts #9290042970A
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::philips {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kSignify = 0x100B;

bool fz_hue_wall_switch(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // hueNotification: button u8, 3 bytes, type u8, …
    const std::size_t off = msg.manufacturer_specific ? 5u : 3u;
    if (msg.raw_data.size() < off + 5) return false;
    const std::uint8_t button = msg.raw_data[off];
    const std::uint8_t type = msg.raw_data[off + 4];
    if (button < 1 || button > 2 || type > 3) return false;
    static constexpr const char* kLabels[2][4] = {
        {"left_press", "left_hold", "left_press_release", "left_hold_release"},
        {"right_press", "right_hold", "right_press_release", "right_hold_release"},
    };
    Value v{}; v.type = ValueType::StringRef; v.str = kLabels[button - 1][type];
    out.put("action", v);
    return true;
}
constexpr FzConverter kFzHueWallSwitch{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificPhilips", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x00, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = { .zcl_fn = fz_hue_wall_switch },
    .user_config = nullptr,
};
constexpr g::ZclWriteLookup kModes[] = {
    {"single_rocker", 0}, {"single_push_button", 1}, {"dual_rocker", 2}, {"dual_push_button", 3} };
constexpr g::ZclAttrRow kModeRows[] = { {0x0034, "device_mode", 1, kModes, sizeof(kModes) / sizeof(kModes[0])} };
constexpr g::ZclAttrMap kModeMap{ kModeRows, 1 };
constexpr FzConverter kFzDeviceMode = g::zcl_attr_fz("genBasic", &kModeMap);
constexpr g::ZclWriteSpec kModeSpec{ "device_mode", 0x0034, 0x30, kSignify, kModes, sizeof(kModes) / sizeof(kModes[0]) };
constexpr TzConverter kTzDeviceMode = g::zcl_write_tz("genBasic", 0x0000, &kModeSpec);

const FzConverter* const kFz[] = {
    &kFzDeviceMode, &kFzHueWallSwitch, &g::kFzCommandToggle, &g::kFzCommandMove, &g::kFzCommandMoveWithOnOff, &g::kFzCommandStop, &g::kFzCommandStopWithOnOff };
const TzConverter* const kTz[] = { &kTzDeviceMode };
constexpr const char* kActions[] = {
    "left_press", "left_press_release", "right_press", "right_press_release", "left_hold", "left_hold_release",
    "right_hold", "right_hold_release", "toggle", "brightness_move_up", "brightness_move_down", "brightness_stop" };
constexpr const char* kModeValues[] = { "single_rocker", "single_push_button", "dual_rocker", "dual_push_button" };
constexpr Expose kExp[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
    {"device_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kModeValues,
     sizeof(kModeValues) / sizeof(kModeValues[0])},
};
constexpr const char* kModels[] = { "ROM002" };
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0xFC00} };
constexpr std::uint8_t kSingleRocker[] = { 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Write, 1, 0x0000, 0, kStepFlagDisableDefaultResponse, kSingleRocker, sizeof(kSingleRocker), 0,
      kSignify, 0x0034, 0x30 },
};
}  // namespace

extern const PreparedDefinition kDef_D9290042970A{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="9290042970A", .vendor="Philips",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::philips
