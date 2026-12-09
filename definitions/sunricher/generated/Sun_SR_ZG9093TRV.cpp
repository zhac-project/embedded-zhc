// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher SR-ZG9093TRV — auto-generated.
// Zigbee thermostatic radiator valve
// z2m-source: sunricher.ts #SR-ZG9093TRV.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: sunricher.ts #SR-ZG9093TRV).
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
// W6-T4 fix I-2 / fix round 2: z2m sunricher.extend.thermostatCurrentHeatingSetpoint (lib/sunricher.ts):
// current_heating_setpoint = unoccupiedHeatingSetpoint (0x0014) when awayOrBoostMode (0x2002) is 1, else
// occupiedHeatingSetpoint (0x0012), in °C; the writer sends 0x0014 in away mode, else 0x0012, rounded to a half
// degree. z2m reads awayOrBoostMode from the device and keeps it (globalStore); here the frame's 0x2002, else the
// device's kept `away_or_boost_mode` (published from 0x2002 with z2m thermostatPreset's words {0 normal, 1 away,
// 2 forced}; the hub keeps it, ctx.state_text). Unknown counts as not away.
constexpr const char* kAwayOrBoostWords[] = {"normal", "away", "forced"};
bool kept_away(RuntimeContext& ctx) {
    char b[8];
    return ctx.state_text && ctx.state_text(ctx.device_index, "away_or_boost_mode", b, sizeof b) &&
           std::strcmp(b, "away") == 0;
}
bool fz_current_heating_setpoint(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                 RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* occ = msg.payload.find("18");
    const Value* unocc = msg.payload.find("20");
    const Value* mode = msg.payload.find("8194");
    bool emitted = false;
    if (mode && mode->type == ValueType::Uint && mode->u < 3) {
        Value w{}; w.type = ValueType::StringRef; w.str = kAwayOrBoostWords[mode->u];
        emitted = out.put("away_or_boost_mode", w);
    }
    if (!occ && !unocc) return emitted;
    const bool away = mode && mode->type == ValueType::Uint ? mode->u == 1 : kept_away(ctx);
    const Value* v = away && unocc ? unocc : occ;
    return ::zhc::generic::put_thermostat_celsius(out, "current_heating_setpoint", v, 100, false) || emitted;
}
bool tz_current_heating_setpoint(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                                 RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (key != "current_heating_setpoint" || out.size() < 8) return false;
    double v = 0;
    if (in.type == ValueType::Float) v = in.f;
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else return false;
    // z2m-source: v26.139.0 lib/sunricher.ts:793: Number((Math.round(Number((v * 2).toFixed(1))) / 2).toFixed(1)) * 100
    // (toFixed rounds a tie up, as Math.round: 21.24 → 42.48 → "42.5" → 43 → 21.5 °C); herdsman's INT16 is the only
    // bound (W6-H3 fix 3 / fix 5).
    const double r = std::floor(std::floor(std::floor(v * 2.0 * 10.0 + 0.5) / 10.0 + 0.5) / 2.0 * 100.0 + 0.5);
    if (!(r >= -32768.0 && r <= 32767.0)) return false;
    const auto raw = static_cast<std::int16_t>(r);
    const std::uint16_t attr = kept_away(ctx) ? 0x0014 : 0x0012;
    const std::uint8_t f[] = {0x10, 0x00, 0x02, static_cast<std::uint8_t>(attr), 0x00, 0x29,
                              static_cast<std::uint8_t>(raw & 0xFF), static_cast<std::uint8_t>((raw >> 8) & 0xFF)};
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzCurrentHeatingSetpoint{.key = "current_heating_setpoint", .cluster = "hvacThermostat",
                                                .cluster_id = 0x0201, .command_id = 0x02,
                                                .fn = tz_current_heating_setpoint, .user_config = nullptr};
constexpr FzConverter kFzCurrentHeatingSetpoint{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = {.zcl_fn = fz_current_heating_setpoint}, .user_config = nullptr};
// W6-T4b: z2m settings (child_lock) — attribute writes / reports as z2m's converters.
// z2m expose / converter words (W6-H2 fix 1): the converter writes 1 only for its on word.
constexpr ::zhc::generic::ZclWriteLookup kW6b_SR_ZG9093TRV_0_specWords[] = {{"LOCK", 1}, {"UNLOCK", 0}};
constexpr ::zhc::generic::ZclWriteSpec kW6b_SR_ZG9093TRV_0_spec{"child_lock", 0x0001, 0x30, 0x0000, kW6b_SR_ZG9093TRV_0_specWords, sizeof(kW6b_SR_ZG9093TRV_0_specWords) / sizeof(kW6b_SR_ZG9093TRV_0_specWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kW6b_SR_ZG9093TRV_0_tz = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kW6b_SR_ZG9093TRV_0_spec);
constexpr ::zhc::generic::ZclAttrRow kW6b_SR_ZG9093TRV_m0_rows[] = {{0x0001, "child_lock", 1, nullptr, static_cast<std::uint8_t>(0), ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kW6b_SR_ZG9093TRV_m0{kW6b_SR_ZG9093TRV_m0_rows, sizeof(kW6b_SR_ZG9093TRV_m0_rows) / sizeof(kW6b_SR_ZG9093TRV_m0_rows[0]), 0x0000};
constexpr FzConverter kW6b_SR_ZG9093TRV_m0_fz = ::zhc::generic::zcl_attr_fz("hvacUserInterfaceCfg", &kW6b_SR_ZG9093TRV_m0);
const FzConverter* const kFz_SR_ZG9093TRV[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzThermostatZ2m,
    &kFzCurrentHeatingSetpoint,
    &::zhc::generic::kFzHvacUserInterface,
    &kW6b_SR_ZG9093TRV_m0_fz,
};
// z2m-source: v26.139.0 (W6-H3): tz.thermostat_system_mode with the plain constants (no legacy "Sleep" / "emergency heating"), exact words.
constexpr ::zhc::generic::ZclWriteLookup kH3SystemModes[] = {{"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"emergency_heating", 5}, {"precooling", 6}, {"fan_only", 7}, {"dry", 8}, {"sleep", 9}};
constexpr ::zhc::generic::ZclWriteSpec kSpecH3SystemMode{"system_mode", 0x001C, 0x30, 0, kH3SystemModes, sizeof(kH3SystemModes) / sizeof(kH3SystemModes[0]), ::zhc::generic::kZclWriteExact};
constexpr TzConverter kTzH3SystemMode = ::zhc::generic::zcl_write_tz("hvacThermostat", 0x0201, &kSpecH3SystemMode);
const TzConverter* const kTz_SR_ZG9093TRV[] = {
    &kTzCurrentHeatingSetpoint,
    &kW6b_SR_ZG9093TRV_0_tz,
    &kTzH3SystemMode,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &::zhc::generic::kTzTemperatureDisplayMode,
    &::zhc::generic::kTzThermostat,
};
constexpr const char* kModels_SR_ZG9093TRV[] = { "ZG9340" };

}  // namespace


// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kW6V_SR_ZG9093TRV_running_state[] = {"idle", "heat"};
constexpr const char* kW6V_SR_ZG9093TRV_temperature_display_mode[] = {"set_temp", "room_temp"};
constexpr const char* kW6V_SR_ZG9093TRV_sm_system_mode[] = {"off", "auto", "heat", "sleep"};
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_SR_ZG9093TRV_sm_system_mode, sizeof(kW6V_SR_ZG9093TRV_sm_system_mode) / sizeof(kW6V_SR_ZG9093TRV_sm_system_mode[0])},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -30, 30},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_SR_ZG9093TRV_running_state, sizeof(kW6V_SR_ZG9093TRV_running_state) / sizeof(kW6V_SR_ZG9093TRV_running_state[0])},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_SR_ZG9093TRV_temperature_display_mode, sizeof(kW6V_SR_ZG9093TRV_temperature_display_mode) / sizeof(kW6V_SR_ZG9093TRV_temperature_display_mode[0])},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fcdb3352b224;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_SR_ZG9093TRV{
    .zigbee_models=kModels_SR_ZG9093TRV, .zigbee_models_count=sizeof(kModels_SR_ZG9093TRV)/sizeof(kModels_SR_ZG9093TRV[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9093TRV", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9093TRV, .from_zigbee_count=sizeof(kFz_SR_ZG9093TRV)/sizeof(kFz_SR_ZG9093TRV[0]),
    .to_zigbee=kTz_SR_ZG9093TRV, .to_zigbee_count=sizeof(kTz_SR_ZG9093TRV)/sizeof(kTz_SR_ZG9093TRV[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::sunricher
