// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara DJT12LM vibration sensor T1.
// z2m-source: lumi.ts #DJT12LM (lumi.vibration.agl01)
// lumiVibration: ssIasZone attribute 45 {1 shake, 2 triple_strike},
// genMultistateInput presentValue 1 → triple_strike, manuSpecificLumi movement
// (0x0118) 1 → movement; lumiReportInterval (0x0110 {1s 1, 5s 2, 10s 3}) and
// lumiSensitivityAdjustment (0x010E {high 1, medium 2, low 3}), both set only;
// lumiBattery (0x00F7 tag 1, 2850-3000 mV).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
bool put_action(const char* a, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value v{}; v.type = ValueType::StringRef; v.str = a;
    return out.put("action", v);
}
bool fz_ias_action(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("45");
    if (!v || v->type != ValueType::Uint) return false;
    return v->u == 1 ? put_action("shake", out) : v->u == 2 ? put_action("triple_strike", out) : false;
}
bool fz_multistate_action(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue
    return v && v->type == ValueType::Uint && v->u == 1 && put_action("triple_strike", out);
}
bool fz_movement(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("280");   // 0x0118 movement
    return v && v->type == ValueType::Uint && v->u == 1 && put_action("movement", out);
}
constexpr FzConverter attr_fz(const char* cluster, FromZigbeeFn fn) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = nullptr,
    };
}
constexpr FzConverter kFzIasAction = attr_fz("ssIasZone", fz_ias_action);
constexpr FzConverter kFzMultistateAction = attr_fz("genMultistateInput", fz_multistate_action);
constexpr FzConverter kFzMovement = attr_fz("manuSpecificLumi", fz_movement);
constexpr ::zhc::generic::ZclWriteLookup kIntervalLut[] = {{"1s", 1}, {"5s", 2}, {"10s", 3}};
constexpr ::zhc::generic::ZclWriteLookup kAdjustmentLut[] = {{"high", 1}, {"medium", 2}, {"low", 3}};
constexpr ::zhc::lumi::LumiSetting kInterval{0x0110, 0x20, ::zhc::lumi::LumiSettingKind::Enum, 1, 0, kIntervalLut,
                                             sizeof(kIntervalLut) / sizeof(kIntervalLut[0])};
constexpr ::zhc::lumi::LumiSetting kAdjustment{0x010E, 0x20, ::zhc::lumi::LumiSettingKind::Enum, 1, 0, kAdjustmentLut,
                                               sizeof(kAdjustmentLut) / sizeof(kAdjustmentLut[0])};
constexpr TzConverter kTzInterval = ::zhc::lumi::lumi_setting_tz("report_interval", &kInterval);
constexpr TzConverter kTzAdjustment = ::zhc::lumi::lumi_setting_tz("sensitivity_adjustment", &kAdjustment);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiBattery,
    &kFzIasAction,
    &kFzMultistateAction,
    &kFzMovement,
};
const TzConverter* const kTz[] = { &kTzInterval, &kTzAdjustment };
constexpr const char* kModels[] = { "lumi.vibration.agl01" };
constexpr const char* kActions[] = { "shake", "triple_strike", "movement" };
constexpr const char* kIntervals[] = { "1s", "5s", "10s" };
constexpr const char* kAdjustments[] = { "high", "medium", "low" };
}
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    {"report_interval", ExposeType::Enum, Access::Set, nullptr, "Reporting interval for the device", kIntervals,
     std::size(kIntervals), ExposeCategory::Config},
    {"sensitivity_adjustment", ExposeType::Enum, Access::Set, nullptr, "Sensitivity adjustment for the device",
     kAdjustments, std::size(kAdjustments), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefDJT12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "DJT12LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
};
}
