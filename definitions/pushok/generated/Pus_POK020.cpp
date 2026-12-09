// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Pushok POK020 — battery powered thermostat valve.
// z2m-source: pushok.ts #POK020 (extends m.onOff, m.battery, several rod
// numerics + pushokExtend.pok020Thermostat()).
// W6-T7b2: the vendor rows decode (they were exposed with no decoder): rod_zero_position (genAnalogInput resolution)
// / rod_length (genAnalogInput presentValue), rod_position (genAnalogOutput presentValue, %, read + write),
// external_temperature (genAnalogValue presentValue, read + write) — single floats, precision 1 — and z2m v26.139.0's
// control_preset (genMultistateOutput, conservative / moderate / aggressive; was exposed as `control_steps`);
// pok020Thermostat's sensor_source (remoteSensing bit 0, written as 0 / 1) and alarm (alarmMask lookup). ponytail:
// the sensor_source write clears remoteSensing's other bits (z2m keeps the last read mask); a lookup-less alarm value
// (z2m `unknown_N`) publishes nothing.
// z2m-source: pushok.ts #POK020
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"

#include <cctype>
#include <cstdlib>

namespace zhc::devices::pushok {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kRodRows[] = {
    {0x006A, "rod_zero_position", 1, nullptr, 0, 0, 1}, {0x0055, "rod_length", 1, nullptr, 0, 0, 1} };
constexpr g::ZclAttrMap kRodMap{ kRodRows, sizeof(kRodRows) / sizeof(kRodRows[0]) };
constexpr FzConverter kFzRod = g::zcl_attr_fz("genAnalogInput", &kRodMap);
constexpr g::ZclAttrRow kRodPositionRows[] = { {0x0055, "rod_position", 1, nullptr, 0, 0, 1} };
constexpr g::ZclAttrMap kRodPositionMap{ kRodPositionRows, sizeof(kRodPositionRows) / sizeof(kRodPositionRows[0]) };
constexpr FzConverter kFzRodPosition = g::zcl_attr_fz("genAnalogOutput", &kRodPositionMap);
// m.numeric precision 1: precisionRound(value, 1) before the write (W6-T7b2 fix round 1, m-2).
constexpr g::PrecisionWrite kRodPositionSpec{ { "rod_position", 0x0055, 0x39, 0, nullptr, 0 }, 1 };
constexpr TzConverter kTzRodPosition = g::precision_write_tz("genAnalogOutput", 0x000D, &kRodPositionSpec);
constexpr g::ZclAttrRow kExtTempRows[] = { {0x0055, "external_temperature", 1, nullptr, 0, 0, 1} };
constexpr g::ZclAttrMap kExtTempMap{ kExtTempRows, sizeof(kExtTempRows) / sizeof(kExtTempRows[0]) };
constexpr FzConverter kFzExtTemp = g::zcl_attr_fz("genAnalogValue", &kExtTempMap);
constexpr g::PrecisionWrite kExtTempSpec{ { "external_temperature", 0x0055, 0x39, 0, nullptr, 0 }, 1 };
constexpr TzConverter kTzExtTemp = g::precision_write_tz("genAnalogValue", 0x000E, &kExtTempSpec);
constexpr g::ZclWriteLookup kPresetLut[] = { {"conservative", 0}, {"moderate", 1}, {"aggressive", 2} };
constexpr const char* kPresets[] = { "conservative", "moderate", "aggressive" };
constexpr g::ZclAttrRow kPresetRows[] = { {0x0055, "control_preset", 1, kPresetLut, sizeof(kPresetLut) / sizeof(kPresetLut[0])} };
constexpr g::ZclAttrMap kPresetMap{ kPresetRows, sizeof(kPresetRows) / sizeof(kPresetRows[0]) };
constexpr FzConverter kFzPreset = g::zcl_attr_fz("genMultistateOutput", &kPresetMap);
// A number outside the lookup's 0..2 is refused (z2m getFromLookup throws; m-3).
constexpr g::ZclWriteSpec kPresetSpec{ "control_preset", 0x0055, 0x21, 0, kPresetLut, sizeof(kPresetLut) / sizeof(kPresetLut[0]), 0, 1, 0, 2 };
constexpr TzConverter kTzPreset = g::type_range_write_tz("genMultistateOutput", 0x0013, &kPresetSpec);
constexpr g::ZclWriteLookup kAlarmLut[] = {
    {"ok", 0}, {"never_calibrated", 1}, {"calibration_error_p0", 2}, {"calibration_error_p1_not_found", 3},
    {"calibration_error_p1_too_close", 4}, {"calibration_error_p2_too_small", 5}, {"calibration_error_p2_not_found", 6},
    {"calibration_lost", 7} };
constexpr const char* kAlarms[] = {
    "ok", "never_calibrated", "calibration_error_p0", "calibration_error_p1_not_found", "calibration_error_p1_too_close",
    "calibration_error_p2_too_small", "calibration_error_p2_not_found", "calibration_lost" };
constexpr g::ZclAttrRow kAlarmRows[] = { {0x001D, "alarm", 1, kAlarmLut, sizeof(kAlarmLut) / sizeof(kAlarmLut[0])} };
constexpr g::ZclAttrMap kAlarmMap{ kAlarmRows, sizeof(kAlarmRows) / sizeof(kAlarmRows[0]) };
constexpr FzConverter kFzAlarm = g::zcl_attr_fz("hvacThermostat", &kAlarmMap);
// remoteSensing 0x001A bit 0 -> sensor_source internal / external.
bool fz_sensor_source(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("26");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = (v->u & 0x01) ? "external" : "internal";
    return out.put("sensor_source", o);
}
constexpr FzConverter kFzSensorSource{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_sensor_source }, .user_config = nullptr };
constexpr g::ZclWriteLookup kSourceLut[] = { {"internal", 0}, {"external", 1} };
constexpr const char* kSources[] = { "internal", "external" };
constexpr g::ZclWriteSpec kSourceSpec{"sensor_source", 0x001A, 0x18, 0, kSourceLut, sizeof(kSourceLut) / sizeof(kSourceLut[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzSensorSource = g::zcl_write_tz("hvacThermostat", 0x0201, &kSourceSpec);
constexpr const char* kSystemModes[] = { "off", "heat" };

const FzConverter* const kFz_POK020[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzThermostat,
    &::zhc::generic::kFzBattery,
    &kFzRod, &kFzRodPosition, &kFzExtTemp, &kFzPreset, &kFzAlarm, &kFzSensorSource,
};
// z2m-source: v26.139.0 pushok.ts POK020 setpoint: Math.round(Number(value) * 100) to occupiedHeatingSetpoint (W6-H3
// fix 3: a string number and true are taken as z2m's Number() takes them; no 0.5 °C step).
constexpr g::ZclWriteSpec kSpecH3PokSetpoint{"occupied_heating_setpoint", 0x0012, 0x29, 0, nullptr, 0, g::kZclWriteNumberRound, 100};
// A word: Number("abc") is NaN, Math.round keeps it, and herdsman's processAttributeWrite writes the attribute's
// default instead — occupiedHeatingSetpoint 2000 (20.00 °C) (W6-H3 fix 5, F3-3). A blank string is Number("") = 0.
constexpr g::ZclWriteSpec kSpecH3PokDefault{"occupied_heating_setpoint", 0x0012, 0x29, 0, nullptr, 0};
bool js_number_is_nan(const char* str) {
    const char* b = str;
    while (*b && std::isspace(static_cast<unsigned char>(*b))) ++b;
    if (!*b) return false;   // "" / "  " → 0
    char* end = nullptr;
    (void)std::strtod(b, &end);
    while (end && *end && std::isspace(static_cast<unsigned char>(*end))) ++end;
    return end == b || (end && *end);
}
bool tz_h3_pok_setpoint(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    TzConverter inner = self;
    if (in.type == ValueType::StringRef && in.str && js_number_is_nan(in.str)) {
        inner.user_config = &kSpecH3PokDefault;
        Value d{}; d.type = ValueType::Int; d.i = 2000;
        return g::tz_zcl_write_attr(key, d, inner, def, ctx, out, n);
    }
    inner.user_config = &kSpecH3PokSetpoint;
    return g::tz_zcl_write_attr(key, in, inner, def, ctx, out, n);
}
constexpr TzConverter kTzH3PokSetpoint{.key = "occupied_heating_setpoint", .cluster = "hvacThermostat",
                                       .cluster_id = 0x0201, .command_id = 0x02, .fn = &tz_h3_pok_setpoint,
                                       .user_config = nullptr};
const TzConverter* const kTz_POK020[] = {
    &::zhc::generic::kTzOnOff,
    &kTzH3PokSetpoint, &::zhc::generic::kTzThermostat,
    &kTzRodPosition, &kTzExtTemp, &kTzPreset, &kTzSensorSource,
};
constexpr const char* kModels_POK020[] = { "POK020" };

}  // namespace


// --- hand-authored exposes block. Climate cluster handled by generic
//     thermostat FZ/TZ; rod_* + external_temperature + control_steps are
//     vendor-defined on genAnalogInput / genAnalogValue / genMultistateOutput
//     and surfaced for UI only (no specialised FZ wired yet). ---
constexpr Expose kAutoExposes[] = {
    {"state",                  ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature",      ExposeType::Numeric, Access::State,    "\xC2\xB0""C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint",   ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", nullptr, nullptr, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", nullptr, nullptr, 0},
    {"system_mode",            ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kSystemModes,
        sizeof(kSystemModes) / sizeof(kSystemModes[0])},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", nullptr, nullptr, 0,
        ExposeCategory::Config},
    {"sensor_source",          ExposeType::Enum,    Access::StateSet, nullptr,
        "Temperature sensor used for control", kSources, sizeof(kSources) / sizeof(kSources[0]), ExposeCategory::Config},
    {"alarm",                  ExposeType::Enum,    Access::State,    nullptr,
        "Calibration status alarm", kAlarms, sizeof(kAlarms) / sizeof(kAlarms[0]), ExposeCategory::Diagnostic},
    {"rod_zero_position",      ExposeType::Numeric, Access::State,    "mm",
        "Rod zero position", nullptr, 0, ExposeCategory::Diagnostic},
    {"rod_length",             ExposeType::Numeric, Access::State,    "mm",
        "Rod length", nullptr, 0, ExposeCategory::Diagnostic},
    {"rod_position",           ExposeType::Numeric, Access::StateSet, "%",
        "Rod position", nullptr, 0, ExposeCategory::State, 0, 100},
    {"external_temperature",   ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C",
        "External temperature", nullptr, 0, ExposeCategory::State, -50, 120},
    {"control_preset",         ExposeType::Enum,    Access::StateSet, nullptr,
        "Control steps preset", kPresets, sizeof(kPresets) / sizeof(kPresets[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0001},  // genPowerCfg
    {1, 0x0201},  // hvacThermostat
};
// --- end hand-authored block ---

extern const PreparedDefinition kDef_POK020{
    .zigbee_models=kModels_POK020, .zigbee_models_count=sizeof(kModels_POK020)/sizeof(kModels_POK020[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK020", .vendor="Pushok",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_POK020, .from_zigbee_count=sizeof(kFz_POK020)/sizeof(kFz_POK020[0]),
    .to_zigbee=kTz_POK020, .to_zigbee_count=sizeof(kTz_POK020)/sizeof(kTz_POK020[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::pushok
