// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara DS-K02D/DS-K02E shutter switch H2 EU.
// z2m v26.125.0 lumiAqaraH2EuShutterSwitchAction: only the wireless buttons
// (EP3 top, EP4 bottom) send actions, `<hold|single|double|release>_<button>`
// from attribute reports (no triple, no read responses). configure binds
// manuSpecificLumi + genMultistateInput on EP3 / EP4 and turns presentValue
// reporting off (max 0xFFFF), which stops the hourly stale replays.
// W1-T3: m.windowCovering({controls: ["lift"], coverInverted: true}) — position as
// reported and sent (no 100 - x), state from it (0 → CLOSE, else OPEN), tz
// cover_state / goToLiftPercentage; m.electricityMeter({cluster: "metering", power:
// false, energy: {divisor: 1000}}); lumiMultiClick per wireless button (0x0286
// {true 2, false 1} on EP3 / EP4). configure (m.windowCovering configureReporting,
// m.electricityMeter): bind closuresWindowCovering and report the lift percentage
// {1 s, MAX, 1} on endpoint 1; report currentSummDelivered {10 s, MAX, 0.1 x 1000 =
// 100} there (optional, no bind: the endpoint z2m finds is not known here).
// z2m-source: lumi.ts #DS-K02D/DS-K02E (lumi.switch.aeu003)
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::lumi::LumiButton kWireless[] = { {3, "top_wireless_button"}, {4, "bottom_wireless_button"} };
constexpr ::zhc::lumi::LumiButtons kButtons{ kWireless, 2 };
bool fz_wireless_action(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue
    if (v && v->type == ValueType::Uint && v->u == 3) return false;   // triple is not in the action map
    return ::zhc::lumi::fz_lumi_switch_action(msg, self, def, ctx, out);
}
constexpr FzConverter kFzWirelessAction{
    .family            = FrameFamily::Zcl,
    .cluster           = "genMultistateInput",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_wireless_action },
    .user_config       = &kButtons,
};
constexpr const char* kActions[] = {
    "hold_top_wireless_button", "hold_bottom_wireless_button", "single_top_wireless_button",
    "single_bottom_wireless_button", "double_top_wireless_button", "double_bottom_wireless_button",
    "release_top_wireless_button", "release_bottom_wireless_button" };
// fz.cover_position_tilt with meta.coverInverted: position = the lift percentage.
bool fz_cover(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("8");   // currentPositionLiftPercentage
    if (!v || v->type != ValueType::Uint || v->u > 100) return false;
    Value p{}; p.type = ValueType::Uint; p.u = v->u;
    Value st{}; st.type = ValueType::StringRef; st.str = v->u == 0 ? "CLOSE" : "OPEN";
    out.put("position", p);
    return out.put("state", st);
}
constexpr FzConverter kFzCover{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_cover },
    .user_config       = nullptr,
};
constexpr ::zhc::lumi::LumiMeterCalibration kEnergyDiv{1000};
constexpr FzConverter kFzEnergy{
    .family            = FrameFamily::Zcl,
    .cluster           = "seMetering",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &::zhc::lumi::fz_lumi_electricity_meter },
    .user_config       = &kEnergyDiv,
};
constexpr TzConverter kTzMultiClickTop =
    ::zhc::lumi::lumi_setting_tz("multi_click_top_wireless_button", &::zhc::lumi::kLumiSettingMultiClick, 3);
constexpr TzConverter kTzMultiClickBottom =
    ::zhc::lumi::lumi_setting_tz("multi_click_bottom_wireless_button", &::zhc::lumi::kLumiSettingMultiClick, 4);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &kFzWirelessAction,
    &kFzCover,
    &kFzEnergy,
    &::zhc::lumi::kFzLumiSettingRead,   // multi_click_* from their own endpoints
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionLift,
    &kTzMultiClickTop,
    &kTzMultiClickBottom,
};
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kModels[] = { "lumi.switch.aeu003" };
}

// --- auto-generated by emit_expose_bindings.py ---
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, std::size(kCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"multi_click_top_wireless_button", ExposeType::Binary, Access::StateSet, nullptr,
     "Multi-click mode for top wireless button", nullptr, 0, ExposeCategory::Config},
    {"multi_click_bottom_wireless_button", ExposeType::Binary, Access::StateSet, nullptr,
     "Multi-click mode for bottom wireless button", nullptr, 0, ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {3, 0x0012},   // z2m also binds manuSpecificLumi here; no lumi def does (3b74e93)
    {4, 0x0012},
    {1, 0x0102},   // closuresWindowCovering
};
constexpr ReportingSpec kReports[] = {
    {3, 0x0012, 0x0055, 0x21, 0, 0xFFFF, 1, 0},   // presentValue: reporting off
    {4, 0x0012, 0x0055, 0x21, 0, 0xFFFF, 1, 0},
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},    // currentPositionLiftPercentage
    {1, 0x0702, 0x0000, 0x25, 10, 65000, 100, 0, kReportFlagOptional},   // currentSummDelivered
};
// --- end auto-generated block ---

extern const PreparedDefinition kDefDS_K02D_DS_K02E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="DS-K02D/DS-K02E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
