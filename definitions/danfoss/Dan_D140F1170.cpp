// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DEVI 140F1170 DEVIreg InControl floor heating thermostat (zigbeeModel devi_f).
// z2m: fzLocal.devi_thermostat = fz.thermostat plus floor_temperature = local_temperature and running_state =
//   "heat" when local_temperature < occupied_heating_setpoint else "idle" (each taken from the frame, else the last
//   known value: kept here in the device's runtime scratch); fz.hvac_user_interface (keypad_lockout);
//   fzLocal.devi_room_temperature = msTemperatureMeasurement measuredValue / 100 -> room_temperature (the optional
//   external sensor). tz: occupied heating setpoint (5-30 °C), local temperature calibration (-12.8..12.7),
//   system_mode (heat), min / max heat setpoint limits, keypad_lockout.
//   Configure: bind hvacThermostat, hvacUserInterfaceCfg, msTemperatureMeasurement; report localTemp and
//   occupiedHeatingSetpoint {0, 1 h, 10}, keypadLockout {10, 1 h}, measuredValue {10, 1 h, 100} (may fail when no
//   external sensor is fitted: optional); read localTemp, occupiedHeatingSetpoint, systemMode, the setpoint limits
//   and keypadLockout.
// Deferred: OTA; room_temperature null for the
//   "no sensor" value -32768 (the hub publishes no null: nothing is published).
// z2m-source: danfoss.ts #140F1170
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"

namespace zhc::devices::danfoss {
namespace {
namespace g = ::zhc::generic;
// scratch[0..4]: last local_temperature and setpoint (int16, 0.01 °C) and which of them are known (bits 0 / 1).
constexpr std::size_t kMemOff = 0;
struct Mem { std::int16_t local; std::int16_t setpoint; std::uint8_t known; };
bool number_of(const Value* v, float& f) {
    if (!v) return false;
    if (v->type == ValueType::Float) { f = v->f; return true; }
    if (v->type == ValueType::Int) { f = static_cast<float>(v->i); return true; }
    if (v->type == ValueType::Uint) { f = static_cast<float>(v->u); return true; }
    return false;
}
std::int16_t centi(float f) { return static_cast<std::int16_t>(f * 100.0f + (f < 0 ? -0.5f : 0.5f)); }
bool fz_devi_thermostat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def,
                        RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t before = out.count;
    if (!g::kFzThermostatZ2m.fn.zcl_fn(msg, g::kFzThermostatZ2m, def, ctx, out) || out.count == before) return false;
    Mem mem{0, 0, 0};
    DeviceRuntimeState* st = ctx.device_state();
    if (st) std::memcpy(&mem, st->scratch.data() + kMemOff, sizeof(mem));
    float local = 0, setpoint = 0;
    if (number_of(out.find("local_temperature"), local)) {
        Value f{}; f.type = ValueType::Float; f.f = local;
        out.put("floor_temperature", f);
        mem.local = centi(local);
        mem.known |= 1;
    } else {
        local = mem.local / 100.0f;
    }
    if (number_of(out.find("occupied_heating_setpoint"), setpoint)) {
        mem.setpoint = centi(setpoint);
        mem.known |= 2;
    } else {
        setpoint = mem.setpoint / 100.0f;
    }
    if (st) std::memcpy(st->scratch.data() + kMemOff, &mem, sizeof(mem));
    if (mem.known == 3) {
        Value r{}; r.type = ValueType::StringRef; r.str = local < setpoint ? "heat" : "idle";
        // Replace fz.thermostat's runningState-derived value, as z2m's assignment does.
        bool replaced = false;
        for (std::uint8_t i = 0; i < out.count; ++i)
            if (std::strcmp(out.items[i].key, "running_state") == 0) { out.items[i].value = r; replaced = true; }
        if (!replaced) out.put("running_state", r);
    }
    return true;
}
constexpr FzConverter kFzDeviThermostat{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_devi_thermostat }, .user_config = nullptr };
bool fz_room(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Int || v->i == -32768) return false;
    Value f{}; f.type = ValueType::Float; f.f = static_cast<float>(v->i) / 100.0f;
    return out.put("room_temperature", f);
}
constexpr FzConverter kFzRoom{
    .family = FrameFamily::Zcl, .cluster = "msTemperatureMeasurement",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_room }, .user_config = nullptr };
const FzConverter* const kFz[] = { &kFzDeviThermostat, &g::kFzHvacUserInterface, &kFzRoom };
// danfoss devi_occupied_heating_setpoint: utils.assertNumber; below 15 first write occupiedHeatingSetpoint 1500
// ("Work around the thermostat display clamp when crossing below 15C"), utils.sleep(3000); then write
// Math.round(value * 100) (int16, default response off). No read after (W6-H4 fix 1).
bool tz_devi_setpoint(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                      std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (in.type == ValueType::Float) d = g::float_as_decimal(in.f);
    else if (in.type == ValueType::Int) d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    const double sp = std::floor(d * 100 + 0.5);   // Math.round
    if (!std::isfinite(sp) || sp < -32768 || sp > 32767) return false;
    const bool low = d < 15;
    if (ctx.tz_frame == 0 && low) ctx.tz_frames_after = 1;
    else if (ctx.tz_frame == 1 && low) ctx.tz_gap_ms = 3000;
    else if (ctx.tz_frame != 0) return false;
    const auto v = static_cast<std::int16_t>(ctx.tz_frame == 0 && low ? 1500 : sp);
    const std::uint8_t f[] = {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, static_cast<std::uint8_t>(v),
                              static_cast<std::uint8_t>(static_cast<std::uint16_t>(v) >> 8)};
    if (out.size() < sizeof f) return false;
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzDeviSetpoint{
    .key = "occupied_heating_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = &tz_devi_setpoint, .user_config = nullptr };
const TzConverter* const kTz[] = {
    &kTzDeviSetpoint, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibration, &g::kTzThermostat,
    &g::kTzMinHeatSetpointLimit, &g::kTzMaxHeatSetpointLimit, &g::kTzKeypadLockout };
constexpr const char* kModes[] = { "heat" };
constexpr const char* kRunning[] = { "idle", "heat" };
constexpr const char* kLockout[] = { "unlock", "lock1", "lock2" };
#define DEG "\xC2\xB0""C"
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device",
     nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kModes, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunning, 2},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -12, 12, 0},
    {"floor_temperature", ExposeType::Numeric, Access::State, DEG, "Floor temperature", nullptr, 0},
    {"room_temperature", ExposeType::Numeric, Access::State, DEG, "Room temperature from optional external sensor",
     nullptr, 0},
    {"keypad_lockout", ExposeType::Enum, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     kLockout, 3},
};
#undef DEG
constexpr BindingSpec kBind[] = { {1, 0x0201}, {1, 0x0204}, {1, 0x0402} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {1, 0x0204, 0x0001, 0x30, 10, 3600, 0, 0},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0, kReportFlagOptional},
};
constexpr std::uint8_t kReadThermostat[] = { 0x00, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x15, 0x00, 0x16, 0x00 };
constexpr std::uint8_t kReadUi[] = { 0x01, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kReadThermostat, sizeof(kReadThermostat), 0, 0},
    {ConfigStepOp::Read, 1, 0x0204, 0, 0, kReadUi, sizeof(kReadUi), 0, 0},
};
constexpr const char* kModels[] = { "devi_f" };
}  // namespace

extern const PreparedDefinition kDef_D140F1170{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="140F1170", .vendor="DEVI",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::danfoss
