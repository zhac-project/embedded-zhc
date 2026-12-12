// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZG-101K — Scene switch.
// W6-T7a: action as z2m (tuya single / double / hold / rotate + on / off / step / move_to_level / colour temp
// commands), operation_mode as z2m;
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// Not ported here: the Tuya time-sync answers z2m sends.
// z2m-source: tuya.ts #ZG-101K
#include "definitions/_generic/command_actions.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::tuya {
namespace {
namespace g = ::zhc::generic;
constexpr const char* kOperationModes[] = { "command", "event" };
// W6-T7a fix 1: z2m's local converter takes only tuyaAction (0xFD: single / double / hold) and tuyaAction2 (0xFC:
// rotate_right / rotate_left); on / off come from fz.command_on / command_off and toggle publishes nothing.
// W6-T7b fix 1: all four go through the library's kFzTuyaActionFlat (same words) for its retransmit dedup (same
// TSN within 10 s publishes once, five TSNs kept — z2m's hasAlreadyProcessedMessage in the local converter and command_on / off);
// only toggle is kept from it, without touching the dedup state.
bool fz_tuya_action(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const FzConverter& flat = ::zhc::tuya::kFzTuyaActionFlat;
    return flat.fn.zcl_fn(msg, flat, def, ctx, out);
}
constexpr FzConverter tuya_action_cvt(std::uint16_t cmd) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = "genOnOff", .type_mask = type_bit(MessageType::Command),
                       .command_id = cmd, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
                       .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer,
                       .fn = {.zcl_fn = &fz_tuya_action}, .user_config = nullptr};
}
constexpr FzConverter kFzTuyaAction = tuya_action_cvt(0xFD);
constexpr FzConverter kFzTuyaAction2 = tuya_action_cvt(0xFC);
constexpr FzConverter kFzActionOff = tuya_action_cvt(0x00);
constexpr FzConverter kFzActionOn = tuya_action_cvt(0x01);
const FzConverter* const kFz[] = {
    &kFzTuyaAction, &kFzTuyaAction2, &kFzActionOn, &kFzActionOff, &g::kFzCommandStep, &g::kFzCommandStepWithOnOff, &g::kFzCommandMoveToLevel,
    &g::kFzCommandMoveToLevelWithOnOff, &g::kFzCommandMoveToColorTemp, &::zhc::tuya::kFzTuyaOperationMode,
    &g::kFzBattery,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_f4a64f1dcd88;
constexpr const char* kModels[] = { "Excellux" };
constexpr const char* kManus[] = { "DSS0010" };
constexpr const char* kActions[] = {
    "single", "double", "hold", "brightness_move_to_level",
    "color_temperature_move", "brightness_step_up", "brightness_step_down", "on",
    "off" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Operation mode: \"command\" - for group control, \"event\" - for clicks", kOperationModes,
     sizeof(kOperationModes) / sizeof(kOperationModes[0])},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
// z2m configure (tuya.ts:30213-30222): magic packet (tuya_base_configure), write genOnOff tuyaOperationMode (0x8004, enum8) = 1 and read it back, read
// genPowerCfg [batteryVoltage, batteryPercentageRemaining], bind genPowerCfg + genOnOff (kBind), batteryPercentageRemaining reporting {3600, 65000, 0}.
constexpr std::uint8_t kOpModeEvent_ZG_101K[] = { 0x01 };
constexpr std::uint8_t kReadOpMode_ZG_101K[] = { 0x04, 0x80 };
constexpr std::uint8_t kReadBattery_ZG_101K[] = { 0x20, 0x00, 0x21, 0x00 };
constexpr ConfigStep kSteps_ZG_101K[] = {
    { ConfigStepOp::Write, 1, 0x0006, 0, 0, kOpModeEvent_ZG_101K, sizeof(kOpModeEvent_ZG_101K), 0, /*manu_code=*/0, /*attr_id=*/0x8004, /*attr_type=*/0x30 },
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadOpMode_ZG_101K, sizeof(kReadOpMode_ZG_101K), 0 },
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery_ZG_101K, sizeof(kReadBattery_ZG_101K), 0 },
};
constexpr ReportingSpec kReports_ZG_101K[] = { {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0} };
}  // namespace

extern const PreparedDefinition kDef_ZG_101K{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZG-101K", .vendor="Excellux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kReports_ZG_101K, .reports_count=sizeof(kReports_ZG_101K)/sizeof(kReports_ZG_101K[0]),
    .config_steps=kSteps_ZG_101K, .config_steps_count=sizeof(kSteps_ZG_101K)/sizeof(kSteps_ZG_101K[0]),
    .configure_first = true,   // z2m: tuyaBase's magic packet precedes the definition's own configure; a failing step must not withhold it
};

}  // namespace zhc::devices::tuya
