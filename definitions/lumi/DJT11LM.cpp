// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara DJT11LM vibration sensor.
// z2m-source: lumi.ts #DJT11LM (lumi.vibration.aq1)
// lumi_basic (MI struct: battery, voltage, device temperature, outage count) and
// lumi_vibration_analog on closuresDoorLock: 0x0055 action {1 vibration, 2 tilt,
// 3 drop} (vibration → vibration true), 0x0503 angle, 0x0505 strength (the middle
// two bytes swapped), 0x0508 x / y / z axes (three LE int16) with the derived
// angles; lumi_vibration_sensitivity: genBasic 0xFF0D u8, code 0x115F, {low 21,
// medium 11, high 1} or 1-21.
// vibration_timeout: z2m publishes vibration false 90 s after the last vibration;
// the hub's shadow does (PreparedDefinition::vibration_timeout, z2m's default; no
// per-device option). Not ported: the x / y / z calibration options.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"

#include <cmath>
#include <utility>

namespace zhc::devices::lumi {
namespace {
bool num(const Value* v, double& d) {
    if (!v) return false;
    if (v->type == ValueType::Uint)      d = static_cast<double>(v->u);
    else if (v->type == ValueType::Int)  d = static_cast<double>(v->i);
    else return false;
    return true;
}
// JS Math.round: halves go up.
std::int64_t js_round(double x) { return static_cast<std::int64_t>(std::floor(x + 0.5)); }

bool fz_vibration(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    Value o{};
    double d = 0;
    if (num(msg.payload.find("85"), d) && d != 0) {   // 0x0055, truthy
        const char* action = d == 1 ? "vibration" : d == 2 ? "tilt" : d == 3 ? "drop" : nullptr;
        if (action) {
            o.type = ValueType::StringRef; o.str = action;
            out.put("action", o);
            if (d == 1) { o.type = ValueType::Bool; o.b = true; out.put("vibration", o); }
            any = true;
        }
    }
    if (num(msg.payload.find("1283"), d) && d != 0) {   // 0x0503
        o.type = ValueType::Int; o.i = static_cast<std::int64_t>(d);
        any = out.put("angle", o) || any;
    }
    if (num(msg.payload.find("1285"), d) && d != 0) {   // 0x0505
        const auto data = static_cast<std::uint64_t>(d) >> 8;
        o.type = ValueType::Uint; o.u = ((data & 0xFF) << 8) | ((data >> 8) & 0xFF);
        any = out.put("strength", o) || any;
    }
    if (const Value* a = msg.payload.find("1288"); a && a->type == ValueType::Uint && a->u) {   // 0x0508, u48
        const auto axis = [&](unsigned shift) {
            return static_cast<double>(static_cast<std::int16_t>((a->u >> shift) & 0xFFFF));
        };
        const double x = axis(0), y = axis(16), z = axis(32);
        constexpr double kDeg = 180.0 / 3.14159265358979323846;
        const std::pair<const char*, double> keys[] = {
            {"x_axis", x}, {"y_axis", y}, {"z_axis", z},
            {"angle_x", static_cast<double>(js_round(std::atan(x / std::sqrt(y * y + z * z)) * kDeg))},
            {"angle_y", static_cast<double>(js_round(std::atan(y / std::sqrt(x * x + z * z)) * kDeg))},
            {"angle_z", static_cast<double>(js_round(std::atan(z / std::sqrt(x * x + y * y)) * kDeg))},
        };
        for (const auto& [key, value] : keys) {
            o.type = ValueType::Int; o.i = static_cast<std::int64_t>(value);
            out.put(key, o);
        }
        const double r = std::sqrt(x * x + y * y + z * z);
        if (r > 0) {
            o.i = js_round(std::acos(x / r) * kDeg); out.put("angle_x_absolute", o);
            o.i = js_round(std::acos(y / r) * kDeg); out.put("angle_y_absolute", o);
        }
        any = true;
    }
    return any;
}
constexpr FzConverter kFzVibration{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresDoorLock",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_vibration },
    .user_config       = nullptr,
};
// lumi_vibration_sensitivity: genBasic 0xFF0D (65293) u8 with the Lumi code.
constexpr ::zhc::generic::ZclWriteLookup kSensitivityLut[] = {{"low", 0x15}, {"medium", 0x0B}, {"high", 0x01}};
constexpr ::zhc::generic::ZclWriteSpec kSensitivityWrite{"sensitivity", 0xFF0D, 0x20, 0x115F, kSensitivityLut, sizeof(kSensitivityLut) / sizeof(kSensitivityLut[0]), ::zhc::generic::kZclWriteLookupOrNumber};
constexpr TzConverter kTzSensitivity{
    .key         = "sensitivity",
    .cluster     = "genBasic",
    .cluster_id  = 0x0000,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSensitivityWrite,
};
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &kFzVibration,
};
const TzConverter* const kTz[] = { &kTzSensitivity };
constexpr const char* kModels[] = { "lumi.vibration.aq1" };
constexpr const char* kActions[] = { "vibration", "tilt", "drop" };
}
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"vibration", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    {"strength", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Sensitivity, 1 = highest, 21 = lowest", nullptr, 0,
     ExposeCategory::State, 1, 21},
    {"angle_x", ExposeType::Numeric, Access::State, "°", nullptr, nullptr, 0},
    {"angle_y", ExposeType::Numeric, Access::State, "°", nullptr, nullptr, 0},
    {"angle_z", ExposeType::Numeric, Access::State, "°", nullptr, nullptr, 0},
    {"x_axis", ExposeType::Numeric, Access::State, nullptr, "Accelerometer X value", nullptr, 0},
    {"y_axis", ExposeType::Numeric, Access::State, nullptr, "Accelerometer Y value", nullptr, 0},
    {"z_axis", ExposeType::Numeric, Access::State, nullptr, "Accelerometer Z value", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefDJT11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "DJT11LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    .vibration_timeout = 90,
};
}
