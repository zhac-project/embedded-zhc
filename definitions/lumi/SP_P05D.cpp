// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara SP-P05D Power plug H2 EU (RGB) (lumi.plug.aeu005) and SP-P06D
// Outdoor power plug H2 EU (RGB) (lumi.plug.aeu007), new in z2m v26.126.0..v26.133.0.
// Same extend list as SP-P06E (see SP_P06E.cpp) plus the RGB indicator:
// lumiIndicatorLight's on/off (0x0203) as `state_led` and its brightness
// (`brightness_led`), led_color_mode (0x02DF), lumiOverloadProtection (0x020B) and
// led_max_power / led_max_energy (0x02E0 / 0x02E1), single floats read back through
// kFzLumiSettingRead, and the indicator's colour (`color_x_led` / `color_y_led`, z2m
// color_led), clamped into its gamut before moveToColor. Before this file both plugs fell
// through the substring pass onto ZNCZ02LM ("lumi.plug").
// Not ported: identify.
// z2m-source: lumi.ts #SP-P05D, #SP-P06D.
#include <algorithm>
#include <cmath>
#include <string_view>
#include <utility>

#include "definitions/lumi/_shared.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::lumi {
namespace {

constexpr std::uint16_t kLumiManu = 0x115F;

constexpr ::zhc::generic::ZclWriteLookup kChildLock[] = { {"UNLOCK", 0}, {"LOCK", 1} };
constexpr ::zhc::generic::ZclWriteLookup kPowerOnBehavior[] = {
    {"on", 0}, {"previous", 1}, {"off", 2}, {"inverted", 3} };

constexpr ::zhc::generic::ZclWriteLookup kLedColorMode[] = {
    {"fixed", 0}, {"power", 1}, {"daily_energy", 2}, {"monthly_energy", 3} };

constexpr ::zhc::generic::ZclAttrRow kSettingRows[] = {
    { 0x0203, "state_led", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x02DF, "led_color_mode", 1, kLedColorMode, 4 },
    { 0x0285, "child_lock", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x0202, "charging_protection", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x0517, "power_on_behavior", 1, kPowerOnBehavior, 4 },
};
constexpr ::zhc::generic::ZclAttrMap kSettingMap{
    kSettingRows, sizeof(kSettingRows)/sizeof(kSettingRows[0]), kLumiManu };
constexpr FzConverter kFzSettings = ::zhc::generic::zcl_attr_fz("manuSpecificLumi", &kSettingMap);

constexpr ::zhc::generic::ZclWriteSpec kLedSpec{ "state_led", 0x0203, 0x10, kLumiManu, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kLedModeSpec{ "led_color_mode", 0x02DF, 0x20, kLumiManu, kLedColorMode, 4 };
constexpr ::zhc::generic::ZclWriteSpec kChildLockSpec{"child_lock", 0x0285, 0x20, kLumiManu, kChildLock, 2, ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr ::zhc::generic::ZclWriteSpec kChargingSpec{"charging_protection", 0x0202, 0x10, kLumiManu, nullptr, 0, ::zhc::generic::kZclWriteBinary};
constexpr ::zhc::generic::ZclWriteSpec kPowerOnSpec{ "power_on_behavior", 0x0517, 0x20, kLumiManu, kPowerOnBehavior, 4 };
constexpr TzConverter kTzLed = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kLedSpec);
constexpr TzConverter kTzLedMode = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kLedModeSpec);
constexpr TzConverter kTzChildLock = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kChildLockSpec);
constexpr TzConverter kTzCharging = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kChargingSpec);
constexpr TzConverter kTzPowerOn = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kPowerOnSpec);

constexpr ::zhc::lumi::LumiSetting kLedMaxPower{0x02E0, 0x39, ::zhc::lumi::LumiSettingKind::Numeric};
constexpr ::zhc::lumi::LumiSetting kLedMaxEnergy{0x02E1, 0x39, ::zhc::lumi::LumiSettingKind::Numeric};
constexpr TzConverter kTzLedMaxPower = ::zhc::lumi::lumi_setting_tz("led_max_power", &kLedMaxPower);
constexpr TzConverter kTzLedMaxEnergy = ::zhc::lumi::lumi_setting_tz("led_max_energy", &kLedMaxEnergy);

// lumiIndicatorLight's brightness: the LED shares endpoint 1 with the relay, so its
// genLevelCtrl currentLevel is `brightness_led`, and a write is moveToLevel (never
// WithOnOff, which would switch the relay), level round(v) in 1..254, transition 0.
bool fz_led_brightness(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // currentLevel
    return v && v->type == ValueType::Uint && out.put("brightness_led", *v);
}
bool tz_led_brightness(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext&, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    double d = 0;
    if (input.type == ValueType::Float)     d = input.f;
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else return false;
    if (!std::isfinite(d) || out_frame.size() < 6) return false;
    const auto level = static_cast<std::uint8_t>(std::clamp(std::round(d), 1.0, 254.0));
    // Cluster-specific moveToLevel (0x00): level, transition time 0.
    const std::uint8_t frame[] = {0x01, 0x00, 0x00, level, 0x00, 0x00};
    std::copy(std::begin(frame), std::end(frame), out_frame.begin());
    out_size = sizeof(frame);
    return true;
}
constexpr FzConverter kFzLedBrightness{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_led_brightness },
    .user_config       = nullptr,
};
constexpr TzConverter kTzLedBrightness{
    .key = "brightness_led", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x00,
    .fn = &tz_led_brightness, .user_config = nullptr,
};

// lumiIndicatorLight's colour (fz.color_colortemp with multiEndpoint, endpoint "led" = 1):
// currentX / currentY as color_x_led / color_y_led, raw / 65535 as kFzColor publishes them.
bool fz_led_color(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (const auto& [attr, key] : {std::pair{"3", "color_x_led"}, std::pair{"4", "color_y_led"}}) {
        const Value* v = msg.payload.find(attr);
        if (!v || v->type != ValueType::Uint || v->u > 0xFFFF) continue;
        Value o{};
        o.type = ValueType::Float;
        o.f = static_cast<float>(v->u) / 65535.0f;
        any = out.put(key, o) || any;
    }
    return any;
}
// z2m clampToIndicatorGamut: the indicator stays dark outside its gamut (sRGB primaries),
// so a colour outside it goes to the closest point of an edge it is outside of, each
// coordinate precisionRound(…, 4).
void clamp_to_indicator_gamut(double& x, double& y) {
    static constexpr double kGamut[][2] = {{0.64, 0.33}, {0.3, 0.6}, {0.15, 0.06}};
    constexpr std::size_t kN = sizeof(kGamut) / sizeof(kGamut[0]);
    double bx = x, by = y, best = HUGE_VAL;
    for (std::size_t i = 0; i < kN; ++i) {
        const double* p = kGamut[i];
        const double* q = kGamut[(i + 1) % kN];
        const double dx = q[0] - p[0], dy = q[1] - p[1];
        if (dx * (y - p[1]) - dy * (x - p[0]) >= 0) continue;
        const double t = std::clamp(((x - p[0]) * dx + (y - p[1]) * dy) / (dx * dx + dy * dy), 0.0, 1.0);
        const double cx = std::round((p[0] + t * dx) * 1e4) / 1e4;
        const double cy = std::round((p[1] + t * dy) * 1e4) / 1e4;
        const double d = (cx - x) * (cx - x) + (cy - y) * (cy - y);
        if (d < best) { bx = cx; by = cy; best = d; }
    }
    x = bx;
    y = by;
}
// Its colour write (z2m tz.light_color on "led"): color_x_led / color_y_led / color_xy_led /
// color_hex_led, read as the generic colour writer reads them without `_led`, then
// clamped and sent as moveToColor on endpoint 1.
bool tz_led_color(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                  RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    constexpr std::string_view kSuffix = "_led";
    if (!key.ends_with(kSuffix)) return false;
    const std::string_view base = key.substr(0, key.size() - kSuffix.size());
    if (base != "color_x" && base != "color_y" && base != "color_xy" && base != "color_hex") return false;
    if (!::zhc::generic::tz_color(base, input, self, def, ctx, out_frame, out_size)) return false;
    // [fc, tsn, 0x07, x lo, x hi, y lo, y hi, transition lo, hi, optionsMask, optionsOverride]
    if (out_size != 11 || out_frame[2] != 0x07) { out_size = 0; return false; }
    double x = (out_frame[3] | (out_frame[4] << 8)) / 65535.0;
    double y = (out_frame[5] | (out_frame[6] << 8)) / 65535.0;
    const double x0 = x, y0 = y;
    clamp_to_indicator_gamut(x, y);
    if (x == x0 && y == y0) return true;   // inside: sent as given
    const auto ux = static_cast<std::uint16_t>(std::lround(x * 65535.0));
    const auto uy = static_cast<std::uint16_t>(std::lround(y * 65535.0));
    out_frame[3] = static_cast<std::uint8_t>(ux & 0xFF);
    out_frame[4] = static_cast<std::uint8_t>(ux >> 8);
    out_frame[5] = static_cast<std::uint8_t>(uy & 0xFF);
    out_frame[6] = static_cast<std::uint8_t>(uy >> 8);
    return true;
}
constexpr FzConverter kFzLedColor{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_led_color },
    .user_config       = nullptr,
};
constexpr TzConverter kTzLedColor{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x07,
    .fn = &tz_led_color, .user_config = nullptr, .endpoint = 1,
};

// z2m lumi plugs: m.electricityMeter({power: {divisor: 1, multiplier: 1}, …}) saves acPower 1/1 (W6-T3b).
constexpr ::zhc::generic::MeterPin kMeterPinRows_SP_P05D[] = { {0x0605, 1, 1, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_SP_P05D{kMeterPinRows_SP_P05D, sizeof(kMeterPinRows_SP_P05D) / sizeof(kMeterPinRows_SP_P05D[0])};
constexpr FzConverter kFzElectricalPinned_SP_P05D = ::zhc::generic::electrical_measurement_fz(&kMeterPins_SP_P05D);
const FzConverter* const kFz_SP_P05D[] = {
    &::zhc::generic::kFzOnOff,
    &kFzElectricalPinned_SP_P05D,
    &::zhc::lumi::kFzLumiElectricityMeter,
    &::zhc::lumi::kFzLumiHeartbeat,
    &::zhc::lumi::kFzLumiSettings,
    &::zhc::lumi::kFzLumiSettingRead,   // overload_protection, led_max_power / _energy
    &kFzSettings,
    &kFzLedBrightness,
    &kFzLedColor,
};
const TzConverter* const kTz_SP_P05D[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
    &kTzLed,
    &kTzLedMode,
    &kTzChildLock,
    &kTzCharging,
    &kTzPowerOn,
    &::zhc::lumi::kTzLumiOverloadProtection,
    &kTzLedMaxPower,
    &kTzLedMaxEnergy,
    &kTzLedBrightness,
    &kTzLedColor,   // wildcard key (color_*_led): last
};

constexpr const char* kModels_SP_P05D[] = { "lumi.plug.aeu005" };
constexpr const char* kModels_SP_P06D[] = { "lumi.plug.aeu007" };
constexpr const char* kLedModeOpts[] = { "fixed", "power", "daily_energy", "monthly_energy" };
constexpr const char* kPowerOnOpts[] = { "on", "previous", "off", "inverted" };

constexpr Expose kExposes_SP_P05D[] = {
    {"state",  ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power",  ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Diagnostic},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss", kPowerOnOpts, 4,
     ExposeCategory::Config},
    {"state_led", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the indicator light", nullptr, 0},
    {"brightness_led", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of the indicator light", nullptr, 0,
     ExposeCategory::State, 0, 254},
    {"color_x_led", ExposeType::Numeric, Access::StateSet, nullptr, "Colour of the indicator light (CIE 1931 x)",
     nullptr, 0},
    {"color_y_led", ExposeType::Numeric, Access::StateSet, nullptr, "Colour of the indicator light (CIE 1931 y)",
     nullptr, 0},
    {"led_color_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Indicator light colour: fixed, or a gradient by current power, daily or monthly energy", kLedModeOpts, 4,
     ExposeCategory::Config},
    {"flip_indicator_light", ExposeType::Binary, Access::StateSet, nullptr,
     "After turn on, the indicator light turns on while switch is off, and vice versa", nullptr, 0,
     ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Disables the physical button", nullptr, 0,
     ExposeCategory::Config},
    {"charging_protection", ExposeType::Binary, Access::StateSet, nullptr,
     "Turn off the plug if the power is below 3W for half an hour", nullptr, 0},
    ::zhc::lumi::lumi_expose_overload_protection(100, 3840),
    {"led_max_power", ExposeType::Numeric, Access::StateSet, "W", "Power at the top of the indicator colour gradient",
     nullptr, 0, ExposeCategory::Config, 0, 3840},
    {"led_max_energy", ExposeType::Numeric, Access::StateSet, "kWh",
     "Daily or monthly energy at the top of the indicator colour gradient", nullptr, 0, ExposeCategory::Config, 0, 10000},
};

constexpr BindingSpec kBindings_SP_P05D[] = {
    {1, 0x0006},
    {0, 0x0B04},   // m.electricityMeter: every endpoint with the cluster (optional, W6-T3b)
};
// lumiOnOff -> modernExtend.onOff setupAttributes (onOff {MIN 0, MAX 65000, change 1})
// and m.electricityMeter power defaults (min 10 s, max MAX, change 5 x the pinned 1/1).
constexpr ReportingSpec kReports_SP_P05D[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
};

}  // namespace

extern const PreparedDefinition kDefSP_P05D{
    .zigbee_models=kModels_SP_P05D,
    .zigbee_models_count=sizeof(kModels_SP_P05D)/sizeof(kModels_SP_P05D[0]),
    .model="SP-P05D", .vendor="Aqara",
    .meta=nullptr,
    .exposes=kExposes_SP_P05D,
    .exposes_count=sizeof(kExposes_SP_P05D)/sizeof(kExposes_SP_P05D[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SP_P05D, .from_zigbee_count=sizeof(kFz_SP_P05D)/sizeof(kFz_SP_P05D[0]),
    .to_zigbee=kTz_SP_P05D, .to_zigbee_count=sizeof(kTz_SP_P05D)/sizeof(kTz_SP_P05D[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SP_P05D,
    .bindings_count=sizeof(kBindings_SP_P05D)/sizeof(kBindings_SP_P05D[0]),
    .bindings_optional_count=1,
    .reports=kReports_SP_P05D,
    .reports_count=sizeof(kReports_SP_P05D)/sizeof(kReports_SP_P05D[0]),
    .power_source_override = 0x01,   // ZCL Basic 0x0007 = Mains (single phase)
};

extern const PreparedDefinition kDefSP_P06D{
    .zigbee_models=kModels_SP_P06D,
    .zigbee_models_count=sizeof(kModels_SP_P06D)/sizeof(kModels_SP_P06D[0]),
    .model="SP-P06D", .vendor="Aqara",
    .meta=nullptr,
    .exposes=kExposes_SP_P05D,
    .exposes_count=sizeof(kExposes_SP_P05D)/sizeof(kExposes_SP_P05D[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SP_P05D, .from_zigbee_count=sizeof(kFz_SP_P05D)/sizeof(kFz_SP_P05D[0]),
    .to_zigbee=kTz_SP_P05D, .to_zigbee_count=sizeof(kTz_SP_P05D)/sizeof(kTz_SP_P05D[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SP_P05D,
    .bindings_count=sizeof(kBindings_SP_P05D)/sizeof(kBindings_SP_P05D[0]),
    .bindings_optional_count=1,
    .reports=kReports_SP_P05D,
    .reports_count=sizeof(kReports_SP_P05D)/sizeof(kReports_SP_P05D[0]),
    .power_source_override = 0x01,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::lumi
