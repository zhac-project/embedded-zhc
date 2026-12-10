// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZBDIM mini dimmer switch, hand-kept (was auto-generated); SONOFF + MiBoxer parity round
// (2026-12-10, task 6). z2m (sonoff.ts #MINI-ZBDIM): m.light({effect: false, powerOnBehavior: true, configureReporting: true}),
// m.numeric current / voltage / power (0xFC11 0x7004 / 0x7005 / 0x7006 UINT32 / 1000, STATE_GET; power reported {10 s, MAX, 0}),
// delayed_power_on_state / _time (0x0014 / 0x0015), inching_control_set (max 86399.5), external_trigger_mode (0x0016, the
// dimmer lookup edge 0 / pulse 1 / "double pulse" 3 / "triple pulse" 4), set_calibration_action (0x001D, a CHAR_STR written
// as the lookup's raw bytes, SET only), calibration_status (0x001E) / calibration_progress (0x0020) / level_for_calibration
// (0x4006, scale 2.55), min / max_brightness_threshold (0x4001 / 0x4002, scale 2.55, precision 0), dimmer_transition_time
// (0x001F UINT32 / 10) and dimming_light_rate (0x4003: "1x".."5x", the device reports 0 until it is calibrated: nothing then).
// Configure as z2m: m.light binds genOnOff + genLevelCtrl and reports onOff {MIN, MAX, 1} = {0, 65000, 1} and currentLevel
// {5 s, MAX, 1} (reading both), the power report binds 0xFC11, the definition reads 0xFC11 [0x0016, 0x001E, 0x4001, 0x4002,
// 0x4003, 0x4006] and every STATE_GET / ALL attribute is read too.
// Deferred: GET of the settings, OTA.
// z2m-source: sonoff.ts #MINI-ZBDIM.
#include <cmath>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kExposePowerOnBehavior
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr const char* kModels_MINI_ZBDIM[] = { "MINI-ZBDIM" };

constexpr double kScale = 2.55;   // m.numeric scale of the brightness thresholds: percent * 2.55 = the attribute's byte

const Value* attr_dec(const DecodedMessage& msg, unsigned id) {
    char key[8];
    std::snprintf(key, sizeof(key), "%u", id);
    return msg.payload.find(key);
}
// raw / 2.55, precisionRound(…, 0): Math.round = floor(x + 0.5).
bool put_percent(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t raw) {
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(std::floor(static_cast<double>(raw) / kScale + 0.5));
    return out.put(key, v);
}
bool fz_zbdim(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = attr_dec(msg, 0x4001); v && v->type == ValueType::Uint) any |= put_percent(out, "min_brightness_threshold", v->u);
    if (const Value* v = attr_dec(msg, 0x4002); v && v->type == ValueType::Uint) any |= put_percent(out, "max_brightness_threshold", v->u);
    if (const Value* v = attr_dec(msg, 0x4006); v && v->type == ValueType::Uint) any |= put_percent(out, "level_for_calibration", v->u);
    // The device reports 0 until the brightness calibration has run: only 1x..5x are published.
    if (const Value* v = attr_dec(msg, 0x4003); v && v->type == ValueType::Uint && v->u >= 1 && v->u <= 5) {
        static constexpr const char* kRates[] = { "1x", "2x", "3x", "4x", "5x" };
        Value r{}; r.type = ValueType::StringRef; r.str = kRates[v->u - 1];
        any |= out.put("dimming_light_rate", r);
    }
    return any;
}
constexpr FzConverter kFzZbdim = s::ewelink_zcl_fz("manuSpecificWoolley", fz_zbdim);

// m.numeric tz: payloadValue = Math.round(value * 2.55), written as UINT8 (the attribute's 0..255).
bool tz_threshold(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                  std::span<std::uint8_t> out, std::size_t& n) {
    double d = 0;
    if (v.type == ValueType::Float) d = v.f;
    else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else return false;
    const std::uint16_t attr = key == "min_brightness_threshold" ? 0x4001 : key == "max_brightness_threshold" ? 0x4002 : 0;
    const double raw = std::floor(d * kScale + 0.5);
    if (!attr || !std::isfinite(raw) || raw < 0 || raw > 255 || out.size() < 7) return false;
    const std::uint8_t f[] = { 0x10, 0x00, 0x02, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), 0x20, std::uint8_t(raw) };
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
// set_calibration_action: m.enumLookup {start: [3, 1, 1, 1], stop: [3, 1, 1, 2]} on a CHAR_STR; herdsman writes the array's
// bytes as they are (writeCharStr: no length byte of its own, the lookup's first byte is the string's length).
bool tz_calibration(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || out.size() < 10) return false;
    const std::uint8_t last = !std::strcmp(v.str, "start") ? 0x01 : !std::strcmp(v.str, "stop") ? 0x02 : 0;
    if (!last) return false;
    const std::uint8_t f[] = { 0x10, 0x00, 0x02, 0x1D, 0x00, 0x42, 0x03, 0x01, 0x01, last };
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzMinBrightness{ .key = "min_brightness_threshold", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
                                        .command_id = 0x02, .fn = tz_threshold, .user_config = nullptr };
constexpr TzConverter kTzMaxBrightness{ .key = "max_brightness_threshold", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
                                        .command_id = 0x02, .fn = tz_threshold, .user_config = nullptr };
constexpr TzConverter kTzCalibration{ .key = "set_calibration_action", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
                                      .command_id = 0x02, .fn = tz_calibration, .user_config = nullptr };

constexpr g::ZclWriteLookup kTrigger[] = { {"edge", 0}, {"pulse", 1}, {"double pulse", 3}, {"triple pulse", 4} };
constexpr g::ZclWriteLookup kCalStatus[] = { {"uncalibrated", 0}, {"calibrating", 1}, {"calibration_failed", 2}, {"calibrated", 3} };
constexpr g::ZclWriteLookup kRate[] = { {"1x", 1}, {"2x", 2}, {"3x", 3}, {"4x", 4}, {"5x", 5} };
constexpr g::ZclAttrRow kRows[] = {
    {0x7004, "current", 1000}, {0x7005, "voltage", 1000}, {0x7006, "power", 1000},
    s::kEwRowDelayedState, s::kEwRowDelayedTime,
    {0x0016, "external_trigger_mode", 1, kTrigger, sizeof(kTrigger) / sizeof(kTrigger[0])},
    {0x001E, "calibration_status", 1, kCalStatus, sizeof(kCalStatus) / sizeof(kCalStatus[0])},
    {0x0020, "calibration_progress"},
    {0x001F, "dimmer_transition_time", 10},
};
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzRows = g::zcl_attr_fz("manuSpecificWoolley", &kMap);   // 0xFC11
constexpr g::ZclWriteSpec kTriggerSpec{ "external_trigger_mode", 0x0016, 0x20, 0, kTrigger, sizeof(kTrigger) / sizeof(kTrigger[0]) };
constexpr g::ZclWriteSpec kRateSpec{ "dimming_light_rate", 0x4003, 0x20, 0, kRate, sizeof(kRate) / sizeof(kRate[0]) };
constexpr g::ZclWriteSpec kTransitionSpec{ "dimmer_transition_time", 0x001F, 0x23, 0, nullptr, 0, 0, 10 };
constexpr TzConverter kTzTrigger = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kTriggerSpec);
constexpr TzConverter kTzRate = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kRateSpec);
constexpr TzConverter kTzTransition = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kTransitionSpec);

const FzConverter* const kFz_MINI_ZBDIM[] = {
    &g::kFzOnOff, &g::kFzBrightness, &g::kFzPowerOnBehavior1, &kFzRows, &kFzZbdim };
const TzConverter* const kTz_MINI_ZBDIM[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzPowerOnBehavior1, &s::kTzEwDelayedState, &s::kTzEwDelayedTime, &s::kTzEwInchingMini,
    &kTzTrigger, &kTzCalibration, &kTzMinBrightness, &kTzMaxBrightness, &kTzTransition, &kTzRate };

constexpr const char* kTriggerValues[] = { "edge", "pulse", "double pulse", "triple pulse" };
constexpr const char* kSetCalValues[] = { "start", "stop" };
constexpr const char* kCalStatusValues[] = { "uncalibrated", "calibrating", "calibration_failed", "calibrated" };
constexpr const char* kRateValues[] = { "1x", "2x", "3x", "4x", "5x" };
#define N(a) a, sizeof(a) / sizeof(a[0])
constexpr Expose kExposes_MINI_ZBDIM[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    g::kExposePowerOnBehavior,
    {"current", ExposeType::Numeric, Access::State, "A", "Current", nullptr, 0, ExposeCategory::State, 0, 0, 1, 2},   // step 0.01
    {"voltage", ExposeType::Numeric, Access::State, "V", "Voltage", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Active power", nullptr, 0},
    s::kEwExposeDelayedState,
    s::kEwExposeDelayedTime,
    ZHC_EW_INCHING_EXPOSE("86399.5"),
    {"external_trigger_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "External trigger mode, which can be one of edge, pulse,double pulse,triple pulse.The appropriate triggering mode can be selected "
     "according to the type of external switch to achieve a better use experience.", N(kTriggerValues), ExposeCategory::Config},
    {"set_calibration_action", ExposeType::Enum, Access::Set, nullptr,
     "After calibration, the light adjustment becomes smooth and consistent.. Takes about 2 minutes; device unavailable during calibration.",
     N(kSetCalValues), ExposeCategory::Config},
    {"calibration_status", ExposeType::Enum, Access::State, nullptr, "Calibration status.", N(kCalStatusValues), ExposeCategory::Diagnostic},
    {"calibration_progress", ExposeType::Numeric, Access::State, "%", "Calibration progress.", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 1},
    {"min_brightness_threshold", ExposeType::Numeric, Access::StateSet, "%", "Lowest brightness level mapped to 1 % on the dimmer slider.",
     nullptr, 0, ExposeCategory::Config, 1, 99, 1},
    {"max_brightness_threshold", ExposeType::Numeric, Access::StateSet, "%", "highest brightness level mapped to 100 % on the dimmer slider.",
     nullptr, 0, ExposeCategory::Config, 2, 100, 1},
    {"level_for_calibration", ExposeType::Numeric, Access::State, "%",
     "Brightness Calibration ensures your dimmer works within the optimal range for your specific bulb.", nullptr, 0,
     ExposeCategory::Diagnostic, 1, 100, 1},
    {"dimmer_transition_time", ExposeType::Numeric, Access::StateSet, "s", "Transition time", nullptr, 0, ExposeCategory::Config, 0, 50, 1, 1},   // 0..5 step 0.1
    {"dimming_light_rate", ExposeType::Enum, Access::StateSet, nullptr, "Speed of brightness change via external switch.", N(kRateValues),
     ExposeCategory::Config},
};
#undef N
constexpr BindingSpec kBindings_MINI_ZBDIM[] = { {1, 0x0006}, {1, 0x0008}, {1, 0xFC11} };
constexpr ReportingSpec kReports_MINI_ZBDIM[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {1, 0xFC11, 0x7006, 0x23, 10, 65000, 0, 0},
};
constexpr ConfigStep kSteps_MINI_ZBDIM[] = {
    s::ew_read<0x0016, 0x001E, 0x4001, 0x4002>(), s::ew_read<0x4003, 0x4006>(),   // the definition's own read
    s::ew_read<0x0000>(0x0006), s::ew_read<0x0000>(0x0008),                       // m.light: onOff, currentLevel
    s::ew_read<0x7004, 0x7005, 0x7006, 0x0014>(), s::ew_read<0x0015, 0x0020, 0x001F>(),
};
}  // namespace

extern const PreparedDefinition kDef_MINI_ZBDIM{
    .zigbee_models=kModels_MINI_ZBDIM, .zigbee_models_count=sizeof(kModels_MINI_ZBDIM)/sizeof(kModels_MINI_ZBDIM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZBDIM", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_MINI_ZBDIM, .exposes_count=sizeof(kExposes_MINI_ZBDIM)/sizeof(kExposes_MINI_ZBDIM[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MINI_ZBDIM, .from_zigbee_count=sizeof(kFz_MINI_ZBDIM)/sizeof(kFz_MINI_ZBDIM[0]),
    .to_zigbee=kTz_MINI_ZBDIM, .to_zigbee_count=sizeof(kTz_MINI_ZBDIM)/sizeof(kTz_MINI_ZBDIM[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MINI_ZBDIM, .bindings_count=sizeof(kBindings_MINI_ZBDIM)/sizeof(kBindings_MINI_ZBDIM[0]),
    .reports=kReports_MINI_ZBDIM, .reports_count=sizeof(kReports_MINI_ZBDIM)/sizeof(kReports_MINI_ZBDIM[0]),
    .config_steps=kSteps_MINI_ZBDIM, .config_steps_count=sizeof(kSteps_MINI_ZBDIM)/sizeof(kSteps_MINI_ZBDIM[0]),
};

}  // namespace zhc::devices::sonoff
