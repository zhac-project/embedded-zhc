// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sinope HP6000ZB — mini-split air conditioner interface.
// W6-T6a2: written from the z2m v26.139.0 run on this model (w6t5b/run.js) and its own converters: fz.fan (fan_mode +
// fan_state), the hvacThermostat converter (local_temperature and the setpoint to one decimal, system_mode by its
// own lookup 0 off / 3 cool / 4 heat / 6 fan_only / 8 dry, occupied_heating_setpoint from the heating setpoint or,
// when that is 0 / absent, the cooling one), the manuSpecificSinope converter (610 swing_mode, 613 display_led ON
// only for 1, currentSetpoint 0x012B → occupied_heating_setpoint). Writers: tz.thermostat_system_mode, tz.fan_mode,
// occupied_heating_setpoint → currentSetpoint Math.round(v * 100) (code 0x119C), swing_mode / display_led → 610 / 613
// ENUM8 ("ON" 1, else 0). configure = z2m's. Binary exposes publish true / false.
// Not ported: the 1 °C expose step is kept; tz.thermostat_local_temperature (get only).
// z2m-source: sinope.ts #HP6000ZB.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/sinope/_shared.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace zhc::devices::sinope {
namespace {

using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;

bool num_of(const DecodedMessage& msg, const char* id, double& d) {
    const Value* v = msg.payload.find(id);
    if (!v) return false;
    if (v->type == ValueType::Uint) d = static_cast<double>(v->u);
    else if (v->type == ValueType::Int) d = static_cast<double>(v->i);
    else if (v->type == ValueType::Float) d = v->f;
    else return false;
    return true;
}
void put_f(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double d) {
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(d); out.put(key, o);
}
void put_s(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s; out.put(key, o);
}
void put_b(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b; out.put(key, o);
}
// Number.parseFloat((x / 100).toFixed(1)): toFixed rounds the binary value (0.15 → 0.1, 0.45 → 0.5); an exact tie
// (x ending in 25 / 75) goes away from zero, where printf would round it to even.
double tenth(double raw) {
    const double a = std::fabs(raw);
    double r = 0;
    if (std::fmod(a, 50.0) == 25.0) {
        r = (std::floor(a / 10.0) + 1) / 10.0;
    } else {
        char b[32];
        std::snprintf(b, sizeof b, "%.1f", a / 100.0);
        r = std::strtod(b, nullptr);
    }
    return raw < 0 ? -r : r;
}

bool fz_hp_thermostat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (num_of(msg, "0", d)) put_f(out, "local_temperature", tenth(d));
    if (num_of(msg, "28", d)) {
        const int m = static_cast<int>(d);
        const char* s = m == 0 ? "off" : m == 3 ? "cool" : m == 4 ? "heat" : m == 6 ? "fan_only" : m == 8 ? "dry" : nullptr;
        if (s) put_s(out, "system_mode", s);
    }
    double heat = 0, cool = 0;
    const bool h = num_of(msg, "18", heat), c = num_of(msg, "17", cool);
    if ((h && heat != 0) || c) put_f(out, "occupied_heating_setpoint", tenth(h && heat != 0 ? heat : cool));
    return true;
}
bool fz_hp_manu(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (num_of(msg, "610", d)) put_b(out, "swing_mode", d == 1);
    if (num_of(msg, "613", d)) put_b(out, "display_led", d == 1);
    if (num_of(msg, "299", d)) put_f(out, "occupied_heating_setpoint", tenth(d));
    return true;
}
// fz.fan: fan_mode by constants.fanMode, fan_state OFF for off.
bool fz_hp_fan(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (!num_of(msg, "0", d)) return false;
    static constexpr const char* kModes[] = {"off", "low", "medium", "high", "on", "auto", "smart"};
    if (d < 0 || d > 6) return true;   // getKey → undefined
    const char* m = kModes[static_cast<int>(d)];
    put_s(out, "fan_mode", m);
    put_s(out, "fan_state", d == 0 ? "OFF" : "ON");
    return true;
}
constexpr FzConverter fz_of(const char* cluster, FromZigbeeFn fn) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fn }, .user_config = nullptr,
    };
}
constexpr FzConverter kFzThermostat = fz_of("hvacThermostat", fz_hp_thermostat);
constexpr FzConverter kFzManu = fz_of("manuSpecificSinope", fz_hp_manu);
constexpr FzConverter kFzFan = fz_of("hvacFanCtrl", fz_hp_fan);

// tz.fan_mode: constants.fanMode, hvacFanCtrl fanMode ENUM8.
constexpr ZclWriteLookup kFanModes[] = {{"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 4}, {"auto", 5}, {"smart", 6}};
constexpr ZclWriteSpec kSpecFanMode{"fan_mode", 0x0000, 0x30, 0, kFanModes, sizeof(kFanModes) / sizeof(kFanModes[0])};
constexpr TzConverter kTzFanMode = ::zhc::generic::zcl_write_tz("hvacFanCtrl", 0x0202, &kSpecFanMode);
// occupied_heating_setpoint → manuSpecificSinope currentSetpoint INT16, Math.round(v * 100), code 0x119C.
constexpr ZclWriteSpec kSpecSetpoint{"occupied_heating_setpoint", 0x012B, 0x29, 0x119C, nullptr, 0, 0, 100};
constexpr TzConverter kTzSetpoint = ::zhc::generic::type_range_write_tz("manuSpecificSinope", 0xFF01, &kSpecSetpoint);
// swing_mode / display_led: value === "ON" ? 1 : 0 (ENUM8, code 0x119C).
bool tz_on_is_1(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    Value v{}; v.type = ValueType::Uint;
    v.u = (in.type == ValueType::Bool && in.b) || (in.type == ValueType::StringRef && in.str && std::strcmp(in.str, "ON") == 0);
    return ::zhc::generic::tz_zcl_write_attr(key, v, self, def, ctx, out, n);
}
constexpr ZclWriteSpec kSpecSwing{"swing_mode", 0x0262, 0x30, 0x119C, nullptr, 0};
constexpr ZclWriteSpec kSpecLed{"display_led", 0x0265, 0x30, 0x119C, nullptr, 0};
constexpr TzConverter kTzSwing{.key = "swing_mode", .cluster = "manuSpecificSinope", .cluster_id = 0xFF01,
                               .command_id = 0x02, .fn = tz_on_is_1, .user_config = &kSpecSwing};
constexpr TzConverter kTzLed{.key = "display_led", .cluster = "manuSpecificSinope", .cluster_id = 0xFF01,
                             .command_id = 0x02, .fn = tz_on_is_1, .user_config = &kSpecLed};

constexpr const char* kV_system_mode[] = { "off", "heat", "cool", "dry", "fan_only" };
constexpr const char* kV_fan_mode[] = { "low", "medium", "high", "auto" };
const FzConverter* const kFz[] = { &kFzFan, &kFzThermostat, &kFzManu };
const TzConverter* const kTz[] = { &::zhc::generic::kTzThermostatSystemModeZ2m, &kTzFanMode, &kTzSetpoint, &kTzSwing, &kTzLed };
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 16, 30, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the fan", kV_fan_mode, sizeof(kV_fan_mode) / sizeof(kV_fan_mode[0]), ExposeCategory::State},
    {"swing_mode", ExposeType::Binary, Access::StateSet, nullptr, "Vertical Swing", nullptr, 0, ExposeCategory::State},
    {"display_led", ExposeType::Binary, Access::StateSet, nullptr, "Display LED", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0201}, {1, 0x0202}, {1, 0xFF01} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {1, 0xFF01, 0x012B, 0x29, 1, 3600, 10, 0x119C},
};
constexpr const char* kModels[] = { "HP6000ZB-GE", "HP6000ZB-HS", "HP6000ZB-MA" };

}  // namespace

extern const PreparedDefinition kDef_HP6000ZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HP6000ZB", .vendor="Sinope",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::sinope
